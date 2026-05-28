# K2 Plus → stock Klipper integration plan

Goal: drive the K2 Plus's existing **load-cell probing hardware** from
mainline (upstream) Klipper, without depending on Creality's proprietary
`prtouch_v3` modules. Frame the work as the smallest set of additions
needed to mainline + a config that wires it all together.

This plan rests on the RE writeup in `deliverables/prtouch_v3.md` —
specifically the hardware identification in §4 (CS1237 on nozzle MCU),
the trigger algorithm in §5, and the host/MCU protocol in §3/§6/§6c.

## 1. What we're integrating

Hardware (immutable, already on the printer):
- **Load-cell ADC** = CS1237 (Chipsea), 24-bit, 2-wire (clk + sdo).
- **Wired to the nozzle MCU** (GD32F303xB, 120 MHz):
  `clk_pin = nozzle_mcu:PB13`, `sdo_pin = nozzle_mcu:PB14`,
  optional `swp_out_pin = nozzle_mcu:PA15` (output).
- **Z stepper on the main MCU** (GD32F303xE, 120 MHz), with `!PC7` available
  as an input that — under Creality firmware — is wired to receive the
  nozzle MCU's swap-pin assertion (the v3 hardware-trigger line).
- The two MCUs talk to the host over the standard Klipper UART/USB.

These three constraints — CS1237, two-MCU split, optional GPIO-loopback
swap line — fully describe what mainline has to learn to support.

## 2. Gap analysis vs upstream Klipper

| Need | What mainline has today | Gap |
|---|---|---|
| 24-bit load-cell ADC driver | `hx71x` (HX711/HX717), `ads1220`, `ads131m0x` | **No CS1237** — must be added |
| MCU-side filter + trigger | `MCU_SosFilter` in `load_cell_probe.py` (drift HP + buzz LP + notch) | Compatible — uses generic sensor stream, no CS1237 assumption |
| Probe protocol | `load_cell_probe` ⇒ probe-protocol surface (probe_prepare / probe_finish / home_start / multi_probe_*) | Already what we want |
| Multi-MCU stop sync | `trsync` (inter-MCU "stop on trigger" via the MCU communication channel) | Works without a hardware swap line |
| Grams calibration | `counts_per_gram` + `trigger_force` (load_cell_probe) | Need a one-time calibration on the K2 Plus |
| Z-axis thermal comp | `axis_twist_compensation` (bed warp, not strictly thermal) | Approximate; accept drift or write a tiny helper |

The single hard gap is **CS1237 support**. Everything else is either already
there, or compensated for via existing mainline primitives.

## 3. The required new code

### 3.1 MCU driver — `src/cs1237.c` (new)

Bit-bang 2-wire CS1237 driver, modelled on mainline's `src/hx71x.c`:

- Same lifecycle hooks: `command_config_cs1237`, `command_query_cs1237`,
  `command_cs1237_state`, with the same kind of timer-driven sampling
  that hx71x.c uses to feed the generic sensor-streaming layer used by
  `load_cell.py`.
- Per CS1237 datasheet and confirmed first-party in the prtouch decomp:
  - **27 SCK clocks per read** (24 data + 3 trailing config-retention)
  - Sign-extend bit 23 to 32 bits
  - DRDY wait: `sdo == 0` (low) before clocking
  - Register write: 7-bit opcode `0x65`, then 8-bit cfg byte
  - Register read:  7-bit opcode `0x56`, then read 8 bits
  - cfg byte fields per datasheet: REF / GAIN / RATE / CHANNEL
- Sample rate / gain selected via a config field that maps to the
  CS1237 register byte (mainline pattern: expose human-friendly names
  like `sample_rate=1280` and `gain=128`).
- Plug into the same generic "sensor produces (tick, count) packets"
  contract that `hx71x`/`ads1220` already satisfy so that
  `load_cell.py` can consume it without changes.

Estimated size: comparable to `src/hx71x.c` (~300 lines C).

### 3.2 Host shim — `klippy/extras/cs1237.py` (new)

Tiny module that:

- Reads CS1237-specific config (pins, sample rate, gain).
- Allocates an MCU oid and emits `config_cs1237` / `add_cs1237` commands.
- Registers itself as a `load_cell`-compatible sensor (mirrors how
  `hx71x.py` exposes itself to `load_cell.py` via the `LoadCell`
  sensor-type registration).

Estimated size: ~100 lines Python.

### 3.3 Mainline MCU build for the two GD32s

- The mainline tree supports GD32F303 (under `src/gd32f303/`). Build two
  firmware images (one per MCU variant) with `cs1237.c` enabled.
- Compile the nozzle MCU firmware to include `cs1237.c` + the existing
  endstop/stepper/fan/etc. drivers it currently uses.
- Compile the main MCU firmware as a stock multi-MCU build (steppers,
  endstops, trsync, no special prtouch).
- Flash both via the existing CanBoot bootloaders that are already on the
  boards (the prtouch_v3 RE confirmed they're plain Klipper firmware with
  CanBoot — same flash path as any community-built K2 Plus mod).

### 3.4 Host config — printer.cfg

Replace the `[prtouch_v3]` section with stock-Klipper sections:

```
[mcu]
serial: /dev/serial/by-id/<main mcu>

[mcu nozzle_mcu]
serial: /dev/serial/by-id/<nozzle mcu>

[cs1237 toolhead_load_cell]
sample_rate: 1280       ; matches Creality's pres_cfg_regs:60 (1280 SPS / 128 gain)
gain:        128
clk_pin:     nozzle_mcu:PB13
sdo_pin:     nozzle_mcu:PB14

[load_cell toolhead_load_cell]
sensor_type: cs1237
sensor_orientation: normal     ; verify sign during calibration
counts_per_gram: <calibrated>  ; see §4 below
reference_tare_counts:         ; left blank — tared at runtime

[load_cell_probe]
sensor_type:    cs1237
trigger_force:  75     ; mainline default; tune to 30..150g range
tare_time:      0.0667 ; mainline default (4/60)
force_safety_limit: 2000
; Filter chain — start with these, refine per noise floor on the actual machine
drift_filter_cutoff_frequency: 2.0
buzz_filter_cutoff_frequency:  50
notch_filter_frequencies:      []   ; add 50/60 Hz if mains hum shows up

[probe]
; load_cell_probe registers itself as `probe` automatically (see
; klippy/extras/load_cell_probe.py:LoadCellPrinterProbe)
```

The Creality `prth_*` / `apax_*` / `pres_*` keys are dropped — none have
mainline analogs.

## 4. Calibration

The CS1237 path produces raw signed 24-bit counts; mainline wants grams.
One-time procedure (per machine):

1. Flash the new firmware, load the new config, restart.
2. With nothing on the bed, send `LOAD_CELL_TARE LOAD_CELL=toolhead_load_cell`.
3. Hang a calibrated weight (e.g. 200 g) from the nozzle.
4. `LOAD_CELL_CALIBRATE LOAD_CELL=toolhead_load_cell GRAMS=200` — the
   wizard records the count and writes `counts_per_gram` back to the
   config via `SAVE_CONFIG`.
5. Verify with `LOAD_CELL_READ LOAD_CELL=toolhead_load_cell` (live grams).
6. `LOAD_CELL_TEST_TAP` on a stationary bed to verify the tap detector
   trips at the configured `trigger_force` without false-positives during
   ambient vibration.

Sign check: if the calibrated value reads negative, set
`sensor_orientation: inverted`.

## 5. Multi-MCU trigger — drop the swap pin

Creality's swap pin (nozzle PA15 ⇒ main !PC7) is a hardware shortcut to
move the trigger-to-stop signal off the host. Mainline reaches the same
end via **trsync** — `load_cell_probe` already invokes trsync to stop the
Z stepper on contact, with the trigger decision happening in the nozzle
MCU's filter+threshold MCU code (the existing mainline `MCU_SosFilter`).

Concretely:
- The nozzle MCU detects the trigger (in the CS1237 sample stream).
- It sets a `trsync` flag.
- The main MCU is listening on the same `trsync`-coordinated channel and
  halts the Z stepper.
- The physical swap GPIO line on the board is simply left unused.

**No hardware change required.** The PA15↔!PC7 trace can stay; mainline
just won't drive it.

## 6. Optional extras and their mainline alternatives

Creality-only feature (in our RE) ⇒ mainline equivalent / alternative.

| Feature | Mainline alternative |
|---|---|
| `prth_tmp_comp` / `temp_non_linaer_*` (thermal Z drift comp) | Use `axis_twist_compensation` if needed for bed warp; for pure thermal drift, accept it or write a small `[delayed_gcode]` that re-runs G28 between layers |
| `bed_mesh_fall_comp_diagonal/_axis` (bed-sag comp) | Mainline `bed_mesh` already supports `relative_reference_index`; the diagonal/axis fall comp is a Creality empirical fudge — drop it or reproduce as a `bed_mesh_offset` config |
| `cmd_NOZZLE_CLEAR` (load-cell-aware wipe) | A regular `[gcode_macro NOZZLE_CLEAR]` that does the wipe — but without the load-cell-driven contact verification, you accept a fixed wipe pattern |
| `cmd_AUTO_APAX` (load-cell dynamic PA) | No mainline analog. Use manual `PRESSURE_ADVANCE_TUNE` test prints. (A new `[load_cell_pa]` module could be written, but it's a separate research effort.) |
| `cmd_PRTOUCH_PLATFORM_DET` | No mainline analog — drop |
| `probe_outlier_check` (mesh point re-probe) | Mainline `bed_mesh` has `relative_reference_index` + `BED_MESH_CALIBRATE PROFILE` workflow; outlier handling is "re-run if results look wrong" |
| `cmd_TEST_SWAP` (loopback test) | Not applicable in trsync world — there's nothing to test |

If any of these matter for your workflow, write them as `klippy/extras/`
modules separately. None are required to *probe*.

## 7. Risk and unknowns

- **CS1237 timing**: the prtouch decomp uses a ~10-iteration busy loop
  per SCK half-period. On the GD32F303 at 120 MHz that's a few hundred
  ns — well within the CS1237's max SCK frequency. Mainline's hx71x.c
  uses a similar bit-bang pattern; replicate the timing constants.
- **CS1237 datasheet bit fields**: `pres_cfg_regs: 60` decodes to
  1280 SPS / gain 128 (per Creality's inline note in printer.cfg). Verify
  against an actual CS1237 datasheet before mapping a "sample_rate" enum.
- **Sample sign**: the decomp sign-extends the 24-bit value; one of the
  `sensor_orientation` flag in mainline `load_cell.py` may need to flip
  the polarity depending on which load-cell wiring direction the K2 Plus
  uses.
- **CanBoot compatibility**: confirm the GD32F303 CanBoot bootloader
  shipped on the K2 Plus accepts a stock-Klipper image (it should — both
  are standard Klipper firmware). Test on one MCU before flashing both.
- **Loss of warranty / OTA updates**: flashing mainline replaces the
  Creality firmware. Document this for any user attempting the port.
- **APAX, NOZZLE_CLEAR variants, bed_mesh_fall_comp**: dropped. If the
  K2 Plus's printing performance regresses without these, recovering
  them is a separate (host-only Python) project.

## 8. Suggested work order

1. **Read the CS1237 datasheet end-to-end**; cross-check the 0x65/0x56
   command bytes and the `cfg_regs:60` decoding against our RE
   (§4 of `deliverables/prtouch_v3.md`).
2. **Write `src/cs1237.c`** modelled on `src/hx71x.c`. Test in
   isolation with the existing nozzle MCU's stock-Klipper build,
   no load_cell yet, just `LOAD_CELL_DIAGNOSTIC`-style raw reads.
3. **Write `klippy/extras/cs1237.py`** as the host sensor module.
4. **Calibrate** as in §4.
5. **Add load_cell_probe** to the config and verify `LOAD_CELL_TEST_TAP`
   trips on contact without false-positives.
6. **Run G28 Z** via the load-cell probe path and confirm repeatability
   (typical bar: <0.01 mm σ across 20 probes).
7. **Run BED_MESH_CALIBRATE** end-to-end. The mainline bed_mesh +
   load_cell_probe combo handles this with no Creality-specific code.
8. **(Optional)** Port any of the Creality extras you decide you need
   (see §6).

## 9. What "done" looks like

Mainline Klipper, with two ~400-line additions (`cs1237.c` + `cs1237.py`)
and a printer.cfg keyed to the K2 Plus pinout, performs:
- Z homing via the load cell on the nozzle MCU
- Bed mesh probing across the full bed
- Optional `LOAD_CELL_TEST_TAP` / diagnostic commands

…with no dependence on `prtouch_v3.py`, the `prtouch_v3_wrapper.so`, or
the `prtouch_v3.o` MCU object. Creality's proprietary host + MCU
modules can be removed from the install. The hardware swap pin trace
becomes a no-op (drop or leave floating).
