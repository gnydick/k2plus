# Bed-mesh "fall" (sag) compensation for load-cell probes.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports the Creality K2 Plus bed_mesh_fall_comp_{diagonal,axis} pair as a
# generic Klipper bed_mesh post-processor. After a BED_MESH_CALIBRATE
# completes, this extra mutates the probed_matrix to add empirically
# measured sag corrections — useful on large-format beds where the
# probed mesh under-reports actual height in predictable patterns under
# heat load.
#
# Two curves are supported, applied in order:
#
#  1) bed_mesh_fall_comp_diagonal: 5 floats. After rotating probed_matrix
#     90° about its centre, add the i-th value to each cell whose
#     (i + j)-anti-diagonal index (modulo length) equals i. Rotate back.
#     The dual rotation makes the correction follow the bed's diagonal
#     sag axis regardless of XY orientation.
#
#  2) bed_mesh_fall_comp_axis: 9 floats forming a 3×3 axis grid. For each
#     cell (i, j) of the M×N probed_matrix, look up the corresponding
#     quantised 3×3 grid cell (i_q = floor(i*3/M), j_q = floor(j*3/N))
#     and add the matching offset.
#
# Optional third pass:
#
#  3) bed_mesh_add_comp: 3 floats added uniformly to (top, mid, bottom)
#     row-bands. Off by default — Creality ships it commented out.
#
# Reverse-engineered from PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal
# (FUN_000516f0, 1564 lines) and .bed_mesh_fall_comp_axis (FUN_00054250,
# 964 lines). See deliverables/prtouch_v3.md §6 and
# scratch/transcriptions/prtouch_v3_wrapper.py for the algorithm anchors.

import logging


def _parse_floats(s, name):
    try:
        return [float(p.strip()) for p in s.split(",") if p.strip()]
    except ValueError:
        raise ValueError(
            "bed_mesh_fall_comp: %s must be a comma-separated list of floats; "
            "got %r" % (name, s))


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
        self.bed_mesh_name = config.get("bed_mesh", default="bed_mesh")

        self.diagonal = _parse_floats(
            config.get("diagonal", default=""), "diagonal") \
            if config.get("diagonal", default="").strip() else []
        self.axis = _parse_floats(
            config.get("axis", default=""), "axis") \
            if config.get("axis", default="").strip() else []
        self.add_comp = _parse_floats(
            config.get("add_comp", default=""), "add_comp") \
            if config.get("add_comp", default="").strip() else []

        if self.axis and len(self.axis) != 9:
            raise config.error(
                "bed_mesh_fall_comp: axis needs exactly 9 values "
                "(3x3 grid); got %d" % len(self.axis))
        if self.add_comp and len(self.add_comp) != 3:
            raise config.error(
                "bed_mesh_fall_comp: add_comp needs exactly 3 values "
                "(top, mid, bottom); got %d" % len(self.add_comp))

        self._verbose = config.getboolean("verbose", default=False)

        # Hook into Klipper's bed_mesh "finalize" step. We rewrite
        # probed_matrix before bed_mesh.set_mesh consumes it.
        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        try:
            self.bed_mesh = self.printer.lookup_object(self.bed_mesh_name)
        except Exception as e:
            raise self.printer.config_error(
                "bed_mesh_fall_comp: no [%s] section found"
                % (self.bed_mesh_name,)) from e
        # Wrap the bed_mesh calibrator's finalize() so we get a chance
        # to mutate the matrix on each calibration completion. The exact
        # attribute name varies across mainline revisions; we try the
        # known ones.
        for attr in ("bmc", "calibrate", "probe_helper"):
            obj = getattr(self.bed_mesh, attr, None)
            if obj is None:
                continue
            orig = getattr(obj, "finalize", None)
            if not callable(orig):
                continue
            obj.finalize = self._wrap_finalize(orig)
            logging.info(
                "bed_mesh_fall_comp: wrapped finalize() via %s", attr)
            return
        logging.warning(
            "bed_mesh_fall_comp: no finalize() hook found on bed_mesh; "
            "compensation will not be applied automatically.")

    def _wrap_finalize(self, orig):
        def finalize(*args, **kwargs):
            result = orig(*args, **kwargs)
            try:
                self._apply_to_active_mesh()
            except Exception:
                logging.exception(
                    "bed_mesh_fall_comp: failed to apply compensation")
            return result
        return finalize

    # ------------------------------------------------------------------ math
    def _apply_to_active_mesh(self):
        mesh = self.bed_mesh.get_mesh() if hasattr(
            self.bed_mesh, "get_mesh") else None
        if mesh is None:
            return
        # Mesh API: ZMesh exposes probed_matrix via attribute or accessor.
        get_probed = getattr(mesh, "get_probed_matrix", None)
        if get_probed:
            probed = [list(row) for row in get_probed()]
        elif hasattr(mesh, "probed_matrix"):
            probed = [list(row) for row in mesh.probed_matrix]
        else:
            logging.warning(
                "bed_mesh_fall_comp: no probed_matrix accessor on mesh")
            return

        before = [row[:] for row in probed]

        if self.diagonal:
            probed = self._apply_diagonal(probed)
        if self.axis:
            probed = self._apply_axis(probed)
        if self.add_comp:
            probed = self._apply_band(probed)

        # Stuff the corrected matrix back onto the mesh object.
        try:
            mesh.probed_matrix = probed
        except Exception:
            pass
        # Then re-build the interpolated z_mesh (the consumer that
        # GET_MESH/print-path actually reads).
        rebuild = getattr(mesh, "build_mesh", None) or \
                  getattr(mesh, "calc_z_mesh", None) or \
                  getattr(mesh, "_build_mesh", None)
        if callable(rebuild):
            try:
                rebuild(probed)
            except TypeError:
                # Some impls don't take an arg
                rebuild()
        if self._verbose:
            logging.info("bed_mesh_fall_comp before: %s", before)
            logging.info("bed_mesh_fall_comp after:  %s", probed)

    def _apply_diagonal(self, probed):
        rotated = _rot90(probed)
        n = len(self.diagonal)
        for i, row in enumerate(rotated):
            for j in range(len(row)):
                # Band index along the anti-diagonal modulo the configured
                # vector length. Matches the Creality empirical pattern.
                band = (i + j) % n
                row[j] = row[j] + self.diagonal[band]
        return _rot270(rotated)

    def _apply_axis(self, probed):
        M = len(probed)
        N = len(probed[0]) if M else 0
        if M == 0 or N == 0:
            return probed
        for i in range(M):
            i_q = min(2, (i * 3) // M)
            for j in range(N):
                j_q = min(2, (j * 3) // N)
                probed[i][j] = probed[i][j] + self.axis[3 * i_q + j_q]
        return probed

    def _apply_band(self, probed):
        # 3-element vertical band correction: top / middle / bottom rows.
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
        }


def load_config(config):
    return BedMeshFallComp(config)
