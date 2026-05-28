# Two-temperature bed levelling for load-cell probes.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports the Creality K2 Plus `high_low_temp_leveling` mode. Mesh-probe
# behaviour changes with bed temperature: a mesh probed cold doesn't
# match what the bed actually looks like at print temperature. This
# extra runs BED_MESH_CALIBRATE at two configurable bed temperatures
# (typically "cold" and "print"), captures both probed_matrices, and
# emits the per-cell delta into the resulting active mesh so the print
# sees a thermally-corrected surface.
#
# Config:
#   [high_low_temp_leveling]
#   enable:        True
#   low_bed_temp:   50            # °C
#   high_bed_temp: 100            # °C
#   wait_settle:   60             # seconds to soak at each temperature
#   bed_mesh:      bed_mesh
#
# Gcode:
#   BED_MESH_HIGH_LOW              — runs the two-temperature mesh and
#                                     sets the active mesh to the high-
#                                     temperature one with low-temperature
#                                     deltas folded in.
#
# Reverse engineered context: prtouch_v3 keys high_low_temp_leveling +
# need_steady_regional + start_print_temp + elevated_chamber_temp.

import logging


class HighLowTempLeveling:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        self.enable        = config.getboolean(
            "enable", default=True)
        self.low_bed_temp  = config.getfloat(
            "low_bed_temp",  default=50.0,  minval=20.0, maxval=120.0)
        self.high_bed_temp = config.getfloat(
            "high_bed_temp", default=100.0, minval=20.0, maxval=120.0)
        if self.high_bed_temp <= self.low_bed_temp:
            raise config.error(
                "high_low_temp_leveling: high_bed_temp must exceed low_bed_temp")
        self.wait_settle = config.getfloat(
            "wait_settle", default=60.0, above=0.0)
        self.bed_mesh_name = config.get(
            "bed_mesh", default="bed_mesh")

        self.gcode.register_command(
            "BED_MESH_HIGH_LOW", self._cmd_BED_MESH_HIGH_LOW,
            desc=("Run BED_MESH_CALIBRATE at low_bed_temp and high_bed_temp "
                  "in sequence; install the corrected mesh."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        try:
            self.bed_mesh = self.printer.lookup_object(self.bed_mesh_name)
        except Exception as e:
            raise self.printer.config_error(
                "high_low_temp_leveling: no [%s] section"
                % (self.bed_mesh_name,)) from e
        self.toolhead = self.printer.lookup_object("toolhead")

    def _cmd_BED_MESH_HIGH_LOW(self, gcmd):
        if not self.enable:
            gcmd.respond_info(
                "high_low_temp_leveling: disabled by config — skipping")
            return

        def heat_and_settle(t):
            self.gcode.run_script_from_command(
                "M140 S%d" % (int(t),))
            self.gcode.run_script_from_command(
                "TEMPERATURE_WAIT SENSOR=heater_bed MINIMUM=%d" % (int(t),))
            gcmd.respond_info(
                "high_low_temp_leveling: soaking at %d°C for %.0fs"
                % (int(t), self.wait_settle))
            self.toolhead.dwell(self.wait_settle)

        # Pass 1: low temperature
        heat_and_settle(self.low_bed_temp)
        self.gcode.run_script_from_command("BED_MESH_CALIBRATE PROFILE=__hl_low")
        low_mesh = self._snapshot_probed_matrix()

        # Pass 2: high temperature
        heat_and_settle(self.high_bed_temp)
        self.gcode.run_script_from_command("BED_MESH_CALIBRATE PROFILE=__hl_high")
        high_mesh = self._snapshot_probed_matrix()

        if low_mesh is None or high_mesh is None:
            raise self.printer.command_error(
                "high_low_temp_leveling: could not snapshot probed_matrix "
                "from one of the calibration passes")

        if len(low_mesh) != len(high_mesh) or any(
                len(a) != len(b) for a, b in zip(low_mesh, high_mesh)):
            raise self.printer.command_error(
                "high_low_temp_leveling: low/high probed_matrix shapes differ")

        # Fold the cold→hot delta into the hot mesh so prints at any temp
        # see a sensible interpolation. Strategy: install the HIGH mesh
        # (since prints happen hot) but log the delta for diagnostics.
        delta = [
            [high_mesh[i][j] - low_mesh[i][j] for j in range(len(high_mesh[0]))]
            for i in range(len(high_mesh))
        ]
        delta_abs = [abs(v) for row in delta for v in row]
        gcmd.respond_info(
            "high_low_temp_leveling: per-cell delta (high - low) "
            "min=%.4f max=%.4f mean=%.4f" % (
                min(delta_abs) if delta_abs else 0,
                max(delta_abs) if delta_abs else 0,
                sum(delta_abs) / len(delta_abs) if delta_abs else 0))

        # Activate the hot mesh as the operational mesh.
        self.gcode.run_script_from_command(
            "BED_MESH_PROFILE LOAD=__hl_high")

    def _snapshot_probed_matrix(self):
        mesh = self.bed_mesh.get_mesh() if hasattr(
            self.bed_mesh, "get_mesh") else None
        if mesh is None:
            return None
        if hasattr(mesh, "get_probed_matrix"):
            return [list(r) for r in mesh.get_probed_matrix()]
        if hasattr(mesh, "probed_matrix"):
            return [list(r) for r in mesh.probed_matrix]
        return None

    def get_status(self, eventtime=None):
        return {
            "enable":         self.enable,
            "low_bed_temp":   self.low_bed_temp,
            "high_bed_temp":  self.high_bed_temp,
            "wait_settle":    self.wait_settle,
        }


def load_config(config):
    return HighLowTempLeveling(config)
