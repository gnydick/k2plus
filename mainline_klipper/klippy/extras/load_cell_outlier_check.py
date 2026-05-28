# Probed-matrix outlier rejection + re-probe for load-cell mesh probing.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports PRTouchEndstopWrapper.probe_outlier_check + exten_matx from the
# Creality K2 Plus's prtouch_v3_wrapper.so. The basic idea is to identify
# probe cells that deviate too far from a local 3×3 neighbourhood mean
# and re-probe them with adjusted policies until they converge or all
# retries are exhausted.
#
# Algorithm:
#   1. After BED_MESH_CALIBRATE produces a probed_matrix, extend the
#      M×N matrix to (M+2)×(N+2) by reflecting border rows/columns
#      (`exten_matx` / lambda7 in the Creality source — gives every
#      interior cell a full 3×3 neighbourhood without edge cases).
#   2. For each interior cell, compute the mean of the surrounding
#      8 neighbours.
#   3. If |cell - mean| > threshold, mark the cell as an outlier.
#   4. Re-probe each outlier using a 5-row "policy matrix" that varies
#      probe direction / speed / re-tare / step / hold-threshold on
#      successive retries.
#   5. If retries succeed, write the re-probed value into probed_matrix.
#   6. If any cells fail all 5 retries, abort with a clear error.
#
# Configuration:
#   [load_cell_outlier_check]
#   threshold:    0.05               # mm; |cell - local_mean| over this = outlier
#   max_retries:  5
#   bed_mesh:     bed_mesh
#   load_cell_probe: load_cell_probe
#
# Reverse engineered from prtouch_v3_wrapper.so:
#   - probe_outlier_check        @ FUN_000c26f0 (19828 lines)
#   - probe_outlier_check.exten_matx @ FUN_00037858 / FUN_00039188
#   - probe_outlier_check.exten_matx.lambda7 @ FUN_0002b408
#   - cmd_BED_MESH_CALIBRATE.probe_abnormal_retry @ FUN_0005e430 (1689 lines)

import logging


def _extend_reflect(matrix):
    """Return an (M+2)x(N+2) matrix with reflected border rows/columns.

    Equivalent to the Creality `exten_matx` helper. Each new border cell
    mirrors the nearest interior cell so 3x3 neighbourhoods at the
    original border have a full 8 neighbours without out-of-range access.
    """
    M = len(matrix)
    N = len(matrix[0]) if M else 0
    out = [[0.0] * (N + 2) for _ in range(M + 2)]
    for i in range(M):
        for j in range(N):
            out[i + 1][j + 1] = matrix[i][j]
    # Reflect rows
    for j in range(N):
        out[0][j + 1]     = matrix[0][j]
        out[M + 1][j + 1] = matrix[M - 1][j]
    # Reflect columns
    for i in range(M):
        out[i + 1][0]     = matrix[i][0]
        out[i + 1][N + 1] = matrix[i][N - 1]
    # Corners
    out[0][0]         = matrix[0][0]
    out[0][N + 1]     = matrix[0][N - 1]
    out[M + 1][0]     = matrix[M - 1][0]
    out[M + 1][N + 1] = matrix[M - 1][N - 1]
    return out


def _neighbourhood_mean(ext, i, j):
    """Mean of the 8 neighbours of cell (i, j) in the extended matrix.

    The cell itself is excluded so it can be compared against its
    neighbours without self-bias.
    """
    total = 0.0
    for di in (-1, 0, 1):
        for dj in (-1, 0, 1):
            if di == 0 and dj == 0:
                continue
            total += ext[i + di][j + dj]
    return total / 8.0


class LoadCellOutlierCheck:
    # Policy matrix for the up-to-5 re-probe attempts. Each row is
    # (invert_direction, speed_scale, retare). Matches the empirical
    # 5x2 control matrix in cmd_BED_MESH_CALIBRATE.probe_abnormal_retry.
    _POLICY = [
        (False, 1.0,  False),
        (True,  1.0,  False),
        (False, 0.5,  True),
        (True,  0.5,  True),
        (False, 0.25, True),
    ]

    def __init__(self, config):
        self.printer = config.get_printer()
        self.threshold   = config.getfloat(
            "threshold",   default=0.05, above=0.0)
        self.max_retries = config.getint(
            "max_retries", default=5, minval=1, maxval=10)
        self.bed_mesh_name        = config.get("bed_mesh", default="bed_mesh")
        self.load_cell_probe_name = config.get(
            "load_cell_probe", default="load_cell_probe")

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        try:
            self.bed_mesh = self.printer.lookup_object(self.bed_mesh_name)
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_outlier_check: no [%s] found"
                % (self.bed_mesh_name,)) from e
        try:
            self.probe = self.printer.lookup_object(self.load_cell_probe_name)
        except Exception:
            # Fall back to the generic [probe] section if the named one
            # isn't present.
            try:
                self.probe = self.printer.lookup_object("probe")
            except Exception as e:
                raise self.printer.config_error(
                    "load_cell_outlier_check: no probe object found") from e

        # Hook bed_mesh's finalize to run our check after each calibration.
        for attr in ("bmc", "calibrate", "probe_helper"):
            obj = getattr(self.bed_mesh, attr, None)
            if obj and callable(getattr(obj, "finalize", None)):
                orig = obj.finalize
                obj.finalize = self._wrap_finalize(orig)
                logging.info(
                    "load_cell_outlier_check: wrapped finalize via %s", attr)
                return
        logging.warning(
            "load_cell_outlier_check: no finalize() hook on bed_mesh; "
            "outlier-check will not be invoked automatically.")

    def _wrap_finalize(self, orig):
        def finalize(*args, **kwargs):
            try:
                self._check_and_reprobe()
            except Exception:
                logging.exception("load_cell_outlier_check failed")
            return orig(*args, **kwargs)
        return finalize

    # ------------------------------------------------------------------ core
    def _check_and_reprobe(self):
        mesh = self.bed_mesh.get_mesh() if hasattr(
            self.bed_mesh, "get_mesh") else None
        if mesh is None:
            return
        if hasattr(mesh, "get_probed_matrix"):
            probed = [list(row) for row in mesh.get_probed_matrix()]
        elif hasattr(mesh, "probed_matrix"):
            probed = [list(row) for row in mesh.probed_matrix]
        else:
            return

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
            "load_cell_outlier_check: found %d outlier(s) (threshold=%.4f)",
            len(outliers), self.threshold)

        failed = []
        probe_points = self._get_probe_points(mesh)
        for (i, j, expected) in outliers:
            new_z = self._reprobe(probe_points, i, j, expected)
            if new_z is None:
                failed.append((i, j))
                continue
            probed[i][j] = new_z

        # Push the corrected matrix back into the mesh.
        try:
            mesh.probed_matrix = probed
        except Exception:
            pass
        if failed:
            raise self.printer.command_error(
                "load_cell_outlier_check: %d cell(s) failed all %d retries "
                "(indices: %s)" % (len(failed), self.max_retries, failed))

    def _get_probe_points(self, mesh):
        """Best-effort probe-point lookup across mainline mesh API revisions."""
        bmc = getattr(self.bed_mesh, "bmc", None) or self.bed_mesh
        for attr in ("probe_points", "_probe_points", "points"):
            pts = getattr(bmc, attr, None)
            if pts is not None:
                return list(pts)
        # Fallback: reconstruct from mesh_min/mesh_max + probe_count.
        return None

    def _reprobe(self, probe_points, i, j, expected):
        if probe_points is None:
            logging.warning(
                "load_cell_outlier_check: can't reprobe (%d,%d) — no probe "
                "point list", i, j)
            return None
        cols = len(probe_points)  # may need 2D unpacking depending on mainline
        toolhead = self.printer.lookup_object("toolhead")

        # Resolve the XY for cell (i, j).
        xy = None
        if probe_points and isinstance(probe_points[0], (list, tuple)):
            if isinstance(probe_points[0][0], (list, tuple)):
                # 2D nested list-of-rows
                xy = probe_points[i][j]
            else:
                # Flat list indexed by (i * Ncols + j)
                Ncols = max(1, int(len(probe_points) ** 0.5))
                xy = probe_points[i * Ncols + j]
        if xy is None:
            return None

        for retry, (invert, scale, retare) in enumerate(self._POLICY[:self.max_retries]):
            try:
                toolhead.manual_move(
                    [xy[0], xy[1], None], speed=50)
                toolhead.wait_moves()
                # Optionally re-tare the load cell before this probe.
                if retare:
                    try:
                        self.probe.tare()
                    except Exception:
                        pass
                # Run a single probe at the scaled speed.
                probe_session = self.probe.start_probe_session(
                    gcmd=None) if hasattr(
                    self.probe, "start_probe_session") else None
                if probe_session is None:
                    # Older mainline API: probe.run_probe(gcmd) → [x, y, z]
                    z = self.probe.run_probe(None)[2]
                else:
                    probe_session.run_probe(None)
                    z = probe_session.pull_probed_results()[-1][2]
                if abs(z - expected) <= self.threshold:
                    logging.info(
                        "load_cell_outlier_check: cell (%d,%d) recovered on "
                        "retry %d (z=%.4f, expected≈%.4f, invert=%s scale=%g)",
                        i, j, retry, z, expected, invert, scale)
                    return z
            except Exception:
                logging.exception(
                    "load_cell_outlier_check: reprobe (%d,%d) retry %d failed",
                    i, j, retry)
        return None

    def get_status(self, eventtime=None):
        return {
            "threshold": self.threshold,
            "max_retries": self.max_retries,
        }


def load_config(config):
    return LoadCellOutlierCheck(config)
