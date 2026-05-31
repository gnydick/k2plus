# high_low_temp_leveling — SUPERSEDED. See [regional_bed_mesh].
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# WHAT THIS FLAG ACTUALLY IS (reverse-engineered + bench-verified 2026-05-28):
#   `high_low_temp_leveling` is a boolean Creality config flag (default True,
#   set True on the K2 Plus, config F008_CR0CN240319C13:350). In the decompiled
#   cmd_BED_MESH_CALIBRATE (FUN_000ddc1c) it has exactly ONE consumer, read once
#   at py source L1857 / decomp L13010. When False the code calls a mesh routine
#   parameterized by the configured Y-bounds (start_y/end_y); when True it skips
#   that and takes a start_y/end_y + modulo branch.
#
#   ROLE UNDETERMINED. It has NO observable effect on bed meshing in any tested
#   condition: standalone BED_MESH_CALIBRATE is identical True vs False (cold and
#   hot), AND a real print with it set False STILL regional-restricted the mesh
#   identically (2026-05-28 bench, findings §5a). So it is NOT the regional gate
#   either — `regional_prtouch_switch` (default True) drives regional meshing.
#   Whatever its decomp branch affects, it does not change the observable mesh.
#
# UPDATE 2026-05-29 → DOWNGRADED 2026-05-31 (branch re/highlow-order-reconcile):
#   A deep read of the decomp branch (FUN_000ddc1c, if iVar3==0 @ L13090) found it
#   *constructs* two serpentine raster orientations (Y-major; X-major when bed
#   target_temp<80) — so for a while this was logged as a "probe-traversal-order
#   toggle." That verdict is now WITHDRAWN. The bench had already captured probe
#   ORDER, and it is an identical concentric *spiral* True-vs-False at cold AND hot
#   (findings §5b/§5c) — never a serpentine. And a static grep of the full 32k-line
#   function finds NO sort/reverse/spiral/distance reorder, while self.probe_points
#   is read BEFORE the branch (L9267 < L13010). So the serpentine the branch builds
#   is not the order actually probed; the flag's runtime effect remains UNOBSERVED
#   (HYPOTHESIS), not resolved. See findings §5e + understanding/migrations/0004.
#
# WHAT IT IS NOT:
#   NOT a two-temperature double-mesh. An earlier port here implemented that
#   ("mesh cold + mesh hot + fold the delta") — the decomp REFUTED it: the
#   calibrate does no bed-temp-setting (no M190/M140/SET_HEATER/heater.set_temp)
#   and no second mesh pass; it only *reads* heater_bed.target_temp for the
#   fall_comp gate. (findings doc §5c.)
#
# BENCH A/B (read-only, cold AND hot to 110 C): toggling the flag produced NO
#   observable difference in a standalone BED_MESH_CALIBRATE — identical probe
#   grid, identical order, compensation differences attributable to noise + the
#   bed-temp delta (uniform, not spatially clustered). Captures:
#   scratch/_logs/highlow_run{A,B,C,D}*.txt.
#
# THE REGION-AWARE FEATURE IS IMPLEMENTED in `regional_bed_mesh.py`, which ports
#   Creality's region-aware meshing (get_regional_cal_data: restrict the mesh to
#   the print model's footprint) on top of mainline's tested calibrate. Its enable
#   is `regional_prtouch_switch` (NOT this flag). Use [regional_bed_mesh] and its
#   REGIONAL_BED_MESH_CALIBRATE command. This `high_low_temp_leveling` flag has no
#   known mesh effect and is not consumed as a gate anywhere.
#
# This module is kept (not deleted) as a documented record and a no-op shim so a
# stray [high_low_temp_leveling] config section does not break startup. It does
# NOT run the old (refuted) two-temperature routine.

import logging


class HighLowTempLeveling:
    def __init__(self, config):
        self.printer = config.get_printer()
        # Read the flag only so an existing config section is accepted. It is NOT
        # a gate for anything (bench-disproven 2026-05-28).
        self.enable = config.getboolean("enable", default=True)
        logging.info(
            "high_low_temp_leveling: SUPERSEDED no-op. Region-aware meshing lives "
            "in [regional_bed_mesh] (enabled by regional_prtouch_switch). This flag "
            "has no known mesh effect (bench-disproven as a gate); the former "
            "two-temperature routine was refuted by the decomp and removed.")

    def get_status(self, eventtime=None):
        return {"enable": self.enable, "superseded_by": "regional_bed_mesh"}


def load_config(config):
    return HighLowTempLeveling(config)
