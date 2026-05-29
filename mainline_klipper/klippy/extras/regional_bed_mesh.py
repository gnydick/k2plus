# Regional (model-bounded) bed-mesh calibration for the K2 Plus.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Faithful port of Creality's `regional_prtouch` feature (the host function
# `get_regional_cal_data`, FUN_000570c0, transcribed 2026-05-28 — see
# deliverables/prtouch_v3.md §10.6 and scratch/transcriptions/
# workflow_findings_2026-05-28.md §5a).
#
# The enable is `regional_prtouch_switch` (default True). NOTE: an earlier draft
# also gated this on `high_low_temp_leveling`, but a bench A/B (2026-05-28)
# DISPROVED that — a print with high_low_temp_leveling:False still
# regional-restricted identically. high_low does NOT gate regional; its real
# role is undetermined (no observable mesh effect in any tested condition).
#
# WHAT CREALITY DOES (decompiled, CONFIRMED):
#   During BED_MESH_CALIBRATE, if regional leveling is enabled, it opens the
#   ACTIVE PRINT's gcode file and parses the slicer header comments
#       ; MINX = ..   ; MINY = ..   ; MAXX = ..   ; MAXY = ..
#   to get the printed model's XY bounding box, clamps that box to the
#   configured [bed_mesh] mesh_min/mesh_max, recomputes the probe-point grid
#   for the smaller region, and meshes only that region (probe only where the
#   model prints -> faster, denser-where-it-matters calibration). On failure to
#   extract the box it raises PR_ERR_CODE_REGION_G29.
#
# HOW CREALITY PICKS THE REGION (bench-confirmed 2026-05-28 on the live printer):
#   It does NOT build a fresh grid over the raw model box. It SNAPS the box to
#   the enclosing cells of the *configured* grid and probes those existing grid
#   points (a subset of the full mesh). Decoded from the live log:
#       [MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53]
#       -> [START_X,START_Y,END_X,END_Y]=[5,3,6,4] (grid indices), RE_CNT=4
#   i.e. SX=floor((MINX-mesh_min)/spacing), EX=ceil((MAXX-mesh_min)/spacing),
#   clamped to [0, count-1]; probe grid points SX..EX x SY..EY.
#   This module reproduces that exactly, then re-dispatches the *stock*
#   BED_MESH_CALIBRATE with MESH_MIN=/MESH_MAX=/PROBE_COUNT= snapped to those
#   grid coords — reusing the tested upstream calibrate, no internal hooks.
#
# NOTE vs mainline's native `BED_MESH_CALIBRATE ADAPTIVE=1`: that path also
#   restricts to the print area but makes a *fresh* grid (model box +/- margin,
#   ratio-scaled count) from `exclude_object`. It's the better choice if your
#   slicer emits exclude_object. This module is the Creality-faithful, grid-
#   ALIGNED variant driven by the `; MINX/MAXX` headers. (An earlier version of
#   this file used the adaptive-style fresh-grid math; the bench A/B above showed
#   Creality grid-snaps, so it was corrected.)
#
# mainline BED_MESH_CALIBRATE enforces PROBE_COUNT >= 3; Creality probed a 2x2
#   here, so when the enclosing span is < min_probe_count we expand it (this is
#   a documented, necessary divergence).
#
# high_low_temp_leveling: INERT for a standalone BED_MESH_CALIBRATE (cold+hot
#   bench A/B), and a print with it set False STILL regional-restricted
#   identically (2026-05-28). So it does NOT gate regional and has no observed
#   effect on bed meshing in any tested condition; its real role is undetermined.
#   It is read here for status only.
#
# Config:
#   [regional_bed_mesh]
#   regional_prtouch_switch:    True    # the enable (Creality default True)
#   high_low_temp_leveling:     True    # status only — NOT a gate (bench-disproven)
#   grid_margin_cells:          0       # extra grid cells of padding (Creality default 0)
#   min_probe_count:            3       # never go below this per axis (mainline needs >=3)
#   bed_mesh:                   bed_mesh
#
# Gcode:
#   REGIONAL_BED_MESH_CALIBRATE [MARGIN_CELLS=] [GCODE_FILE=<path>] \
#                               [<any BED_MESH_CALIBRATE params>]
#       - meshes only the active print model's footprint. Point your PRINT_START
#         at this instead of BED_MESH_CALIBRATE (or wrap it with a
#         [gcode_macro ... rename_existing]). With no active print / no headers,
#         it transparently falls back to a full BED_MESH_CALIBRATE.

import logging
import math


def _parse_model_box(path, max_header_lines=400):
    """Mirror get_regional_cal_data's header scan: read the gcode and pull the
    `; MINX/MINY/MAXX/MAXY =` slicer comments. Returns (minx,miny,maxx,maxy) or
    None if not all four were found. Tolerant of spacing/case."""
    keys = {"minx": None, "miny": None, "maxx": None, "maxy": None}
    try:
        with open(path, "r", errors="replace") as fh:
            for i, line in enumerate(fh):
                if i > max_header_lines and any(v is None for v in keys.values()):
                    # headers are at the top; keep scanning a bounded window
                    if i > max_header_lines * 8:
                        break
                s = line.strip()
                if not s.startswith(";"):
                    continue
                low = s.lower().replace(" ", "")
                for k in keys:
                    pref = ";" + k + "="
                    if low.startswith(pref):
                        try:
                            keys[k] = float(low[len(pref):])
                        except ValueError:
                            pass
                if all(v is not None for v in keys.values()):
                    break
    except (IOError, OSError):
        return None
    if any(v is None for v in keys.values()):
        return None
    return keys["minx"], keys["miny"], keys["maxx"], keys["maxy"]


class RegionalBedMesh:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")
        self.enable = config.getboolean("regional_prtouch_switch", default=True)
        # high_low_temp_leveling is read for status ONLY. A bench A/B (2026-05-28,
        # findings §5a) DISPROVED that it gates regional meshing: with it set False,
        # a print still regional-restricted identically. `regional_prtouch_switch`
        # is the actual driver; high_low's role is undetermined (no observable mesh
        # effect in any tested condition). So it is NOT part of the gate.
        self.high_low = config.getboolean("high_low_temp_leveling", default=True)
        # Padding around the model in whole GRID CELLS. Creality's default is 0
        # (it snaps to the enclosing cells only — bench-confirmed 2026-05-28).
        self.grid_margin_cells = config.getint(
            "grid_margin_cells", default=0, minval=0)
        # `regional_prtouch_percentage` is read for status only; the grid-snap
        # algorithm (which matches the firmware) does not use it.
        self.percentage = config.getfloat(
            "regional_prtouch_percentage", default=None)
        self.min_probe_count = config.getint("min_probe_count", 3, minval=3)
        self._bm_name = config.get("bed_mesh", "bed_mesh")
        self.gcode.register_command(
            "REGIONAL_BED_MESH_CALIBRATE", self.cmd_REGIONAL_BED_MESH_CALIBRATE,
            desc="Bed mesh calibrate restricted to the active model's footprint")

    # ------------------------------------------------------------------ helpers
    def _orig_bounds(self):
        """Configured [bed_mesh] mesh_min/mesh_max and probe counts."""
        bed_mesh = self.printer.lookup_object(self._bm_name, None)
        if bed_mesh is None:
            return None
        bmc = getattr(bed_mesh, "bmc", None)
        if bmc is None:
            return None
        oc = getattr(bmc, "orig_config", {})
        mn = oc.get("mesh_min")
        mx = oc.get("mesh_max")
        xc = oc.get("x_count")
        yc = oc.get("y_count")
        if None in (mn, mx, xc, yc):
            return None
        return (mn[0], mn[1]), (mx[0], mx[1]), int(xc), int(yc)

    def _active_gcode_path(self):
        vsd = self.printer.lookup_object("virtual_sdcard", None)
        if vsd is None:
            return None
        try:
            return vsd.file_path()
        except Exception:
            st = vsd.get_status(self.printer.get_reactor().monotonic())
            return st.get("file_path")

    # ------------------------------------------------------------------ command
    def cmd_REGIONAL_BED_MESH_CALIBRATE(self, gcmd):
        passthrough = gcmd.get_command_parameters().copy()
        pad_cells = gcmd.get_int("MARGIN_CELLS", self.grid_margin_cells, minval=0)
        passthrough.pop("MARGIN_CELLS", None)
        passthrough.pop("GCODE_FILE", None)   # ours, not BED_MESH_CALIBRATE params
        extra = " ".join("%s=%s" % (k, v) for k, v in passthrough.items())

        def run_full(reason):
            if reason:
                gcmd.respond_info("regional_bed_mesh: %s -> full mesh" % reason)
            self.gcode.run_script_from_command(
                ("BED_MESH_CALIBRATE %s" % extra).strip())

        if not self.enable:
            return run_full("disabled (regional_prtouch_switch=False)")
        bounds = self._orig_bounds()
        if bounds is None:
            return run_full("no [bed_mesh] config bounds available")
        (omnx, omny), (omxx, omxy), oxc, oyc = bounds

        # GCODE_FILE= lets you validate the region logic against a specific
        # sliced file WITHOUT starting a print (reads its headers directly).
        path = gcmd.get("GCODE_FILE", None) or self._active_gcode_path()
        if not path:
            return run_full("no active print file (and no GCODE_FILE=)")
        box = _parse_model_box(path)
        if box is None:
            # Creality raises PR_ERR_CODE_REGION_G29 here; we prefer a safe
            # full-mesh fallback so a calibrate never hard-fails on header
            # absence (e.g. non-Creality slicer).
            return run_full("no ; MINX/MAXX headers in gcode")
        minx, miny, maxx, maxy = box

        # CREALITY-FAITHFUL region (bench-confirmed 2026-05-28 against the live
        # printer). Creality does NOT mesh a fresh grid over the raw model box
        # (that is mainline's `ADAPTIVE=1`); it SNAPS the box to the enclosing
        # cells of the configured grid and probes the existing grid points.
        # Decoded from the live log line:
        #   [MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53]
        #   -> [START_X,START_Y,END_X,END_Y]=[5,3,6,4] (grid indices), RE_CNT=4
        #   SX=floor((MINX-mesh_min)/dx); EX=ceil((MAXX-mesh_min)/dx); clamp[0,N-1]
        #   grid coord(i) = mesh_min + i*spacing; spacing = (mesh_max-mesh_min)/(N-1)
        dx = (omxx - omnx) / (oxc - 1) if oxc > 1 else 1.0
        dy = (omxy - omny) / (oyc - 1) if oyc > 1 else 1.0

        def _snap(lo, hi, gmin, step, count):
            si = max(0, min(count - 1, int(math.floor((lo - gmin) / step))))
            ei = max(0, min(count - 1, int(math.ceil((hi - gmin) / step))))
            if ei <= si:
                ei = min(count - 1, si + 1)
            return si, ei

        sx, ex_i = _snap(minx, maxx, omnx, dx, oxc)
        sy, ey_i = _snap(miny, maxy, omny, dy, oyc)
        if pad_cells:
            sx = max(0, sx - pad_cells); ex_i = min(oxc - 1, ex_i + pad_cells)
            sy = max(0, sy - pad_cells); ey_i = min(oyc - 1, ey_i + pad_cells)

        # mainline BED_MESH_CALIBRATE enforces PROBE_COUNT >= 3 (Creality probed a
        # 2x2 here); expand the index span (centered, clamped) to min_probe_count.
        def _ensure_min(si, ei, count, need):
            need = min(need, count)
            while (ei - si + 1) < need:
                if si > 0:
                    si -= 1
                elif ei < count - 1:
                    ei += 1
                else:
                    break
            return si, ei

        sx, ex_i = _ensure_min(sx, ex_i, oxc, self.min_probe_count)
        sy, ey_i = _ensure_min(sy, ey_i, oyc, self.min_probe_count)

        amnx = omnx + sx * dx; amxx = omnx + ex_i * dx
        amny = omny + sy * dy; amxy = omny + ey_i * dy
        nx = ex_i - sx + 1; ny = ey_i - sy + 1

        gcmd.respond_info(
            "regional_bed_mesh: model box (%.1f,%.1f)-(%.1f,%.1f) -> grid idx "
            "[%d,%d]-[%d,%d] -> mesh (%.1f,%.1f)-(%.1f,%.1f) probe_count=%d,%d"
            % (box[0], box[1], box[2], box[3], sx, sy, ex_i, ey_i,
               amnx, amny, amxx, amxy, nx, ny))
        self.gcode.run_script_from_command(
            "BED_MESH_CALIBRATE MESH_MIN=%.3f,%.3f MESH_MAX=%.3f,%.3f "
            "PROBE_COUNT=%d,%d %s"
            % (amnx, amny, amxx, amxy, nx, ny, extra))

    def get_status(self, eventtime=None):
        return {
            "regional_prtouch_switch": self.enable,
            "high_low_temp_leveling": self.high_low,  # status only; not a gate
            "grid_margin_cells": self.grid_margin_cells,
        }


def load_config(config):
    return RegionalBedMesh(config)
