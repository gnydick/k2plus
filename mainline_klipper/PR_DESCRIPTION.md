# PR: Add CS1237 24-bit load-cell ADC support + optional load-cell extras

## Summary

This change adds support for the Chipsea **CS1237** 24-bit load-cell ADC,
the chip Creality picked for the K2 Plus toolhead (and which appears in
several other recent load-cell-equipped printers). Mainline already
supports HX711/HX717 (`hx71x`), ADS1220, and ADS131M0x as load-cell
front-ends; CS1237 is the one remaining widely-used chip with no
in-tree driver. After this PR, owners of any printer using a CS1237 can
configure `[load_cell]` / `[load_cell_probe]` with `sensor_type: cs1237`
the same way they would with HX711.

The PR is split into two layers:

1. **Core driver — proposed for upstream merge** (`src/cs1237.c`,
   `klippy/extras/cs1237.py`). Mainline-style, generic, no
   printer-specific assumptions. ~400 lines total. This is what we'd
   like reviewed and merged.

2. **K2-Plus-specific feature ports — separate, opt-in extras**
   (everything else under `klippy/extras/load_cell_*.py`,
   `klippy/extras/bed_mesh_*.py`, etc.). These reproduce Creality's
   load-cell-related host-side features (thermal Z compensation, bed-sag
   correction, mesh outlier reprobing, regional mesh, dynamic Pressure
   Advance via the load cell, etc.) as small standalone Klipper modules.
   They depend only on the core driver and on existing mainline
   infrastructure (`load_cell`, `load_cell_probe`, `bed_mesh`, `trsync`).
   We're including them here for visibility and for K2 Plus users, but
   we'd be happy to split this into a separate downstream package if the
   maintainers prefer a smaller core PR.

## What's in the core driver

- 27-clock 2-wire read, 24-bit signed, MSB-first.
- Register write opcode `0x65`, register read opcode `0x56`.
- Configurable sample rate (10/40/640/1280 SPS) and PGA gain (1/2/64/128)
  via a generic `sample_rate:`/`gain:` config interface that maps to the
  CS1237 config-register byte under the hood.
- DRDY wait with a 5 ms timeout; sentinel sample on timeout so the host
  sample stream stays time-aligned with the configured cadence.
- Self-verifying register handshake: on first start, the host's requested
  cfg byte is written, then read back; we don't begin streaming samples
  until the readback matches. Catches wiring issues at start of run.
- Standard `sensor_bulk` streaming, so `load_cell.py` consumes it without
  any change.

The protocol details are taken from the public CS1237 datasheet and were
independently cross-checked against a reverse engineering of Creality's
prtouch_v3 firmware (which also drives a CS1237). Every protocol step —
opcodes, clock counts, gap-clock placement, sign-extension — agrees
between the datasheet and the production firmware.

## What the feature extras add

Each is a small (50–250 line) self-contained module. None are required
for basic CS1237 probing; users opt into each via a printer.cfg section.

| Module | Purpose |
|---|---|
| `load_cell_swap_trigger` | Port of Creality's hardware GPIO trigger output (sub-µs inter-MCU trigger latency). Optional — `trsync` covers the same correctness guarantee at slightly higher latency. |
| `load_cell_thermal_comp` | Per-target-temperature Z compensation (linear curve or quadratic non-linear). Cumulative-heating-time bucket selector for age-tracking. |
| `bed_mesh_fall_comp` | Empirical bed-sag corrections via diagonal-band and 3×3 axis-grid additions to the probed matrix. |
| `load_cell_outlier_check` | 3×3-neighbourhood outlier rejection on the probed matrix, with re-probe via a 5-row policy matrix. |
| `load_cell_g28_precise` | Multi-sample-median G28 Z with retry-on-variance and thermal-comp integration. |
| `load_cell_test_swap` | Hardware loopback verifier for the inter-MCU swap-pin wire. |
| `bed_mesh_cal_loop` | Repeated `BED_MESH_CALIBRATE` runs with per-iteration CSV logging for stability characterisation. |
| `regional_mesh` | Restricts `BED_MESH_CALIBRATE` to mesh points overlapping the XY envelope of a specific gcode file. |
| `load_cell_platform_det` | Probes configured slot positions to detect platform / build-plate presence. |
| `high_low_temp_leveling` | Captures mesh at two bed temperatures and installs a thermally-corrected mesh. |
| `load_cell_nozzle_clean` | Load-cell-aware nozzle wipe routine (probes for a clean reference Z, then drags through a randomised path). |
| `load_cell_fan_disturb` | Reduces toolhead-fan speeds during probing to suppress vibration coupling into the load cell. |
| `load_cell_wave_debug` | Live UDP streaming of pressure samples for host-side plotting. |
| `load_cell_pa_tune` | Dynamic Pressure Advance auto-tuning via load-cell-back-pressure regression. Includes the MCU helper `src/load_cell_apax.c` for synchronized (tick, pres, e-step-interval) capture. |

The K2 Plus + this package gives full feature parity with Creality's
shipped `prtouch_v3` stack, while running entirely on stock Klipper —
no proprietary `.so` or `.o` blobs in the install path. The reverse-
engineering writeup that backs every protocol detail is in the linked
project (see "Provenance" below).

## Testing

Bench-tested approach (documented in `INSTALL.md` and `docs/calibration.md`):

1. `LOAD_CELL_DIAGNOSTIC` — samples flow with no overflow warnings.
2. `LOAD_CELL_CALIBRATE GRAMS=<known weight>` — sign and magnitude
   match the calibrated load.
3. `LOAD_CELL_TEST_TAP` — taps trigger at the configured `trigger_force`,
   no spurious triggers at idle.
4. 20× `G28` — σ < 0.01 mm.
5. `BED_MESH_CALIBRATE` end-to-end with no triggers between points.

The core CS1237 driver was verified at the protocol level against the
CS1237 datasheet (Chipsea) and at the working-system level against
Creality's `prtouch_v3.o` which uses the same chip.

## Provenance

The CS1237 protocol implementation is original work; it was written from
the chip's datasheet and from a reverse engineering of a known-working
production driver. Every step (opcodes, clock counts, register layout)
was cross-verified between the two sources. No proprietary code or
binaries are included or referenced at runtime; the integration runs
entirely on upstream Klipper plus this PR's additions.

Detailed RE evidence: see the `deliverables/prtouch_v3.md` /
`evidence/` / `scratch/` directories in the linked project, including
first-party Ghidra decomp output, the inflated MCU dictionaries, the
extracted Cython string-tab map, and per-function algorithm summaries.

## Open items / requests to maintainers

- **`load_cell.py` sensor registry**: stock load_cell.py looks up
  sensor types via a dict that lists `hx71x`, `ads1220`, etc. The PR
  ships `klippy/extras/cs1237_register.py` which auto-registers
  `'cs1237'` at import time (probes the dict's name across recent
  revisions). If you'd prefer an explicit one-line edit in
  `load_cell.py` instead, we're happy to switch to that.

- **Splitting the feature extras**: as noted above, we're flexible on
  whether the per-printer feature modules belong in mainline or in a
  downstream package. The CS1237 core is the part that genuinely needs
  to be upstream so the chip works out of the box.

- **`load_cell_apax.c`** depends on a small `stepper_get_last_step_time`
  helper in `stepper.h`. If that helper isn't already exposed in the
  current mainline, the apax path can be made an opt-in extra that's
  off by default; the rest of the PR works without it.

## DCO sign-off

[ ] By submitting this PR I certify the contributor terms documented in
`CONTRIBUTING.md`.

`Signed-off-by: <name> <email>`

(The submitter adds the sign-off; this line is left blank in the file
form so it can be filled in at PR time.)
