# Fan-disturbance suppression around load-cell probing.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports disturb_ctl from PRTouchEndstopWrapper. The toolhead fans on a
# load-cell printer couple vibration into the strain gauge — visible as
# a ~50-200g noise floor at full RPM that can mask the per-step
# trigger threshold. This extra saves the controlled-fan speeds at the
# start of each probe, forces them down to the configured min, then
# restores them after the probe completes.
#
# Config:
#   [load_cell_fan_disturb]
#   fans:        fan, fan generic toolhead_fan
#   min_fans:    0.6                # fraction (0..1)
#   load_cell_probe: load_cell_probe
#
# Reverse-engineered from disturb_ctl @ FUN_00036bcc (482 lines). Preserves
# the Creality "DISTUURB_CTL" log tag (note the typo in the original) so
# operators familiar with the prtouch logs see consistent messages.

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
        self._is_active    = False

        self.printer.register_event_handler(
            "klippy:connect", self._connect)
        self.printer.register_event_handler(
            "homing:homing_move_begin", self._on_begin)
        self.printer.register_event_handler(
            "homing:homing_move_end", self._on_end)
        # Also hook bed_mesh's start/end so mesh runs get the same protection.
        self.printer.register_event_handler(
            "bed_mesh:probe_finalize", self._on_end)

    def _connect(self):
        self.fans = []
        for name in self.fan_names:
            try:
                self.fans.append(
                    (name, self.printer.lookup_object(name)))
            except Exception:
                logging.warning(
                    "load_cell_fan_disturb: fan %s not found — skipping", name)

    def _set_speed(self, fan_obj, value):
        # Klipper fan objects expose set_speed(print_time, value) or
        # set_speed_from_command(...). Use whichever is available.
        toolhead = self.printer.lookup_object("toolhead")
        print_time = toolhead.get_last_move_time()
        if hasattr(fan_obj, "set_speed"):
            try:
                fan_obj.set_speed(print_time, value)
                return True
            except TypeError:
                pass
        if hasattr(fan_obj, "fan") and hasattr(fan_obj.fan, "set_speed"):
            try:
                fan_obj.fan.set_speed(print_time, value)
                return True
            except TypeError:
                pass
        if hasattr(fan_obj, "set_speed_from_command"):
            fan_obj.set_speed_from_command(value)
            return True
        return False

    def _get_speed(self, fan_obj):
        # Try common ways to read current fan speed.
        for attr in ("get_status", "fan"):
            obj = getattr(fan_obj, attr, None)
            if obj is None:
                continue
        try:
            return fan_obj.get_status(
                self.printer.get_reactor().monotonic()).get("speed", 0.0)
        except Exception:
            return 0.0

    def _on_begin(self, *args):
        if self._is_active:
            return
        self._saved_speeds = {}
        for name, obj in self.fans:
            self._saved_speeds[name] = self._get_speed(obj)
            self._set_speed(obj, min(self._saved_speeds[name], self.min_fans))
        self._is_active = True
        logging.info(
            "[DISTUURB_CTL] SET_FANS<=%.2f, saved=%s",
            self.min_fans, self._saved_speeds)

    def _on_end(self, *args):
        if not self._is_active:
            return
        for name, obj in self.fans:
            saved = self._saved_speeds.get(name, 0.0)
            self._set_speed(obj, saved)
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
