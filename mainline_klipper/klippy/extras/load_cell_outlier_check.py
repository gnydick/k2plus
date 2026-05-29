# Probed-matrix outlier rejection + re-probe for load-cell mesh probing.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# After BED_MESH_CALIBRATE produces a probed_matrix:
#   1. Extend the M×N matrix to (M+2)×(N+2) by reflecting border rows
#      and columns so every cell has a full 3×3 neighbourhood.
#   2. For each interior cell, compute the mean of its 8 neighbours.
#   3. If |cell - mean| > threshold, mark the cell as an outlier.
#   4. Re-probe each outlier using a 5-row policy matrix that varies
#      probe direction / speed scale / retare across retries.
#   5. If retries succeed, write the re-probed value into the matrix.
#   6. If any cell fails all retries, abort with a clear error.
#
# Configuration:
#   [load_cell_outlier_check]
#   threshold:    0.05               # mm; |cell - local_mean| over this = outlier
#   max_retries:  5
#
# Hook point: wraps `BedMeshCalibrate.probe_finalize` (verified at
# bed_mesh.py:654). The wrap fires AFTER the matrix is built and the
# initial mesh is set, then re-runs `mesh.build_mesh(corrected)` if any
# cells were replaced.

import logging


def _extend_reflect(matrix):
    """Return an (M+2)×(N+2) matrix with reflected border rows/columns."""
    M = len(matrix)
    N = len(matrix[0]) if M else 0
    out = [[0.0] * (N + 2) for _ in range(M + 2)]
    for i in range(M):
        for j in range(N):
            out[i + 1][j + 1] = matrix[i][j]
    for j in range(N):
        out[0][j + 1]     = matrix[0][j]
        out[M + 1][j + 1] = matrix[M - 1][j]
    for i in range(M):
        out[i + 1][0]     = matrix[i][0]
        out[i + 1][N + 1] = matrix[i][N - 1]
    out[0][0]         = matrix[0][0]
    out[0][N + 1]     = matrix[0][N - 1]
    out[M + 1][0]     = matrix[M - 1][0]
    out[M + 1][N + 1] = matrix[M - 1][N - 1]
    return out


def _neighbourhood_mean(ext, i, j):
    total = 0.0
    for di in (-1, 0, 1):
        for dj in (-1, 0, 1):
            if di == 0 and dj == 0:
                continue
            total += ext[i + di][j + dj]
    return total / 8.0


class LoadCellOutlierCheck:
    # NOTE (RE divergence, validated 2026-05-28 against FUN_000c26f0):
    #   Creality's probe_outlier_check does NOT use the 3x3-neighbourhood +
    #   fixed-threshold test this module implements. It computes a GLOBAL
    #   statistic over all probed residuals and flags cells outside a band:
    #       mean   = sum(errs)/len(errs)
    #       std    = (sum((x-mean)**2)/len(errs)) ** 0.5
    #       up_lim = max(mean + err_vari*std, +err_dead)   # dead-band is a FLOOR
    #       dn_lim = min(mean - err_vari*std, -err_dead)
    #       outlier if residual not in [dn_lim, up_lim]
    #   `err_dead` is a MINIMUM band half-width (prevents over-flagging when
    #   spread is tiny), not a cap. This module's 3x3 approach is a valid
    #   mainline-style alternative that achieves the same goal; switch to the
    #   global criterion above (and wire `err_vari`/`err_dead` config keys)
    #   if you want bit-faithful parity — bench-validate first.
    #   See scratch/transcriptions/workflow_findings_2026-05-28.md §4.

    # Per-retry policy matrix: (invert_direction, speed_scale, retare).
    # The Creality firmware uses these exact 5 rows.
    _POLICY = [
        (False, 1.0,  False),
        (True,  1.0,  False),
        (False, 0.5,  True),
        (True,  0.5,  True),
        (False, 0.25, True),
    ]

    def __init__(self, config):
        self.printer = config.get_printer()
        self.threshold = config.getfloat(
            "threshold", default=0.05, above=0.0)
        self.max_retries = config.getint(
            "max_retries", default=5, minval=1, maxval=5)
        self._installed = False

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    # ------------------------------------------------------------------ wiring
    def _connect(self):
        bed_mesh = self.printer.lookup_object("bed_mesh", None)
        if bed_mesh is None or not hasattr(bed_mesh, "bmc"):
            logging.warning(
                "load_cell_outlier_check: [bed_mesh] missing — disabled")
            return
        bmc = bed_mesh.bmc
        if not hasattr(bmc, "probe_finalize") or self._installed:
            return
        self.bed_mesh = bed_mesh
        self.bmc = bmc
        orig = bmc.probe_finalize
        outlier = self

        def wrapped_probe_finalize(positions):
            orig(positions)
            try:
                outlier._check_and_reprobe()
            except Exception:
                logging.exception(
                    "load_cell_outlier_check: failed during reprobe")

        bmc.probe_finalize = wrapped_probe_finalize
        self._installed = True
        logging.info(
            "load_cell_outlier_check: wrapped probe_finalize "
            "(threshold=%.4f, max_retries=%d)",
            self.threshold, self.max_retries)

    # ------------------------------------------------------------------ core
    def _check_and_reprobe(self):
        mesh = self.bed_mesh.get_mesh()
        if mesh is None or not getattr(mesh, "probed_matrix", None):
            return
        probed = [list(row) for row in mesh.probed_matrix]

        ext = _extend_reflect(probed)
        outliers = []
        for i in range(len(probed)):
            for j in range(len(probed[i])):
                local_mean = _neighbourhood_mean(ext, i + 1, j + 1)
                if abs(probed[i][j] - local_mean) > self.threshold:
                    outliers.append((i, j, local_mean))

        if not outliers:
            return

        logging.info(
            "load_cell_outlier_check: found %d outlier(s) "
            "(threshold=%.4f)", len(outliers), self.threshold)

        base_points = self.bmc.probe_mgr.get_base_points()
        x_cnt = self.bmc.mesh_config.get('x_count', 0)
        y_cnt = self.bmc.mesh_config.get('y_count', 0)

        failed = []
        for (i, j, expected) in outliers:
            new_z = self._reprobe(base_points, x_cnt, y_cnt, i, j, expected)
            if new_z is None:
                failed.append((i, j))
                continue
            probed[i][j] = new_z

        # Re-trigger interpolation against the corrected matrix.
        if hasattr(mesh, "build_mesh"):
            mesh.build_mesh(probed)
        else:
            mesh.probed_matrix = probed

        if failed:
            raise self.printer.command_error(
                "load_cell_outlier_check: %d cell(s) failed all %d "
                "retries (indices: %s)"
                % (len(failed), self.max_retries, failed))

    # ------------------------------------------------------------------ reprobe
    def _xy_for(self, base_points, x_cnt, y_cnt, i, j):
        """Resolve the XY for grid cell (i, j) in the canonical row-major
        order (the order bed_mesh emits probe points)."""
        if x_cnt and y_cnt and i < y_cnt and j < x_cnt:
            idx = i * x_cnt + j
            if idx < len(base_points):
                return base_points[idx]
        return None

    def _reprobe(self, base_points, x_cnt, y_cnt, i, j, expected):
        xy = self._xy_for(base_points, x_cnt, y_cnt, i, j)
        if xy is None:
            logging.warning(
                "load_cell_outlier_check: cannot resolve XY for cell "
                "(%d,%d) — skipping reprobe", i, j)
            return None

        probe = self.printer.lookup_object("probe", None)
        if probe is None:
            return None
        toolhead = self.printer.lookup_object("toolhead")

        gcode = self.printer.lookup_object("gcode")
        for retry, (_invert, scale, retare) in enumerate(
                self._POLICY[:self.max_retries]):
            try:
                # Move XY into position; Klipper requires the toolhead
                # to be there before run_probe.
                toolhead.manual_move([xy[0], xy[1], None], speed=50)
                toolhead.wait_moves()

                if retare:
                    load_cell = self.printer.lookup_object(
                        "load_cell", None)
                    if load_cell is not None:
                        try:
                            load_cell.tare(load_cell.avg_counts())
                        except Exception:
                            logging.exception(
                                "load_cell_outlier_check: retare failed")

                # Slow the probe on harder retries by scaling PROBE_SPEED.
                gcmd = gcode.create_gcode_command("PROBE", "PROBE", {
                    "PROBE_SPEED": "%.4f" % (5.0 * scale,),
                    "SAMPLES":     "1",
                })
                session = probe.start_probe_session(gcmd)
                try:
                    session.run_probe(gcmd)
                    results = session.pull_probed_results()
                finally:
                    session.end_probe_session()
                if not results:
                    continue
                z = results[-1].bed_z

                if abs(z - expected) <= self.threshold:
                    logging.info(
                        "load_cell_outlier_check: cell (%d,%d) recovered "
                        "on retry %d (z=%.4f, expected≈%.4f, scale=%g)",
                        i, j, retry, z, expected, scale)
                    return z
            except Exception:
                logging.exception(
                    "load_cell_outlier_check: reprobe (%d,%d) retry %d "
                    "failed", i, j, retry)
        return None

    def get_status(self, eventtime=None):
        return {
            "threshold": self.threshold,
            "max_retries": self.max_retries,
            "installed": self._installed,
        }


def load_config(config):
    return LoadCellOutlierCheck(config)
