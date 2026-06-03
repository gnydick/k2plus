---
id: 0021
topic: cfs_rs485
title: Open cfs.py control layer BUILT — primitives + feed-by-distance host loop; compiles + unit-tested; motor constants safety-gated, pending a live box
date: 2026-06-02
branch: re/cfs-rs485-protocol
supersedes: 0020
confidence: the module + its pure logic = FACT (compiles; frame/CRC/parse/encoder-decode/feed-target unit-tested vs the readable oracle in scratch/test_cfs.py); the wire behaviour against a REAL box = UNVALIDATED (no CFS hardware / no bus capture); the three numeric constants (motor act/speed, encoder counts→mm) = HYPOTHESIS still (live-capture-gated, unchanged from 0019) — now config-overridable + safety-gated so they cannot silently drive a motor
status: superseded
evidence:
  - mainline_klipper/klippy/extras/cfs.py — NEW open module (reuses serial_485 floor + readable [auto_addr]; replaces box_wrapper logic)
  - scratch/test_cfs.py — passes: crc8 vs auto_addr_wrapper.crc8_cal on 500 random buffers, frame build/parse/CRC-verify round-trip, encoder decode, feed-target math, motor-gate set
  - mainline_klipper/config/cfs.cfg — example config (keeps [serial_485]+[auto_addr]; documents the gate + the constant-discovery procedure)
  - rootfs/usr/share/klipper/klippy/extras/auto_addr_wrapper.py — the readable transport interface cfs.py mirrors (cmd_send_data_with_response; payload/response byte order)
  - deliverables/cfs_rs485.md — the spec the module implements
affected_docs:
  - mainline_klipper/klippy/extras/cfs.py — NEW (load-bearing)
  - mainline_klipper/config/cfs.cfg — NEW
  - scratch/test_cfs.py — NEW
  - deliverables/cfs_rs485.md — status note: open implementation now exists (compiles + unit-tested, pending a live box)
affected_course:
  - course/RE-Masters-verify-scale-reimplement/14_a-bus-and-a-readable-oracle.qmd — §7 dated callout: the module is now BUILT (the design arc the chapter taught is implemented; honest ceiling = compiles + unit-tested vs validated-on-box)
course_grep: 'cfs\.py|open control layer|motor_constants_verified|CFS_FEED|feed-by-distance host loop|serial_485 floor'
---

## CLAIM (new HEAD this migration installs)

**The open `cfs.py` control layer is built.** It replaces the box LOGIC blob
(`box_wrapper.cpython-39.so`) with open Python while KEEPING two pieces: the stock
`serial_485` transport (the half-duplex RS485 floor — line-turnaround + HEAD 0xF7 + CRC, reused
via `cmd_send_data_with_response` exactly as the readable `auto_addr_wrapper.py` does) and the
readable `[auto_addr]` discovery module. The 0019/0020 decode belief is **unchanged**; this
migration records the *implementation*.

What the module provides:
- **Transport** (`CFSBus`): builds `[addr, len+3, status, cmd, *data]`, calls the stock
  transport, parses `[head, addr, len, status, fn, *data, crc]`, and **verifies the response CRC**.
- **Primitives**: ping, measuring-wheel encoder read, remain-len, buffer/filament-sensor/RFID/
  box-state/hardware/version queries (read-only); material/connection motor action, set-speed
  (motor-class).
- **Feed-by-distance** (`CFS.feed` / `CFS_FEED`): the headline **Model-B host loop** — set speed,
  run motor, poll the encoder until target counts, **always stop in `finally`** (timeout, stall,
  and shutdown guarded). This is the user's "feed 2 m, read the distance fed."
- **Gcode**: `CFS_PING/STATUS/GET_ENCODER/GET_BUFFER/GET_SENSOR/GET_RFID/GET_REMAIN` (read-only),
  `CFS_SET_SPEED/MOTOR/FEED` (motor-class), `CFS_SEND` (raw frame — the constant-discovery tool).

**Safety design for the live-capture residual:** the three unverified numbers (motor act bytes,
speed units, encoder counts→mm) are **config-overridable** and every motor-driving command is
**gated behind `motor_constants_verified: 1`** (default 0). Read-only queries always work; motor
commands refuse until a human validates the constants (via `CFS_SEND` on a known box). So a wrong
placeholder can never silently run a motor — the architecture is complete and the three numbers are
honest fill-ins.

## UP — install this understanding
- Add `mainline_klipper/klippy/extras/cfs.py`, `mainline_klipper/config/cfs.cfg`,
  `scratch/test_cfs.py` (passes). Add a §7 dated callout to course ch.14 (module now built).
- Note in `deliverables/cfs_rs485.md` that the open implementation exists.
- Mark 0020 superseded (belief carried forward unchanged; HEAD is now 0021).

## DOWN — revert to the prior understanding
`git revert` the UP commit removes the module + test + config + the course callout and restores
0020 as HEAD (decode + course taught, but UNBUILT). The decode belief is untouched.

## WHY (trigger + evidence)
The user asked to build the open control layer. The decode (0019) had answered every architectural
question — framing (readable oracle), catalog (module-exec), and the Model-B control decision
(payload widths) — so the implementation was well-defined. Reusing the stock `serial_485` transport
(the timing-critical half-duplex floor) is the same "keep the floor" move as the prtouch port
(ch.13/mig 0017) and is exactly how Creality's own readable `auto_addr_wrapper.py` uses it, so the
module is pure protocol logic with a small, testable core.

## RESIDUALS after 0021
- **Unvalidated on hardware** — no CFS box on the bench, no bus capture; the module has never
  exchanged a real frame. Gate to clear: load `[cfs]` on a host with a box attached and run the
  read-only commands, then the `CFS_SEND` discovery procedure (`cfs.cfg`). `‡ refresh-when` a live
  box validates it.
- **The three numeric constants remain HYPOTHESIS** (act/speed/counts) — now safely gated, not
  fabricated. Filling them in + flipping `motor_constants_verified` is the next migration.
- **Encoder response layout assumed** — `decode_uint` defaults big-endian over the payload bytes;
  width/order are a labelled guess pending a capture.
- **Not wired into INSTALL.md's mainline copy-list** and **no raw-pyserial transport** (a true
  non-Creality host would need one; the frame+CRC spec for it is in the module).
- **High-level macros UNBUILT** — load/change/unload composed from these primitives (the open-MMU
  orchestration) is future work; this migration delivers the primitive layer + feed-by-distance.
</content>
