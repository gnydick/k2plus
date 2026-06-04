# CFS RS485 protocol — decoded (transport + addressing)

**Status:** transport + addressing layers **DECODED** (FACT — from readable Python +
first-party decomp), 2026-06-01, branch `re/cfs-rs485-protocol`. The box-app **command
catalog** (which `function_code` = which box operation) is the remaining sub-task (in the
`box_wrapper` blob's `communication_*` methods).

## Stack (3 layers)

```
box_wrapper.so  BoxAction.send_data(self, addr, cmd, timeout, state, data, report_err)
   |  builds the box-app command (function_code = cmd, payload = data)
serial_485.so   cmd_send_data_with_response(data_send, timeout, ...)   [transport, blob]
   |  prepends HEAD(0xF7), appends CRC8; drives /dev/ttyS6 @460800
RS485 bus  ->  cfs0 GD32 slave(s) (+ closed-loop / belt-tension motor slaves)
```
`auto_addr_wrapper.py` (READABLE) speaks the SAME framing for device addressing, so it is the
authoritative spec for the wire format below.

## Wire frame  (FACT — `auto_addr_wrapper.py` `DataPackage` + `data_handler` response parse)

```
+------+-----------+--------+--------+---------------+-----------+--------+
| HEAD | slave_addr| length | status | function_code | data[0..n]| crc8   |
| 0xF7 |   1 B     |  1 B   |  1 B   |     1 B       |   n B     |  1 B   |
+------+-----------+--------+--------+---------------+-----------+--------+
```
- **HEAD** = `0xF7` (`PACK_HEAD`).
- **length** = `len(data) + 3`  (counts status + function_code + data + crc).
- **status** = `0x00` = `STATUS_OK` (response carries the slave's status).
- **crc8** = CRC-8, **poly `0x07`, init `0x00`, MSB-first, no reflect/xorout** (`crc8_cal`),
  computed over **`[length, status, function_code, *data]`** (excludes HEAD, slave_addr, crc — per `cal_pack_crc`).
- Response is the same shape: `data_handler` unpacks `ret = [head, slave_addr, length, status,
  function_code, *data, crc]`. So HEAD + slave_addr sit OUTSIDE the CRC.
- `send_package` hands `[slave_addr, length, status, function_code, *data]` to `serial_485`,
  which adds HEAD + crc on the wire (the transport blob is the actual byte mover — a bus capture
  would confirm head/crc placement end-to-end; CRC *definition* is already FACT from `crc8_cal`).

Reference CRC (Python, from `crc8_cal`):
```python
def crc8(buf):              # poly 0x07, init 0
    crc = 0
    for b in buf:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x07) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF
    return crc
# frame crc = crc8([length, status, function_code, *data])
```

## Addresses & device types  (FACT — `auto_addr_wrapper.py`)

| Device type | id | addr range | broadcast |
|---|---|---|---|
| **MB** material box (CFS) | 1 | `0x01–0x04` | `0xFE` |
| CLM closed-loop motor | 2 | `0x81–0x84` | `0xFD` (defined, currently disabled) |
| BTM belt-tension motor | 3 | `0x91–0x92` | `0xFC` (defined, disabled) |
| global broadcast | — | — | `0xFF` |

Only **MB** is active in `dev_table_map_table` (CLM/BTM commented out). Up to 4 boxes.

## Addressing function codes  (FACT)

| function_code | name | purpose |
|---|---|---|
| `0xA0` | CMD_SET_SLAVE_ADDR | assign an address to a slave (by uniid) |
| `0xA1` | CMD_GET_SLAVE_INFO | broadcast discovery → slave returns dev_type/mode/uniid |
| `0xA2` | CMD_ONLINE_CHECK | periodic liveness check |
| `0xA3` | CMD_GET_ADDR_TABLE | read back the slave's address mapping |
| `0x0B` | CMD_LOADER_TO_APP | jump slave from bootloader → application |

**Addressing ack payload** = `[dev_type, mode, *uniid]` (`FcAckData`; `mode` 0=APP, 1=LOADER).
**Handshake:** broadcast `GET_SLAVE_INFO` → collect uniids → `addr_allocate` (prefers the
previously-saved uniid↔addr mapping persisted in `[auto_addr] mb_addr_table_uniids`) →
`SET_SLAVE_ADDR` → ack flips the slot ONLINE; `ONLINE_CHECK` keeps it alive; uniid↔addr table is
saved via `CXSAVE_CONFIG`.

## Box-app command interface  (FACT — methoddef + send_data signature)

`BoxAction.send_data(self, addr, cmd, timeout, state, data, report_err)` — `cmd` becomes the
frame's `function_code`, `data` the payload, `addr` the target box. Every `communication_*`
method is a thin wrapper that calls `send_data` with a specific `cmd` byte. Recovered addresses
(Ghidra, `evidence/2026-06-01_box_wrapper_methoddefs.tsv`):

| method | fn @ Ghidra |
|---|---|
| `send_data` (impl `FUN_0017dcd4`) | wrapper `0x0018e49c` |
| `cmd_send_data` / `BOX_SEND_DATA` (raw gcode) | `0x000ce680` |
| `motor_send_data` | `0x0008d428` |
| `communication_get_rfid` | `0x000765c0` |
| `communication_get_remain_len` | `0x00075e18` |
| `communication_get_buffer_state` | `0x00076d34` |
| `communication_set_pre_loading` | `0x0017bfa0` |
| (+ get_box_state/mode, extrude/retrude_process, get_version_sn, get_hardware_status, …) | see tsv |

## Evidence
- `rootfs/usr/share/klipper/klippy/extras/auto_addr_wrapper.py` (readable) — `DataPackage`,
  `crc8_cal`/`cal_pack_crc`, `data_pack`/`send_package`/`data_handler`, the CMD_*/addr constants.
- `evidence/2026-06-01_box_wrapper_methoddefs.tsv` (39 method→addr) + `..._strtab.tsv` (1855 names).
- `evidence/2026-06-01_ghidra_box_protocol/` (78 decompiled fns incl. `send_data` wrapper `FUN_0018e49c`).
- Tooling: `scripts/extract_methoddefs.py` (new), `scripts/extract_strtab_relocs.py`.

## Command catalog — RESOLVED (operation → function_code)  [FACT]

The full box-app command table (the `Box_cmd` module dict, built in the module-exec
`FUN_00028698`; codes stored as 1-char `chr(code)` strings, read from `.rodata`):

| function_code | operation | function_code | operation |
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
(see §addressing), `0x12` reserved/unused. **Bold = the low-level primitives for the
feed-by-distance control goal** (motor action + speed + encoder). The earlier "interned-int"
guess was wrong — codes are `chr(code)` strings; `Box_cmd` is the dict named at slot
`0x001f8858`. Extraction: `FUN_00028698` `_PyDict_NewPresized(0x14)` block → 20
`PyDict_SetItem(Box_cmd, key, chr(code))`, value byte read from the value-slot strtab string.

### (superseded scratch text below — kept for the method)

The box-app `function_code` for each operation is **not** an inline literal. Traced from
`communication_get_rfid` impl (`FUN_0007603c`):

```
cmd  = <module-level dict @ slot DAT_001f8858>["GET_RFID"]     # operation name -> code byte
data = self.parse.parse_num_to_byte(n)                          # payload encoder (num->bytes)
self.send_data(addr, cmd, timeout, data=data)
```

So the catalog is a **single module-level dict** (Cython global at Ghidra `0x001f8858`) mapping
operation-name → code byte, built once in the module-init. Helpers on the `ParseData` class:
- `ParseData.__init__` is a **no-op** (`FUN_0003de68` returns None) — the table is class/module
  level, not instance state.
- `ParseData.get_cmd_num` (`FUN_00044560`) is a **slot/lane bitmask decoder** (tests bits 0-3 of
  a value → which of the 4 box lanes A/B/C/D it targets) — NOT the code table.
- `ParseData.parse_num_to_byte` / `parse_num_string_to_byte` — payload (int/str → byte list).
- `ParseData.get_key_from_value` — reverse map (code → name).

**Operation keyspace (FACT — strtab, ~30 keys):** GET_RFID, GET_REMAIN_LEN, GET_BUFFER_STATE,
GET_BOX_STATE, GET_BOX_MODE, SET_BOX_MODE, GET_FILAMENT_SENSOR_STATE, GET_HARDWARE_STATUS,
GET_VERSION_SN, PRELOADING, CREATE_CONNECT, CTRL_CONNECTION_MOTOR_ACTION,
CTRL_MATERIAL_MOTOR_ACTION, MEASURING_WHEEL, EXTRUDE, EXTRUDE_PROCESS, RETRUDE, RETRUDE_PROCESS,
BUFFER, FLUSH_ARRAY, FLUSH_LENGTH, MODE, CONNECTION(S), … (+ EXTRUDE_ERR*/RETRUDE_ERR* = result
states, CR_BOX_* = flush/gcode-generation tokens, 6-hex = filament RGB colors — all distinct
from the wire codes).

**The one piece still missing = the literal `name → byte` values.** They are interned-int
constants set into the `0x001f8858` dict by the module-init (`__pyx_pymod_exec_box_wrapper`).

## Payload semantics + the feed-by-distance control model  [decoded 2026-06-01]

**Argument encoding (FACT).** `ParseData.parse_num_to_byte(n)` (`FUN_000ac46c`) =
`bytes([n])` — each command argument is encoded as a **single byte (0–255)**.
`parse_num_string_to_byte` handles multi-byte values (for the >255 cases; layout TBD).

**Motor primitives (FACT).** The motors are driven by a **1-byte action code**, not a distance:
- `BoxAction.communication_ctrl_connection_motor_action(self, addr, act)` →
  `data = bytes([act])`, `function_code = 0x07`. The connection (CLM) motor does discrete actions.
- The **material** feed motor (`CTRL_MATERIAL_MOTOR_ACTION` 0x06) and `SET_MOTOR_SPEED` (0x09) go
  through the generic `BoxAction.motor_send_data(self, data, cmd, addr, state, timeout)` — the
  caller supplies `cmd` + a 1-byte `data` (act / speed). No dedicated `communication_*` method.
- `act` / speed code values (run / stop / dir; speed units) live in the callers — TBD (or settle
  by a live bus capture).

**Encoder reads (FACT).** Separate query commands, not motor feedback:
- `communication_measuring_wheel(self, addr)` (`0x0E`) — bare encoder query → reading in response.
- `communication_get_remain_len(self, num, addr)` (`0x03`) — per-slot (`num`) remaining length.
- Decoded by `ParseData.get_measuring_wheel` / `get_remain_len` (`FUN_000aa798`) — dense
  string-formatting goto-soup; the **counts→mm calibration** is not cleanly transcribed and is best
  confirmed by a live capture (not behaviorally needed to drive the loop).

### ⇒ Control model = **B (host-side closed loop)** — matches the user's vision
There is **no box-side "feed N mm" motor primitive**: the motor commands carry a 1-byte action
code, and distance comes from a *separate* encoder query. So an open host `cfs.feed(mm)` is:
```
ctrl_material_motor_action(addr, act=RUN)   # + set_motor_speed(addr, speed)
loop: d = measuring_wheel(addr)             # poll the encoder
      if d >= target: break
ctrl_material_motor_action(addr, act=STOP)
```
i.e. the host runs the motor + reads the encoder + stops — exactly "feed 2 m, read distance fed."
(A box-side alternative may exist via `EXTRUDE_PROCESS` 0x10 if it takes a length — not yet
decoded; useful as a reference/fallback, but not required for the primitive control we want.)

## RESIDUALS CLOSED → slave firmware RE (2026-06-03, migration 0023)

The three numeric residuals below ("Remaining" item 1) were **closed statically** by RE'ing the
`cfs0` GD32 slave firmware — see `scratch/cfs0_slave_decode.md`. act = {0=stop,1=dir0,2=dir1};
speed = PWM 0-255 via `0x09 [motor,dir,pwm]`; encoder = `0x0E [0=reset|1=read]` → 4-byte
big-endian counts. Only the direction *sign* + counts→mm calibration need a live box now. `cfs.py`
updated to the real protocol.

## GRADUATED → `deliverables/cfs_rs485.md` + migration 0019 (2026-06-02)

This scratch is now consolidated into the deliverable and recorded in the portable ledger
(`understanding/migrations/0019_cfs_rs485_protocol_decoded.md`, topic `cfs_rs485`). The
deliverable is the HEAD; this file stays as the decode log.

## Remaining (next sub-steps, in order) — re-prioritised for the feed-by-distance goal

Transport + addressing + the full command catalog + payload-encoding + control-model are now
DECODED. The remaining items are **numeric-only** and (1–2) are **live-capture-gated** —
verified 2026-06-02, see below.

1. **Motor act/speed byte VALUES** (the gating numerics for "feed 2 m"):
   - `CTRL_MATERIAL_MOTOR_ACTION` (0x06) / `SET_MOTOR_SPEED` (0x09): the literal run/stop/dir
     codes + speed units. **VERIFIED NOT STATICALLY RECOVERABLE (2026-06-02):** decompiled the
     candidate callers — `make_material_loose` (`FUN_0006a520`) composes **gcode strings**
     (`PyUnicode_Format` + attribute dispatch), NOT raw `motor_send_data`; `check_speed_and_extrude`
     (`FUN_00093a70`) tail-calls a body (`func_0x0009328c`) in format-string goto-soup; and
     `motor_send_data` body (`FUN_0008c87c`) is pure frame assembly with no literals. ⇒ settle by
     a **live RS485 bus capture** or by decoding the **`cfs0` GD32 slave firmware**.
     Evidence: `evidence/2026-06-02_ghidra_box_motor_callers/`.
   - `MEASURING_WHEEL` (0x0E) / `GET_REMAIN_LEN` (0x03): response encoding → encoder counts and
     the counts→mm calibration (`get_measuring_wheel` `FUN_001ca584`, 38 KB goto-soup). The host
     poll loop works on raw counts; real-mm feed needs the factor. Same gate.
2. **`serial_485` transport blob:** confirm head/crc placement + escaping/retry on the wire.
3. **`filament_rack_wrapper`** role on the bus.
4. **`EXTRUDE_PROCESS`/`EXTRUDE_PROCESS_MODEL2`** (0x10/0x13) payloads — the box's own model-A
   feed routines (`communication_extrude_process` `FUN_00079d34`); useful as a reference/fallback.
5. **Course chapter** for CFS (no coverage yet — next operation, per migration 0019).
