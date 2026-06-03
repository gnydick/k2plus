# Creality Filament System (CFS / "box") — RS485 control protocol

**Subsystem:** the K2 Plus multi-colour filament changer ("box"), an RS485-addressed
external unit (up to 4 boxes × 4 lanes) with its own `cfs0` GD32 slave MCU.
**Deliverable goal:** decode the host↔box RS485 protocol well enough to **replace the
closed host blob with an open-Python low-level control layer** — *feed-by-distance*, motor
run/stop, encoder read, cutter, buffer/filament sensors — and compose load/change/unload in
host macros (same philosophy as the prtouch host-blob replacement; community framing =
Happy Hare / AFC / ERCF).

**Status (2026-06-02):** transport + addressing + command catalog + payload-encoding +
control-model are **DECODED (FACT)**. Remaining residuals are **numeric-only** (motor
action/speed byte *values*, encoder counts→mm calibration) and are **confirmed
live-capture / cfs0-slave-firmware territory** — see §8. Branch `re/cfs-rs485-protocol`.

> **Open implementation BUILT (2026-06-02, migration 0021).** This spec is now implemented by
> `mainline_klipper/klippy/extras/cfs.py` — the primitives + the Model-B `CFS_FEED` host loop,
> reusing the stock `serial_485` transport (the floor). It **compiles** and its pure logic is
> **unit-tested** (`scratch/test_cfs.py`); it is **not yet validated on a real box**. The three
> §8 numeric constants are config-overridable and every motor-driving command is gated behind
> `motor_constants_verified: 1`, so a placeholder can never silently drive a motor. Example
> config + the constant-discovery procedure: `mainline_klipper/config/cfs.cfg`.

> This deliverable graduates `scratch/cfs_rs485_protocol.md` + `scratch/cfs_box_python_notes.md`.
> The host blob `box_wrapper.cpython-39.so` (1.9 MB, stripped ARM Cython) is the RE target;
> `auto_addr_wrapper.py` (readable rootfs Python) is the **authoritative wire-format spec** and
> the primary triangulation source for everything in §§2–3.

---

## 1. Subsystem shape

```
host gcode (BOX_*)  ──>  box.py  ──>  MultiColorMeterialBoxWrapper  (box_wrapper.cpython-39.so)
                                          │  class BoxAction: builds box-app commands
                                          │  class ParseData:  payload encode/decode
                                          ▼
                                  serial_485 transport (.so blob)   ── HEAD 0xF7 + CRC8
                                          ▼
                       /dev/ttyS6 @ 460800  ──RS485──>  cfs0 GD32 slave(s)
```

- **Host logic = `rootfs/usr/share/klipper/klippy/extras/box_wrapper.cpython-39.so`**, loaded
  by the 3-line glue `box.py` → class `MultiColorMeterialBoxWrapper` (Creality's "Meterial"
  misspelling is a useful grep anchor). All CFS logic is in this closed blob.
- **Config:** `config/F008/box.cfg` (+ `F008_CR0CN240319C13[_1]`, K1_MAX, GS_0x, Z2, … variants).
  F008 is the K2 Plus profile (matches the prtouch deliverable's profile finding).
- **Box MCU:** the CFS carries its **own `cfs0` GD32**, an **RS485 slave**, firmware
  `fw/cfs/cfs0_050_G30-cfs0_000_142.bin` (+ `G32` variant), flashed by `mcu_util_485`.
- **Transport channels (reconciled):** the **runtime** data bus is `[serial_485 serial485]
  /dev/ttyS6 @460800` (`box.cfg`); the **firmware-flash** bus in `etc/init.d/mcu_update` is
  `/dev/ttyS5`. Two distinct UARTs — flash vs run — *not* a stale duplicate.
- Secondary blob: `filament_rack_wrapper.cpython-39.so` (207 KB) — rack/spool side, role TBD (§8).

Evidence: `scratch/cfs_box_python_notes.md`; `rootfs/.../config/F008/box.cfg`;
`rootfs/.../fw/cfs/`; `evidence/2026-06-01_box_wrapper_strtab.tsv`.

---

## 2. Wire frame  — FACT

Authoritative source: `auto_addr_wrapper.py` (readable) `DataPackage` + `crc8_cal` /
`cal_pack_crc` / `data_pack` / `send_package` / `data_handler`, which speak the **same
framing** as the box-app for device addressing.

```
+------+------------+--------+--------+---------------+-----------+--------+
| HEAD | slave_addr | length | status | function_code | data[0..n]| crc8   |
| 0xF7 |    1 B     |  1 B   |  1 B   |     1 B       |    n B    |  1 B   |
+------+------------+--------+--------+---------------+-----------+--------+
```

- **HEAD** = `0xF7` (`PACK_HEAD`).
- **length** = `len(data) + 3` (counts status + function_code + data + crc).
- **status** = `0x00` `STATUS_OK` on a request; the response carries the slave's status.
- **crc8** = CRC-8, **poly `0x07`, init `0x00`, MSB-first, no reflect, no xorout** (`crc8_cal`),
  computed over **`[length, status, function_code, *data]`** — HEAD, slave_addr and crc itself
  are **outside** the CRC (per `cal_pack_crc`).
- Response shape is identical: `data_handler` unpacks
  `[head, slave_addr, length, status, function_code, *data, crc]`.
- `send_package` hands `[slave_addr, length, status, function_code, *data]` to the
  `serial_485` blob, which prepends HEAD and appends crc on the wire. The transport blob is the
  actual byte-mover; head/crc *placement on the wire* is FACT from the framing spec, and a bus
  capture would confirm end-to-end (the CRC *definition* is already FACT from `crc8_cal`).

Reference CRC (from `crc8_cal`):
```python
def crc8(buf):                          # poly 0x07, init 0, MSB-first
    crc = 0
    for b in buf:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x07) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF
    return crc
# frame_crc = crc8([length, status, function_code, *data])
```

Evidence: `rootfs/usr/share/klipper/klippy/extras/auto_addr_wrapper.py`.

---

## 3. Addressing layer  — FACT

### Device types & address ranges (`auto_addr_wrapper.py` `dev_table_map_table`)

| Device type | id | addr range | broadcast | active? |
|---|---|---|---|---|
| **MB** material box (CFS) | 1 | `0x01–0x04` | `0xFE` | **yes** (up to 4 boxes) |
| CLM closed-loop motor | 2 | `0x81–0x84` | `0xFD` | defined, commented out |
| BTM belt-tension motor | 3 | `0x91–0x92` | `0xFC` | defined, commented out |
| global broadcast | — | — | `0xFF` | — |

Only **MB** is live in `dev_table_map_table` (CLM/BTM are present in the constants but
disabled).

### Addressing function codes (FACT)

| fn code | name | purpose |
|---|---|---|
| `0xA0` | CMD_SET_SLAVE_ADDR | assign an address to a slave (keyed by uniid) |
| `0xA1` | CMD_GET_SLAVE_INFO | broadcast discovery → slave returns dev_type/mode/uniid |
| `0xA2` | CMD_ONLINE_CHECK | periodic liveness check |
| `0xA3` | CMD_GET_ADDR_TABLE | read back the slave's address mapping |
| `0x0B` | CMD_LOADER_TO_APP | jump slave bootloader → application |

- **Addressing ack payload** = `[dev_type, mode, *uniid]` (`FcAckData`; `mode` 0=APP, 1=LOADER).
- **Handshake:** broadcast `GET_SLAVE_INFO` → collect uniids → `addr_allocate` (prefers the
  previously-saved uniid↔addr mapping in `[auto_addr] mb_addr_table_uniids`) → `SET_SLAVE_ADDR`
  → ack flips the slot ONLINE; `ONLINE_CHECK` keeps it alive; the uniid↔addr table is persisted
  via `CXSAVE_CONFIG`.

Evidence: `auto_addr_wrapper.py` (CMD_* + addr constants, `addr_allocate`).

---

## 4. Box-app command catalog  — FACT (operation → function_code)

The full box-app command table is the `Box_cmd` module-level dict, built once in the module-exec
`FUN_00028698`: a `_PyDict_NewPresized(0x14)` block followed by 20 `PyDict_SetItem(Box_cmd, key,
chr(code))` — i.e. each code is stored as a **1-char `chr(code)` string** read from a value-slot
string in `.rodata` (the earlier "interned-int" guess was wrong).

| fn code | operation | fn code | operation |
|---|---|---|---|
| `0x01` | CREATE_CONNECT | `0x0D` | SET_PRE_LOADING |
| `0x02` | GET_RFID | `0x0E` | **MEASURING_WHEEL** (encoder) |
| `0x03` | GET_REMAIN_LEN (encoder dist) | `0x0F` | TIGHTEN_UP_ENABLE |
| `0x04` | SET_BOX_MODE | `0x10` | EXTRUDE_PROCESS |
| `0x05` | GET_BUFFER_STATE | `0x11` | RETRUDE_PROCESS |
| `0x06` | **CTRL_MATERIAL_MOTOR_ACTION** | `0x13` | EXTRUDE_PROCESS_MODEL2 |
| `0x07` | **CTRL_CONNECTION_MOTOR_ACTION** | `0x14` | GET_VERSION_SN |
| `0x08` | GET_FILAMENT_SENSOR_STATE | `0x15` | GET_HARDWARE_STATUS |
| `0x09` | **SET_MOTOR_SPEED** | `0x55` | COMMUNICATION_TEST (ping) |
| `0x0A` | GET_BOX_STATE | | |
| `0x0C` | GET_BOX_MODE | | |

Sequential `0x01–0x15` + `0x55` ping. Gaps: `0x0B` is the addressing-layer `LOADER_TO_APP`
(§3); `0x12` reserved/unused. **Bold = the low-level primitives for the feed-by-distance goal**
(motor action + speed + encoder).

Evidence: `evidence/2026-06-01_ghidra_box_cmdtable.log` (the `FUN_00028698` dict build);
`evidence/2026-06-01_box_wrapper_strtab.tsv` (operation-name keyspace).

---

## 5. Command interface in the blob  — FACT

`BoxAction.send_data(self, addr, cmd, timeout, state, data, report_err)` — `cmd` becomes the
frame's `function_code`, `data` the payload, `addr` the target box. Each `communication_*` method
is a thin wrapper that calls `send_data`/`motor_send_data` with a fixed `cmd`. Recovered
implementation addresses (Ghidra; `box_wrapper.cpython-39.so`):

| method | impl @ Ghidra | fn code |
|---|---|---|
| `send_data` | `FUN_0017dcd4` (wrapper `0x0018e49c`) | (carries `cmd`) |
| `motor_send_data` | parse `0x0008d428` → body `FUN_0008c87c` | (carries `cmd`) |
| `communication_get_rfid` | `0x000765c0` (impl `FUN_0007603c`) | `0x02` |
| `communication_get_remain_len` | `0x00075e18` | `0x03` |
| `communication_get_buffer_state` | `0x00076d34` | `0x05` |
| `communication_ctrl_connection_motor_action` | `0x00078444` → body `FUN_00077f50` | `0x07` |
| `communication_measuring_wheel` | `0x00074868` → decode `ParseData.get_measuring_wheel` `FUN_001ca584` | `0x0E` |
| `communication_tighten_up_enable` | `0x00074044` | `0x0F` |
| `communication_extrude_process` | `0x00079d34` | `0x10` |
| `communication_extrude2_process` | `0x000737b4` | `0x13` |
| `communication_set_pre_loading` | `0x0017bfa0` | `0x0D` |
| `communication_create_connect` | `0x0007a66c` | `0x01` |
| (+ get_box_state/mode, set_box_mode, get_hardware_status, get_version_sn, …) | see tsv | per §4 |

`motor_send_data`'s body `FUN_0008c87c` is pure frame assembly: it concatenates the byte lists
`addr + length + cmd + data` via `PyNumber_Add` chains and hands them to the bus object — it
contains **no** action/speed literals (those are supplied by callers, §6).

Evidence: `evidence/2026-06-01_box_wrapper_methoddefs_all.tsv` (299 method→addr);
`evidence/2026-06-01_ghidra_box_protocol/` (78 fns); `evidence/2026-06-01_ghidra_box_motor/`;
`evidence/2026-06-02_ghidra_box_motor_callers/`.

---

## 6. Payload semantics + control model  — FACT (encoding) / HYPOTHESIS (numeric values)

**Argument encoding (FACT).** `ParseData.parse_num_to_byte(n)` (`FUN_000ac46c`) = `bytes([n])`
— each command argument is encoded as a **single byte (0–255)**. `parse_num_string_to_byte`
handles >255 / multi-byte values (layout TBD).

**Motor primitives (FACT — structure).** The motors are driven by a **1-byte action code**, not
a distance:
- `communication_ctrl_connection_motor_action(self, addr, act)` → `data = bytes([act])`,
  `function_code = 0x07`. Discrete connection-motor (CLM) actions.
- The **material** feed motor (`CTRL_MATERIAL_MOTOR_ACTION` `0x06`) and `SET_MOTOR_SPEED`
  (`0x09`) go through the generic `motor_send_data(self, data, cmd, addr, state, timeout)` — the
  caller supplies `cmd` + a 1-byte `data` (act / speed). There is **no dedicated
  `communication_*` method** for them.

**Encoder reads (FACT — structure).** Separate query commands, not motor feedback:
- `communication_measuring_wheel(self, addr)` (`0x0E`) — bare encoder query → reading in response.
- `communication_get_remain_len(self, num, addr)` (`0x03`) — per-slot remaining length.
- Decoded by `ParseData.get_measuring_wheel` (`FUN_001ca584`) / `get_remain_len` (`FUN_000aa798`)
  — dense string-formatting goto-soup; the **counts→mm calibration** is not cleanly transcribed.

### ⇒ Control model = **B (host-side closed loop)**

There is **no box-side "feed N mm" motor primitive**: the motor commands carry a 1-byte action
code and distance comes from a *separate* encoder query. So an open host `cfs.feed(mm)` is:

```python
ctrl_material_motor_action(addr, act=RUN)      # + set_motor_speed(addr, speed)
while measuring_wheel(addr) < target_counts:   # poll the encoder
    pass
ctrl_material_motor_action(addr, act=STOP)
```

i.e. the host runs the motor, reads the encoder, and stops — exactly the user's "feed 2 m, read
the distance fed" vision. A box-side **fallback** may exist via `EXTRUDE_PROCESS` (`0x10`) /
`EXTRUDE_PROCESS_MODEL2` (`0x13`) if they accept a length argument (the box's own canned feed
routines) — useful as a reference, not required for primitive control.

> **Note on `box.cfg` velocities.** `Tn_retrude_velocity: 600`, `Tn_extrude_velocity: 360`,
> `cut_velocity`/`clean_velocity: 12000` in `[box]` are the **printer toolhead/extruder** move
> speeds during a tool change — *not* the box's own RS485 feed-motor speed (`SET_MOTOR_SPEED`
> `0x09`). Do not conflate them.

Evidence: `evidence/2026-06-01_ghidra_box_motor/FUN_00078444@*.c` (conn-motor `data=bytes([act])`);
`FUN_0008c87c@*.c` (frame assembly); `FUN_000ac46c` (`parse_num_to_byte`).

---

## 7. Public surface (host gcode + config)

**Config (`box.cfg`):** cutter (`pre_cut_pos_x/y`, `cut_pos_x/y`, `cut_velocity`), retract/extrude
(`Tn_retrude` −6, `Tn_extrude_temp` 220 / `Tn_extrude` 140 preheat, velocities, `buffer_empty_len`
30), nozzle clean (`clean_{left,right}_pos_x/y`, `clean_velocity`), purge (`extrude_pos_x/y`,
`has_extrude_pos` = K1_MAX-vs-F008 distinguisher, `safe_pos_y`), `filament_sensor` ref,
commented `switch_pin: !nozzle_mcu:PB9`.

**Gcode (40+ `BOX_*`, registered inside the blob).** Load/change: `BOX_CHECK_MATERIAL[_REFILL]`,
`BOX_CUT_MATERIAL`, `BOX_RETRUDE_MATERIAL[_WITH_TNN]`, `BOX_EXTRUDE_MATERIAL`,
`BOX_EXTRUDER_EXTRUDE`, `BOX_MATERIAL_FLUSH`, `BOX_MATERIAL_CHANGE_FLUSH`,
`BOX_EXTRUSION_ALL_MATERIALS`, `BOX_GENERATE_FLUSH_ARRAY`, `BOX_GO_TO_EXTRUDE_POS`,
`BOX_MOVE_TO_CUT`. State/telemetry: `BOX_GET_{RFID,REMAIN_LEN,BUFFER_STATE,BOX_STATE,BOX_MODE,
FILAMENT_SENSOR_STATE,HARDWARE_STATUS,VERSION_SN,FLUSH_LEN,GCODE_USED_TNN}`, `BOX_CUT_STATE`.
Setup/diag: `BOX_SET_PRE_LOADING`, `BOX_FIRST_POWER_ON_PRELOAD`, `BOX_CREATE_CONNECT`,
`BOX_COMMUNICATION_TEST`, `BOX_CUT_HALL_TEST`/`_ZERO`, `BOX_CTRL_CONNECTION_MOTOR_ACTION`,
`BOX_BLOW`, `BOX_ENABLE_CFS_PRINT`, `BOX_ENABLE_AUTO_REFILL`, `BOX_ENABLE/DISABLE_HEART_PROCESS`,
`BOX_ERROR_CLEAR`, `BOX_ERROR_RESUME_PROCESS`, `BOX_END[_PRINT]`. Slot naming `TNN` = `T1A`
(addr digit + side letter).

**Error-code vocabulary (`key8xx`) — confirms mechanism.** `831` serial_485 timeout; `840` box
switch-state error carries `addr:%d, cmd:0x%x` (⇒ RS485 = addressed byte-commands); `841`/`855`/
`856` cutter (sensor/rebound/position/no-cutter ⇒ cutter has a hall sensor + rebound check);
`843`/`861`/`862`/`890` RFID (per-slot, **left+right** cards, `rfid slot [%d,%d,%d,%s]`);
`850`/`851` retrude + `864` extrude + `860`/`buffer` (⇒ a buffer with empty/full limits gates
retract/extrude).

Evidence: `scratch/cfs_box_python_notes.md`; `box.cfg`; `evidence/2026-06-01_box_wrapper_strtab.tsv`.

---

## 8. Unknowns (mandatory)

1. **Motor action byte values** — the literal `act` codes for `CTRL_MATERIAL_MOTOR_ACTION`
   (`0x06`) and `CTRL_CONNECTION_MOTOR_ACTION` (`0x07`): which values = run-forward / run-reverse
   / stop. **Verified this session that these are NOT cleanly recoverable from static decomp:**
   the candidate caller `make_material_loose` (`FUN_0006a520`) composes **gcode strings**
   (`PyUnicode_Format` + attribute dispatch), not raw `motor_send_data` calls, and
   `check_speed_and_extrude` (`FUN_00093a70`) tail-calls a body (`func_0x0009328c`) in
   format-string goto-soup. ⇒ **best settled by a live RS485 bus capture, or by decoding the
   `cfs0` GD32 slave firmware** (which interprets the codes). HYPOTHESIS until then.
2. **`SET_MOTOR_SPEED` (`0x09`) units** — what the 1-byte speed value maps to (mm/s? PWM duty?
   step rate?). Same live-capture / slave-firmware gate as (1).
3. **Encoder calibration** — `MEASURING_WHEEL` (`0x0E`) / `GET_REMAIN_LEN` (`0x03`) response
   layout and the **counts→mm** conversion (`get_measuring_wheel` `FUN_001ca584`, 38 KB goto-soup;
   `get_remain_len` `FUN_000aa798`). Behaviorally the host just polls until `counts ≥ target`, so
   the loop works without the exact mm factor, but feed-by-*distance* in real mm needs it.
4. **`serial_485` transport blob** — on-wire confirmation of HEAD/crc placement, byte escaping,
   and retry/timeout behaviour (the `.so` is the actual byte-mover; not yet decompiled).
5. **`EXTRUDE_PROCESS` (`0x10`) / `EXTRUDE_PROCESS_MODEL2` (`0x13`) payloads** — whether the box's
   own canned feed routines take a length arg (the Model-A fallback). `communication_extrude_process`
   = `FUN_00079d34`, not yet decoded for its `data=[…]` build.
6. **`filament_rack_wrapper.cpython-39.so`** (207 KB) — the rack/spool side's role on the bus.
7. **AI waste-management hook** (`execute_toolhead_ai_waste_management`, ties to `usr/lib/yolov5/`)
   — in/out of scope for this control layer (decision pending).

**Closing 1–3 needs either a physically-attached CFS box with authorised serial capture (command
execution is NOT currently authorised — only read-only file SSH per CLAUDE.md) or a separate RE
pass on the `cfs0_*.bin` GD32 slave.** The *architecture* needed to build the open host control
layer is complete without them; only the final numeric constants are gated.

---

## 9. Evidence index

- `rootfs/usr/share/klipper/klippy/extras/auto_addr_wrapper.py` — readable framing/CRC/addressing spec.
- `rootfs/usr/share/klipper/klippy/extras/box.py` (+ `.pyc`), `config/F008/box.cfg`.
- `binaries/box_wrapper.cpython-39.so` — the RE target (also at the rootfs path).
- `evidence/2026-06-01_box_wrapper_strtab.tsv` (1855 names) · `..._methoddefs.tsv` /
  `..._methoddefs_all.tsv` (39 / 299 method→addr).
- `evidence/2026-06-01_ghidra_box_{decomp,import,protocol,cmdtable,modinit,modexec,modexec2,motor}.log`
  + the `*_box_protocol/`, `*_box_motor/`, `2026-06-02_*_box_motor_callers/` decompile folders.
- `scripts/extract_methoddefs.py`, `scripts/extract_strtab_relocs.py` — extraction tooling.
- Transcript scratch: `scratch/cfs_rs485_protocol.md`, `scratch/cfs_box_python_notes.md`.
</content>
</invoke>
