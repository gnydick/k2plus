# CFS `cfs0` slave firmware — decode (closes the 3 numeric residuals)

**Status:** the `cfs0` GD32 slave firmware RE **closes all three live-capture-gated residuals
statically** (motor act codes, speed encoding, encoder read), 2026-06-03, branch
`re/cfs-rs485-protocol`. The host-side decode (`deliverables/cfs_rs485.md`) said these were
"not statically recoverable from the host blob" and "live-capture-gated" — true of the *host*
blob, but the **slave** firmware (which interprets the codes) defines them, and it is readable.

## Image facts (FACT)

- File: `rootfs/usr/share/klipper/fw/cfs/cfs0_050_G30-cfs0_000_142.bin` (174820 B). The `G30`
  and `G32` bins are **byte-identical** (same app; the version pairs only differ in their
  bootloader). RE one, covers both.
- **ARM Cortex-M (GD32), RT-Thread** (`rt_ringbuffer`, `rt_timer`, MSH shell `_msh_exec_cmd`).
- **App load base = `0x08010000`** (64 KB bootloader at `0x08000000` below). Determined by the
  reset vector `0x0801a640` landing exactly on a `push {r4-r6,lr}` prologue at base `0x08010000`
  (file off `0xa640`), preceded by the prior function's `pop {r4-r6,pc}`. The vector-table seed
  created 70 handlers; analysis succeeded. Tooling: `ghidra_scripts/SeedCortexMVectors.java`.

## RS485 command path (FACT)

- Frame validator `FUN_08017730`: `head==0xF7`, `addr ∈ {0xFF, 0xFE, my_addr}`, `length-3 < 0x62`
  (≤100, = `MAX_DATA_LEN`). (Inlined — no direct callers.)
- **Box-command dispatcher `FUN_0801c080`.** Receives the validated frame **head-stripped**:
  `f[0]=addr, f[1]=length, f[2]=status, f[3]=function_code, f[4..]=data[0..]`. Logs
  `get_cmd_0x%x`. Each handler first validates the length field via
  `FUN_0801b9c6(cmd, f[1], expected_len)`, then acts, then replies via
  `FUN_0801b8f6(cmd, status, data, len)` (builds `0xF7 | addr | len | status | fn | data | crc`).
- Opcodes `0x00–0x0F` dispatch through a **`tbb` jump table at `0x0801c0b6`** (Ghidra couldn't
  recover it; read manually). Opcodes `0x10+` are inline `if/switch`. (`0x14 GET_VERSION_SN`
  builds `"142"` = the app version — confirms the frame indexing.)
- The lane selector `FUN_0801b98c` converts a **one-hot slot bitmask → lane index**
  (`0x01→0, 0x02→1, 0x04→2, 0x08→3`; matches host `ParseData.get_cmd_num`).

## The motor/encoder primitives — RESIDUALS CLOSED (FACT)

Two motors: **motor 0 = material/feed**, **motor 1 = connection/coupling**. Drivers are
**AT8236 / MS3791** DC H-bridges: `FUN_08019ffc(motor, dir, speed)` = `FUN_0801d078(motor, dir)`
(**direction GPIO**) + `FUN_0801ce20(motor, pwm)` (**PWM duty**). So **speed = PWM duty (0–255)**,
**direction = a GPIO level (dir 0 / dir 1)**.

| fn | op | handler | data layout | semantics |
|---|---|---|---|---|
| `0x06` | CTRL_MATERIAL_MOTOR_ACTION | `FUN_0801b9de` | `[slot_bitmask, act]` (len=5) | slot = `0x01/02/04/08` (lane A–D); **act: 0=stop, 1=run dir-0 (pwm=ctx[1]), 2=run dir-1 (pwm=ctx[6])** |
| `0x07` | CTRL_CONNECTION_MOTOR_ACTION | `FUN_0801ba2a` | `[act]` (len=4) | **act: 0=stop, 1=run dir-0 (pwm=ctx[2]), 2=run dir-1 (pwm=ctx[7])** |
| `0x09` | SET_MOTOR_SPEED | `FUN_0801bad6` | `[motor_sel, dir_sel, pwm]` (len=5, reads 3 data B) | stores **PWM duty (0–255)** for `(motor 0/1, dir 0/1)` → `ctx[1/6/2/7]` |
| `0x0E` | MEASURING_WHEEL | `FUN_0801bdca` | `[sub]` (len=4) | **sub 0 = reset/zero** (`FUN_08018598`); **sub 1 = read** (`FUN_0801840a`) → reply is a **4-byte BIG-ENDIAN** raw count |
| `0x03` | GET_REMAIN_LEN | `FUN_0801bd6a` | `[slot]` (len=4) | per-slot remaining length |

**⇒ The three residuals are CLOSED (FACT, firmware-decoded):**
1. **Motor act codes** = `{0: stop, 1: run dir-0, 2: run dir-1}` for both 0x06 and 0x07. (Invalid
   act → status=1 error reply; running while busy → status=3.)
2. **Speed encoding** = a raw **PWM duty byte 0–255**, set per `(motor, direction)` via `0x09
   [motor_sel, dir_sel, pwm]`; the motor then runs at that stored duty when actioned via 0x06/0x07.
3. **Encoder** = a 32-bit counter, `0x0E [1]` reads it as **4 bytes big-endian**, `0x0E [0]`
   zeroes it. (The slave returns **raw counts**; counts→mm is a *host* calibration = measuring-wheel
   circumference / counts-per-rev — not a firmware constant.)

## One residual remains (sign only), and it's a 1-line live check
**Which physical filament direction (feed-out vs retract) is act 1 (dir-0) vs act 2 (dir-1)** is
NOT determinable from firmware (it's H-bridge wiring; `FUN_0801d078` just toggles a GPIO). The
feeder enum strings (`FEEDER_DIR_OUT`/`FEEDER_DIR_IN`, `task_tset 0(out)/1(back)`) *suggest*
dir-0 = out/feed, but the act codes (1/2) ≠ task codes (0/1), so this is a **HYPOTHESIS**: confirm
on a real box (run `act 1`, watch which way filament moves). The protocol enum itself is FACT.

## Other context recovered (FACT, not on the host side)
- Box **state enum** (`FUN_0801c7e4`): 0=IDLE, 1=PRELOAD, 2=PRINT, 3=RELOAD, 4=ERROR, 5=TEST
  (→ `GET_BOX_STATE 0x0A` / `GET_BOX_MODE` semantics).
- **DES** crypto (`FUN_080200fc` = DES key schedule) + **RFID** auth (`FM176xx`/`FM15L013`,
  `RFID_authentication`) — the box authenticates filament spools.
- A `bl24cxx` I2C **EEPROM** (the `0xA0/0xA1` false-positives were its I2C R/W addresses).
- Feed state machine: `cmd_parse_out_stage1`/`back_stage2`, `detooth`, `pretension` gating,
  `motor_blocked_detect` (stall), `tim_rotational_speed_detect` (MS3791 FG speed feedback).

## Evidence
- `evidence/2026-06-03_ghidra_cfs0_import_scan.log` (seed + scan), `..._boxdispatch/FUN_0801c080@*.c`
  (dispatcher), `..._handlers/` (the 6 handler fns: `FUN_0801b9de/ba2a/bad6/bdca/bd6a/b98c`),
  `..._rs485_motor/` (state + motor drive `FUN_08019ffc`).
- `ghidra_scripts/SeedCortexMVectors.java`, `ScanImmediates.java`, `FindCallers.java` (new).
- Ghidra project: `ghidra_proj_cfs0/` (raw bin @ `0x08010000`, `ARM:LE:32:Cortex`).
</content>
