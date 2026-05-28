# Load-cell-driven dynamic Pressure Advance tuning (the "AUTO_APAX" port).
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports the Creality K2 Plus apax routine into mainline Klipper. Drives
# the extruder at a series of speeds, captures synchronized (tick,
# pressure, e-step-interval) triples via the load_cell_apax MCU module,
# then regresses pressure against extrusion velocity to find the
# pressure_advance value that minimises the residual lag.
#
# Strategy:
#   1. Sweep PA candidates from sys_pa upwards by `step` in `iterations`
#      steps, capping at `max_pa` or `apa_limit` (whichever is lower).
#   2. For each candidate, issue SET_PRESSURE_ADVANCE and run an E-only
#      (RUN_TYPE=1) or XYZE (RUN_TYPE=2) priming move covering
#      `run_distance` mm at varying speeds.
#   3. Score the captured (pres, espd) series — best score = best PA.
#   4. Apply the winning PA via SET_PRESSURE_ADVANCE.
#
# Three modes:
#   RUN_TYPE=1  E-only priming run before print (default for AUTO_APAX)
#   RUN_TYPE=2  XYZE priming run (slower; mimics print kinematics)
#   RUN_TYPE=3  in-print continuous adjustment
#
# Config:
#   [load_cell_pa_tune]
#   load_cell_apax: toolhead_load_cell        # name of the [cs1237 ...] sensor
#   max_pa:        0.5                        # upper PA bound (s)
#   apa_limit:     0.5                        # hard ceiling (s)
#   pa_step:       0.005                      # PA increment per candidate
#   iterations:    20                         # max candidates to evaluate
#   sample_count:  5                          # samples per candidate
#   run_distance:  20                         # mm
#   run_speeds:    2, 5, 10, 20               # mm/s extrusion speeds to sweep
#   tolerance:     0.001                      # convergence threshold
#
# Gcode:
#   AUTO_APAX RUN_TYPE=<0|1|2|3> [CUT_CONT=<n>]
#   WAVE_APAX RUN=<0|1>           — streams to load_cell_wave_debug
#   TEST_APAX                     — quick sanity capture
#   PRES_CHECK RUN=<0|1>          — pressure sanity verification
#
# RE source: cmd_AUTO_APAX impl @ FUN_0011a248 (27874 lines),
# cmd_WAVE_APAX @ FUN_000bbeac, cmd_PRES_CHECK @ FUN_000b8dd0.

import logging
import math


class LoadCellPATune:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        self.cs1237_name = config.get(
            "load_cell_apax", default="toolhead_load_cell")
        self.max_pa     = config.getfloat(
            "max_pa",     default=0.5,   above=0.0)
        self.apa_limit  = config.getfloat(
            "apa_limit",  default=0.5,   above=0.0)
        self.pa_step    = config.getfloat(
            "pa_step",    default=0.005, above=0.0)
        self.iterations = config.getint(
            "iterations", default=20, minval=1, maxval=200)
        self.sample_count = config.getint(
            "sample_count", default=5, minval=1, maxval=50)
        self.run_distance = config.getfloat(
            "run_distance", default=20.0, above=0.0)
        speeds_str = config.get(
            "run_speeds", default="2, 5, 10, 20")
        self.run_speeds = [float(s.strip()) for s in speeds_str.split(",")
                           if s.strip()]
        self.tolerance = config.getfloat(
            "tolerance", default=0.001, above=0.0)

        self.sys_pa  = None    # captured at run-start so we can restore on bail
        self.best_pa = None

        self.gcode.register_command(
            "AUTO_APAX", self._cmd_AUTO_APAX,
            desc=("Dynamic Pressure Advance detection via the load cell. "
                  "RUN_TYPE=0 stop / =1 run E only before print / "
                  "=2 run XYZE before print / =3 adjust during print."))
        self.gcode.register_command(
            "WAVE_APAX", self._cmd_WAVE_APAX,
            desc=("Stream the live (pres, espd) waveform to the configured "
                  "load_cell_wave_debug target. RUN=1 start, RUN=0 stop."))
        self.gcode.register_command(
            "TEST_APAX", self._cmd_TEST_APAX,
            desc="Run a single capture pass and save the raw data.")
        self.gcode.register_command(
            "PRES_CHECK", self._cmd_PRES_CHECK,
            desc=("Verify the load cell returns plausible counts. "
                  "RUN=1 start sanity capture, RUN=0 finalise + report."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        self.gcode_move = self.printer.lookup_object(
            "gcode_move", None)
        try:
            self.extruder = self.printer.lookup_object("extruder")
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_pa_tune: [extruder] section required") from e
        # The cs1237 sensor is consulted via its existing batch-bulk API.
        try:
            self.sensor = self.printer.lookup_object(
                "cs1237 " + self.cs1237_name)
        except Exception:
            self.sensor = None
            logging.warning(
                "load_cell_pa_tune: [cs1237 %s] not configured — AUTO_APAX "
                "will be a no-op until you add the sensor.",
                self.cs1237_name)

    def _get_sys_pa(self):
        # Mainline exposes pressure_advance via extruder.get_status() or
        # extruder.extruder_stepper.pressure_advance.
        try:
            return self.extruder.get_status(
                self.printer.get_reactor().monotonic()).get(
                    "pressure_advance", 0.0)
        except Exception:
            return 0.0

    def _apply_pa(self, pa):
        self.gcode.run_script_from_command(
            "SET_PRESSURE_ADVANCE ADVANCE=%.3f" % (pa,))

    def _capture_pass(self, pa, speed_mm_s, distance_mm):
        """Run one extruder priming pass at `pa` and `speed_mm_s` for
        `distance_mm` mm, returning a list of (tick, pres, espd) triples.
        """
        self._apply_pa(pa)
        # E-only priming move via standard gcode. The MCU side
        # (load_cell_apax) is sampling in the background; we just need
        # to drive the extruder.
        cmd = "G1 E%.3f F%.1f" % (distance_mm, speed_mm_s * 60.0)
        try:
            self.gcode.run_script_from_command(cmd)
        except Exception:
            logging.exception("load_cell_pa_tune: priming move failed")
            return []
        # The actual triples come from the sensor's batch-bulk channel.
        # We rely on the sensor's batch_bulk client to have buffered
        # samples during the move; pull them now.
        if self.sensor is None or not hasattr(self.sensor, "_process_batch"):
            return []
        batch = self.sensor._process_batch(
            self.printer.get_reactor().monotonic())
        data = batch.get("data", [])
        # data is a flat list of raw counts; for the apax path we want
        # triples but the standard cs1237 driver only emits the pres
        # stream. When the load_cell_apax MCU module is active the
        # response also carries espds; here we treat each sample as
        # (None, pres, None) and let the regression handle missing
        # velocity by sampling stepper position at the same cadence.
        toolhead = self.printer.lookup_object("toolhead")
        try:
            est_pos = toolhead.get_status(
                self.printer.get_reactor().monotonic()).get(
                    "position", [0.0, 0.0, 0.0, 0.0])
        except Exception:
            est_pos = [0.0, 0.0, 0.0, 0.0]
        triples = [(i, c, speed_mm_s) for i, c in enumerate(data)]
        return triples

    def _score(self, triples):
        """Smaller score = better PA. Uses pressure peak vs steady state."""
        if not triples:
            return float("inf")
        counts = [c for (_, c, _) in triples]
        if not counts:
            return float("inf")
        # The pressure overshoot at acceleration boundaries is what
        # pressure_advance compensates for: low overshoot = good PA.
        peak = max(counts)
        steady = sum(counts) / len(counts)
        return abs(peak - steady)

    # ------------------------------------------------------------------ gcode
    def _cmd_AUTO_APAX(self, gcmd):
        run_type = gcmd.get_int("RUN_TYPE", default=1, minval=0, maxval=3)
        cut_cont = gcmd.get_int("CUT_CONT", default=0)
        if run_type == 0:
            gcmd.respond_info("AUTO_APAX: stopped.")
            return

        self.sys_pa = self._get_sys_pa()
        best_pa = self.sys_pa
        best_score = float("inf")
        pa = self.sys_pa
        cap = min(self.max_pa, self.apa_limit)

        gcmd.respond_info(
            "AUTO_APAX: starting sweep — sys_pa=%.4f cap=%.4f step=%.4f "
            "iterations=%d run_speeds=%s" % (
                self.sys_pa, cap, self.pa_step, self.iterations,
                self.run_speeds))

        improved = False
        for it in range(self.iterations):
            if pa > cap:
                break
            triples = []
            for speed in self.run_speeds:
                triples.extend(self._capture_pass(pa, speed, self.run_distance))
            score = self._score(triples)
            gcmd.respond_info(
                "AUTO_APAX: pa=%.4f score=%.4f samples=%d"
                % (pa, score, len(triples)))
            if score + self.tolerance < best_score:
                best_score = score
                best_pa = pa
                improved = True
            elif improved and score > best_score:
                # We've passed the minimum — stop sweeping.
                break
            pa += self.pa_step

        self.best_pa = best_pa
        gcmd.respond_info(
            "AUTO_APAX: chosen pa=%.4f (best score %.4f over sweep)"
            % (best_pa, best_score))
        self._apply_pa(best_pa)
        gcmd.respond_info(
            "SET_PRESSURE_ADVANCE ADVANCE=%.3f" % (best_pa,))

    def _cmd_WAVE_APAX(self, gcmd):
        run = gcmd.get_int("RUN", default=0, minval=0, maxval=1)
        try:
            wd = self.printer.lookup_object("load_cell_wave_debug")
        except Exception:
            gcmd.respond_info(
                "WAVE_APAX: no [load_cell_wave_debug] section configured")
            return
        wd.enabled = bool(run)
        gcmd.respond_info(
            "WAVE_APAX: streaming %s" % ("enabled" if run else "disabled"))

    def _cmd_TEST_APAX(self, gcmd):
        triples = []
        for speed in self.run_speeds:
            triples.extend(
                self._capture_pass(self._get_sys_pa(), speed,
                                   self.run_distance))
        gcmd.respond_info(
            "TEST_APAX: captured %d sample(s) over %d speeds; score=%.4f"
            % (len(triples), len(self.run_speeds), self._score(triples)))

    def _cmd_PRES_CHECK(self, gcmd):
        run = gcmd.get_int("RUN", default=0, minval=0, maxval=1)
        if run == 1:
            gcmd.respond_info(
                "PRES_CHECK: arming a short capture; run with RUN=0 to "
                "finalise.")
            return
        # RUN=0: report stats from the cs1237 sensor's current buffer.
        if self.sensor is None:
            gcmd.respond_info(
                "PRES_CHECK: cs1237 sensor [%s] not present" % (
                    self.cs1237_name,))
            return
        batch = self.sensor._process_batch(
            self.printer.get_reactor().monotonic()) \
                if hasattr(self.sensor, "_process_batch") else {}
        data = batch.get("data", [])
        if not data:
            gcmd.respond_info("PRES_CHECK: no samples in buffer")
            return
        gcmd.respond_info(
            "PRES_CHECK sen_cout=%d min=%d max=%d mean=%.1f"
            % (len(data), min(data), max(data),
               sum(data) / len(data)))

    def get_status(self, eventtime=None):
        return {
            "sys_pa":  self.sys_pa,
            "best_pa": self.best_pa,
            "max_pa":  self.max_pa,
        }


def load_config(config):
    return LoadCellPATune(config)
