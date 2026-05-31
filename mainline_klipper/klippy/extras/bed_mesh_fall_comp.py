# Bed-mesh "fall" (sag) compensation for load-cell probes.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# After BED_MESH_CALIBRATE finishes building its probed_matrix this extra
# adds empirically measured sag corrections to the matrix and rebuilds the
# interpolated mesh — useful on large-format beds where the probed mesh
# under-reports actual height in predictable patterns under heat load.
#
# Two curves are supported, applied in order (algorithms verified against
# the decompiled Creality functions — see deliverables/prtouch_v3.md §10.9
# and scratch/transcriptions/workflow_findings_2026-05-28.md §8/§9):
#
#  1) `diagonal:` a comp vector. The probed matrix is rotated 90° (np.rot90),
#     the vector is resized to the rotated width (pad with 0.0 / truncate),
#     added as a per-column constant on the rotated matrix, then rotated
#     back — so the correction follows the bed's diagonal sag axis.
#     (FUN_000516f0; supersedes the earlier (i+j) mod N modulo-band guess.)
#
#  2) `axis:` a comp vector applied as a PER-COLUMN constant. The vector is
#     resized to N columns (pad with 0.0 / truncate) and `z[:, j] += fit[j]`.
#     The K2 Plus default 9-value axis maps 1:1 onto a 9-column mesh as an
#     X-axis sag profile. (FUN_00054250; supersedes the earlier 3×3-grid
#     interpretation, which a decompile of the function refuted.)
#
# Optional third pass:
#  3) `add_comp:` 3 floats added uniformly to top/middle/bottom row
#     bands. Off by default.
#
# NOTE (bench-observed 2026-05-28): on the stock firmware fall-comp is GATED on
# chamber temperature — it only applies when chamber_temp_now > start_print_temp
# (i.e. during a real enclosed, chamber-heated print), not on a standalone or
# bed-only-heated BED_MESH_CALIBRATE. This module applies the correction
# unconditionally whenever the section is configured; that's a deliberate
# simplification for the mainline port (opt-in via printer.cfg). If you want
# bug-for-bug parity, gate _apply_to() on your chamber sensor vs a start-temp.
#
# Hook point: `BedMesh.set_mesh(z_mesh)` (verified at bed_mesh.py:137).
# We wrap it so the corrections are applied just before the mesh is
# committed; that means GET_MESH / print-path consumers see the
# corrected interpolated surface, not the raw probed one.

import logging


def _parse_floats(s, name):
    try:
        return [float(p.strip()) for p in s.split(",") if p.strip()]
    except ValueError:
        raise ValueError(
            "bed_mesh_fall_comp: %s must be a comma-separated list of "
            "floats; got %r" % (name, s))


def _rot90(matrix):
    """Rotate a 2-D list 90° clockwise."""
    if not matrix or not matrix[0]:
        return matrix
    rows = len(matrix)
    cols = len(matrix[0])
    return [[matrix[rows - 1 - r][c] for r in range(rows)] for c in range(cols)]


def _rot270(matrix):
    """Inverse of _rot90 (90° counter-clockwise)."""
    if not matrix or not matrix[0]:
        return matrix
    rows = len(matrix)
    cols = len(matrix[0])
    return [[matrix[r][cols - 1 - c] for r in range(rows)] for c in range(cols)]


class BedMeshFallComp:
    def __init__(self, config):
        self.printer = config.get_printer()

        diag_str = config.get("diagonal", default="").strip()
        axis_str = config.get("axis",     default="").strip()
        addc_str = config.get("add_comp", default="").strip()

        self.diagonal = _parse_floats(diag_str, "diagonal") if diag_str else []
        self.axis     = _parse_floats(axis_str, "axis")     if axis_str else []
        self.add_comp = _parse_floats(addc_str, "add_comp") if addc_str else []

        # axis/diagonal accept ANY length now — each is resized to the
        # matrix dimension at apply time (pad-0 / truncate), matching
        # Creality. The K2 Plus ships 9 axis values for a 9-column mesh.
        if self.add_comp and len(self.add_comp) != 3:
            raise config.error(
                "bed_mesh_fall_comp: add_comp needs exactly 3 values "
                "(top, mid, bottom); got %d" % len(self.add_comp))

        self._verbose = config.getboolean("verbose", default=False)
        self._installed = False

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    # ------------------------------------------------------------------ wiring
    def _connect(self):
        bed_mesh = self.printer.lookup_object("bed_mesh", None)
        if bed_mesh is None:
            logging.warning(
                "bed_mesh_fall_comp: no [bed_mesh] section — disabled")
            return
        if not hasattr(bed_mesh, "set_mesh") or self._installed:
            return
        orig_set_mesh = bed_mesh.set_mesh
        fc = self

        def wrapped_set_mesh(mesh):
            if mesh is not None:
                try:
                    fc._apply_to(mesh)
                except Exception:
                    logging.exception(
                        "bed_mesh_fall_comp: failed to apply compensation")
            return orig_set_mesh(mesh)

        bed_mesh.set_mesh = wrapped_set_mesh
        self._installed = True
        logging.info("bed_mesh_fall_comp: installed set_mesh wrapper")

    # ------------------------------------------------------------------ math
    def _apply_to(self, mesh):
        probed = getattr(mesh, "probed_matrix", None)
        if not probed:
            return
        # Mutate a copy so we don't disturb anything else holding onto
        # the original matrix.
        new_probed = [list(row) for row in probed]
        if self.diagonal:
            new_probed = self._apply_diagonal(new_probed)
        if self.axis:
            new_probed = self._apply_axis(new_probed)
        if self.add_comp:
            new_probed = self._apply_band(new_probed)
        # Rebuild the interpolated z_mesh from the corrected matrix.
        # `ZMesh.build_mesh(z_matrix)` (bed_mesh.py:1405) rewrites both
        # `probed_matrix` and the interpolated `mesh_matrix`.
        if hasattr(mesh, "build_mesh"):
            mesh.build_mesh(new_probed)
        else:
            # Older mainline that exposes attribute access only.
            mesh.probed_matrix = new_probed
        if self._verbose:
            logging.info("bed_mesh_fall_comp before: %s", probed)
            logging.info("bed_mesh_fall_comp after:  %s", new_probed)

    @staticmethod
    def _resize(vec, n):
        """Match Creality's comp-vector resize: pad with 0.0 if shorter than
        n, truncate if longer. Verified in FUN_00054250 (axis) L361-460 and
        FUN_000516f0 (diagonal) L652-685 — `if len(comp) < N: comp =
        list(comp) + [0]*(N-len); else: comp = comp[:N]`."""
        return (list(vec) + [0.0] * max(0, n - len(vec)))[:n]

    def _apply_diagonal(self, probed):
        # Creality bed_mesh_fall_comp_diagonal (FUN_000516f0): rotate the probed
        # matrix forward with np.rot90 default **k=1 / CCW** (L248 GetAttrStr rot90,
        # L257 PyTuple_New(1) = 1-arg call), add the comp vector as a per-column
        # constant on the rotated matrix, then rotate **back with k=-1 / CW**
        # (L1030 rot90, L1050-1051 PyDict_SetItem("k", DAT_0015d11c=-1)).
        # ROTATE-BACK DIRECTION RESOLVED 2026-05-31 (migration 0012, static decomp):
        # forward = CCW (k=1), back = CW (k=-1). The earlier version had this
        # BACKWARDS — it used _rot90 (CW) forward + _rot270 (CCW) back, which
        # reverses the comp vector (adds fit[N-1-i] instead of fit[i], verified on a
        # 2x2). Fixed here: forward = _rot270 (CCW, == np.rot90 default), back =
        # _rot90 (CW, == np.rot90 k=-1). (This supersedes the (i+j)%n modulo-band
        # guess that was wrong in a different way.)
        rotated = _rot270(probed)   # CCW forward, matches np.rot90 default k=1
        if not rotated or not rotated[0]:
            return probed
        width = len(rotated[0])
        fit = self._resize(self.diagonal, width)
        for row in rotated:
            for j in range(len(row)):
                row[j] = row[j] + fit[j]
        return _rot90(rotated)      # CW back, matches np.rot90 k=-1

    def _apply_axis(self, probed):
        # Creality bed_mesh_fall_comp_axis (FUN_00054250): per-column constant
        # offset, NOT a 3x3 quantised grid. z = np.array(matrix); the comp
        # vector is resized to N columns (pad-0 / truncate, L361-460) then
        # `z[:, j] += fit[j]` for each column j. The K2 Plus default 9-value
        # axis maps 1:1 onto a 9-column mesh as an X-axis sag profile.
        M = len(probed)
        N = len(probed[0]) if M else 0
        if M == 0 or N == 0:
            return probed
        fit = self._resize(self.axis, N)
        for i in range(M):
            for j in range(N):
                probed[i][j] = probed[i][j] + fit[j]
        return probed

    def _apply_band(self, probed):
        M = len(probed)
        if M == 0:
            return probed
        for i in range(M):
            band = min(2, (i * 3) // M)
            for j in range(len(probed[i])):
                probed[i][j] = probed[i][j] + self.add_comp[band]
        return probed

    def get_status(self, eventtime=None):
        return {
            "diagonal": self.diagonal,
            "axis": self.axis,
            "add_comp": self.add_comp,
            "installed": self._installed,
        }


def load_config(config):
    return BedMeshFallComp(config)
