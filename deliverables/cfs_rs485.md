# Creality Filament System (CFS / "box") — RS485 control protocol

**Subsystem:** the K2 Plus multi-colour filament changer ("box"), an RS485-addressed
external unit (up to 4 boxes × 4 lanes) with its own `cfs0` GD32 slave MCU.
**Deliverable goal:** decode the host↔box RS485 protocol well enough to **replace the
closed host blob with an open-Python low-level control layer** — *feed-by-distance*, motor
run/stop, encoder read, cutter, buffer/filament sensors — and compose load/change/unload in
host macros (same philosophy as the prtouch host-blob replacement; community framing =
Happy Hare / AFC / ERCF).

**Status (2026-06-03):** transport + addressing + command catalog + payload-encoding +
control-model + **the motor/speed/encoder semantics** are now **DECODED (FACT)**. The three
numeric residuals that §8 (2026-06-02) called "live-capture-gated" were **closed statically by
reverse-engineering the `cfs0` slave firmware** (see `scratch/cfs0_slave_decode.md` and §6 below).
What remains is two *one-time hardware confirmations* (the direction sign + the counts→mm
calibration), not protocol unknowns. Branch `re/cfs-rs485-protocol`.

> **Read-path VALIDATED on live hardware (2026-06-03, migration 0024).** The user's K2 Plus has
> **four CFS boxes online** (addr `0x01`–`0x04`, model "R582"). A read-only pull of the stock
> `klippy.log` captured **1401 RS485 frames, 100% CRC-OK** against this spec's CRC — so framing,
> CRC, addressing, and the function-code catalog are confirmed on real silicon. The capture also
> corrected two response decoders: **`0x03` GET_REMAIN_LEN = 4 per-lane bytes** (e.g.
> `[100,100,0,100]`, not a single int) and **`0x0A` GET_BOX_STATE = a 6-byte status block**
> (`[temp?, humidity?, 0,0,0,0]`, not the 0–5 state enum). The motor/encoder *write* path is still
> unvalidated (no load/change occurred during the passive capture).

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

## 6. Payload semantics + control model  — FACT

> **Slave-side decode (2026-06-03) closed the numeric residuals.** The host blob only *sends*
> the bytes; the **`cfs0` GD32 slave firmware** *interprets* them, and it is readable (RT-Thread,
> base `0x08010000`). Reverse-engineering its RS485 dispatcher (`FUN_0801c080`, a `tbb` table at
> `0x0801c0b6`) and the motor/encoder handlers yields the exact semantics — full write-up in
> `scratch/cfs0_slave_decode.md`. **The box has two DC motors on AT8236/MS3791 H-bridges**
> (`FUN_08019ffc` = direction-GPIO + PWM-duty): **motor 0 = material/feed, motor 1 =
> connection/coupling**. Decoded handler payloads:
>
> | fn | op | data | semantics (FACT) |
> |---|---|---|---|
> | `0x06` | CTRL_MATERIAL_MOTOR_ACTION | `[slot_bitmask, act]` | slot = `1<<lane` (A–D = `0x01/02/04/08`); **act 0=stop, 1=run dir-0 (pwm=ctx[1]), 2=run dir-1 (pwm=ctx[6])** (`FUN_0801b9de`) |
> | `0x07` | CTRL_CONNECTION_MOTOR_ACTION | `[act]` | **act 0=stop, 1=run dir-0 (pwm=ctx[2]), 2=run dir-1 (pwm=ctx[7])** (`FUN_0801ba2a`) |
> | `0x09` | SET_MOTOR_SPEED | `[motor_sel, dir_sel, pwm]` | stores **PWM duty 0–255** for `(motor 0/1, dir 0/1)` (`FUN_0801bad6`) |
> | `0x0E` | MEASURING_WHEEL | `[sub]` | **sub 0 = reset/zero, sub 1 = read** → reply is a **4-byte BIG-ENDIAN** raw count (`FUN_0801bdca`) |
> | `0x03` | GET_REMAIN_LEN | `[slot]` | per-lane remaining length (`FUN_0801bd6a`) |
>
> So **act enum (both motors) = {0:stop, 1:dir-0, 2:dir-1}**; speed = PWM duty (0–255), set per
> (motor, direction); the encoder returns raw 4-byte big-endian counts. The slave decodes the
> one-hot slot bitmask to a lane index (`FUN_0801b98c` == host `ParseData.get_cmd_num`). The only
> hardware-confirmation items left: **which act physically feeds vs retracts** (H-bridge wiring,
> not in firmware) and the **counts→mm** factor (measuring-wheel circumference; the slave returns
> raw counts). Evidence: `evidence/2026-06-03_ghidra_cfs0_*`.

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

1. **~~Motor action byte values~~ — RESOLVED (2026-06-03, slave RE).** act = `{0:stop, 1:dir-0,
   2:dir-1}` for both `0x06`/`0x07` (`FUN_0801b9de`/`FUN_0801ba2a`). The host blob hid them
   (gcode-string + goto-soup callers), but the slave firmware that *interprets* them defines them
   plainly. See §6 + `scratch/cfs0_slave_decode.md`.
2. **~~`SET_MOTOR_SPEED` units~~ — RESOLVED.** `0x09 [motor_sel, dir_sel, pwm]` stores a **PWM
   duty byte 0–255** per (motor, direction) (`FUN_0801bad6`; AT8236/MS3791 H-bridge PWM).
3. **~~Encoder response layout~~ — RESOLVED (layout) / 1 calibration left.** `0x0E [1]` returns a
   **4-byte big-endian** raw count, `0x0E [0]` zeroes it (`FUN_0801bdca`). The slave sends **raw
   counts**; the **counts→mm** factor is a *host* calibration (measuring-wheel circumference /
   resolution) — measure one known feed on a real box and set `encoder_counts_per_mm`.
4. **DIRECTION SIGN (the one real residual)** — which act (1=dir-0 vs 2=dir-1) physically feeds
   filament *out* vs *retracts* it. The firmware only toggles a GPIO (`FUN_0801d078`); the
   filament direction depends on H-bridge wiring. The feeder enum (`FEEDER_DIR_OUT/IN`) *suggests*
   dir-0 = out, but act-codes (1/2) ≠ task-codes (0/1) — **HYPOTHESIS, confirm on a box** (run act
   1, watch the filament). `cfs.py` gates motor commands behind `motor_constants_verified` until
   this + (3) are set.
5. **`serial_485` transport blob** — on-wire confirmation of HEAD/crc placement, byte escaping,
   retry/timeout (the `.so` is the byte-mover; not decompiled — not needed, we reuse it).
6. **`EXTRUDE_PROCESS` (`0x10`) / `MODEL2` (`0x13`) payloads** — the box's own canned feed
   (Model-A reference); `communication_extrude_process` = `FUN_00079d34`, not decoded. Not needed
   for the primitive control layer.
7. **`filament_rack_wrapper.cpython-39.so`** (207 KB) — rack/spool side's bus role.
8. **AI waste-management hook** — in/out of scope (decision pending).

**The protocol RE is complete** (transport + addressing + catalog + payload + the motor/speed/
encoder semantics, all FACT). The only items that need a physical box are the **direction sign**
(item 4) and the **counts→mm calibration** (item 3) — two one-time confirmations, both already
wired as config in `cfs.py` (`feed_act`, `encoder_counts_per_mm`).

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
