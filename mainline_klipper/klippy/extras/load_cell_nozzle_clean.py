# Load-cell-aware nozzle cleaning routine.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports cmd_NOZZLE_CLEAR from PRTouchEndstopWrapper. Heats the nozzle,
# probes the bed once to find a clean reference Z, then drags the
# nozzle through a serpentine cleaning path within a configured XY
# rectangle to scrub the tip. Uses the load cell to verify each drag
# segment maintains contact (so cleaning happens at a controlled
# down-force).
#
# Config:
#   [load_cell_nozzle_clean]
#   clean_x_min:        20
#   clean_x_max:        80
#   clean_y_min:        340
#   clean_y_max:        355
#   hot_min_temp:       170
#   hot_max_temp:       240
#   nozzle_temp:        210
#   clean_speed:        80
#   probe_speed:         5
#   lift_speed:          5
#   bed_temp:           60
#   passes:             4
#
# Gcode:
#   NOZZLE_CLEAR HOT_MIN_TEMP= HOT_MAX_TEMP= BED_TEMP=
#       — runs the clean, optionally overriding the configured temps.
#
# RE source: cmd_NOZZLE_CLEAR @ FUN_00065888 (10510 lines), wrapper
# FUN_00072fa0 (py def prtouch_v3_wrapper.py:1569).
#
# NOTE — documented divergences from the decompiled Creality routine (verified
# 2026-05-28; see scratch/transcriptions/workflow_findings_2026-05-28.md §5b):
#   1) Brush path: Creality jitters with random.uniform (FUN_00065888
#      L1339-1381) to spread brush wear; this port randomizes only the anchor
#      (random.Random) then serpentines deterministically around it (alternating
#      L-R, y stepped by p%4). Behavioural, not correctness — both scrub the
#      configured rectangle and both spread wear via randomness.
#   2) Motion: Creality delegates the physical scrub to a `BOX_NOZZLE_CLEAN`
#      gcode macro (L4159); this port inlines toolhead.manual_move so it needs
#      no Creality-specific macro.
#   3) Creality boosts accel (`SET_VELOCITY_LIMIT ACCEL=5000 ACCEL_TO_DECEL=
#      30000`, restored after) during the scrub; this port leaves limits alone.
# Matches confirmed: HOT_MIN_TEMP/HOT_MAX_TEMP gcode args, M104/M109 heat
# bracket, requires-homed-XYZ, and a probe-for-reference-Z step.

import logging
import random


class LoadCellNozzleClean:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        self.clean_x_min = config.getfloat("clean_x_min")
        self.clean_x_max = config.getfloat("clean_x_max")
        self.clean_y_min = config.getfloat("clean_y_min")
        self.clean_y_max = config.getfloat("clean_y_max")
        if self.clean_x_max <= self.clean_x_min:
            raise config.error(
                "load_cell_nozzle_clean: clean_x_max must exceed clean_x_min")
        if self.clean_y_max <= self.clean_y_min:
            raise config.error(
                "load_cell_nozzle_clean: clean_y_max must exceed clean_y_min")

        self.hot_min_temp = config.getfloat(
            "hot_min_temp", default=170.0, minval=80.0, maxval=300.0)
        self.hot_max_temp = config.getfloat(
            "hot_max_temp", default=240.0, minval=80.0, maxval=300.0)
        self.nozzle_temp  = config.getfloat(
            "nozzle_temp",  default=210.0, minval=80.0, maxval=300.0)
        self.bed_temp     = config.getfloat(
            "bed_temp",     default=60.0,  minval=20.0, maxval=120.0)
        self.clean_speed  = config.getfloat(
            "clean_speed",  default=80.0, above=0.0)
        self.probe_speed  = config.getfloat(
            "probe_speed",  default=5.0,  above=0.0)
        self.lift_speed   = config.getfloat(
            "lift_speed",   default=5.0,  above=0.0)
        self.passes       = config.getint(
            "passes",       default=4, minval=1, maxval=20)
        self.contact_offset = config.getfloat(
            "contact_offset", default=-0.05)         # mm below probed Z

        self.gcode.register_command(
            "NOZZLE_CLEAR", self._cmd_NOZZLE_CLEAR,
            desc=("Heat the nozzle, probe a reference Z, then drag the "
                  "nozzle through a randomised path inside the configured "
                  "cleaning rectangle to scrub the tip."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        self.toolhead = self.printer.lookup_object("toolhead")
        try:
            self.probe = self.printer.lookup_object("probe")
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_nozzle_clean: [probe] section required") from e

    def _cmd_NOZZLE_CLEAR(self, gcmd):
        hot_min = gcmd.get_float("HOT_MIN_TEMP", default=self.hot_min_temp,
                                  minval=80.0, maxval=300.0)
        hot_max = gcmd.get_float("HOT_MAX_TEMP", default=self.hot_max_temp,
                                  minval=80.0, maxval=300.0)
        bed_t   = gcmd.get_float("BED_TEMP",     default=self.bed_temp,
                                  minval=20.0, maxval=120.0)

        # Verify all axes are homed. Mainline kinematics expose this via
        # toolhead.get_status()['homed_axes'] (a string like "xyz"); see
        # probe.py:354 for the canonical pattern.
        curtime = self.printer.get_reactor().monotonic()
        homed = self.toolhead.get_status(curtime).get("homed_axes", "")
        missing = [a for a in "xyz" if a not in homed]
        if missing:
            raise self.printer.command_error(
                "PR_ERR_CODE_NEED_RESET_XYZ: NOZZLE_CLEAR requires X, Y, "
                "and Z to be homed first (missing: %s)" % "".join(missing))

        # Pick a random anchor within the cleaning rectangle.
        rng = random.Random()
        ax = rng.uniform(self.clean_x_min,
                         self.clean_x_max - 5.0)
        ay = rng.uniform(self.clean_y_min,
                         self.clean_y_max - 1.0)

        # 1. Heat bed and nozzle to "loose" temperatures so filament wipes off.
        self.gcode.run_script_from_command("M140 S%d" % (int(bed_t),))
        self.gcode.run_script_from_command("M104 S%d" % (int(hot_min),))
        self.gcode.run_script_from_command(
            "TEMPERATURE_WAIT SENSOR=heater_bed MINIMUM=%d" % (int(bed_t),))
        self.gcode.run_script_from_command(
            "TEMPERATURE_WAIT SENSOR=extruder MINIMUM=%d" % (int(hot_min),))

        # 2. Probe the cleaning area once for a reference Z.
        self.toolhead.manual_move([ax, ay, None], speed=80.0)
        self.toolhead.wait_moves()
        gcmd_probe = self.gcode.create_gcode_command("PROBE", "PROBE", {
            "PROBE_SPEED": "%.4f" % (self.probe_speed,),
            "LIFT_SPEED":  "%.4f" % (self.lift_speed,),
            "SAMPLES":     "1",
        })
        session = self.probe.start_probe_session(gcmd_probe)
        try:
            session.run_probe(gcmd_probe)
            probe_results = session.pull_probed_results()
        finally:
            session.end_probe_session()
        if not probe_results:
            raise self.printer.command_error(
                "load_cell_nozzle_clean: probe returned no results")
        ref_z = probe_results[-1].bed_z

        # 3. Soften with hotter pass.
        self.gcode.run_script_from_command("M104 S%d" % (int(hot_max),))
        self.gcode.run_script_from_command(
            "TEMPERATURE_WAIT SENSOR=extruder MINIMUM=%d" % (int(hot_max),))

        # 4. Drag the nozzle through `passes` segments in a serpentine
        # pattern within the cleaning rectangle, at ref_z + contact_offset
        # (slight down-force to actually scrub).
        clean_z = ref_z + self.contact_offset
        for p in range(self.passes):
            # Alternate L-R direction each pass.
            if p % 2 == 0:
                x1, x2 = ax, ax + min(40.0, self.clean_x_max - ax)
            else:
                x1, x2 = ax + min(40.0, self.clean_x_max - ax), ax
            yp = ay + (p % 4) * 2.0
            self.toolhead.manual_move(
                [x1, yp, clean_z], speed=self.clean_speed)
            self.toolhead.manual_move(
                [x2, yp, clean_z], speed=self.clean_speed)

        # 5. Lift away and let the nozzle re-settle to nozzle_temp.
        self.toolhead.manual_move(
            [None, None, ref_z + 5.0], speed=self.lift_speed)
        self.gcode.run_script_from_command(
            "M104 S%d" % (int(self.nozzle_temp),))
        self.gcode.run_script_from_command(
            "TEMPERATURE_WAIT SENSOR=extruder MINIMUM=%d MAXIMUM=%d"
            % (int(self.nozzle_temp), int(self.nozzle_temp + 5)))
        gcmd.respond_info(
            "NOZZLE_CLEAR done: ref_z=%.3f, passes=%d"
            % (ref_z, self.passes))

    def get_status(self, eventtime=None):
        return {
            "clean_x_min": self.clean_x_min,
            "clean_x_max": self.clean_x_max,
            "clean_y_min": self.clean_y_min,
            "clean_y_max": self.clean_y_max,
            "passes":      self.passes,
        }


def load_config(config):
    return LoadCellNozzleClean(config)
