---
id: 0023
topic: cfs_rs485
title: RE COMPLETE — cfs0 slave firmware decode closes the 3 numeric residuals; cfs.py updated to the real protocol
date: 2026-06-03
branch: re/cfs-rs485-protocol
supersedes: 0022
confidence: the motor/speed/encoder SEMANTICS are now FACT (first-party RE of the readable cfs0 RT-Thread slave firmware: dispatcher FUN_0801c080 + handlers FUN_0801b9de/ba2a/bad6/bdca, all triangulated against the host-side ParseData.get_cmd_num). Two items remain HYPOTHESIS, both 1-time HARDWARE confirmations (NOT protocol unknowns): the direction SIGN (which act feeds vs retracts) and the encoder counts->mm calibration. cfs.py updated + unit-tested; still UNVALIDATED on a live box.
status: superseded
evidence:
  - scratch/cfs0_slave_decode.md — the full slave decode (image facts, frame path, the handler table)
  - evidence/2026-06-03_ghidra_cfs0_boxdispatch/FUN_0801c080@*.c — the RS485 box dispatcher (tbb table @0x0801c0b6)
  - evidence/2026-06-03_ghidra_cfs0_handlers/ — FUN_0801b9de(0x06)/ba2a(0x07)/bad6(0x09)/bdca(0x0E)/b98c(lane decoder)/08019ffc(motor drive)
  - evidence/2026-06-03_ghidra_cfs0_import_scan.log + ghidra_proj_cfs0/ — raw bin @0x08010000, ARM:LE:32:Cortex, 70 vectors seeded
  - ghidra_scripts/SeedCortexMVectors.java + ScanImmediates.java + FindCallers.java — NEW raw-MCU-bin tooling
  - mainline_klipper/klippy/extras/cfs.py + config/cfs.cfg + scratch/test_cfs.py — updated to the decoded protocol (compiles; tests pass)
affected_docs:
  - deliverables/cfs_rs485.md — §6 slave-decode table added; §8 items 1-3 RESOLVED, item 4 = the direction-sign residual; status line updated
  - scratch/cfs0_slave_decode.md — NEW (the decode of record)
  - scratch/cfs_rs485_protocol.md — "Remaining" residuals now resolved
  - mainline_klipper/klippy/extras/cfs.py — protocol corrected (0x06 [slot,act], 0x09 [motor,dir,pwm], 0x0E [sub]->4B BE); residual framing updated
  - mainline_klipper/config/cfs.cfg — feed_act/encoder_counts_per_mm + the per-box confirmation procedure
affected_course:
  - (pending) — course-cfs Vol III (the residual/limits) + the main-book ch.14 §6 "residual-by-kind" both reference the live-capture-gated residual; update them to "closed by the second binary (the slave)" when Vol III / the next course pass lands. course_grep below finds the stale framing.
course_grep: 'live-capture-gated|not statically recoverable|cfs0 slave|act enum|0=stop.{0,3}1=dir|measuring.?wheel|AT8236|MS3791|tbb|0x0801c0b6'
---

## CLAIM (new HEAD this migration installs)

**The CFS RS485 RE is complete.** The three numeric residuals that 0019 declared
"live-capture-gated / not statically recoverable" were recoverable after all — not from the host
blob (which hides them in gcode-string + goto-soup), but from the **`cfs0` GD32 slave firmware**,
which *interprets* the bytes and is **readable** (RT-Thread, app base `0x08010000`). First-party
RE of its RS485 dispatcher (`FUN_0801c080`, a `tbb` jump table at `0x0801c0b6`) and motor/encoder
handlers yields the exact semantics:

- **Two DC motors on AT8236/MS3791 H-bridges** (`FUN_08019ffc` = direction-GPIO + PWM-duty):
  motor 0 = material/feed, motor 1 = connection/coupling.
- **act enum (0x06/0x07) = {0:stop, 1:run dir-0, 2:run dir-1}** (`FUN_0801b9de`/`FUN_0801ba2a`).
- **`0x09` SET_MOTOR_SPEED = `[motor_sel, dir_sel, pwm]`**, pwm = **PWM duty 0–255** (`FUN_0801bad6`).
- **`0x0E` MEASURING_WHEEL = `[sub]`** (0=reset, 1=read) → reply is a **4-byte big-endian** raw
  count (`FUN_0801bdca`).
- **`0x06` material motor = `[slot_bitmask, act]`**, slot = `1<<lane` decoded by `FUN_0801b98c`
  (== host `ParseData.get_cmd_num`).

**Belief upgrade: the act/speed/encoder semantics move HYPOTHESIS → FACT.** Only two items remain,
and both are *one-time hardware confirmations*, not protocol unknowns: (A) the **direction sign**
(which act physically feeds vs retracts — H-bridge wiring, not in firmware) and (B) the **counts→mm
calibration** (the slave returns raw counts). `cfs.py` was updated to the real protocol and wires
both as config (`feed_act`, `encoder_counts_per_mm`); motor commands stay gated behind
`motor_constants_verified` until (A)+(B) are set for a given box.

## UP — install this understanding
- Record the slave decode (`scratch/cfs0_slave_decode.md`); update `deliverables/cfs_rs485.md`
  §6/§8. Rewrite `cfs.py` motor/speed/encoder methods + the feed loop to the decoded frames;
  update `cfs.cfg` + `test_cfs.py` (pass). Mark 0022 superseded.

## DOWN — revert to the prior understanding
`git revert` the UP commit restores 0022 as HEAD: the residuals back to "live-capture-gated
HYPOTHESIS", `cfs.py` back to the placeholder act/speed/encoder frames. The slave evidence files
remain on disk but are no longer load-bearing.

## WHY (trigger + evidence)
Session goal: "complete the RE and implement the new control style." The host-blob RE had bottomed
out on three numeric residuals; the unexplored static path was the *slave* binary. Loading the raw
`cfs0_*.bin` at the correct base (`0x08010000`, found by the reset vector landing on a function
prologue) and seeding the Cortex-M vector table made it analyzable. The slave is verbose
(RT-Thread, debug strings), so the motor/encoder vocabulary (`AT8236`/`MS3791`, `FEEDER_DIR_*`,
`tim_rotational_speed_detect`) surfaced fast, and the `tbb` dispatch table gave the exact handlers.

## RESIDUALS after 0023
- **(A) direction sign** + **(B) counts→mm** — the only protocol-adjacent unknowns; both 1-line
  live checks, config-wired. `‡ refresh-when` a box confirms them → flip `motor_constants_verified`.
- **Unvalidated on hardware** — `cfs.py` compiles + unit-tests pass; never exchanged a real frame.
- **Course not yet synced** — course-cfs Vol III + main-book ch.14 still say "live-capture-gated";
  reframe to "closed by the second binary" on the next course pass (course_grep set).
- **Out of scope (decoded enough):** the `serial_485` transport blob internals, `EXTRUDE_PROCESS`
  payloads, `filament_rack_wrapper`, the DES/RFID auth layer, high-level load/change/unload macros.
</content>
