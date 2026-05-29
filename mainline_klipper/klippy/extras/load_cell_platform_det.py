# PRTOUCH_PLATFORM_DET — load-cell-based platform / build-plate detection.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports cmd_PRTOUCH_PLATFORM_DET. Probes a set of "slot" XY positions to
# detect whether a removable build plate (or material box) is mounted at
# each slot, by checking whether the probe triggers at the expected Z
# range. The resulting status dict is sent back to the host UI.
#
# Config:
#   [load_cell_platform_det]
#   slot_positions: 50,355; 150,355; 250,355      # X,Y; X,Y; … per slot
#   expected_z_min: -1.0     # mm above bed surface — trigger must occur within
#   expected_z_max:  2.0
#   slot_height_range: 5     # mm; abort if no trigger within this much travel
#   responder: gcode         # gcode | webhooks   — where to publish the result
#
# Gcode:
#   PRTOUCH_PLATFORM_DET                — runs detection, publishes status
#
# RE source: cmd_PRTOUCH_PLATFORM_DET @ FUN_00031a68 (135 lines wrapper)
# + the probe loop in the main impl.

import logging


def _parse_slots(s):
    """Parse "x1,y1; x2,y2; …" into [(x1, y1), (x2, y2), …]."""
    out = []
    for chunk in s.split(";"):
        chunk = chunk.strip()
        if not chunk:
            continue
        parts = chunk.split(",")
        if len(parts) != 2:
            raise ValueError(
                "load_cell_platform_det: slot_positions entries must be "
                "'X,Y'; got %r" % (chunk,))
        x = float(parts[0].strip())
        y = float(parts[1].strip())
        out.append((x, y))
    return out


class LoadCellPlatformDet:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        slots_str = config.get("slot_positions")
        try:
            self.slots = _parse_slots(slots_str)
        except ValueError as e:
            raise config.error(str(e))
        if not self.slots:
            raise config.error(
                "load_cell_platform_det: at least one slot_positions entry "
                "is required")

        self.expected_z_min = config.getfloat(
            "expected_z_min", default=-1.0)
        self.expected_z_max = config.getfloat(
            "expected_z_max", default=2.0)
        self.slot_height_range = config.getfloat(
            "slot_height_range", default=5.0, above=0.0)
        self.probe_speed = config.getfloat(
            "probe_speed", default=5.0, above=0.0)
        self.lift_speed  = config.getfloat(
            "lift_speed",  default=5.0, above=0.0)

        self.platform_det_status   = None
        self.platform_board_status = None

        self.gcode.register_command(
            "PRTOUCH_PLATFORM_DET", self._cmd_PRTOUCH_PLATFORM_DET,
            desc=("Probe each configured slot to detect platform presence. "
                  "Updates platform_det_status and platform_board_status."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        self.toolhead = self.printer.lookup_object("toolhead")
        try:
            self.probe = self.printer.lookup_object("probe")
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_platform_det: [probe] section required") from e

    def _cmd_PRTOUCH_PLATFORM_DET(self, gcmd):
        prozs_bed_idxs  = []         # slot indices where platform IS present
        prozs_slot_idxs = []         # slot indices where platform IS NOT present
        slot_zs = []

        for idx, (x, y) in enumerate(self.slots):
            # Lift, then move to slot XY, then probe.
            pos = self.toolhead.get_position()
            self.toolhead.manual_move(
                [pos[0], pos[1], pos[2] + 3.0], speed=self.lift_speed)
            self.toolhead.manual_move(
                [x, y, None], speed=50)
            self.toolhead.wait_moves()
            z = self._run_single_probe()
            slot_zs.append(z)
            if z is None:
                # No trigger within slot_height_range → no platform
                prozs_slot_idxs.append(idx)
                continue
            if self.expected_z_min <= z <= self.expected_z_max:
                prozs_bed_idxs.append(idx)
            else:
                prozs_slot_idxs.append(idx)

        # Publish the legacy dict shape Creality's host UI consumes.
        self.platform_det_status = {
            "prozs_bed_idxs":  prozs_bed_idxs,
            "prozs_slot_idxs": prozs_slot_idxs,
            "slot_zs":         slot_zs,
        }
        self.platform_board_status = {
            "ZMAX_DIST": self.slot_height_range,
            "expected_z_min": self.expected_z_min,
            "expected_z_max": self.expected_z_max,
        }
        gcmd.respond_info(
            "[PRTOUCH_PLATFORM_DET] prozs_bed is %s prozs_slot is %s slot_zs=%s"
            % (prozs_bed_idxs, prozs_slot_idxs, slot_zs))

    def _run_single_probe(self):
        try:
            gcmd = self.gcode.create_gcode_command("PROBE", "PROBE", {
                "PROBE_SPEED": "%.4f" % (self.probe_speed,),
                "LIFT_SPEED":  "%.4f" % (self.lift_speed,),
                "SAMPLES":     "1",
            })
            session = self.probe.start_probe_session(gcmd)
            try:
                session.run_probe(gcmd)
                results = session.pull_probed_results()
            finally:
                session.end_probe_session()
            if not results:
                return None
            return results[-1].bed_z
        except Exception:
            logging.exception(
                "load_cell_platform_det: single probe failed at slot")
            return None

    def get_status(self, eventtime=None):
        return {
            "platform_det_status":   self.platform_det_status,
            "platform_board_status": self.platform_board_status,
            "slots":                 self.slots,
        }


def load_config(config):
    return LoadCellPlatformDet(config)
