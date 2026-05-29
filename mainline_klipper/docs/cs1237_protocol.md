# CS1237 protocol reference

The single-paragraph version: CS1237 is a Chipsea 24-bit, single-channel
load-cell ADC with selectable sample rate (10/40/640/1280 Hz) and PGA
gain (1/2/64/128). The host bit-bangs a 2-wire interface (SCK + a single
shared data line) to read samples and to write a one-byte configuration
register. The 24-bit sample is signed and emitted MSB-first; the chip
asserts DRDY by pulling the data line low when a conversion is ready.

This document is what `src/sensor_cs1237.c` implements, with cross-references to
the RE evidence in `../../deliverables/prtouch_v3.md` so anyone reviewing
the driver can verify each step against both the public datasheet and
known-working production firmware.

## Pin and signal map

| Signal | Direction (vs MCU) | Notes |
|---|---|---|
| SCK | MCU → CS1237 | MCU drives clock unconditionally |
| SDO / DRDY | normally CS1237 → MCU | MCU drives during opcode + cfg-byte transmission only |

On the K2 Plus:
- `SCK` is at `nozzle_mcu:PB13`
- `SDO / DRDY` is at `nozzle_mcu:PB14`

Pulling SCK low and waiting for SDO to go low is how the host detects
"new conversion ready" (DRDY assertion).

## Configuration register (1 byte)

Layout MSB → LSB:

| Bit | Field | Values |
|---|---|---|
| 6 | REFO  | 0 = REFO pin tri-stated; 1 = chip drives REFO with internal reference |
| 5–4 | SPEED | 00=10 Hz, 01=40 Hz, 10=640 Hz, 11=1280 Hz |
| 3–2 | PGA  | 00=gain 1, 01=gain 2, 10=gain 64, 11=gain 128 |
| 1–0 | CH    | 00=ChA (the only meaningful value on the single-channel CS1237) |

The K2 Plus runs `0x3C` = `0b00111100`:
- REFO=0, SPEED=11 (1280 Hz), PGA=11 (128), CH=00

Bit layout **verified against three live `pres_cfg_regs` values** (2026-05-28):
`60`=1280/128, `44`=640/128, `56`=1280/64 — the only layout consistent with all
three is SPEED at bits[5:4] and PGA at bits[3:2]. (An earlier draft placed them at
[6:5]/[4:3], which would have encoded 1280/128 as `0x78` and mis-configured the
chip; corrected in `klippy/extras/cs1237.py`.) This matches the Creality config
value `pres_cfg_regs: 60` (decimal) and the inline comment in their printer.cfg
("60 (1280/128) 44 (640/128)") — confirmed against
`deliverables/prtouch_v3.md` §4 and against the CS1237 datasheet's
register-format table.

## Operations

### Normal sample read (27 SCK pulses total)

1. Pull SCK low.
2. Wait for DRDY: poll until SDO reads 0. Timeout if it takes longer
   than a few sample periods (driver uses 5 ms).
3. Issue **24 SCK pulses**, sampling SDO on the high phase of each.
   Build a 24-bit MSB-first integer from the bits read.
4. Issue **3 trailing SCK pulses**. These tell the CS1237 to keep its
   current rate/gain selection for the next conversion. (The chip uses
   pulse counts after the 24 data bits to differentiate "stay on this
   config" from "enter register-access mode" — see write/read below.)
5. Sign-extend bit 23 of the 24-bit value to bit 31.

### Write configuration register

1. Pull SCK low.
2. Wait for DRDY.
3. Issue 24 SCK pulses to clock out the current sample (discarded by
   the driver during a register write — the sample is captured but
   not pushed to the host stream, since the chip is mid-reconfiguration).
4. Switch SDO from input (chip driving) to output (host driving).
5. Clock out the 7-bit opcode `0x65`, MSB first (one pulse per bit, with
   host SDO bit set at SCK low → SCK high → bit valid for chip to read).
6. Issue **one "gap" SCK pulse** with SDO untouched. The CS1237 uses
   this gap clock to register the opcode and prepare for the byte.
7. Clock out the 8-bit configuration byte, MSB first.
8. Switch SDO back to input (release to the chip).
9. Issue **one finishing SCK pulse** to commit.

### Read configuration register

Same as write through step 5, but with opcode `0x56`. Then:

6. Issue one "gap" SCK pulse.
7. Switch SDO back to input (release to the chip — the chip will drive
   it for the readback).
8. Issue 8 SCK pulses, sampling SDO on the high phase of each. Build
   the byte MSB-first.
9. Issue one finishing SCK pulse.

The driver uses register-read to **verify a register-write took effect**:
after writing the target cfg byte, the next conversion cycle reads it
back and compares. The state machine retries until they match (clears
the `CFG_DIRTY` flag only on confirmed match).

## Timing

Per CS1237 datasheet:
- `t_SCK_min` (minimum clock period): ≈100 ns (10 MHz max)
- `t_setup` (data setup before SCK rising): tens of ns
- `t_hold` (data hold after SCK rising): tens of ns
- Conversion settling time depends on rate: ~1 ms at 1280 Hz

The driver uses a small NOP-spin (24 NOPs at 120 MHz ≈ 200 ns per SCK
half-cycle = 400 ns SCK period = 2.5 MHz clock rate). Generous; well
under the chip's max and well over the per-bit setup/hold minima.

## RE cross-reference

Each protocol detail in `src/sensor_cs1237.c` was verified against the first-
party Ghidra decompilation of Creality's `prtouch_v3.o`. Relevant
addresses in `evidence/2026-05-27_ghidra_prtouch_v3/`:

| Driver feature | RE evidence file | What it shows |
|---|---|---|
| Write opcode `0x65` | `pres_csx_w_cfg@00010154.c` | Literal `0x65` clocked out 7 bits MSB-first |
| Read opcode `0x56` | `pres_csx_r_cfg@000103e8.c` | Literal `0x56` clocked out 7 bits MSB-first |
| 27-clock normal read | `pres_get_datas@0001066c.c` | Inner loop `iVar4 = 0x1b` (= 27 iterations) |
| `>>3` + sign-extend | `pres_get_datas@0001066c.c` | `uVar2 = uVar3 >> 3; if (uVar3 * 0x20 < 0) … | 0xff000000` |
| DRDY wait | `pres_get_datas@0001066c.c` | `if (gpio_in_read(sdi_pin) != 0)` check with timer-based timeout |
| Cfg write/verify handshake | `prtouch_pres_task@00010e50.c` | Alternates `pres_csx_w_cfg` / `pres_csx_r_cfg` until `reg_vals[0] == cfg_regs` |

If you need to chase any of these to source, the full DAT → identifier
map is at `evidence/2026-05-27_prtouch_v3_so_strtab.tsv` (1335 entries).
