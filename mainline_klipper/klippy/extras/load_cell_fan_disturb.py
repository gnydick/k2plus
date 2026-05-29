# Fan-disturbance suppression around load-cell probing.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# The toolhead fans on a load-cell printer couple vibration into the
# strain gauge — visible as a ~50-200 g noise floor at full RPM that can
# mask the per-step trigger threshold. This extra saves the controlled-
# fan speeds at the start of each probe, forces them down to the
# configured ceiling, then restores them at probe completion.
#
# Config:
#   [load_cell_fan_disturb]
#   fans:      fan, heater_fan toolhead_cooling_fan
#   min_fans:  0.6                # ceiling fraction during probing (0..1)
#
# Implementation:
#   Verified against mainline `klippy/extras/fan.py:69` —
#   `Fan.set_speed(self, value, print_time=None)`. The value is the FIRST
#   arg, print_time the second. The Fan object lives directly under
#   `[fan]` or as a member of a wrapper (e.g. `heater_fan.fan`,
#   `controller_fan.fan`, `fan_generic.fan`); we look it up either way.

import logging


class LoadCellFanDisturb:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        fans_str = config.get("fans")
        self.fan_names = [f.strip() for f in fans_str.split(",") if f.strip()]
        if not self.fan_names:
            raise config.error(
                "load_cell_fan_disturb: at least one fan name required")
        self.min_fans = config.getfloat(
            "min_fans", default=0.6, minval=0.0, maxval=1.0)

        self._saved_speeds = {}
        self._is_active = False
        self.fans = []                 # resolved (name, fan_obj) pairs

        self.printer.register_event_handler(
            "klippy:connect", self._connect)
        # The Creality stack disturb_ctl wraps the homing-move window.
        # Mainline emits `homing:homing_move_begin` / `homing:homing_move_end`
        # around every G28 / G29 / probe move, which covers our use case.
        self.printer.register_event_handler(
            "homing:homing_move_begin", self._on_begin)
        self.printer.register_event_handler(
            "homing:homing_move_end", self._on_end)

    # ------------------------------------------------------------------ setup
    def _connect(self):
        self.fans = []
        for name in self.fan_names:
            try:
                obj = self.printer.lookup_object(name)
            except Exception:
                logging.warning(
                    "load_cell_fan_disturb: %s not found — skipping", name)
                continue
            fan_obj = self._unwrap(obj)
            if fan_obj is None:
                logging.warning(
                    "load_cell_fan_disturb: %s has no exposed Fan — skipping",
                    name)
                continue
            self.fans.append((name, fan_obj))

    def _unwrap(self, obj):
        """Find the bare `fan.Fan` object given an arbitrary Klipper fan-
        like wrapper. Handles [fan] (PrinterFan.fan), [heater_fan X]
        (HeaterFan.fan), [controller_fan X] (ControllerFan.fan),
        [fan_generic X] (PrinterFanGeneric.fan)."""
        if hasattr(obj, "set_speed") and callable(obj.set_speed):
            return obj
        for attr in ("fan",):
            inner = getattr(obj, attr, None)
            if inner is not None and hasattr(inner, "set_speed"):
                return inner
        return None

    # ------------------------------------------------------------------ control
    def _set_speed(self, fan_obj, value):
        # set_speed(value, print_time=None) — confirmed in mainline fan.py.
        # print_time=None makes the call schedule against the next planned
        # toolhead move which is what we want for a probing-window pulse.
        try:
            fan_obj.set_speed(value)
        except Exception:
            logging.exception("load_cell_fan_disturb: set_speed failed")

    def _get_speed(self, fan_obj):
        # Fan exposes get_status({...}) → {"speed": ..., "rpm": ...}.
        try:
            eventtime = self.printer.get_reactor().monotonic()
            return float(fan_obj.get_status(eventtime).get("speed", 0.0) or 0)
        except Exception:
            # Fall back to the cached `last_req_value` field.
            return float(getattr(fan_obj, "last_req_value", 0.0) or 0.0)

    def _on_begin(self, *args):
        if self._is_active:
            return
        self._saved_speeds = {}
        for name, fan_obj in self.fans:
            current = self._get_speed(fan_obj)
            self._saved_speeds[name] = current
            self._set_speed(fan_obj, min(current, self.min_fans))
        self._is_active = True
        logging.info(
            "[DISTUURB_CTL] SET_FANS<=%.2f, saved=%s",
            self.min_fans, self._saved_speeds)

    def _on_end(self, *args):
        if not self._is_active:
            return
        for name, fan_obj in self.fans:
            saved = self._saved_speeds.get(name, 0.0)
            self._set_speed(fan_obj, saved)
        logging.info(
            "[DISTUURB_CTL] restored fans=%s", self._saved_speeds)
        self._saved_speeds = {}
        self._is_active = False

    def get_status(self, eventtime=None):
        return {
            "fans":      self.fan_names,
            "min_fans":  self.min_fans,
            "is_active": self._is_active,
            "saved":     self._saved_speeds,
        }


def load_config(config):
    return LoadCellFanDisturb(config)
