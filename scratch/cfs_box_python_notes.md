# CFS (Creality Filament System / "box") — host-side recon notes

**Status:** recon START on `feature/cfs`, 2026-06-01. Read-only host-side map only; no
deliverable yet, nothing reverse-engineered from the blob's *bytes* yet — this is step 2 of
the standard workflow ("map the readable host side first"). Evidence is the readable rootfs
host surface + a `strings` pass of the blob.

## Subsystem shape (blob + glue + RS485 MCU) — same pattern as prtouch_v3

- **Host logic = `box_wrapper.cpython-39.so`** (1.9 MB, stripped ARM Cython), loaded by the
  3-line glue `box.py` → class **`MultiColorMeterialBoxWrapper`** (Creality's "Meterial"
  misspelling — grep anchor). The real CFS logic is this closed blob.
- Secondary: `filament_rack.py` → `filament_rack_wrapper.cpython-39.so` (207 KB) — the
  rack/spool side (role TBD).
- **Config:** `config/F008/box.cfg` (+ `F008_CR0CN240319C13[_1]` variants).
- **MCU:** the CFS has **its own `cfs0` GD32** (`fw/cfs/cfs0_050_G30-cfs0_000_142.bin` +
  `cfs0_050_G32-...` + `version.json`), an **RS485 slave** flashed by `mcu_util_485`.
- **Transport to reconcile:** runtime bus in `box.cfg` = `[serial_485 serial485] /dev/ttyS6
  @460800`; the firmware-flash bus in `etc/init.d/mcu_update` = `/dev/ttyS5`. Two channels, or
  one is stale? **FLAG.**
- `[auto_addr]` section = RS485 **auto-addressing** of the slave box unit(s).

## Config surface (`box.cfg`)

- **Cut** (physical filament cutter, 撞刀/切料): `pre_cut_pos_x/y`, `cut_pos_x/y`, `cut_velocity`.
- **Retract/extrude**: `Tn_retrude` (-6) + velocity, `Tn_extrude_temp` (220) / `Tn_extrude`
  (140 preheat) + velocity, `buffer_empty_len` (30).
- **Nozzle clean** (teflon wipe, 擦嘴): `clean_left/right_pos_x/y`, `clean_velocity`.
- **Purge** (吐料): `extrude_pos_x/y`, `has_extrude_pos` (K1_MAX vs F008 distinguisher), `safe_pos_y`.
- `filament_sensor` reference; commented `switch_pin: !nozzle_mcu:PB9`.

## Gcode surface (registered inside the blob — 40+ `BOX_*` commands)

Load/change flow: `BOX_CHECK_MATERIAL`, `BOX_CHECK_MATERIAL_REFILL`, `BOX_CUT_MATERIAL`,
`BOX_RETRUDE_MATERIAL`(`_WITH_TNN`), `BOX_EXTRUDE_MATERIAL`, `BOX_EXTRUDER_EXTRUDE`,
`BOX_MATERIAL_FLUSH`, `BOX_MATERIAL_CHANGE_FLUSH`, `BOX_EXTRUSION_ALL_MATERIALS`,
`BOX_GENERATE_FLUSH_ARRAY`, `BOX_GO_TO_EXTRUDE_POS`, `BOX_MOVE_TO_CUT`.
State/telemetry: `BOX_GET_RFID`, `BOX_GET_REMAIN_LEN`, `BOX_GET_BUFFER_STATE`,
`BOX_GET_BOX_STATE`, `BOX_GET_BOX_MODE`, `BOX_GET_FILAMENT_SENSOR_STATE`,
`BOX_GET_HARDWARE_STATUS`, `BOX_GET_VERSION_SN`, `BOX_GET_FLUSH_LEN`, `BOX_GET_GCODE_USED_TNN`,
`BOX_CUT_STATE`. Setup/diag: `BOX_SET_PRE_LOADING`, `BOX_FIRST_POWER_ON_PRELOAD`,
`BOX_CREATE_CONNECT`, `BOX_COMMUNICATION_TEST`, `BOX_CUT_HALL_TEST`/`_ZERO`,
`BOX_CTRL_CONNECTION_MOTOR_ACTION`, `BOX_BLOW`, `BOX_ENABLE_CFS_PRINT`,
`BOX_ENABLE_AUTO_REFILL`, `BOX_ENABLE/DISABLE_HEART_PROCESS`, `BOX_ERROR_CLEAR`,
`BOX_ERROR_RESUME_PROCESS`, `BOX_END`/`BOX_END_PRINT`. Slot naming: `TNN` like `T1A` (addr+side).

## Error-code vocabulary (`key8xx`) — these reveal the mechanism

- `831` serial_485 communication timeout · `840` box switch state error (carries `addr:%d,
  cmd:0x%x` → **the RS485 protocol is addressed byte-commands**).
- `841` cut error: "cut sensor not detected, cutting not rebound" · `855` cut position error ·
  `856` no cutter → **the cutter has a position/hall sensor + a rebound check**.
- `843`/`861`/`862`/`890` RFID: per-slot, **left + right RFID cards**, `rfid slot [%d,%d,%d,%s]`.
- `850`/`851` retrude (retract) errors ("buffer empty limit", "multiple connections triggered") ·
  `864` extrude error ("buffer full limit") · `860` buffer error → **a buffer with empty/full
  limit switches gates retract/extrude**.

## Internal action methods (`BoxAction.*`, from strings) — the protocol bridge

- `communication_get_buffer_state` / `communication_get_remain_len` / `communication_get_rfid`
  / `communication_set_pre_loading` — **gcode → RS485 byte-command bridge** (forms the `0x%x`
  in key840). This is the core RE target.
- `cut_hall_find_test` / `cut_hall_find_zero` — cutter hall calibration.
- `check_preloading_scrap_slot` / `check_rfid_valid` / `break_move_to_cut`.

## Mechanism summary (inferred from the surface — to be confirmed against the blob)

An RS485-addressed multi-color filament changer. On tool change: **cut** the current filament
(mechanical cutter w/ hall sensor + rebound), **retract** to the buffer-empty limit, feed +
**extrude** the new material to the buffer-full limit, **purge** at the flush position, **wipe**
the nozzle. Tracks **RFID** (material identity, left+right per slot) and **remaining length**
per slot; supports auto-refill and a "heart"(beat) keep-alive process. There's also an **AI
waste-management** hook (`execute_toolhead_ai_waste_management ai_switch/ai_waste_switch`) that
ties to the `usr/lib/yolov5/*` models — scope TBD.

## Design direction (2026-06-01, user): LOW-LEVEL primitive control, host-composed

**Goal change.** Stock model = host sends HIGH-LEVEL canned operations ("load new filament" →
the box MCU autonomously runs the whole cut→retract→extrude→wipe sequence). New goal = expose
the box's **low-level primitives** and compose the high-level behaviour in **open host Python** —
e.g. **"feed 2 m"** (using the box's measuring-wheel **encoder** for distance), "run/stop feed
motor", "read encoder", "actuate cutter", "read buffer/filament sensor". Same philosophy as the
prtouch host-blob replacement and the open-MMU pattern (Happy Hare / AFC): thin understood
primitives + host orchestration macros, replacing the blob's canned commands.

**Why the protocol supports it** (from the decoded keyspace — these are primitives, not just
canned ops):
- `CTRL_MATERIAL_MOTOR_ACTION` / `CTRL_CONNECTION_MOTOR_ACTION` — direct feed/connection MOTOR actuation.
- `MEASURING_WHEEL` + `GET_REMAIN_LEN` — the **encoder / distance** feedback.
- `GET_BUFFER_STATE` (`BUFFER`) — buffer empty/full sensor.
- `CUT_STATE` / `MOVE_TO_CUT` / `CUT_HALL_*` — cutter actuation + sensor.
- `GET_FILAMENT_SENSOR_STATE`, `GET_RFID`, `GET_HARDWARE_STATUS` — sensors / identity.

**Key unknown → now the decode priority (payload SEMANTICS, not just cmd bytes).**
Granularity of feed-by-distance — two models, decided by the `CTRL_*_MOTOR_ACTION` +
`MEASURING_WHEEL` payloads:
- **(A) box-side closed loop:** host sends "feed N mm", the box MCU runs the motor and stops at N
  via its encoder (simplest host; needs the box to accept a distance arg).
- **(B) host-side closed loop:** box exposes motor on/off/dir/speed + read-encoder-counts; the
  host polls the encoder and stops at N (more host control + RS485 traffic; works even with no
  distance arg).
→ Decoding `CTRL_MATERIAL_MOTOR_ACTION`'s payload (distance? steps? speed? dir?) and
  `MEASURING_WHEEL`/`GET_REMAIN_LEN`'s read (encoder counts → mm calibration) answers it. This is
  the gating question; the catalog decode now prioritises the motor + encoder commands.

**Deliverable shift:** from "document/replicate the blob" → "**open low-level CFS control layer**
(feed-by-distance, motor, cut, encoder, buffer, RFID) + host-composed load/change/unload macros."
Transport is decoded; the motor/encoder command semantics are the foundation for this control.

**Safety (impl phase):** driving the cutter + feed motors from host primitives needs the
interlocks the blob's canned ops did internally (buffer-limit, encoder-stall, cut-rebound checks).

## Open questions / next recon steps

1. **Decode the RS485 box↔`cfs0` protocol** (the core deliverable): RE `BoxAction.communication_*`
   in `box_wrapper.so` via Ghidra — the `0x%x` command bytes, addressing, framing/CRC.
2. **Capture/extract the `cfs0` MCU command dict** (from the `cfs/cfs0_*.bin`, or via read-only
   SSH if a box is physically attached — none captured in `evidence/` yet).
3. **Reconcile `ttyS5` (flash) vs `ttyS6` (runtime)** RS485 channels.
4. **`filament_rack_wrapper`** (207 KB) — the rack/spool side; map its surface too.
5. **Comparison target:** no mainline AMS analog; closest community MMU = Happy Hare / AFC /
   ERCF for re-implementation framing.
6. **AI waste-management** scope decision (in/out of this feature).

Raw: `scratch/_box_wrapper_strings.txt` (2369 strings; regenerable via
`strings box_wrapper.cpython-39.so` — not committed).
