---
id: 0024
topic: cfs_rs485
title: Read-path VALIDATED on live hardware (4 boxes online, 1401 frames CRC-OK); response decoders refined from real frames
date: 2026-06-03
branch: re/cfs-rs485-protocol
supersedes: 0023
confidence: read-path = VALIDATED ON LIVE HARDWARE (frame/CRC/addressing/fn-catalog: 1401 captured frames, 100% CRC-OK against cfs.crc8); the GET_REMAIN_LEN (4 per-lane bytes) + GET_BOX_STATE (6-byte env block) response layouts = FACT (corrected from live frames); temp/humidity field IDENTITY within the box-state block = HYPOTHESIS; the motor/encoder WRITE path + the 2 calibration items (direction sign, counts->mm) remain UNVALIDATED (no load/change in the passive capture)
status: applied
evidence:
  - scratch/_k2_klog_tail.txt (local recon, gitignored) — 9000 log lines / 1401 Serial_485 frames, parsed 100% CRC-OK
  - mainline_klipper/klippy/extras/cfs.py — get_remain_len + get_box_state corrected; CFS_STATUS/CFS_GET_REMAIN updated
  - scratch/test_cfs.py — NEW test_live_frames: the 3 verbatim captured frames as fixtures (CRC + parse), all pass
  - the live evidence (read-only SSH, klippy.log): ONLINE_CHECK 0xA2 x1085 (addr 1-4), GET_BOX_STATE 0x0A x288, GET_REMAIN_LEN 0x03 x28
affected_docs:
  - mainline_klipper/klippy/extras/cfs.py — get_remain_len (4 per-lane bytes, not big-endian int), get_box_state (6-byte status block: temp/humidity hypothesis, NOT the 0-5 state enum), BOX_STATES comment, the 2 gcode handlers
  - scratch/test_cfs.py — live-frame read-path fixtures
  - deliverables/cfs_rs485.md — status note: read-path validated on live hardware; response layouts refined
affected_course:
  - (pending) — same as 0023: course-cfs Vol III + main-book ch.14 should note "decode closed by the slave binary AND read-path confirmed on the live 4-box rig"; sync on the next course pass.
course_grep: 'live.{0,15}(hardware|frames|capture|validat)|1401 frames|per-lane|temp/humidity|4 boxes|R582|read-path'
---

## CLAIM (new HEAD this migration installs)

**The read path is validated on live hardware, and two response decoders are corrected from real
frames.** The user's K2 Plus has **four CFS boxes attached and online** (addresses `0x01`–`0x04`,
model "R582"). A read-only pull of the stock `klippy.log` (no gcode sent) captured **1401 RS485
frames, 100% CRC-OK** against `cfs.crc8` — so the framing, CRC, addressing, and function-code
catalog (0019-0023) are now **confirmed on real silicon**, not just self-consistent.

The captured responses corrected two decoders that the firmware decode alone had left ambiguous:
- **`0x03` GET_REMAIN_LEN** returns **4 PER-LANE bytes** `[A,B,C,D]` (0-100), e.g. `[100,100,0,100]`
  (lane C empty) — **not** a single big-endian int as 0023's `cfs.py` assumed. Fixed.
- **`0x0A` GET_BOX_STATE** returns a **6-byte status block** `[b0, b1, 0,0,0,0]` with b0 stable
  (~26-27) and b1 drifting (~34-41) → **HYPOTHESIS b0 = temperature degC, b1 = humidity %%** (the
  CFS has a temp/humidity sensor). It is **NOT** the operational 0-5 state enum (`FUN_0801c7e4`) —
  that enum belongs to a different field/command (likely `GET_BOX_MODE` 0x0C). Fixed + flagged.
- **`0xA2` ONLINE_CHECK** confirmed as `[dev_type=1, mode=0, *uniid(12)]` (matches `FcAckData`).

`cfs.py` updated; `test_cfs.py` gains the three verbatim captured frames as read-path fixtures
(CRC + parse), all passing.

## UP — install this understanding
- Refine `cfs.py` `get_remain_len`/`get_box_state` + their gcode; add `test_live_frames`. Note the
  live validation in the deliverable. Mark 0023 superseded.

## DOWN — revert to the prior understanding
`git revert` restores 0023 as HEAD: the two decoders back to their firmware-only guesses (remain =
big-endian int, box-state = 0-5 enum), and no live-validation record. The framing/CRC/catalog
belief is unchanged either way (0023 already had it FACT; 0024 just adds the live confirmation).

## WHY (trigger + evidence)
The user asked to check the live printer for an attached box, then to refine the decoders against
the live frames. The stock `klippy.log` logs every RS485 exchange (`Serial_485: got ...`), so a
read-only pull + local parse gave ground-truth response layouts with zero risk (no commands sent) —
and incidentally validated the entire read path (1401/1401 CRC-OK).

## RESIDUALS after 0024
- **Write path unvalidated** — the passive capture had no load/change, so no `0x06/0x07/0x09`
  (motor) or `0x0E` (measuring-wheel) frames; those decoders + the 2 calibration items (direction
  sign, counts->mm) still need a *triggered* capture / bench run on the live rig.
- **Box-state field identity** — b0/b1 = temp/humidity is a HYPOTHESIS; confirm against the UI
  humidity display or a captured `GET_BOX_MODE` (0x0C).
- **Untested read decoders** — buffer (0x05), filament-sensor (0x08), RFID (0x02), version (0x14),
  hardware (0x15), mode (0x0C) weren't in the heartbeat; capture during a UI refresh to refine.
- **Course-sync pending** (as 0023).
</content>
