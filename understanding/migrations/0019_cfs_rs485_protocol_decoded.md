---
id: 0019
topic: cfs_rs485
title: CFS/box RS485 protocol decoded — transport + addressing + command catalog + control-model B; numeric residuals are live-capture-gated
date: 2026-06-02
branch: re/cfs-rs485-protocol
supersedes: none
confidence: transport/addressing/CRC = FACT (readable auto_addr_wrapper.py, multi-source); command catalog (op→fn_code) = FACT (the Box_cmd module dict build in FUN_00028698); payload-encoding (1-byte-per-arg) + control-model B = FACT (decomp of motor_send_data/conn-motor + parse_num_to_byte); the literal motor act/speed VALUES + encoder counts→mm = HYPOTHESIS / UNRECOVERED-STATICALLY (verified this session: callers are gcode-string + goto-soup; live-capture or cfs0-slave-firmware gated)
status: superseded
evidence:
  - rootfs/usr/share/klipper/klippy/extras/auto_addr_wrapper.py — readable: DataPackage, crc8_cal/cal_pack_crc, data_pack/send_package/data_handler, CMD_*/addr constants (authoritative wire-format spec)
  - deliverables/cfs_rs485.md — the graduated writeup (§§2-9)
  - evidence/2026-06-01_ghidra_box_cmdtable.log — the Box_cmd dict build (FUN_00028698): 20× PyDict_SetItem(key, chr(code))
  - evidence/2026-06-01_box_wrapper_methoddefs_all.tsv — 299 method→addr (send_data, motor_send_data, communication_*)
  - evidence/2026-06-02_ghidra_box_motor_callers/ — make_material_loose=gcode-string composition (NOT motor_send_data); check_speed_and_extrude tail-calls goto-soup → act/speed literals not statically recoverable
  - evidence/2026-06-01_ghidra_box_motor/FUN_0008c87c@*.c — motor_send_data body = pure frame assembly (addr+length+cmd+data concat), no act/speed literals
affected_docs:
  - deliverables/cfs_rs485.md — NEW (graduates scratch/cfs_rs485_protocol.md + scratch/cfs_box_python_notes.md)
  - scratch/cfs_rs485_protocol.md — the working decode log (now reflected in the deliverable)
affected_course:
  - (pending) — CFS is a NEW subsystem with no course coverage yet; a dedicated chapter (RS485-addressed-blob: framing/CRC from a readable sibling, op→code dict in module-exec, control-model A-vs-B, and the "numeric residual is live-capture territory" honesty move) is the next course operation. course_grep below will locate it once written.
course_grep: 'CFS|material box|RS485|0xF7|Box_cmd|feed-by-distance|measuring.?wheel|MultiColorMeterial'
---

## CLAIM (new HEAD this migration installs)

**The Creality Filament System (CFS / "box") host↔box RS485 protocol is decoded down to the
byte, except for a small set of numeric constants that are confirmed live-capture-gated.** The
host blob `box_wrapper.cpython-39.so` speaks a 3-layer stack to the box's `cfs0` GD32 slave over
`/dev/ttyS6 @460800`:

1. **Wire frame (FACT):** `HEAD(0xF7) | slave_addr | length | status | function_code | data… |
   crc8`. `length = len(data)+3`; **CRC-8 poly 0x07, init 0, MSB-first** over
   `[length, status, function_code, *data]` (HEAD/addr/crc excluded). Triangulated from the
   **readable** `auto_addr_wrapper.py`, which speaks the *same* framing for device addressing.
2. **Addressing (FACT):** device types MB=1 (`0x01–0x04`, bcast `0xFE`, the only active type),
   CLM=2 / BTM=3 (defined, disabled), global `0xFF`; addressing fn-codes `0xA0` SET_SLAVE_ADDR /
   `0xA1` GET_SLAVE_INFO / `0xA2` ONLINE_CHECK / `0xA3` GET_ADDR_TABLE / `0x0B` LOADER_TO_APP;
   handshake = broadcast-discover → addr_allocate (uniid↔addr persisted) → set-addr → online-check.
3. **Command catalog (FACT):** the `Box_cmd` module dict (built in module-exec `FUN_00028698` as
   `chr(code)` strings) maps 21 operations to `0x01–0x15` + `0x55` ping. The
   feed-by-distance primitives are `CTRL_MATERIAL_MOTOR_ACTION 0x06`, `CTRL_CONNECTION_MOTOR_ACTION
   0x07`, `SET_MOTOR_SPEED 0x09`, `MEASURING_WHEEL 0x0E`, `GET_REMAIN_LEN 0x03`,
   `GET_BUFFER_STATE 0x05`.
4. **Payload + control model (FACT):** `parse_num_to_byte = bytes([n])` (1 byte/arg); motors take
   a 1-byte action/speed code, distance comes from a *separate* encoder query ⇒ **no box-side
   "feed N mm" primitive** ⇒ **control model B (host-side closed loop)**: host runs motor + polls
   encoder + stops. This matches the user's "feed 2 m, read distance fed" goal and the open-MMU
   (Happy Hare / AFC) pattern.

**The residuals are numeric, not architectural** (see RESIDUALS): the literal motor *act*/speed
byte values and the encoder counts→mm factor. Verified this session that they are **not cleanly
recoverable from static decomp** and are gated on a live bus capture or a `cfs0`-slave-firmware
RE pass. The architecture needed to build the open host control layer is complete without them.

## UP — install this understanding
- New topic `cfs_rs485`. Graduate `scratch/cfs_rs485_protocol.md` + `scratch/cfs_box_python_notes.md`
  into `deliverables/cfs_rs485.md` (done, this migration's branch `re/cfs-rs485-protocol`).
- (Next, not in this migration) write the CFS course chapter; decode `EXTRUDE_PROCESS 0x10`
  payload as the model-A fallback reference; if a box is attached + capture is authorised, settle
  the act/speed/counts constants.

## DOWN — revert to the prior understanding
New topic (`supersedes: none`). `git revert` the UP commit removes the deliverable + this ledger
entry; the prior state is "CFS = host-side recon only, in scratch, nothing decoded from the
blob's bytes" (the `df631c1` recon commit's framing).

## WHY (trigger + evidence)
The user redirected from the prtouch host-blob work to the CFS, with a specific goal:
**low-level primitive control composed in open host Python** (feed-by-distance via the box's
measuring-wheel encoder), not the stock canned high-level ops. Decoding the protocol was the
prerequisite. The decode leaned on the **readable** `auto_addr_wrapper.py` as the wire-format
oracle (so framing/CRC/addressing are FACT, not blob inference), plus first-party Ghidra on the
`box_wrapper` blob for the command catalog and payload encoding. The single gating question for
the goal — "is feed-by-distance host-side or box-side?" — resolved to **host-side (model B)**
because the motor commands carry only a 1-byte action code with distance supplied by a separate
encoder query.

## RESIDUALS after 0019
- **Motor act byte values** (`0x06`/`0x07`: run-fwd/run-rev/stop) — NOT statically recoverable
  (this session: `make_material_loose` = gcode-string composition, not `motor_send_data`;
  `check_speed_and_extrude` = goto-soup body). Live-capture or `cfs0`-firmware gated.
- **`SET_MOTOR_SPEED 0x09` units** — 1-byte value → mm/s? PWM? step-rate? Same gate.
- **Encoder counts→mm** — `get_measuring_wheel` `FUN_001ca584` (38 KB goto-soup); the host poll
  loop works on raw counts, but real-mm feed-by-distance needs the factor.
- **`serial_485` transport blob** — on-wire HEAD/crc/escaping/retry not yet decompiled.
- **`EXTRUDE_PROCESS 0x10` / model2 `0x13` payloads** — the box's own canned feed (model-A
  fallback); `communication_extrude_process` `FUN_00079d34` not yet decoded.
- **`filament_rack_wrapper.so`** (207 KB) role; **AI waste-management** scope decision.
- **Course-sync pending** — CFS has no course chapter yet (a NEW subsystem); next operation.
- **Open host control layer is UNBUILT** — no `cfs.py` open module written yet; the deliverable
  is the spec it would implement.
</content>