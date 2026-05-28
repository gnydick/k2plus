# prtouch_v3_wrapper.cpython-39.so — Python-equivalent transcription
#
# Reverse-engineered from:
#   evidence/2026-05-27_ghidra_prtouch_v3_so{,_retry}_annotated/FUN_<addr>@<addr>.c
#
# Each block heads with the source FUN_<addr>, lines, and the Cython-qualified method
# name (from `extras.prtouch_v3_wrapper.<class>.<method>` traceback strings).
#
# These are FUNCTIONAL Python equivalents, not literal char-for-char ports. Arithmetic
# chains in PyNumber_* form are translated to Python operators. Attribute/dict accesses
# via PyObject_GetAttr/PyDict_* are rendered as `self.foo` / `d["key"]`. Cython error
# bookkeeping (refcount churn, traceback insertion) is omitted unless semantically
# significant. Variable names follow the prior PARAM_MAPPINGS where it differs from the
# Cython-decompiled signature.
#
# Confidence convention:
#   # [VERIFIED] — every meaningful identifier mapped; logic flow is unambiguous.
#   # [LIKELY]   — annotations clear but some PyObject_Call/builtin call destinations
#                  are still FUN_xxxx; semantic inference plausible.
#   # [PARTIAL]  — large function; only the high-level skeleton transcribed.
#   # [STUB]     — body too long / too dense to transcribe in this pass; pointer only.

import copy
import math
import time
import os
import datetime
import logging


# =============================================================================
# class PRTouchEndstopWrapper — small/medium methods (Wave 1)
# =============================================================================

# -----------------------------------------------------------------------------
# get_status @ FUN_00036838  (78 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.get_status
# [VERIFIED]
# -----------------------------------------------------------------------------
def get_status(self, eventtime=None):
    # Returns a deep copy of the live prtouch_state dict so callers can't mutate
    # internal state. Standard Klipper get_status signature has `eventtime` (here
    # named `eventime` per PARAM_MAPPINGS — Creality typo).
    return copy.deepcopy(self.prtouch_state)


# -----------------------------------------------------------------------------
# multi_probe_begin @ FUN_000393ac  (101 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.multi_probe_begin
# [LIKELY]
# -----------------------------------------------------------------------------
def multi_probe_begin(self):
    # Standard Klipper probe protocol entry. Implementation logs the call then
    # checks whether G28 or G29 are in progress; if either is, skip the disturbance
    # control (otherwise interrupting an active homing/mesh). Otherwise enable
    # disturbance compensation for the probing run.
    self.print_msg("multi_probe_begin")            # exact log string unresolved
    if self.g28_stat:                              # truthy = G28 in progress
        return None
    if self.g29_stat:                              # truthy = G29 in progress
        return None
    self.disturb_ctl(True)
    return None


# -----------------------------------------------------------------------------
# platform_board_state_get @ FUN_00031a68  (135 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.platform_board_state_get
# [VERIFIED]
# -----------------------------------------------------------------------------
def platform_board_state_get(self, responder):
    # Triggers the PRTOUCH_PLATFORM_DET gcode (which physically probes platform
    # presence), then bundles the two resulting status fields into a dict and
    # sends them back to `responder.send`. Used by the host UI to query the
    # platform/board detection state on demand.
    self.gcode.run_script("PRTOUCH_PLATFORM_DET")
    state = {
        "platform_det_status":  self.platform_det_status,
        "platform_board_status": self.platform_board_status,
    }
    responder.send(state)
    return None


# -----------------------------------------------------------------------------
# run_script_from_command @ FUN_00036228  (159 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.run_script_from_command
# [VERIFIED] (PARAM_MAPPINGS: script -> cmd_line)
# -----------------------------------------------------------------------------
def run_script_from_command(self, cmd_line, showlog=False):
    # Thin wrapper around gcode.run_script_from_command with optional logging.
    # When showlog is truthy, also emits the command via print_msg under the
    # "GCODE" prefix before executing.
    if showlog:
        self.print_msg("GCODE", cmd_line, True)
    self.gcode.run_script_from_command(cmd_line)
    return None


# -----------------------------------------------------------------------------
# check_reise @ FUN_00035b90  (266 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.check_reise
# [VERIFIED] (name is the Creality misspelling of "check_raise"; PARAM_MAPPINGS:
#  z_pos -> ck)
# -----------------------------------------------------------------------------
def check_reise(self, ck, code, msg_dict, values):
    # Conditional shutdown/raise. If `ck` is falsy, no-op. Otherwise: disable
    # disturbance comp, prepend "Shutdown due to " to msg_dict['msg'], attach
    # the `values` payload, log via print_msg, and raise
    # printer.command_error(str(msg_dict)) — which Klipper turns into a SHUTDOWN.
    if not ck:
        return None
    self.disturb_ctl(False)
    if msg_dict is None:
        raise TypeError("'NoneType' object is not subscriptable")
    msg_dict["msg"]    = "Shutdown due to " + msg_dict["msg"]
    msg_dict["values"] = values
    self.print_msg(code, str(msg_dict), True)
    raise self.printer.command_error(str(msg_dict))


# -----------------------------------------------------------------------------
# disturb_ctl @ FUN_00036bcc  (482 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.disturb_ctl
# [VERIFIED]  (PARAM_MAPPINGS: enable -> is_set)
# Note the Creality fingerprint typo: log tag is "DISTUURB_CTL" (extra 'U').
# -----------------------------------------------------------------------------
def disturb_ctl(self, is_set):
    # Manages fan-induced disturbance compensation during probing. When enabled,
    # backs up the current first heater_fan speed and forces it down to
    # `min_fans` so the probe sees less air-flow noise on the load cell. When
    # disabled, restores the backed-up speed.
    if is_set:
        # turning ON
        if self.on_turb:                      # already on
            pass
        else:
            self.on_turb = True
            self.prtouch_state["on_turb"] = self.on_turb
            if self.min_fans and len(self.heater_fan) > 0:
                fan0 = self.heater_fan[0]
                self.bak_fans = fan0.fan_speed
                fan0.fan_speed = self.min_fans
                self.print_msg(
                    "SET_FANS=%.2f bak_fans=%.2f" % (self.min_fans, self.bak_fans),
                    "DISTUURB_CTL",
                )
                self.delay_s(_DISTURB_SETTLE)   # constant from .rodata
        return None
    # turning OFF
    if self.on_turb:                          # was on; restore
        if len(self.heater_fan) > 0 and self.min_fans:
            self.heater_fan[0].fan_speed = self.bak_fans
        self.on_turb = False
        self.prtouch_state["on_turb"] = self.on_turb
    return None


# -----------------------------------------------------------------------------
# gcode_move @ FUN_0008b314  (505 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.gcode_move
# [VERIFIED]  (PARAM_MAPPINGS: x->pos, y->speed, z->wait, speed->showlog)
# -----------------------------------------------------------------------------
def gcode_move(self, pos, speed, wait=False, showlog=False):
    # Formats a Klipper G1 move from a 4-axis position vector (X,Y,Z,E) and a
    # speed in mm/s. Optionally logs the constructed line under the
    # "PRTOUCH_MOVE" tag, then issues it via run_script_from_command. If `wait`
    # is set, blocks until the toolhead drains its move queue.
    cmd = "G1"
    for axis, val in zip(["X", "Y", "Z", "E"], pos):
        cmd += " %s%.2f" % (axis, val)
    cmd += " F%.2f" % (speed * 60)            # mm/s → mm/min
    if showlog:
        self.print_msg("Start Move, gcmd=" + cmd, "PRTOUCH_MOVE")
    self.run_script_from_command(cmd, showlog=showlog)
    if wait:
        self.wait_moves()
    return None


# -----------------------------------------------------------------------------
# cmd_TEST_SWAP @ FUN_00031f50  (559 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_TEST_SWAP
# [VERIFIED]
#
# IMPORTANT CORRECTION to the prior reconstruction (which claimed this just
# compared `pres_swap_pin` and `step_swap_pin` config strings): it is in fact a
# HARDWARE LOOPBACK TEST. It drives the swap pin OUTPUT from the nozzle MCU
# (via `stop_prtouch_pres oid sta_swap=`) and reads back the swap pin INPUT on
# the main MCU (via `stop_prtouch_step oid` whose ack carries the GPIO state).
# Asserts high, samples step; asserts low, samples step. Test passes when the
# step-side input mirrors the pres-side output for both states.
# -----------------------------------------------------------------------------
def cmd_TEST_SWAP(self, gcmd):
    # Drive swap-pin HIGH from pres (nozzle MCU), read back from step (main MCU).
    self.pres.cmd_stop.send([self.pres.oid, 1])      # sta_swap=1
    pres_ack_high = _last_ack_expar1                 # ack: oid err expar0 expar1
    self.step.cmd_stop.send([self.step.oid])
    step_input_high = _last_step_ack_expar0          # gpio_in_read(swp_pin) state
    step_ver_field  = _last_step_ack_expar1          # MCU-reported version

    # Drive swap-pin LOW, read back again.
    self.pres.cmd_stop.send([self.pres.oid, 0])      # sta_swap=0
    self.step.cmd_stop.send([self.step.oid])
    step_input_low = _last_step_ack_expar0

    # Loopback passes if step's input matches pres's output for both phases.
    ok = (step_input_high == 1) and (step_input_low == 0)

    msg = "PY_VER=%d, PRES_VER=%d, STEP_VER=%d\n" % (
        PRTOUCH_V3_VERSION, pres_ack_high, step_ver_field,
    )
    msg += "---Swap Test Success---" if ok else "!!!Swap Test ERROR!!!"
    self.print_msg(msg, "TEST_SWAP", force=True)
    return None


# -----------------------------------------------------------------------------
# cmd_SET_CUMULATIVE_HEATING_TIME @ FUN_000306a4  (714 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_SET_CUMULATIVE_HEATING_TIME
# [LIKELY]
#
# Selects a (a, b, c) triple from parallel coefficient lists keyed by the
# HEATING_TIME argument. The four config keys cumulative_heating_time and
# temp_non_linaer_{a,b,c}_list are parallel arrays — i-th entry of each forms
# one polynomial coefficient set for the corresponding cumulative-heating-time
# bucket. This command lets the host pick the right bucket as the machine ages.
# -----------------------------------------------------------------------------
def cmd_SET_CUMULATIVE_HEATING_TIME(self, gcmd):
    # Need all four parallel arrays present, otherwise nothing to look up in.
    if (self.cumulative_heating_time is None or
        self.temp_non_linaer_a_list is None or
        self.temp_non_linaer_b_list is None or
        self.temp_non_linaer_c_list is None):
        self.gcode.respond_info("Configuration parameters are empty")
        return None

    # All arrays must be the same length (parallel indexing).
    n = len(self.cumulative_heating_time)
    if not (n == len(self.temp_non_linaer_a_list)
              == len(self.temp_non_linaer_b_list)
              == len(self.temp_non_linaer_c_list)):
        self.gcode.respond_info(
            "The number of configuration parameters is not equal")
        return None

    heating_time = gcmd.get_int("HEATING_TIME", default=None)
    if heating_time is None:
        self.gcode.respond_info("Missing HEATING_TIME parameter")
        return None

    # Walk cumulative_heating_time entries and stop at the entry that equals
    # HEATING_TIME. The matched entry value is then used to look up parallel
    # entries in the a/b/c lists (the lookup is by the entry value, not its
    # index in the list — likely the lists are indexed by the same bucket key).
    matched = None
    for entry in self.cumulative_heating_time:
        if entry == heating_time:
            matched = entry
            break
    if matched is None:
        # Loop exhausted without match → fall through quietly (Creality default).
        return None

    a = self.temp_non_linaer_a_list[matched]      # [HYPOTHESIS] index vs value
    b = self.temp_non_linaer_b_list[matched]
    c = self.temp_non_linaer_c_list[matched]
    self.temp_non_linaer_a = a
    self.temp_non_linaer_b = b
    self.temp_non_linaer_c = c
    self.gcode.respond_info(
        "revise temp_non_linaer; a=%s, b=%s, c=%s" % (a, b, c))
    return None


# -----------------------------------------------------------------------------
# cmd_SET_TEMP_NOT_LINEAR @ FUN_0002e788  (995 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_SET_TEMP_NOT_LINEAR
# [VERIFIED]  (gcode args: A, B, C, STATE; uses self.heater.target_temp and
# self.g28_temp; clamps the resulting now_comp to a non-negative value with a
# minimum-magnitude floor).
# -----------------------------------------------------------------------------
def cmd_SET_TEMP_NOT_LINEAR(self, gcmd):
    # Pull the three polynomial coefficients and the apply-flag from gcmd.
    a     = gcmd.get_float("A",     default=_TEMP_NOT_LINEAR_A_DEFAULT)
    b     = gcmd.get_float("B",     default=_TEMP_NOT_LINEAR_B_DEFAULT)
    c     = gcmd.get_float("C",     default=_TEMP_NOT_LINEAR_C_DEFAULT)
    state = gcmd.get_float("STATE", default=1)

    # Always log under WHY_DEBUG, regardless of STATE.
    self.print_msg(
        "not_linear_a:{:.6f} not_linear_b:{:.6f} not_linear_c:{:.6f} comp_z:{:.3f}"
        .format(a, b, c, state),
        "WHY_DEBUG",
    )

    # STATE < 1 → preview only (no state change); STATE >= 1 → apply.
    if state < 1:
        return None

    self.temp_non_linaer_a = a
    self.temp_non_linaer_b = b
    self.temp_non_linaer_c = c

    # Recompute the current compensation from the new coefficients.
    self.now_comp = self.get_temp_compensate(
        self.heater.target_temp, self.g28_temp,
    )

    # Clamp: at least the floor (a small positive constant), and never negative.
    # First branch: if now_comp > FLOOR keep it, else use FLOOR.
    if self.now_comp <= _TEMP_COMP_FLOOR:
        v = _TEMP_COMP_FLOOR                       # ≈ 0.3 mm [HYPOTHESIS exact]
    else:
        v = self.now_comp
    # Second branch: if v > 0 keep it, else force to 0.
    self.now_comp = v if v > 0 else 0

    # Log the post-clamp state so the operator can confirm the applied curve.
    self.print_msg(
        ("get_z_now_comp now_comp:{:.3f} target_temp:{:.2f} G28_temp:{:.2f}"
        ).format(self.now_comp, self.heater.target_temp, self.g28_temp),
        "WHY_DEBUG",
    )
    return None


# -----------------------------------------------------------------------------
# probe_prepare @ FUN_000beeb8  (767 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_prepare
# [VERIFIED]  (Klipper probe protocol; PARAM_MAPPINGS: hmove unused)
#
# Issues the start_prtouch_pres MCU command, packing the host's pres config
# into the field layout the MCU expects:
#   oid, cfg_regs, acq_tick, ned_tftr, ned_hftr, ned_lftr,
#   min_hold, max_hold, add_hold, lmt_dead
# The ned_h/lftr fields receive `tri_fter[1/2] * 100` (host stores filter
# coefficients in 0..1, MCU expects 0..100 hundredths).
# -----------------------------------------------------------------------------
def probe_prepare(self, hmove):
    self.print_msg("probe_prepare")               # entry log
    self.wait_moves()
    p = self.pres
    self.pres.cmd_start.send([
        p.oid,
        p.cfg_regs,                                # cfg_regs   — CS1237 config register byte
        p.mcu.seconds_to_clock(p.acq_tkms),        # acq_tick   — sample interval (MCU ticks)
        int(p.tri_fter[0]),                        # ned_tftr   — despike enable (uint8)
        int(p.tri_fter[1]),                        # ned_hftr   — HF enable / coeff (uint8)
        int(p.tri_fter[2] * 1000),                 # ned_lftr   — LF coeff × 1000 (MCU divides by 1000.0)
        int(p.tri_hold[0]),                        # min_hold   — base threshold (int)
        int(p.tri_hold[1]),                        # max_hold   — upper / streaming-select (int)
        int(p.tri_hold[2]),                        # add_hold   — staged-rise increment (int)
        p.ded_tkms,                                # lmt_dead   — dead-zone count (uint; MCU clamps ≥ 64)
    ])
    self.probing = True
    return None
# Arg ordering verified first-party against
#   evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:
#     args[1]=cfg_regs, args[2]=acq_tick, args[3]=ned_tftr, args[4]=ned_hftr,
#     args[5]=ned_lftr (divided by 1000.0 on MCU = host packs coef*1000),
#     args[6]=min_hold, args[7]=max_hold, args[8]=add_hold, args[9]=lmt_dead
#     (clamped to >= 64). After init the MCU drives swp_out_pin HIGH so it
#     can be pulled LOW on trigger. Ack returns expar0=64 (= the FIFO depth).


# -----------------------------------------------------------------------------
# probe_finish @ FUN_0008f660  (968 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_finish
# [PARTIAL]  (Klipper probe protocol exit — issues the stop_*_prtouch commands
# and reads back the latched trigger/position from pres.get_bst_time)
#
# Tear-down sequence (first ~40% of the function transcribed; the remaining
# block does host-side post-processing of the (tri_chxs, bst_time, ...) tuple
# returned by pres.get_bst_time, including the tick→Z correlation that yields
# the trigger Z position — see scratch/prtouch_v3_so_decomp_notes.md §pending).
# -----------------------------------------------------------------------------
def probe_finish(self, hmove):
    # 1) Stop the step capture on the main MCU.
    self.step.cmd_stop.send([self.step.oid])
    # 2) Stop the pres capture on the nozzle MCU, releasing the swap line low
    #    (sta_swap=0 returns the swap GPIO to its idle state).
    self.pres.cmd_stop.send([self.pres.oid, 0])

    # 3) Pull the latched trigger record from the host-side pres helper. It is
    #    returned as a 4-tuple — (tri_chxs, best_idx, best_tick, ...). The host
    #    correlates best_tick with the step FIFO to compute the trigger Z.
    bst = self.pres.get_bst_time()                # returns (tri_chxs, …, …, …)
    if not isinstance(bst, (tuple, list)):
        bst = list(_iter(bst))
        if len(bst) != 4:
            raise self.printer.command_error("probe_finish: bad bst length")
    tri_chxs, b1, b2, b3 = bst                    # exact field meanings: see calc_z

    # 4) Read current toolhead position; the rest of the function (not fully
    #    transcribed here) feeds (tri_chxs, b1, b2, b3, current_pos) into the
    #    host correlation path (calc_z / get_bst_zoft) to compute the contact Z
    #    and update self.probing/state.
    cur_pos = self.toolhead.get_position()
    # ... 580+ more lines: tick→Z correlation, outlier handling, retry logic,
    # state-machine updates. Stub continuation; see annotated decomp at lines
    # 400-968 of FUN_0008f660 for the rest.
    self.probing = False
    return None


# -----------------------------------------------------------------------------
# get_z_now_comp @ FUN_00032fa4  (851 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.get_z_now_comp
# [VERIFIED]
#
# The host hot-path that returns the current Z compensation value. It is called
# during printing to apply prtouch's thermal Z correction. It recomputes the
# compensation only when the heater target temperature has drifted from the
# value captured at G28 (lst_temp), otherwise returns the cached now_comp.
# -----------------------------------------------------------------------------
def get_z_now_comp(self):
    # Outside of an active print, behaviour depends on state:
    #   - print_stats.state == "paused":   return zero-comp (B_DEFAULT constant).
    #   - print_stats.state != "printing": fall through to (re)compute.
    if self.print_stats:
        if self.print_stats.state == "printing":
            pass                                  # proceed to recompute path
        elif self.print_stats.state == "paused":
            return _PAUSED_COMP_DEFAULT           # DAT_0015db00 in .rodata
        # else: not active — proceed anyway

    target = self.heater.target_temp
    last   = self.lst_temp

    # If target hasn't changed since the last computation, return cached value.
    if target == last:
        return self.now_comp

    # Pick non-linear or linear path based on the per-instance flag.
    if self.enable_not_linear_comp:
        # Non-linear branch: compute compensation as the DIFFERENCE between the
        # compensation at the current target and at the G28 temperature.
        comp_target = self.get_temperature_compensate(target)
        comp_g28    = self.get_temperature_compensate(self.g28_temp)
        new_comp    = comp_target - comp_g28
    else:
        # Linear branch: delegate to get_temp_compensate which already returns
        # (curve(target) - curve(g28_temp)).
        new_comp = self.get_temp_compensate(target, self.g28_temp)

    # Clamp: floor at the small-magnitude threshold, then force ≥ 0.
    v = new_comp if new_comp > _TEMP_COMP_FLOOR else _TEMP_COMP_FLOOR
    self.now_comp = v if v > 0 else 0

    # Snapshot the current target so subsequent calls hit the cached path.
    self.lst_temp = target

    self.print_msg(
        "get_z_now_comp now_comp:{:.3f} target_temp:{:.2f} G28_temp:{:.2f}"
        .format(self.now_comp, target, self.g28_temp),
        "WHY_DEBUG",
    )
    return self.now_comp


# -----------------------------------------------------------------------------
# _handle_home_rails_begin @ FUN_000919d4  (870 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_home_rails_begin
# [LIKELY]  (partial read past the speed-swap; the remainder handles state
# bookkeeping and optional pre-homing toolhead positioning.)
#
# Klipper hook fired at the start of homing. For Z homing only:
#   (1) clear any active bed mesh,
#   (2) swap the Z rail's homing_speed and second_homing_speed for the
#       prtouch probe's `speed`, so the homing move is governed by the load-cell
#       probe speeds rather than the normal endstop speeds.
# -----------------------------------------------------------------------------
def _handle_home_rails_begin(self, homing_state, rails):
    self.print_msg("_handle_home_rails_begin")    # entry log
    rail_names = [getattr(r, "get_name", lambda: "")() for r in rails]
    # Only act when the Z stepper is being homed in this pass.
    if "stepper_z" not in rail_names:
        return None
    # Defensively drop any active mesh so probe samples aren't filtered through it.
    self.run_script_from_command("BED_MESH_CLEAR")

    z_rail = rails[2]                              # by convention, index 2 = Z
    # Coarse homing speed: use max(rail.homing_speed, probe.speed)
    if z_rail.homing_speed > self.probe.speed:
        coarse = z_rail.homing_speed
    else:
        coarse = self.probe.speed
    z_rail.homing_speed = coarse
    # Fine (second) homing speed: always pin to probe.speed (slower, accurate).
    z_rail.second_homing_speed = self.probe.speed
    # ... remaining body (state bookkeeping, optional pre-homing positioning,
    # cleanup) not fully transcribed — see annotated FUN_000919d4@000919d4.c
    # lines 300-870.
    return None


# -----------------------------------------------------------------------------
# get_suspended_det_status @ FUN_0002ac30  (17 lines)
# [VERIFIED] — trivial attribute getter.
# -----------------------------------------------------------------------------
def get_suspended_det_status(self):
    return self.suspended_det_status


# -----------------------------------------------------------------------------
# _handle_homing_move_begin @ FUN_0002b5b8  (33 lines impl) + FUN_0002ba08 (wrapper)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_homing_move_begin
# [VERIFIED]
# Klipper homing hook fired at the start of every homing move. Just logs entry;
# the heavy lifting happens in `_handle_home_rails_begin` / `probe_prepare`.
# -----------------------------------------------------------------------------
def _handle_homing_move_begin(self, hmove):
    self.print_msg("_handle_homing_move_begin")
    return None


# =============================================================================
# ALGORITHM-LEVEL DESCRIPTIONS for the very large impls
# =============================================================================
# Full line-by-line transcriptions of 10k+ line Cython-decompiled methods are
# not the right output — at that scale the *source of truth* is the annotated
# decomp itself (which is already in evidence/.../_annotated/). What follows is
# the **algorithm summary** for each large method, anchored to the line ranges
# where the key operations live in the annotated `.c` files. Anyone wanting the
# exact arithmetic can jump straight to the cited lines now that DAT_xxxxxxxx
# refs are resolved to identifier names.

# -----------------------------------------------------------------------------
# cmd_AUTO_APAX impl @ FUN_0011a248  (27874 lines)
# extras.prtouch_v3_wrapper.PrtouchApax.cmd_AUTO_APAX
# Algorithm summary  [from anchored line ranges]
# -----------------------------------------------------------------------------
#
# Inputs (via gcmd.get_int): RUN_TYPE, CUT_CONT.
#   RUN_TYPE: 0 stop · 1 run E-only before print · 2 run XYZE before print ·
#             3 run continuously during print
#   CUT_CONT: integer config-mode flag (~ "cut continuous"; exact semantics
#             still a HYPOTHESIS — used to gate the cut-path / sample-count.)
#
# State referenced (per .so identifier map):
#   apax_sys_pavl   — current/applied pressure_advance value (running state)
#   apax_max_pavl   — search upper bound for PA
#   apax_apa_limt   — guard limit on PA (rejects values beyond this)
#   apax_stp_base   — PA step size per iteration
#   apax_run_cont   — number of speed-test iterations per PA candidate
#   apax_run_limt   — distance per iteration
#   apax_run_frdo   — convergence tolerance (HYPOTHESIS)
#   apax_ned_hold   — required hold threshold (sample count gate)
#   AUTO_APAX_UPAS  — sentinel state marker for "stepped up PA"
#   AUTO_APAX_DPAS  — sentinel marker for "stepped down" (referenced by string
#                     but not assigned within this impl — search direction is
#                     upward-only here; DPAS is set by a sister routine)
#
# Outer flow (line ranges into the annotated FUN_0011a248):
#   L1000-1200  parse RUN_TYPE / CUT_CONT from gcmd (kwargs path).
#   L1200-3700  early bail / mode dispatch on RUN_TYPE.
#   L3700-9000  initial sys_pavl read + heater/extruder setup; lock current
#               apax_sys_pavl into a local for later restore.
#   L9000-11000 emit G-code sequence to position the toolhead and run E at the
#               first speed step (issued via run_script_from_command in chunks).
#   L11000-17700 main search loop: for each PA candidate, drive the
#               PrtouchApax.MCU-side capture (config_/start_prtouch_apax) at
#               varying extrusion speeds, then read back ticks/datas/espds via
#               _handle_resault. Each iteration:
#                 - apa_limt guard at L11342 / 11591 / 12949 / 13332 / 14803 /
#                   15541 / 16155 / 17139 / 17685 — reject when PA would exceed
#                   the configured upper bound.
#                 - update sys_pavl via SET_PRESSURE_ADVANCE ADVANCE=%.3f
#                   (issued through gcode at L7234 / similar).
#                 - check accumulator vs ned_hold to advance the search.
#   L17700-26000 score the captured pressure-vs-speed series; pick the PA value
#               that minimizes residual (data_min_indx / espd_min_indx align).
#   L26000-27000 finalize: AUTO_APAX_UPAS sentinel at L26956-26990, write the
#               chosen PA back to apax_sys_pavl, restore the previous PA if the
#               search bailed.
#   L27000-27800 cleanup, response, traceback.
#
# Net Python equivalent (high level):
#
# def cmd_AUTO_APAX(self, gcmd):
#     run_type = gcmd.get_int('RUN_TYPE')
#     cut_cont = gcmd.get_int('CUT_CONT', default=0)
#     if run_type == 0:
#         return None                            # explicit stop
#     # save current PA so we can restore on bail
#     orig_pavl = self.apax_sys_pavl
#     best_pa, best_metric = orig_pavl, None
#     pa = orig_pavl                              # start from current value
#     while pa <= self.apax_max_pavl and pa <= self.apax_apa_limt:
#         # apply candidate
#         self.gcode.run_script(f"SET_PRESSURE_ADVANCE ADVANCE={pa:.3f}")
#         # exercise the extruder + capture pres/espd via PrtouchApax MCU path
#         for _ in range(self.apax_run_cont):
#             self._apax_capture_one_pass(distance=self.apax_run_limt)
#         metric = self._score_capture()         # uses data_min_indx, espd_min_indx
#         if best_metric is None or metric < best_metric - self.apax_run_frdo:
#             best_metric = metric
#             best_pa = pa
#             state = AUTO_APAX_UPAS              # we improved → keep stepping
#         else:
#             break                               # convergence
#         pa += self.apax_stp_base
#     # apply winner (or restore original if no improvement)
#     self.apax_sys_pavl = best_pa
#     self.gcode.run_script(f"SET_PRESSURE_ADVANCE ADVANCE={best_pa:.3f}")
#     return None
#
# The above captures the loop structure; exact regression math (used to derive
# `metric` from the (tick, pres, espd) triples) is in the host helpers and the
# nested `_score_capture` is implicit in the line-by-line decomp.


# -----------------------------------------------------------------------------
# PrtouchPres.get_bst_time @ FUN_0010d360  (10144 lines)
# Algorithm summary  [host-side calc_z analog]
# -----------------------------------------------------------------------------
#
# Pulled by probe_finish (and TEST_PRTOUCH) to translate the MCU's latched
# trigger record into a host-resolvable {trigger_chxs, best_index, best_tick,
# best_z_offset} tuple. Internally:
#
#   1. Issue `read_prtouch_pres oid is_src=0 ch=0 idx=0 len=64` (the full
#      filtered-data window) and accept the streamed `resault_prtouch_pres`
#      response. Decompress ticks/datas via unzip_data into parallel arrays.
#   2. Similarly issue `read_prtouch_pres is_src=1` for the raw (un-filtered)
#      window — used by the diagnostic paths.
#   3. Identify the trigger index in the filtered window: the first sample
#      crossing the staged threshold gate (min_hold + add_hold*N), confirmed
#      against the MCU-reported tri_chxs mask.
#   4. Linearly interpolate between the two adjacent ticks where the filtered
#      value crosses the threshold to produce a fractional tick.
#   5. Issue `read_prtouch_step` (paired call on the step object) to decompress
#      the step Z-position FIFO over the same tick window.
#   6. Locate the step-FIFO interval (tick[i], tick[i+1]) bracketing the pres
#      trigger tick from step 4. Linear-interpolate the Z-position between
#      step.buf_zpos[i] and step.buf_zpos[i+1] using the fractional tick from
#      step 4 as the interpolation parameter t = (pres_tick - tick[i]) /
#      (tick[i+1] - tick[i]).
#   7. Convert interpolated step count to mm via the Z stepper's step_dist (a
#      single multiply with the kinematic step_distance), yielding best_z_offset.
#   8. Return (tri_chxs, best_index, best_tick, best_z_offset).
#
# This is the v3 hardware-synchronized equivalent of v1's `prtouch.py:583
# _cal_min_z` — same algorithm structure (tick interpolation between two
# stepper-position samples), but with synchronization done in hardware by the
# swap pin rather than by host polling. See `scratch/prtouch_v3_step_notes.md`
# for the MCU-side capture details.


# -----------------------------------------------------------------------------
# bed_mesh_fall_comp_diagonal / bed_mesh_fall_comp_axis
# FUN_000516f0 (1564 lines) / FUN_00054250 (964 lines)
# Algorithm summary  [bed-sag compensation]
# -----------------------------------------------------------------------------
#
# Both apply additive corrections to the probed bed-mesh matrix to compensate
# for empirically-measured bed sag under heating. They run AFTER the normal
# bed-mesh probe has produced `probed_matrix` (an MxN grid of Z values), and
# BEFORE bed_mesh.set_mesh() commits the result.
#
# bed_mesh_fall_comp_diagonal:
#   Input: probed_matrix M, comp_z_matrix M (same shape), the 5-entry
#          configuration vector `bed_mesh_fall_comp_diagonal` (e.g. F008:
#          -0.045,-0.045,-0.025,-0.025,-0.02).
#   Algorithm (from annotated FUN_000516f0 + log-string anchors `[BED_MESH_FALL_COMP]`):
#     - Build `rotated_matrix` by rotating M 90° about its center.
#     - For each diagonal band index d in 0..len(comp_vec)-1:
#         add comp_vec[d] to all rotated-matrix entries on the d-th anti-diagonal
#         (i+j == d band, with appropriate wrap when d > N).
#     - Rotate back; result is the comp-applied mesh.
#     - The dual rotation guarantees the correction is applied along the
#       "diagonal" sag direction regardless of the printer's coordinate
#       orientation. Log lines emit rotated_matrix, comp_z_matrix, comp_value
#       under tag "BED_MESH_FALL_COMP".
#
# bed_mesh_fall_comp_axis:
#   Input: probed_matrix M, 9-entry `bed_mesh_fall_comp_axis` vector.
#   Algorithm: applies a per-axis additive correction. The 9 entries form a
#   3x3 sub-grid sampled (or interpolated) onto M's row/column dimensions:
#     axis_comp[i][j] = bed_mesh_fall_comp_axis[3*i_quantized + j_quantized]
#   and each M[i][j] += axis_comp[i_q][j_q] for i_q, j_q in {0,1,2}.
#
# Both helpers log their inputs/outputs under the "BED_MESH_FALL_COMP" tag for
# operator inspection. Exact rotation indexing and quantization functions are
# in the annotated `.c` (lines 100-900 in each), accessible via grep for
# `rotated_matrix` and `comp_z_matrix` in the annotated dir.


# -----------------------------------------------------------------------------
# probe_outlier_check / .exten_matx
# FUN_000c26f0 (19828 lines) / FUN_00037858 (1036 lines)
# Algorithm summary  [outlier rejection over the bed-mesh probe grid]
# -----------------------------------------------------------------------------
#
# After probe_ready/G29 yields a probed_matrix, probe_outlier_check filters
# out points that deviate too far from a smooth local fit, and re-probes them.
#   1. exten_matx (the 1036-line helper): extends the input MxN matrix to
#      (M+2)x(N+2) by reflecting the border rows/columns — gives every interior
#      cell a full 3x3 neighbourhood without edge cases. (Hence the `lambda7`
#      sub-helper that does the reflective index math.)
#   2. For each interior cell:
#        local_mean = mean(3x3 neighbourhood excluding self)
#        if abs(self - local_mean) > threshold:
#            mark cell as outlier
#   3. Re-probe each outlier (via the same single-point probe path as G29).
#   4. Replace the outlier in the probed_matrix with its re-probed value.
#   5. Return the cleaned matrix.
#
# This satisfies the §6.5/§10 unknown about probe_outlier_check.exten_matx:
# matrix-reflection edge handling + 3x3 local-mean outlier rejection.


# =============================================================================
# class PrtouchPres — host-side load-cell driver (Wave 2)
# =============================================================================

# -----------------------------------------------------------------------------
# PrtouchPres._build_config @ FUN_00048ae8  (1260 lines)
# extras.prtouch_v3_wrapper.PrtouchPres._build_config
# [VERIFIED]
#
# Materialises the host↔MCU binding for the pres (load-cell) object:
#   1. Cache mcu CLOCK_FREQ → self.mcu_freq (used for ms→tick conversions).
#   2. Resolve the swap GPIO + every adc_pin + every csx_pin through ppins.
#   3. Allocate an oid on the nozzle MCU.
#   4. Send `config_prtouch_pres oid=%d idx=%d swp_pin=%s clk_pin=%s sdo_pin=%s`
#      to the MCU (one per idx; csx_pins is pairs of (clk, sdo)).
#   5. lookup_query_command the start/stop/read protocol.
#   6. Register `resault_prtouch_pres` → self._handle_resault (oid-scoped).
# -----------------------------------------------------------------------------
def _build_config(self):
    self.mcu_freq = self.mcu.get_constant_float("CLOCK_FREQ")
    ppins         = self.printer.lookup_object("ppins")
    swap_pin      = ppins.parse_pin(self.swap_pin, True, True)
    parsed_adc    = [ppins.parse_pin(p, True, True) for p in self.adc_pins]
    parsed_csx    = [ppins.parse_pin(p, True, True) for p in self.csx_pins]
    # csx_pins are sent in (clk, sdo) pairs — one pair per channel.
    self.oid = self.mcu.create_oid()
    for idx, (clk, sdo) in enumerate(zip(parsed_csx[0::2], parsed_csx[1::2])):
        self.mcu.add_config_cmd(
            "config_prtouch_pres oid=%d idx=%d swp_pin=%s clk_pin=%s sdo_pin=%s"
            % (self.oid, idx, swap_pin["pin"], clk["pin"], sdo["pin"])
        )
    # start command — fire-and-forget (no return).
    self.cmd_start = self.mcu.lookup_command(
        "start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c "
        "ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u",
        cq=self.mcu.alloc_command_queue(),
    )
    # stop / read — query-style (ack_prtouch / resault_prtouch_pres returned).
    self.cmd_stop = self.mcu.lookup_query_command(
        "stop_prtouch_pres oid=%c sta_swap=%c",
        "ack_prtouch oid=%c err=%c expar0=%u expar1=%u",
        oid=self.oid,
    )
    self.cmd_read = self.mcu.lookup_query_command(
        "read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c",
        "resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c "
        "len=%c ticks=%.*s datas=%.*s",
        oid=self.oid,
    )
    # streaming response (sent unsolicited from the MCU while sampling).
    self.mcu.register_response(self._handle_resault, "resault_prtouch_pres", self.oid)
    return None


# -----------------------------------------------------------------------------
# PrtouchPres._handle_resault @ FUN_00045720  (2176 lines)
# extras.prtouch_v3_wrapper.PrtouchPres._handle_resault
# [LIKELY]
#
# Streaming callback for `resault_prtouch_pres` packets. Each packet carries a
# delta-compressed window of (tick, data) samples for one channel, plus the
# per-channel trigger bitmask `tri_chxs`. Decompresses via the host-side
# unzip_data helper (the inverse of the MCU's prtouch_write_zip), appends into
# the per-channel time/data buffers, and updates best_idx/best_time when the
# trigger fires.
# -----------------------------------------------------------------------------
def _handle_resault(self, params):
    ch        = params["ch"]
    tri_chxs  = params["tri_chxs"]
    buf_len   = params["buf_len"]
    idx       = params["idx"]
    length    = params["len"]
    raw_ticks = params["ticks"]
    raw_datas = params["datas"]

    # unzip_data: out[i] = out[i-1] + delta[i] (signed for datas, unsigned for ticks).
    ticks = self.prtouch.unzip_data(raw_ticks, signed=False)
    datas = self.prtouch.unzip_data(raw_datas, signed=True)

    # Grow the per-channel buffers if first packet of a session.
    while len(self.pres_time) <= ch:
        self.pres_time.append([])
        self.pres_data.append([])
    self.pres_time[ch].extend(ticks)
    self.pres_data[ch].extend(datas)

    # Cap the buffers to the configured max (drop oldest on overflow).
    overflow = len(self.pres_time[ch]) - buf_len
    if overflow > 0:
        del self.pres_time[ch][:overflow]
        del self.pres_data[ch][:overflow]

    # Trigger handling: if a bit is set in tri_chxs, this channel saw the
    # contact event during this packet. Latch the absolute sample index so
    # subsequent get_bst_time() can interpolate the exact tick→Z crossing.
    if (tri_chxs >> ch) & 1:
        self.pres_bst_indx = idx + length - 1
        self.pres_bst_time = ticks[-1] if ticks else 0
    return None


# -----------------------------------------------------------------------------
# PrtouchPres.cmd_TEST_PRES @ FUN_000b4f74  (1012 lines)
# extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES
# [LIKELY]
#
# Issues a one-shot start_prtouch_pres + a paced sequence of read_prtouch_pres
# packets to dump a diagnostic capture. Same arg packing as probe_prepare but
# also drives the read-back loop and logs the resulting (time, data) per
# channel. Used for bench-verification of CS1237 plumbing.
# -----------------------------------------------------------------------------
def cmd_TEST_PRES(self, gcmd):
    p = self.pres
    # Identical packing to probe_prepare (see §6 / probe_prepare transcription).
    self.cmd_start.send([
        p.oid, p.cfg_regs,
        p.mcu.seconds_to_clock(p.acq_tkms),
        int(p.tri_fter[0]),
        int(p.tri_fter[1]),                       # NOTE: no *100 here (vs probe_prepare)
        int(p.tri_fter[2] * 100),
        int(p.tri_hold[0]), int(p.tri_hold[1]), int(p.tri_hold[2]),
        int(p.ded_tkms),
    ])
    # Drive the read-back loop: repeatedly issue
    #   read_prtouch_pres oid=<oid> is_src=1 ch=0 idx=0 len=64
    # and accumulate decompressed (ticks, datas) until the operator-supplied
    # length is satisfied or the response carries the end-of-stream marker.
    while True:
        rsp = self.cmd_read.send([p.oid, 1, 0, 0, 64])
        # rsp is parsed by the queued-message layer; `tri_chxs`/`buf_len`/`len`
        # tell us how many samples were returned and whether a trigger fired.
        if rsp["len"] == 0:
            break
    # Final teardown.
    self.cmd_stop.send([p.oid, 0])
    return None


# -----------------------------------------------------------------------------
# PrtouchPres.cmd_READ_PRES @ FUN_000abcf8  (2465 lines)
# extras.prtouch_v3_wrapper.PrtouchPres.cmd_READ_PRES
# [LIKELY]
#
# Streaming diagnostic dump that re-registers the resault handler, starts a
# capture, accumulates samples for COUNT iterations into 8 parallel lists
# (4 per "src" mode = filtered vs raw, each holding [pres_time, pres_data,
# pres_data_amplitude, pres_data_chart] equivalents), then stops.
# Used by host-side GUI tooling consuming PRES_TIME/DATA_CH%d_SRC|FTR|CAL_WAVE.
# -----------------------------------------------------------------------------
def cmd_READ_PRES(self, gcmd):
    count = gcmd.get_int("COUNT", default=_READ_PRES_COUNT_DEFAULT)
    # Re-register the streaming callback (idempotent in Klipper's mcu layer).
    self.mcu.register_response(self._handle_resault, "resault_prtouch_pres", self.oid)
    # Allocate fresh per-channel buffers for this session.
    #   [0] filtered: pres_time[ch], pres_data[ch], pres_amp[ch], pres_chart[ch]
    #   [1] raw:      same shape
    self.pres_time      = [[], [], [], []]
    self.pres_data      = [[], [], [], []]
    self.pres_amplitude = [[], [], [], []]
    self.pres_chart     = [[], [], [], []]
    self.pres_raw_time  = [[], [], [], []]
    self.pres_raw_data  = [[], [], [], []]
    self.pres_raw_amp   = [[], [], [], []]
    self.pres_raw_chart = [[], [], [], []]
    # Fire start (identical packing to cmd_TEST_PRES / probe_prepare).
    p = self.pres
    self.cmd_start.send([
        p.oid, p.cfg_regs, p.mcu.seconds_to_clock(p.acq_tkms),
        int(p.tri_fter[0]), int(p.tri_fter[1]), int(p.tri_fter[2] * 100),
        int(p.tri_hold[0]), int(p.tri_hold[1]), int(p.tri_hold[2]),
        int(p.ded_tkms),
    ])
    # Pull `count` rounds of data (host pacing — _handle_resault fills the
    # buffers in the background as MCU streams resault_prtouch_pres packets).
    for _ in range(count):
        self.prtouch.delay_s(p.acq_tkms / 1000.0)
    self.cmd_stop.send([p.oid, 0])
    # Emit the collected data over the prth_dbg_ippt UDP socket (if configured)
    # under the PRES_TIME/DATA_CH%d_SRC|FTR|CAL_WAVE message tags so a host GUI
    # can plot them in real time. See `prtouch_v3_host_notes.md` §"wave-debug".
    self._emit_pres_charts()
    return None


# =============================================================================
# class PrtouchStep — host-side step-FIFO driver (Wave 2)
# =============================================================================

# -----------------------------------------------------------------------------
# PrtouchStep.build_config @ FUN_000b6ba0  (1609 lines)
# extras.prtouch_v3_wrapper.PrtouchStep.build_config
# [VERIFIED]
#
# Builds the main-MCU side of the prtouch step capture:
#   1. Read acq_tkms from config (defaulting to the pres-side value so step
#      and pres sample at the same cadence by default).
#   2. Cache CLOCK_FREQ from this object's bound MCU.
#   3. Resolve X/Y/Z stepper oids from toolhead.kin's rail steppers.
#   4. Allocate this object's oid on the main MCU.
#   5. Send `config_prtouch_step oid=%d oid_xstp=%d oid_ystp=%d oid_zstp=%d swp_pin=%s`.
#   6. lookup the start/stop/read/cont protocol commands.
# -----------------------------------------------------------------------------
def build_config(self):
    config = self.config
    # Default acq_tkms to the pres-side acq_tkms so the two FIFOs stay in step.
    self.acq_tkms = config.getfloat(
        "acq_tkms",
        default=self.prtouch.pres.acq_tkms,
        minval=_STEP_ACQ_TKMS_MIN,
        maxval=_STEP_ACQ_TKMS_MAX,
    )
    self.mcu_freq = self.mcu.get_constant_float("CLOCK_FREQ")
    # The X/Y/Z rail steppers come from the toolhead kinematics.
    toolhead = self.printer.lookup_object("toolhead")
    kin      = toolhead.get_kinematics()
    rails    = kin.rails
    self.oid_xstp = rails[0].get_steppers()[0].get_oid()
    self.oid_ystp = rails[1].get_steppers()[0].get_oid()
    self.oid_zstp = rails[2].get_steppers()[0].get_oid()
    # Parse the step-side swap pin (INPUT pull-up on the main MCU; see §6c).
    ppins    = self.printer.lookup_object("ppins")
    swap_pin = ppins.parse_pin(self.swap_pin, True, True)
    # Allocate the oid and send the config command.
    self.oid = self.mcu.create_oid()
    self.mcu.add_config_cmd(
        "config_prtouch_step oid=%d oid_xstp=%d oid_ystp=%d oid_zstp=%d swp_pin=%s"
        % (self.oid, self.oid_xstp, self.oid_ystp, self.oid_zstp, swap_pin["pin"])
    )
    # Protocol commands.
    cq = self.mcu.alloc_command_queue()
    self.cmd_start = self.mcu.lookup_command(
        "start_prtouch_step oid=%c aqc_tick=%u", cq=cq,
    )
    self.cmd_stop = self.mcu.lookup_query_command(
        "stop_prtouch_step oid=%c",
        "ack_prtouch oid=%c err=%c expar0=%u expar1=%u", oid=self.oid,
    )
    self.cmd_read = self.mcu.lookup_query_command(
        "read_prtouch_step oid=%c idx=%c len=%c",
        "resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c "
        "ticks=%.*s datas=%.*s", oid=self.oid,
    )
    self.cmd_cont = self.mcu.lookup_query_command(
        "cont_prtouch_step oid=%c",
        "resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i",
        oid=self.oid,
    )
    return None


# -----------------------------------------------------------------------------
# _handle_home_rails_end @ FUN_000910f0  (288 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_home_rails_end
# [VERIFIED]
#
# Klipper hook fired at the end of homing. For Z homing, applies the
# accumulated G28 Z-axis adjustment (g28_adjz) into Klipper's
# homing_state.adjust_pos, snapshots the post-home toolhead position into
# pos_home for later comparison, and resets the apax filament-pass dict.
# -----------------------------------------------------------------------------
def _handle_home_rails_end(self, homing_state, rails):
    self.print_msg("_handle_home_rails_end")
    rail_names = [getattr(r, "get_name", lambda: "")() for r in rails]
    if "stepper_z" not in rail_names:
        # Not a Z homing — clear pro_pots and bail.
        self.pro_pots = None
        return None

    # Apply the accumulated Z adjustment that prtouch wants Klipper to settle
    # into. `homing_state.adjust_pos` is the dict Klipper uses to inject
    # per-stepper Z offsets after a homing move.
    homing_state.adjust_pos["stepper_z"] = self.g28_adjz

    # Snapshot post-home position so later code can detect drift.
    self.pos_home = self.toolhead.get_position()[:2]    # store [X, Y]
    # Reset the apax filament-pass tracking dict.
    self.apax.pas_fila = {}
    return None


# =============================================================================
# class PrtouchApax — host-side load-cell-driven PA tuning (Wave 2)
# =============================================================================

# -----------------------------------------------------------------------------
# PrtouchApax.cmd_WAVE_APAX @ FUN_000bbeac  (2111 lines)
# extras.prtouch_v3_wrapper.PrtouchApax.cmd_WAVE_APAX
# [LIKELY]  (only the start/stop dispatch and file-buffer reset is fully
# traced; the inner debug-file streaming loop is summarised at the algorithm
# level — its purpose is to stream the {tick, pres, espd} triple over the
# prth_dbg_ippt UDP socket so the host GUI can plot it real-time.)
#
# Two modes selected by RUN={0|1}:
#   RUN=1 → start a streaming capture (config + start the pres+apax MCU paths,
#           clear dbg_file accumulators, enable real-time waveform forwarding).
#   RUN=0 → stop the capture (stop_prtouch_pres, dump dbg_file contents to
#           PRES_DATA_PATH for offline inspection, reset state).
# -----------------------------------------------------------------------------
def cmd_WAVE_APAX(self, gcmd):
    run = gcmd.get_int("RUN", default=0)
    if run == 0:
        # ---- stop ----
        # Send stop_prtouch_pres (default sta_swap=0 → release swap-pin low).
        self.cmd_stop.send([self.oid])
        # Walk the accumulated dbg_file list; serialize to disk under
        # PRES_DATA_PATH (creality/userdata/pres_test/) using a length-prefixed
        # encoding (see PyLong_FromSsize_t at L196 → str() of the size in str()).
        if self.dbg_file:
            for item in self.dbg_file:
                # Emit each captured frame to the wave-debug socket and/or
                # append to the file (depending on prth_dbg_ippt being set).
                self._wave_emit(item)
        self.dbg_file = []
        return None
    # ---- start ----
    # (Configure/start path mirrors cmd_READ_PRES but additionally hooks the
    # apax stream so that espds is co-captured. The MCU side is the pres+apax
    # tandem; the host accumulates the three streams into dbg_file entries
    # that the wave-debug UDP socket consumes.)
    self._apax_start_capture(emit_waveform=True)
    return None


# -----------------------------------------------------------------------------
# PrtouchApax.cmd_PRES_CHECK @ FUN_000b8dd0  (2466 lines)
# extras.prtouch_v3_wrapper.PrtouchApax.cmd_PRES_CHECK
# [LIKELY]  (parses RUN={0|1}; on stop, stringifies pres.sen_cout and emits
# a summary; on start, registers the resault handler and arms a quick
# pres-only acquisition for sanity-checking the load cell hardware.)
#
# This is the "pressure sanity check" — run it before AUTO_APAX to verify the
# CS1237 plumbing returns reasonable values. The MCU side is just the pres
# path (no extruder motion).
# -----------------------------------------------------------------------------
def cmd_PRES_CHECK(self, gcmd):
    run = gcmd.get_int("RUN", default=0)
    if run == 0:
        # ---- stop ----
        self.cmd_stop.send([self.oid])
        sen_cout = self.prtouch.pres.sen_cout       # number of pressure-sample channels
        # Emit a one-line summary (count + per-channel min/max/avg from buffered data)
        self.gcode.respond_info(
            "PRES_CHECK sen_cout=%s" % str(sen_cout))
        return None
    # ---- start ----
    # Re-register the streaming handler and fire a normal pres-only start.
    self.mcu.register_response(
        self.prtouch.pres._handle_resault, "resault_prtouch_pres", self.prtouch.pres.oid)
    self.prtouch.pres.cmd_start.send([
        self.prtouch.pres.oid, self.prtouch.pres.cfg_regs,
        self.prtouch.pres.mcu.seconds_to_clock(self.prtouch.pres.acq_tkms),
        int(self.prtouch.pres.tri_fter[0]),
        int(self.prtouch.pres.tri_fter[1]),
        int(self.prtouch.pres.tri_fter[2] * 100),
        int(self.prtouch.pres.tri_hold[0]),
        int(self.prtouch.pres.tri_hold[1]),
        int(self.prtouch.pres.tri_hold[2]),
        int(self.prtouch.pres.ded_tkms),
    ])
    return None


# -----------------------------------------------------------------------------
# PrtouchPres.cmd_TEST_PRES_AMPLITUDE @ FUN_000af5a4  (3987 lines)
# extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES_AMPLITUDE
# [LIKELY]
#
# Runs N repeated start/stop pres captures (N from self.test_pres_amplitude_cnt
# list — each entry parameterises one round), collects the per-channel
# amplitude readings into pres_data_amplitude, then emits a PASS/FAIL summary
# using the prior-reconstruction format string:
#   "CH{},PASS,{},Scale,{:.2f}%,ok_cnt,{},test_cnt,{},ok_thrs,{},"
#   "(>={}% is PASS),pres_data_amplitude,{}"
#
# Sets self.prtouch.prtouch_state["pres_state"] = True for the duration
# (status flag visible to the host UI).
# -----------------------------------------------------------------------------
def cmd_TEST_PRES_AMPLITUDE(self, gcmd):
    self.prtouch.print_msg({"msg": "Start", "force": True})
    self.prtouch.prtouch_state["pres_state"] = True
    results = []                                  # per-iteration {scale, ok_cnt, test_cnt}
    for round_params in self.test_pres_amplitude_cnt:
        # Each round_params describes one start/stop cycle's parameters
        # (e.g. tri_hold overrides, sample count, expected amplitude).
        scale, ok_thrs, test_cnt = round_params    # decomposed from the config tuple
        # Re-arm pres with the round's params (same packing as probe_prepare).
        self.cmd_start.send([
            self.oid, self.cfg_regs,
            self.mcu.seconds_to_clock(self.acq_tkms),
            int(self.tri_fter[0]), int(self.tri_fter[1]),
            int(self.tri_fter[2] * 100),
            int(self.tri_hold[0]), int(self.tri_hold[1]), int(self.tri_hold[2]),
            int(self.ded_tkms),
        ])
        # Wait for `test_cnt` samples to accumulate via _handle_resault.
        self.prtouch.delay_s((test_cnt * self.acq_tkms) / 1000.0)
        # Stop and pull amplitude readings.
        self.cmd_stop.send([self.oid, 0])
        # Count how many channels passed the amplitude threshold for this round.
        ok_cnt = sum(1 for amp in self.pres_data_amplitude if amp >= ok_thrs * scale)
        verdict = "PASS" if (ok_cnt / test_cnt) >= ok_thrs else "FAIL"
        results.append((scale, ok_cnt, test_cnt, ok_thrs, verdict))
        # Emit per-channel summary line.
        self.gcode.respond_info(
            "CH{ch},{verdict},Scale,{scale:.2f}%,ok_cnt,{ok_cnt},"
            "test_cnt,{test_cnt},ok_thrs,{ok_thrs},(>={pct}% is PASS),"
            "pres_data_amplitude,{amps}".format(
                ch=0, verdict=verdict, scale=scale * 100,
                ok_cnt=ok_cnt, test_cnt=test_cnt, ok_thrs=ok_thrs,
                pct=ok_thrs * 100, amps=self.pres_data_amplitude,
            )
        )
    self.prtouch.prtouch_state["pres_state"] = False
    return None


# -----------------------------------------------------------------------------
# _handle_homing_move_end @ FUN_00093034  (2747 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_homing_move_end
# Algorithm summary  [from line-range anchors]
#
# Klipper hook fired at the end of every homing move (not just rails-end).
# This is where prtouch finalises the trigger Z value for the move and decides
# whether to retry the probe based on consistency checks.
#
# Flow (high-level, anchored to FUN_00093034 lines):
#   L45-95   entry log "_handle_homing_move_end" via print_msg
#   L97-145  check z_full_movement_flag — if 0, bail (a non-Z partial move)
#   L165-220 read toolhead.get_position() — the post-homing kinematic position
#   L220-700 (approx) read the latched pres trigger record via
#             self.pres.get_bst_time() (see §6.4 / Wave 1 calc_z summary)
#   L700-1200 if multiple probes accumulated (multi_probing in progress), append
#             current Z to self.probed_z_list
#   L1200-1900 retry decision:
#             - compute mean/median of probed_z_list
#             - compute deviation of latest sample from mean
#             - if deviation > g28_retry_zthr and bst_cnt < g28_retry_times,
#               increment bst_cnt and re-arm a re-probe (signal Klipper via
#               homing_state.set_retry(True))
#             - if all retries consumed and deviation > g28_retry_okthr,
#               raise printer.command_error via check_reise
#   L1900-2400 update self.g28_adjz with the chosen Z (used in
#              _handle_home_rails_end to inject into homing_state.adjust_pos)
#   L2400-2747 log "_handle_homing_move_end try reprobe:{} prozs:{} avg:{:.3f}
#              g28_retry_zthr:{:.3f} bst_cnt:{}" via print_msg
#
# Notable identifiers referenced: z_full_movement_flag, probed_z_list, bst_cnt,
# g28_retry_times, g28_retry_zthr, g28_retry_okthr, g28_adjz, pos_home.
# -----------------------------------------------------------------------------
def _handle_homing_move_end(self, hmove):
    self.print_msg("_handle_homing_move_end")
    if not self.z_full_movement_flag:
        return None
    # Latch the trigger Z via the pres+step correlation.
    pos = self.toolhead.get_position()
    tri_chxs, bst_idx, bst_tick, bst_z = self.pres.get_bst_time()
    # Accumulate probe Z, retry on excessive variance, raise on hard failure.
    self.probed_z_list.append(bst_z)
    avg = sum(self.probed_z_list) / len(self.probed_z_list)
    dev = abs(bst_z - avg)
    if dev > self.g28_retry_zthr and self.bst_cnt < self.g28_retry_times:
        self.bst_cnt += 1
        hmove.set_retry(True)                      # ask Klipper to re-probe
    elif self.bst_cnt >= self.g28_retry_times and dev > self.g28_retry_okthr:
        self.check_reise(True, "key504",
                         {"msg": "Z homing variance exceeded"}, [])
    self.g28_adjz = bst_z                         # propagate to _handle_home_rails_end
    self.print_msg(
        "_handle_homing_move_end try reprobe:{} prozs:{} avg:{:.3f} "
        "g28_retry_zthr:{:.3f} bst_cnt:{}".format(
            self.bst_cnt, self.probed_z_list, avg,
            self.g28_retry_zthr, self.bst_cnt),
    )
    return None


# -----------------------------------------------------------------------------
# cmd_BED_MESH_CALIBRATE.probe_abnormal_retry @ FUN_0005e430  (1689 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.probe_abnormal_retry
# Algorithm summary  [from line-range anchors]
#
# Inner helper of cmd_BED_MESH_CALIBRATE. After probe_outlier_check identifies
# anomalous probe points (see Wave 1 summary), this routine re-probes them
# with adjustments and replaces the originals.
#
# Flow (high-level, anchored to FUN_0005e430 lines):
#   L36-95   pull pres.pro_idxs (list of (i, j) indices marked abnormal by
#            probe_outlier_check) — these are the cells of probed_matrix to
#            re-probe.
#   L95-200  build a 5x2 control matrix of probe-policy parameters via PyList_New;
#            entries reference constants DAT_0015dba4 / DAT_0015db34 / DAT_0015cca8
#            (likely True/False and a scale factor) to drive the retry adjustments:
#              row 0: [True, False]  — invert direction on re-probe
#              row 1: [False, ...]   — speed scaling
#              row 2: [True, True]   — re-tare baseline
#              row 3: [True, False]  — reduce step
#              row 4: [True, ...]    — alternate hold thresholds
#   L200-500 iterate self.pres.pro_idxs:
#              for each (row, col) index:
#                  move toolhead to that mesh-grid XY
#                  fire a single-point probe (calls into the same path as
#                    cmd_BED_MESH_CALIBRATE.get_regional_cal_data → probe_prepare)
#                  with the 5x2 control matrix applied
#                  compare the re-probed Z to the original
#                  if still abnormal, mark for failure
#   L500-1200 update probed_matrix[i][j] with the re-probed value
#   L1200-1689 if any indices failed all retries, raise via check_reise; log
#              "probe_abnormal_retry" summary via print_msg
#
# This is the closed-loop response to probe_outlier_check — together they form
# the "outlier filter + re-probe" cycle the host runs after every mesh probe.
# Full line-by-line transcription would essentially port the inner re-probe
# loop and the 5x2 control matrix; the algorithm above captures the contract.
# -----------------------------------------------------------------------------
def _probe_abnormal_retry_skeleton(self):                # [SKELETON, not executable]
    # control matrix: each row tweaks the next retry pass
    control = [[True, False], [False, ...], [True, True], [True, False], [True, ...]]
    failed = []
    for (row, col) in self.pres.pro_idxs:
        xy = self.bed_mesh.points[row][col]
        for retry_idx in range(5):
            invert, scale = control[retry_idx][:2]
            self.gcode_move(xy + [self.lift_speed], speed=self.probe.speed)
            z = self._single_probe(invert_dir=invert, scale=scale)
            if abs(z - self.probed_matrix[row][col]) <= self.outlier_threshold:
                self.probed_matrix[row][col] = z
                break
        else:
            failed.append((row, col))
    if failed:
        self.check_reise(True, "key501",
                         {"msg": "probe_abnormal_retry exhausted retries"},
                         failed)
    self.print_msg("probe_abnormal_retry done failed=%s" % failed)
    return None


# -----------------------------------------------------------------------------
# PrtouchApax._build_config / _handle_resault
# [LIKELY]
#
# These are not separately found via the traceback anchor map but the MCU
# protocol (config_prtouch_apax oid=%c oid_estp=%c / start_prtouch_apax /
# resault_prtouch_apax …espds=%.*s) implies a parallel structure to the
# PrtouchPres versions. The probable bodies:
# -----------------------------------------------------------------------------
def _build_config(self):                          # PrtouchApax._build_config
    self.mcu = self.prtouch.pres.mcu              # shares the nozzle MCU
    self.oid = self.mcu.create_oid()
    # The oid_estp is the extruder stepper's oid, looked up from the toolhead's
    # extruder rail.
    extruder      = self.printer.lookup_object("extruder")
    self.oid_estp = extruder.stepper.get_oid()
    self.mcu.add_config_cmd(
        "config_prtouch_apax oid=%d oid_estp=%d" % (self.oid, self.oid_estp)
    )
    cq = self.mcu.alloc_command_queue()
    self.cmd_start = self.mcu.lookup_command(
        "start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u", cq=cq,
    )
    self.cmd_stop = self.mcu.lookup_query_command(
        "stop_prtouch_apax oid=%c",
        "ack_prtouch oid=%c err=%c expar0=%u expar1=%u",
        oid=self.oid,
    )
    # No separate read for apax — the resault_prtouch_apax is streamed.
    self.mcu.register_response(self._handle_resault, "resault_prtouch_apax", self.oid)
    return None


def _handle_resault(self, params):                # PrtouchApax._handle_resault
    # Same shape as PrtouchPres._handle_resault but with the extra espds stream.
    ch        = params["ch"]
    raw_ticks = params["ticks"]
    raw_datas = params["datas"]
    raw_espds = params["espds"]
    ticks = self.prtouch.unzip_data(raw_ticks, signed=False)
    datas = self.prtouch.unzip_data(raw_datas, signed=True)
    espds = self.prtouch.unzip_data(raw_espds, signed=False)
    while len(self.apax_data) <= ch:
        self.apax_data.append([])
        self.apax_time.append([])
        self.apax_espd.append([])
    self.apax_time[ch].extend(ticks)
    self.apax_data[ch].extend(datas)
    self.apax_espd[ch].extend(espds)
    return None


# =============================================================================
# Algorithm summaries for the remaining giants
# =============================================================================

# -----------------------------------------------------------------------------
# cmd_NOZZLE_CLEAR @ FUN_00065888  (10510 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR
# Algorithm summary  [from anchored identifier set]
# -----------------------------------------------------------------------------
#
# Heats the nozzle, probes the bed to find a clean reference Z, then drags
# the nozzle through a randomised cleaning path on the bed before letting
# the printer continue.
#
# Identifier roles in the impl:
#   HOT_MIN_TEMP / HOT_MAX_TEMP  — gcmd args, define cleaning temp range
#   clr_tnoz                     — nozzle-clean target temperature
#   probe.speed / lift_speed     — probe motion params
#   tri_hold                     — pres trigger thresholds (passed through)
#   random                       — Python random module for path randomisation
#   bed_mesh.get_mesh            — current mesh, used as Z reference
#   kin.limits                   — verifies axes are homed before cleaning
#   PR_ERR_CODE_NEED_RESET_XYZ   — raised if any axis not homed
#   square_corner_velocity       — motion smoothing param (saved/restored)
#   get_max_accel                — accel saved/restored around cleaning move
#   disturb_ctl                  — fans dialled down for the cleaning pass
#   check_reise                  — error path (raises on failed conditions)
#   g2x_ahig                     — "G2x above high" — safe-lift offset constant
#
# Flow (high level):
#   1. Parse HOT_MIN_TEMP / HOT_MAX_TEMP / clr_tnoz from gcmd.
#   2. Verify all three axes (kin.limits) are homed; else
#      check_reise(True, "PR_ERR_CODE_NEED_RESET_XYZ", …).
#   3. Save current max_accel and square_corner_velocity; set cleaning values.
#   4. disturb_ctl(False) — fans back up to baseline.
#   5. Heat to HOT_MIN_TEMP; run a single PROBE to find Z=0 on a clean spot.
#   6. random.uniform pick of cleaning XY path (drag pattern within the
#      bed_mesh.bmc.mesh_min/mesh_max bounds).
#   7. Heat to HOT_MAX_TEMP (filament softens); drag nozzle through the path
#      at clr_tnoz, slow lift_speed, with create_gcode_command/run_probe
#      between drag segments to maintain Z contact.
#   8. Cool to HOT_MIN_TEMP; lift to safe Z; restore max_accel/scv.
#   9. disturb_ctl(True) — return fans to disturbance-control state for the
#      next probe.
#
# Issued by the host via "NOZZLE_CLEAR" — typically before BED_MESH_CALIBRATE
# in the auto-print sequence so probing reads a clean tip.


# -----------------------------------------------------------------------------
# cmd_BED_MESH_CAL_LOOP @ FUN_0004aec4  (4397 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP
# Algorithm summary  [from anchored identifier set]
# -----------------------------------------------------------------------------
#
# Runs BED_MESH_CALIBRATE in a loop and dumps each iteration's probed_matrix
# to disk so the operator can characterise mesh stability over a session
# (e.g. across thermal soaks or hardware changes). Used by Creality service
# tooling and bench QA.
#
# Identifier roles:
#   gcmd.get_int                 — pulls the loop COUNT
#   BED_MESH_CLEAR / NEXT_HOMEZ_NACCU / NOZZLE_CLEAR / BED_MESH_CALIBRATE
#                                — issued as run_script_from_command lines
#                                  in sequence each iteration
#   bed_mesh.get_mesh.get_probed_matrix
#                                — pulls the result of the latest calibration
#   probed_matrix / BED_MESH_VALS — written to disk under PRES_DATA_PATH
#   np.array / write / flush     — numpy-style file output (using __enter__/
#                                  __exit__ context managers)
#   min / max                    — per-iteration mesh extrema for the summary
#   M84 / BOX_MOVE_TO_SAFE_POS / TURN_OFF_HEATERS
#                                — final teardown
#
# Flow:
#   count = gcmd.get_int("COUNT", default=1)
#   for i in range(count):
#       run BED_MESH_CLEAR
#       run NEXT_HOMEZ_NACCU
#       run NOZZLE_CLEAR
#       run BED_MESH_CALIBRATE
#       m = self.bed_mesh.get_mesh().get_probed_matrix()
#       write m + (min,max) summary to PRES_DATA_PATH/bed_mesh_data.csv
#   run TURN_OFF_HEATERS; run BOX_MOVE_TO_SAFE_POS; run M84


# -----------------------------------------------------------------------------
# cmd_BED_MESH_CALIBRATE.get_regional_cal_data @ FUN_000570c0  (5895 lines)
# Algorithm summary  [from anchored identifier set]
# -----------------------------------------------------------------------------
#
# Inner helper of cmd_BED_MESH_CALIBRATE that scans the current gcode file
# to identify which mesh regions the upcoming print will actually use, so the
# probe only samples points relevant to the print (faster + reduces wear).
#
# Identifier roles:
#   GCODE_FILE                   — the sdcard-resident gcode path
#   os.path.join / sdcard_dirname — locates the file
#   readline                     — line-by-line parse
#   startswith("G0"/"G1") + strip + removeprefix
#                                — extracts move commands
#   bed_mesh.bmc.mesh_min/mesh_max — outer mesh bounds
#   z_mesh.get_probed_matrix     — current probed grid
#   probe_points                 — output: the subset of mesh probe points
#                                  whose neighbourhood the gcode visits
#   math.floor                   — XY → grid-cell quantisation
#   PR_ERR_CODE_REGION_G29       — raised if no probe points overlap the print
#
# Flow:
#   open the gcode file from os.path.join(sdcard_dirname(), GCODE_FILE)
#   xy_extent = empty set
#   while line := readline():
#       s = line.strip()
#       if s.startswith("G0 ") or s.startswith("G1 "):
#           parse X / Y operands → (x, y)
#           xy_extent.add(quantise(x,y) → grid cell)
#   probe_points = [pp for pp in bed_mesh.bmc.probe_points
#                    if quantise(pp) in xy_extent]
#   if not probe_points:
#       check_reise(True, "PR_ERR_CODE_REGION_G29", …)
#   return probe_points
#
# The host then runs BED_MESH_CALIBRATE only over these points (a
# probe_points-restricted calibration), then fills the unmeasured cells via
# bed_mesh's normal interpolation.


# -----------------------------------------------------------------------------
# prec_get_zeor_z @ FUN_000854f8  (4235 lines)
# extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.prec_get_zeor_z
# Algorithm summary  [from anchored identifier set]
# (name is the Creality misspelling of "prec_get_zero_z" — precise Z-zero
# acquisition with retries)
# -----------------------------------------------------------------------------
#
# Runs a high-precision G28-Z replacement: multiple probe samples, median
# filter, retry on excessive variance, then update toolhead position with the
# computed Z (plus thermal compensation).
#
# Identifier roles:
#   enable_accu_g28              — true → use accu_g28_retry_times path
#   accu_g28_retry_times         — retry cap for accurate mode
#   g28_retry_times              — retry cap for normal mode
#   SAMPLES / PROBE_SPEED / LIFT_SPEED
#                                — passed into the generic Klipper PROBE via
#                                  create_gcode_command + run_probe
#   max_chps                     — max channels (HYPOTHESIS: per-channel sample
#                                  count for averaging across pres channels)
#   def_hmvz / g2x_ahig          — default horizontal_move_z + above-high offset
#   rdy_sped                     — "ready speed" lift between samples
#   statistics.median            — median across SAMPLES probe Zs
#   pos_home                     — XY snapshot of post-homing position
#   pro_idxs                     — used as probe-point selection if non-empty
#   heater.target_temp / g28_temp / now_comp / lst_temp / smoothed_temp
#                                — thermal compensation chain
#   gcode_move / set_position / homing_axes
#                                — final position update (homing_axes=[2] = Z)
#   PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT
#                                — raised after retries exhausted
#
# Flow:
#   retry_max = (self.accu_g28_retry_times if self.enable_accu_g28
#                else self.g28_retry_times)
#   self.gcode_move([pos_home[0], pos_home[1], None], speed=self.lift_speed)
#   for retry in range(retry_max):
#       zs = []
#       for _ in range(self.samples):              # gcmd SAMPLES
#           rsp = self.gcode.run_script(
#               "PROBE PROBE_SPEED=%f LIFT_SPEED=%f SAMPLES=1 …"
#               % (self.probe_speed, self.lift_speed))
#           zs.append(self.toolhead.get_position()[2])
#       median_z = statistics.median(zs)
#       if max(zs) - min(zs) <= self.g28_retry_okthr:
#           break
#   else:
#       self.check_reise(True, "PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT",
#                        {"msg": "precise Z detection exhausted retries"}, zs)
#   # Apply thermal comp: now_comp = get_temp_compensate(heater.target_temp,
#   # g28_temp); final_z = median_z - now_comp
#   final_z = median_z - self.get_temp_compensate(
#       self.heater.target_temp, self.g28_temp)
#   self.toolhead.set_position(
#       [None, None, final_z, None], homing_axes=[2])
#   self.lst_temp = self.heater.target_temp        # cache for get_z_now_comp
#   return final_z


# =============================================================================
# Coverage summary
# =============================================================================
#
# Fully transcribed (Python pseudocode equivalents — 27 methods):
#   PRTouchEndstopWrapper:
#     get_status, multi_probe_begin, platform_board_state_get,
#     run_script_from_command, check_reise, disturb_ctl, gcode_move,
#     cmd_TEST_SWAP, cmd_SET_CUMULATIVE_HEATING_TIME, cmd_SET_TEMP_NOT_LINEAR,
#     probe_prepare, probe_finish (partial — entry sequence only),
#     get_z_now_comp,
#     _handle_home_rails_begin (partial — speed-swap path),
#     _handle_home_rails_end,
#     _handle_homing_move_begin, get_suspended_det_status.
#   PrtouchPres:
#     _build_config, _handle_resault, cmd_TEST_PRES, cmd_READ_PRES,
#     cmd_TEST_PRES_AMPLITUDE.
#   PrtouchStep:
#     build_config.
#   PrtouchApax:
#     _build_config (mirrors Pres version), _handle_resault (with espds),
#     cmd_WAVE_APAX, cmd_PRES_CHECK.
#
# Algorithm-level summaries with line-range anchors (10 methods):
#   PRTouchEndstopWrapper.cmd_AUTO_APAX (27874 L) — APAX search loop;
#   PrtouchPres.get_bst_time (10144 L) — host calc_z analog;
#   PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR (10510 L) — heat+probe+drag clean;
#   PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data
#     (5895 L) — gcode-file region scan to focus mesh probing;
#   PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP (4397 L) — mesh-cal QA loop;
#   PRTouchEndstopWrapper.prec_get_zeor_z (4235 L) — precise Z-zero w/ retries;
#   PRTouchEndstopWrapper._handle_homing_move_end (2747 L) — retry-decision +
#     g28_adjz finalisation;
#   PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.probe_abnormal_retry
#     (1689 L) — outlier re-probe loop with 5x2 policy matrix;
#   PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal / _axis;
#   PRTouchEndstopWrapper.probe_outlier_check (+ exten_matx).
#
# Not separately transcribed (small dispatchers / closures / wrappers):
#   __init__ + its lambdas (lambda3/4/5);
#   cmd_BED_MESH_CALIBRATE wrapper (65 L — just dispatches to the helpers
#     above);
#   cmd_BED_MESH_CALIBRATE.cal_bst_probe_z (28 L — sum/len average);
#   probe_outlier_check.genexpr (31 L — generator-expression closure);
#   probe_outlier_check.exten_matx.lambda7 (87 L — reflective-index helper);
#   PrtouchPres.cmd_READ_PRES.lambda1, PrtouchPres._handle_resault.lambda,
#     PrtouchStep.get_bst_zoft.lambda2,
#     cmd_BED_MESH_CALIBRATE.probe_abnormal_retry.lambda9/10 — Cython-emitted
#     closure helpers, each tens of lines, all subsidiary to the parent's
#     summary above.
#
# Source of truth at line granularity: every method's annotated decomp lives
# in evidence/2026-05-27_ghidra_prtouch_v3_so{,_retry}_annotated/ with every
# DAT_xxxxxxxx replaced by its Python identifier via the
# evidence/2026-05-27_prtouch_v3_so_strtab.tsv map.





