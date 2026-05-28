# Repeated BED_MESH_CALIBRATE loop with per-iteration CSV logging.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports cmd_BED_MESH_CAL_LOOP from PRTouchEndstopWrapper. Used by service
# tooling to characterise mesh stability across thermal soaks or hardware
# changes. Runs `count` calibration passes (each with NOZZLE_CLEAR +
# NEXT_HOMEZ_NACCU + BED_MESH_CALIBRATE) and writes the resulting
# probed_matrix plus a (min, max) summary to a CSV under
# <save_dir>/bed_mesh_data.csv.
#
# Config:
#   [bed_mesh_cal_loop]
#   default_count: 1
#   save_dir:      ~/printer_data/logs
#   pre_cmds:      BED_MESH_CLEAR, NEXT_HOMEZ_NACCU, NOZZLE_CLEAR
#   final_cmds:    TURN_OFF_HEATERS, M84
#
# Gcode:
#   BED_MESH_CAL_LOOP COUNT=<n>
#
# RE source: cmd_BED_MESH_CAL_LOOP @ FUN_0004aec4 (4397 lines).

import logging
import os
import time


class BedMeshCalLoop:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        self.default_count = config.getint(
            "default_count", default=1, minval=1, maxval=100)
        self.save_dir = os.path.expanduser(
            config.get("save_dir", default="~/printer_data/logs"))
        self.pre_cmds = [s.strip() for s in config.get(
            "pre_cmds",
            default="BED_MESH_CLEAR, NEXT_HOMEZ_NACCU, NOZZLE_CLEAR").split(",")
            if s.strip()]
        self.final_cmds = [s.strip() for s in config.get(
            "final_cmds",
            default="TURN_OFF_HEATERS, M84").split(",")
            if s.strip()]
        self.bed_mesh_name = config.get("bed_mesh", default="bed_mesh")

        self.gcode.register_command(
            "BED_MESH_CAL_LOOP", self._cmd_BED_MESH_CAL_LOOP,
            desc=("Run BED_MESH_CALIBRATE COUNT times and log each "
                  "iteration's probed_matrix and (min, max) summary to "
                  "<save_dir>/bed_mesh_data.csv. Useful for "
                  "characterising mesh stability."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        try:
            self.bed_mesh = self.printer.lookup_object(self.bed_mesh_name)
        except Exception as e:
            raise self.printer.config_error(
                "bed_mesh_cal_loop: no [%s] section" % (self.bed_mesh_name,)) from e
        if not os.path.isdir(self.save_dir):
            try:
                os.makedirs(self.save_dir, exist_ok=True)
            except Exception:
                logging.warning(
                    "bed_mesh_cal_loop: cannot create save_dir %s",
                    self.save_dir)

    def _cmd_BED_MESH_CAL_LOOP(self, gcmd):
        count = gcmd.get_int("COUNT", default=self.default_count,
                             minval=1, maxval=100)
        gcmd.respond_info(
            "BED_MESH_CAL_LOOP starting: %d iteration(s); logging to %s"
            % (count, os.path.join(self.save_dir, "bed_mesh_data.csv")))

        csv_path = os.path.join(self.save_dir, "bed_mesh_data.csv")
        try:
            f = open(csv_path, "a", encoding="utf-8")
        except Exception:
            gcmd.respond_info(
                "bed_mesh_cal_loop: failed to open %s — skipping per-run log"
                % (csv_path,))
            f = None

        for i in range(count):
            ts = time.strftime("%Y-%m-%d %H:%M:%S")
            gcmd.respond_info(
                "BED_MESH_CAL_LOOP iteration %d/%d at %s"
                % (i + 1, count, ts))
            for cmd in self.pre_cmds:
                self.gcode.run_script_from_command(cmd)
            self.gcode.run_script_from_command("BED_MESH_CALIBRATE")

            mesh = self.bed_mesh.get_mesh() if hasattr(
                self.bed_mesh, "get_mesh") else None
            probed = []
            if mesh is not None:
                if hasattr(mesh, "get_probed_matrix"):
                    probed = list(mesh.get_probed_matrix())
                elif hasattr(mesh, "probed_matrix"):
                    probed = list(mesh.probed_matrix)
            if f is not None:
                flat = [v for row in probed for v in row]
                lo = min(flat) if flat else 0
                hi = max(flat) if flat else 0
                f.write("%s,%d,%g,%g,%s\n" % (
                    ts, i + 1, lo, hi,
                    "|".join(",".join("%g" % v for v in row) for row in probed),
                ))
                f.flush()

        if f is not None:
            f.close()

        for cmd in self.final_cmds:
            self.gcode.run_script_from_command(cmd)
        gcmd.respond_info("BED_MESH_CAL_LOOP done.")

    def get_status(self, eventtime=None):
        return {
            "save_dir": self.save_dir,
            "default_count": self.default_count,
        }


def load_config(config):
    return BedMeshCalLoop(config)
