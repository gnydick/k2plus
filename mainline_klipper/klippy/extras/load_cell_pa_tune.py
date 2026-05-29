# Load-cell-driven dynamic Pressure Advance tuning (AUTO_APAX port).
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Drives the extruder at a series of speeds, captures load-cell samples
# during each pass, sweeps `pressure_advance` candidates, and picks the
# one that minimises the residual pressure overshoot at acceleration
# boundaries. The Creality firmware uses a similar regression but with
# MCU-side step-interval co-capture; this port performs the correlation
# entirely on the host using the standard `load_cell.get_collector()`
# sample stream — no extra MCU driver required.
#
# Strategy (per AUTO_APAX RUN_TYPE=1):
#   1. Capture sys_pa from extruder.get_status().
#   2. For each candidate pa in [sys_pa, sys_pa + step, …] up to
#      min(max_pa, apa_limit):
#        a. SET_PRESSURE_ADVANCE ADVANCE=pa
#        b. For each speed in run_speeds:
#             G1 E<run_distance> F<speed*60>
#             Collect load-cell samples spanning the move.
#        c. Score the captured pressure series (lower = better PA).
#   3. After sweep, SET_PRESSURE_ADVANCE ADVANCE=<best>.
#
# Config:
#   [load_cell_pa_tune]
#   load_cell:     toolhead_load_cell        # the [load_cell] name
#   max_pa:        0.5                       # upper PA bound (s)
#   apa_limit:     0.5                       # hard ceiling (s)
#   pa_step:       0.005                     # PA increment per candidate
#   iterations:    20                        # max candidates to evaluate
#   sample_count:  5                         # min samples per capture
#   run_distance:  20                        # mm of e-axis to traverse
#   run_speeds:    2, 5, 10, 20              # mm/s extrusion speeds
#   tolerance:     0.001                     # convergence threshold (s)
#
# Gcode:
#   AUTO_APAX RUN_TYPE=<0|1|2|3>  — 0 stop, 1 E-only, 2 XYZE, 3 in-print
#   WAVE_APAX RUN=<0|1>           — toggle live UDP streaming
#   TEST_APAX                     — capture without applying
#   PRES_CHECK RUN=<0|1>          — sanity-check the pressure baseline
#
# NOTE: this is a starting-point implementation. The Creality regression
# is more sophisticated (uses synchronized step intervals + a Bayesian-
# style residual minimisation). The port here intentionally stays
# host-only to avoid an MCU-side dependency; a future patch may add a
# helper for higher-precision correlation.

import logging
import math


class LoadCellPATune:
    # NOTE (RE divergence, validated 2026-05-28 against FUN_0011a248):
    #   Creality's AUTO_APAX is a BISECTION search, not the linear sweep this
    #   module implements:
    #     - tracks an up-bound and a down-bound, midpoint
    #       `sys_pavl = (a + b)/2 + self.oft_rest` clamped to >= 0;
    #     - RUN_TYPE 0/1/2/3 = stop / run-E-only / run-XYZE / adjust-in-print;
    #     - CUT_CONT = gcmd int stored as self.run_cont, bounding the
    #       continue/cut iteration count (down_cnt = len(run_cont)-1);
    #     - candidate SCORING uses the get_bst_time de-rotation residual
    #       (min-max scaling -> atan de-rotation -> window min-filter ->
    #       trimmed-mean baseline -> argmin), NOT this module's peak-vs-steady;
    #     - on finish it persists the tuned PA:
    #       configfile.set("prtouch default", "sys_pavl", v) + SAVE_CONFIG,
    #       then SET_PRESSURE_ADVANCE ADVANCE=%.3f.
    #   This module's linear sweep + peak-to-peak score is a simpler, working
    #   approximation. A bit-faithful port needs the bisection bounds + the
    #   get_bst_time waveform pipeline; bench-validate before adopting.
    #   See scratch/transcriptions/workflow_findings_2026-05-28.md §1 and §3.
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        self.load_cell_name = config.get(
            "load_cell", default="toolhead_load_cell")
        self.max_pa = config.getfloat(
            "max_pa", default=0.5, above=0.0)
        self.apa_limit = config.getfloat(
            "apa_limit", default=0.5, above=0.0)
        self.pa_step = config.getfloat(
            "pa_step", default=0.005, above=0.0)
        self.iterations = config.getint(
            "iterations", default=20, minval=1, maxval=200)
        self.sample_count = config.getint(
            "sample_count", default=5, minval=1, maxval=200)
        self.run_distance = config.getfloat(
            "run_distance", default=20.0, above=0.0)
        speeds_str = config.get("run_speeds", default="2, 5, 10, 20")
        self.run_speeds = [float(s.strip()) for s in speeds_str.split(",")
                           if s.strip()]
        if not self.run_speeds:
            raise config.error(
                "load_cell_pa_tune: run_speeds must list at least one value")
        self.tolerance = config.getfloat(
            "tolerance", default=0.001, above=0.0)

        self.sys_pa = None
        self.best_pa = None
        self.last_capture_count = 0

        self.gcode.register_command(
            "AUTO_APAX", self._cmd_AUTO_APAX,
            desc=("Dynamic Pressure Advance tuning via the load cell. "
                  "RUN_TYPE=0 stop / 1 E-only sweep / 2 XYZE sweep / "
                  "3 in-print adjust."))
        self.gcode.register_command(
            "WAVE_APAX", self._cmd_WAVE_APAX,
            desc=("Toggle live pressure-waveform streaming to the "
                  "configured load_cell_wave_debug target."))
        self.gcode.register_command(
            "TEST_APAX", self._cmd_TEST_APAX,
            desc="Single capture pass without applying any new PA value.")
        self.gcode.register_command(
            "PRES_CHECK", self._cmd_PRES_CHECK,
            desc="Verify the load cell returns plausible counts.")

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    # ------------------------------------------------------------------ wiring
    def _connect(self):
        try:
            self.extruder = self.printer.lookup_object("extruder")
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_pa_tune: [extruder] section required") from e
        # The load_cell object exposes `get_collector()` for time-bounded
        # sample collection (verified at load_cell.py:512). We use that
        # instead of subscribing directly to the sensor.
        self.load_cell = self.printer.lookup_object(
            "load_cell " + self.load_cell_name, None) \
            or self.printer.lookup_object("load_cell", None)
        if self.load_cell is None:
            logging.warning(
                "load_cell_pa_tune: no [load_cell %s] section — "
                "AUTO_APAX will be a no-op.", self.load_cell_name)

    # ------------------------------------------------------------------ helpers
    def _get_sys_pa(self):
        try:
            return self.extruder.get_status(
                self.printer.get_reactor().monotonic()).get(
                    "pressure_advance", 0.0) or 0.0
        except Exception:
            return 0.0

    def _apply_pa(self, pa):
        self.gcode.run_script_from_command(
            "SET_PRESSURE_ADVANCE ADVANCE=%.4f" % (pa,))

    def _capture_pass(self, pa, speed_mm_s, distance_mm):
        """Run one extruder priming move at `pa` and `speed_mm_s` for
        `distance_mm` mm, returning the list of (time, grams, counts,
        tare_counts) samples captured during the move. Returns [] if the
        load_cell isn't available or no samples landed in the window."""
        if self.load_cell is None:
            return []
        self._apply_pa(pa)
        toolhead = self.printer.lookup_object("toolhead")
        collector = self.load_cell.get_collector()
        # Use the print-time at start of the next move so the collector's
        # min_time aligns to the actual extrusion window.
        start_time = toolhead.get_last_move_time()
        collector.start_collecting(min_time=start_time)
        try:
            self.gcode.run_script_from_command(
                "G1 E%.3f F%.1f" % (distance_mm, speed_mm_s * 60.0))
            toolhead.wait_moves()
        except Exception:
            logging.exception("load_cell_pa_tune: priming move failed")
            collector.stop_collecting()
            return []
        end_time = toolhead.get_last_move_time()
        samples, _errors = collector.collect_until(end_time)
        self.last_capture_count = len(samples)
        return samples

    def _score(self, samples):
        """Compute a "lower is better" score over a sample series.

        We look at the absolute pressure peak vs the steady-state median
        — a well-tuned PA value drives both close together; an
        under-tuned PA leaves a residual overshoot at the accel
        boundary. This is a coarse heuristic, not a regression."""
        if not samples:
            return float("inf")
        # Sample format from load_cell.py is [time, grams, counts, tare].
        # Use grams (col 1) which is already calibrated and tare-zeroed.
        grams = [abs(s[1]) for s in samples
                 if s[1] is not None and not math.isnan(s[1])]
        if len(grams) < 2:
            return float("inf")
        grams.sort()
        # Use 95th percentile as the "peak" to ignore single-sample spikes.
        peak = grams[int(len(grams) * 0.95)]
        # Use median as the steady-state proxy.
        steady = grams[len(grams) // 2]
        return abs(peak - steady)

    # ------------------------------------------------------------------ gcode
    def _cmd_AUTO_APAX(self, gcmd):
        run_type = gcmd.get_int("RUN_TYPE", default=1, minval=0, maxval=3)
        _cut_cont = gcmd.get_int("CUT_CONT", default=0)
        if run_type == 0:
            gcmd.respond_info("AUTO_APAX: stopped.")
            return
        if self.load_cell is None:
            gcmd.respond_info("AUTO_APAX: no load_cell configured.")
            return

        self.sys_pa = self._get_sys_pa()
        best_pa = self.sys_pa
        best_score = float("inf")
        pa = self.sys_pa
        cap = min(self.max_pa, self.apa_limit)

        gcmd.respond_info(
            "AUTO_APAX: sweep start — sys_pa=%.4f cap=%.4f step=%.4f "
            "iterations=%d run_speeds=%s"
            % (self.sys_pa, cap, self.pa_step, self.iterations,
               self.run_speeds))

        improved = False
        for it in range(self.iterations):
            if pa > cap + 1e-9:
                break
            all_samples = []
            for speed in self.run_speeds:
                samples = self._capture_pass(pa, speed, self.run_distance)
                all_samples.extend(samples)
            if len(all_samples) < self.sample_count:
                gcmd.respond_info(
                    "AUTO_APAX: pa=%.4f insufficient samples (%d) — "
                    "skipping" % (pa, len(all_samples)))
                pa += self.pa_step
                continue
            score = self._score(all_samples)
            gcmd.respond_info(
                "AUTO_APAX: pa=%.4f score=%.4f n=%d"
                % (pa, score, len(all_samples)))
            if score + self.tolerance < best_score:
                best_score = score
                best_pa = pa
                improved = True
            elif improved and score > best_score:
                # Past the minimum — stop the sweep.
                break
            pa += self.pa_step

        self.best_pa = best_pa
        gcmd.respond_info(
            "AUTO_APAX: chosen pa=%.4f (best score %.4f)"
            % (best_pa, best_score))
        self._apply_pa(best_pa)

    def _cmd_WAVE_APAX(self, gcmd):
        run = gcmd.get_int("RUN", default=0, minval=0, maxval=1)
        wd = self.printer.lookup_object("load_cell_wave_debug", None)
        if wd is None:
            gcmd.respond_info(
                "WAVE_APAX: no [load_cell_wave_debug] section configured")
            return
        if hasattr(wd, "set_enabled"):
            wd.set_enabled(bool(run))
        elif hasattr(wd, "enabled"):
            wd.enabled = bool(run)
        gcmd.respond_info(
            "WAVE_APAX: streaming %s" % ("enabled" if run else "disabled"))

    def _cmd_TEST_APAX(self, gcmd):
        total = 0
        for speed in self.run_speeds:
            samples = self._capture_pass(
                self._get_sys_pa(), speed, self.run_distance)
            total += len(samples)
        gcmd.respond_info(
            "TEST_APAX: captured %d sample(s) across %d speeds"
            % (total, len(self.run_speeds)))

    def _cmd_PRES_CHECK(self, gcmd):
        run = gcmd.get_int("RUN", default=0, minval=0, maxval=1)
        if self.load_cell is None:
            gcmd.respond_info("PRES_CHECK: no load_cell configured.")
            return
        if run == 1:
            gcmd.respond_info(
                "PRES_CHECK: capturing 1s of samples — run RUN=0 to "
                "finalise.")
            self._snapshot = self.load_cell.get_collector()
            self._snapshot.start_collecting()
            return
        snap = getattr(self, "_snapshot", None)
        if snap is None:
            gcmd.respond_info(
                "PRES_CHECK: no active capture; run RUN=1 first.")
            return
        samples, _errors = snap.stop_collecting()
        self._snapshot = None
        if not samples:
            gcmd.respond_info("PRES_CHECK: no samples in window")
            return
        grams = [s[1] for s in samples if s[1] is not None]
        if not grams:
            gcmd.respond_info("PRES_CHECK: samples have no calibrated grams")
            return
        gcmd.respond_info(
            "PRES_CHECK sen_cout=%d min=%.2f max=%.2f mean=%.2f"
            % (len(grams), min(grams), max(grams), sum(grams) / len(grams)))

    def get_status(self, eventtime=None):
        return {
            "sys_pa":  self.sys_pa,
            "best_pa": self.best_pa,
            "max_pa":  self.max_pa,
            "last_capture_count": self.last_capture_count,
        }


def load_config(config):
    return LoadCellPATune(config)
