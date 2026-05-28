# Thermal Z compensation for load-cell probes.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports the Creality K2 Plus prth_tmp_comp / temp_non_linaer machinery as a
# generic Klipper extra. Two compensation curves are supported:
#
#  - LINEAR (per `prth_tmp_comp` 4-tuple [T0, Tmax, comp_at_T0, slope]):
#        offset(T) = slope * clamp(T - T0, 0, Tmax - T0) + comp_at_T0
#    Selected when `temp_non_linear: False`.
#
#  - NON-LINEAR (per `temp_non_linaer_a/b/c` quadratic):
#        offset(T) = a*T*T + b*T + c
#    Selected when `temp_non_linear: True`.
#
# Cumulative-heating-time bucket selector: as the machine ages the thermal
# coefficients drift. The Creality firmware reads `cumulative_heating_time`
# from EEPROM and selects matching (a, b, c) tuples from parallel arrays
# `temp_non_linaer_a/b/c_list` keyed by total heat-hours. This module
# exposes:
#   SET_CUMULATIVE_HEATING_TIME HEATING_TIME=<hours>
# to switch buckets at runtime, plus:
#   SET_TEMP_NOT_LINEAR A=<a> B=<b> C=<c> STATE=<0|1>
# to override coefficients live (STATE=0 = preview-only, STATE=1 = apply).
#
# Integration with load_cell_probe:
#   On each successful probe, the host queries get_z_now_comp() and
#   *adds* the result to the Z value the probe handler returns. This means
#   downstream consumers (BED_MESH_CALIBRATE, G28 Z, …) all see the
#   thermally-corrected Z without any further wiring.
#
# Reverse-engineered from prtouch_v3's PRTouchEndstopWrapper:
#   - get_temp_compensate / get_temperature_compensate
#   - get_z_now_comp  (the hot-path cache keyed on heater.target_temp)
#   - cmd_SET_TEMP_NOT_LINEAR
#   - cmd_SET_CUMULATIVE_HEATING_TIME

import logging


_FLOOR_DEFAULT = 0.0       # smallest comp magnitude; values below this are zeroed
_DEFAULT_HEATER = "extruder"


def _parse_floats(s, name):
    try:
        return [float(p.strip()) for p in s.split(",") if p.strip()]
    except ValueError:
        raise ValueError(
            "load_cell_thermal_comp: %s must be a comma-separated list of "
            "floats; got %r" % (name, s))


class LoadCellThermalComp:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        # Which heater drives the compensation curve. Default = extruder.
        self.heater_name = config.get("heater", _DEFAULT_HEATER)

        # Linear curve: 4 values "T0, Tmax, comp_at_T0, slope" (Creality
        # prth_tmp_comp). Example "26, 300, 0, 0.0115" = no comp at 26°C,
        # rising linearly to 0.0115·(300-26) = 3.15 mm at 300°C.
        linear_str = config.get("linear_comp", default="").strip()
        if linear_str:
            vals = _parse_floats(linear_str, "linear_comp")
            if len(vals) != 4:
                raise config.error(
                    "load_cell_thermal_comp: linear_comp needs exactly 4 "
                    "values (T0, Tmax, comp_at_T0, slope); got %d" % len(vals))
            self.linear = tuple(vals)
        else:
            self.linear = None

        # Non-linear quadratic curve: a*T^2 + b*T + c (the temp_non_linaer
        # family). Single point (current bucket); parallel arrays for
        # cumulative-heating-time buckets are set separately below.
        self.nl_a = config.getfloat("not_linear_a", default=0.0)
        self.nl_b = config.getfloat("not_linear_b", default=0.0)
        self.nl_c = config.getfloat("not_linear_c", default=0.0)

        # Cumulative-heating-time buckets (parallel arrays). Each entry of
        # cumulative_heating_time has matching coefficients in the
        # not_linear_{a,b,c}_list. The active bucket is selected by
        # SET_CUMULATIVE_HEATING_TIME HEATING_TIME=<value> at runtime.
        cht_str = config.get("cumulative_heating_time", default="").strip()
        self.cht_list = _parse_floats(cht_str, "cumulative_heating_time") \
            if cht_str else []
        self.nl_a_list = _parse_floats(
            config.get("not_linear_a_list", default=""),
            "not_linear_a_list") if config.get(
                "not_linear_a_list", default="").strip() else []
        self.nl_b_list = _parse_floats(
            config.get("not_linear_b_list", default=""),
            "not_linear_b_list") if config.get(
                "not_linear_b_list", default="").strip() else []
        self.nl_c_list = _parse_floats(
            config.get("not_linear_c_list", default=""),
            "not_linear_c_list") if config.get(
                "not_linear_c_list", default="").strip() else []
        if self.cht_list:
            ok = all(len(x) == len(self.cht_list)
                     for x in (self.nl_a_list, self.nl_b_list, self.nl_c_list))
            if not ok:
                raise config.error(
                    "load_cell_thermal_comp: cumulative_heating_time and "
                    "not_linear_{a,b,c}_list must all have the same length")

        # Use the non-linear curve when set; otherwise fall back to linear.
        self.use_non_linear = config.getboolean(
            "temp_non_linear", default=bool(self.nl_a or self.nl_b or self.nl_c))

        # Z compensation floor — never report a value with magnitude below
        # this (avoids dithering jitter into the toolhead position).
        self.comp_floor = config.getfloat("comp_floor", default=_FLOOR_DEFAULT)

        # Cached result of the last get_z_now_comp() call. Re-computed only
        # when heater.target_temp changes.
        self._last_target = None
        self._cached_comp = 0.0
        self._g28_temp = None         # target_temp captured at last G28 Z

        # Register gcode commands.
        self.gcode.register_command(
            "SET_TEMP_NOT_LINEAR", self._cmd_SET_TEMP_NOT_LINEAR,
            desc=("Set non-linear thermal-compensation coefficients live. "
                  "STATE=0 previews; STATE=1 applies."))
        self.gcode.register_command(
            "SET_CUMULATIVE_HEATING_TIME", self._cmd_SET_CUMULATIVE_HEATING_TIME,
            desc=("Select the (a,b,c) coefficient bucket matching the "
                  "given cumulative heating time in hours."))

        # Wire ourselves into Klipper's get_status output.
        self.printer.register_event_handler(
            "homing:home_rails_end", self._on_home_rails_end)

    # ------------------------------------------------------------------ public API
    def get_temp_compensate(self, temp):
        """Return the comp offset (mm) at temperature `temp` (°C).

        Used by load_cell_probe to add to the raw triggered Z.
        """
        if self.use_non_linear and (self.nl_a or self.nl_b or self.nl_c):
            return self.nl_a * temp * temp + self.nl_b * temp + self.nl_c
        if self.linear is not None:
            t0, tmax, comp_at_t0, slope = self.linear
            x = max(0.0, min(tmax - t0, temp - t0))
            return slope * x + comp_at_t0
        return 0.0

    def get_z_now_comp(self):
        """Cached compensation for the *current* heater target_temp.

        Re-evaluated only when target_temp changes. Mirrors
        PRTouchEndstopWrapper.get_z_now_comp from the RE.
        """
        heater = self._lookup_heater()
        if heater is None:
            return 0.0
        target = heater.target_temp
        g28_temp = self._g28_temp if self._g28_temp is not None else target
        if target == self._last_target:
            return self._cached_comp
        comp_t   = self.get_temp_compensate(target)
        comp_g28 = self.get_temp_compensate(g28_temp)
        comp = comp_t - comp_g28
        # Floor: ignore tiny corrections, never go below 0 (matches Creality
        # clamp where now_comp >= max(floor, 0)).
        if abs(comp) < self.comp_floor:
            comp = 0.0
        if comp < 0:
            comp = 0.0
        self._last_target = target
        self._cached_comp = comp
        return comp

    # ------------------------------------------------------------------ gcode handlers
    def _cmd_SET_TEMP_NOT_LINEAR(self, gcmd):
        a     = gcmd.get_float("A",     default=self.nl_a)
        b     = gcmd.get_float("B",     default=self.nl_b)
        c     = gcmd.get_float("C",     default=self.nl_c)
        state = gcmd.get_int("STATE",   default=1, minval=0, maxval=1)
        gcmd.respond_info(
            "load_cell_thermal_comp: A=%.6f B=%.6f C=%.6f STATE=%d"
            % (a, b, c, state))
        if state != 1:
            return  # preview only
        self.nl_a, self.nl_b, self.nl_c = a, b, c
        self.use_non_linear = True
        # Invalidate cache so next get_z_now_comp() picks up the new curve.
        self._last_target = None

    def _cmd_SET_CUMULATIVE_HEATING_TIME(self, gcmd):
        if not self.cht_list:
            gcmd.respond_info(
                "load_cell_thermal_comp: no cumulative_heating_time list "
                "configured")
            return
        ht = gcmd.get_int("HEATING_TIME", default=None)
        if ht is None:
            gcmd.respond_info(
                "load_cell_thermal_comp: HEATING_TIME parameter missing")
            return
        # Match the bucket whose threshold equals HEATING_TIME (Creality
        # uses equality, not the nearest-bucket interpretation).
        if ht not in (int(x) for x in self.cht_list):
            gcmd.respond_info(
                "load_cell_thermal_comp: no bucket matches HEATING_TIME=%d "
                "(configured buckets: %s)"
                % (ht, [int(x) for x in self.cht_list]))
            return
        idx = [int(x) for x in self.cht_list].index(ht)
        self.nl_a = self.nl_a_list[idx]
        self.nl_b = self.nl_b_list[idx]
        self.nl_c = self.nl_c_list[idx]
        self.use_non_linear = True
        self._last_target = None
        gcmd.respond_info(
            "revise temp_non_linear; a=%g b=%g c=%g"
            % (self.nl_a, self.nl_b, self.nl_c))

    # ------------------------------------------------------------------ hooks
    def _on_home_rails_end(self, homing_state, rails):
        # Snapshot the heater target at the moment of Z homing — this is
        # the "reference" the cached comp is relative to.
        heater = self._lookup_heater()
        if heater is None:
            return
        rail_names = [getattr(r, "get_name", lambda: "")() for r in rails]
        if "stepper_z" not in rail_names:
            return
        self._g28_temp = heater.target_temp
        self._last_target = None

    # ------------------------------------------------------------------ helpers
    def _lookup_heater(self):
        try:
            if self.heater_name == "extruder":
                return self.printer.lookup_object("extruder").heater
            return self.printer.lookup_object(
                "heater " + self.heater_name).heater
        except Exception:
            return None

    def get_status(self, eventtime=None):
        return {
            "use_non_linear": self.use_non_linear,
            "a": self.nl_a, "b": self.nl_b, "c": self.nl_c,
            "linear": self.linear,
            "now_comp": self._cached_comp,
            "g28_temp": self._g28_temp,
        }


def load_config(config):
    return LoadCellThermalComp(config)
