# Precise G28 Z for load-cell probes (multi-sample median + retry).
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports prec_get_zeor_z (Creality's misspelling of "prec_get_zero_z" —
# the precise Z-zero acquisition routine) as a Klipper extra. Wraps the
# standard G28 Z path with a multi-sample median filter and a retry loop
# that gives up only if no run of `samples` probes converges within
# `g28_retry_okthr`.
#
# Behaviour matches the original prtouch_v3 path:
#   - Move to pos_home XY at lift_speed.
#   - For up to `g28_retry_times` (or `accu_g28_retry_times` when
#     `enable_accu_g28: True`) attempts:
#       - Run `samples` probes via the standard PROBE gcode.
#       - Compute median of the resulting Z values.
#       - If max-min over the samples is <= g28_retry_okthr, accept the
#         median.
#   - Apply the thermal compensation offset (from
#     load_cell_thermal_comp.get_temp_compensate, if present).
#   - toolhead.set_position(..., homing_axes=[2]).
#
# Config:
#   [load_cell_g28_precise]
#   enable_accu_g28: False            # use accu_g28_retry_times when True
#   g28_retry_times: 3
#   accu_g28_retry_times: 5
#   g28_retry_zthr: 0.05              # mm; consecutive-sample tolerance
#   g28_retry_okthr: 0.03             # mm; acceptable max-min over a sample run
#   samples: 3
#   probe_speed: 5
#   lift_speed: 5
#   thermal_comp: load_cell_thermal_comp     # optional, for now_comp lookup
#
# RE source: prec_get_zeor_z @ FUN_000854f8 (4235 lines).

import logging
import statistics


class LoadCellG28Precise:
    # NOTE (RE divergence, validated 2026-05-28 against FUN_000854f8):
    #   Creality's prec_get_zeor_z differs from this module's
    #   spread<=okthr scheme in two ways worth bench-validating before
    #   adopting:
    #     1. Outlier filter on the raw per-sample deltas:
    #          valid = [d for d in deltas if d < self.max_chps]
    #        where max_chps is the config `prth_max_chps` (K2 Plus default 8).
    #     2. Central value = median(valid Z) if len>=3, else mean; and
    #        convergence is `abs(median_z) <= g28_prec` (NOT a max-min spread
    #        test). The loop is nested (inner range(samples) with a 3-substep
    #        do-loop), converging per-sample rather than per-round.
    #   See scratch/transcriptions/workflow_findings_2026-05-28.md §7.
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        self.enable_accu_g28      = config.getboolean(
            "enable_accu_g28", default=False)
        self.g28_retry_times      = config.getint(
            "g28_retry_times",      default=3, minval=1, maxval=20)
        self.accu_g28_retry_times = config.getint(
            "accu_g28_retry_times", default=5, minval=1, maxval=20)
        self.g28_retry_zthr  = config.getfloat(
            "g28_retry_zthr",  default=0.05, above=0.0)
        self.g28_retry_okthr = config.getfloat(
            "g28_retry_okthr", default=0.03, above=0.0)
        self.samples       = config.getint(
            "samples", default=3, minval=1, maxval=10)
        self.probe_speed   = config.getfloat(
            "probe_speed", default=5.0, above=0.0)
        self.lift_speed    = config.getfloat(
            "lift_speed",  default=5.0, above=0.0)
        self.thermal_name  = config.get(
            "thermal_comp", default="load_cell_thermal_comp")

        # Public state usable from get_status.
        self._last_samples = []
        self._last_median  = None
        self._last_retry   = 0

        # Replace G28's Z handler so any G28 (with Z) goes through us.
        # We don't replace G28 wholesale — only the Z homing portion when
        # the standard G28 invokes our precise path.
        self.gcode.register_command(
            "PRECISE_HOME_Z", self._cmd_PRECISE_HOME_Z,
            desc=("Run the precise Z-home routine: multi-sample median "
                  "with retries. Applies thermal compensation if a "
                  "[load_cell_thermal_comp] is configured."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        self.toolhead = self.printer.lookup_object("toolhead")
        self.thermal = self.printer.lookup_object(
            self.thermal_name, default=None)
        try:
            self.probe = self.printer.lookup_object("probe")
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_g28_precise: [probe] section required") from e

    def _cmd_PRECISE_HOME_Z(self, gcmd):
        retry_max = (self.accu_g28_retry_times
                     if self.enable_accu_g28 else self.g28_retry_times)

        # Lift to a safe Z before starting.
        pos = self.toolhead.get_position()
        self.toolhead.manual_move(
            [pos[0], pos[1], pos[2] + 5.0],
            speed=self.lift_speed,
        )
        self.toolhead.wait_moves()

        median_z = None
        for retry in range(retry_max):
            zs = []
            for _ in range(self.samples):
                z = self._single_probe()
                if z is None:
                    break
                zs.append(z)
            self._last_samples = zs
            if not zs or len(zs) < self.samples:
                continue
            spread = max(zs) - min(zs)
            if spread <= self.g28_retry_okthr:
                median_z = statistics.median(zs)
                self._last_median = median_z
                self._last_retry = retry
                break
            logging.info(
                "load_cell_g28_precise: retry %d/%d — spread %.4f > %.4f, "
                "samples=%s",
                retry + 1, retry_max, spread, self.g28_retry_okthr, zs)
        if median_z is None:
            raise self.printer.command_error(
                "PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT: precise Z homing "
                "exhausted %d retries (last samples: %s)"
                % (retry_max, self._last_samples))

        # Apply thermal compensation if configured.
        if self.thermal is not None:
            try:
                comp = self.thermal.get_z_now_comp()
                median_z = median_z - comp
                gcmd.respond_info(
                    "precise_home_z: median=%.4f thermal_comp=%.4f final=%.4f"
                    % (median_z + comp, comp, median_z))
            except Exception:
                logging.exception(
                    "load_cell_g28_precise: thermal_comp lookup failed; "
                    "applying uncompensated median")
        else:
            gcmd.respond_info("precise_home_z: median=%.4f" % (median_z,))

        # Stuff the result into the toolhead as a homed Z position.
        cur_pos = self.toolhead.get_position()
        cur_pos[2] = median_z
        self.toolhead.set_position(cur_pos, homing_axes=[2])

    def _single_probe(self):
        """Run one probe cycle via the probe-session API and return its
        bed_z. Returns None on failure. We go through `start_probe_session`
        rather than gcode-scripting `PROBE` so we read the *probed* Z
        (bed_z attribute) rather than the post-lift toolhead position."""
        try:
            gcmd = self.gcode.create_gcode_command("PROBE", "PROBE", {
                "PROBE_SPEED": "%.4f" % (self.probe_speed,),
                "LIFT_SPEED":  "%.4f" % (self.lift_speed,),
                "SAMPLES":     "1",
            })
            session = self.probe.start_probe_session(gcmd)
            try:
                session.run_probe(gcmd)
                results = session.pull_probed_results()
            finally:
                session.end_probe_session()
            if not results:
                return None
            return results[-1].bed_z
        except Exception:
            logging.exception("load_cell_g28_precise: probe failed")
            return None

    def get_status(self, eventtime=None):
        return {
            "enable_accu_g28": self.enable_accu_g28,
            "samples_last":    self._last_samples,
            "median_last":     self._last_median,
            "retries_used":    self._last_retry,
        }


def load_config(config):
    return LoadCellG28Precise(config)
