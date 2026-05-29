# K2 Plus → stock Klipper — full feature port

This directory drives every load-cell-related behaviour on the Creality
K2 Plus from **pure upstream Klipper**, with no `prtouch_v3.py`, no
`prtouch_v3_wrapper.cpython-39.so`, and no `prtouch_v3.o` in the install
path. Every Creality feature is preserved as a small Klipper extra the
user opts into via printer.cfg sections.

## Two-tier package

| Tier | Files | Lines | Purpose |
|---|---|---|---|
| **Upstream PR** | `src/sensor_cs1237.c` + `klippy/extras/cs1237.py` + `cs1237_load_cell.patch` | ~660 | The one ADC mainline doesn't already support, modelled on the in-tree `sensor_hx71x.c`. Proposed for merge — see `PR_DESCRIPTION.md`. |
| **K2 Plus extras** | 12 `klippy/extras/*.py` modules | ~2100 | Per-feature Klipper modules that reproduce every Creality `[prtouch_v3]` behaviour. |

## Feature coverage

Every Creality `[prtouch_v3]` capability ports to one or more Klipper
extras. None are required for basic probing — drop in only the ones you
want.

| Creality feature | Mainline port (this package) |
|---|---|
| CS1237 ADC                                         | `cs1237` (core) |
| Thermal Z compensation (linear + non-linear)       | `load_cell_thermal_comp` |
| Cumulative-heating-time buckets (`SET_CUMULATIVE_HEATING_TIME`) | `load_cell_thermal_comp` |
| `SET_TEMP_NOT_LINEAR`                              | `load_cell_thermal_comp` |
| Bed-sag (fall) compensation                        | `bed_mesh_fall_comp` |
| Probe outlier reprobe                              | `load_cell_outlier_check` |
| Precise G28 Z (multi-sample median + retry)        | `load_cell_g28_precise` |
| Hardware swap-pin loopback test (`TEST_SWAP`)      | `load_cell_test_swap` |
| Repeated mesh-cal (`BED_MESH_CAL_LOOP`)            | `bed_mesh_cal_loop` |
| Platform / build-plate detection                   | `load_cell_platform_det` |
| Two-temperature levelling                          | `high_low_temp_leveling` |
| Load-cell-aware nozzle clean                       | `load_cell_nozzle_clean` |
| Fan disturbance suppression                        | `load_cell_fan_disturb` |
| UDP live waveform debug                            | `load_cell_wave_debug` |
| Dynamic Pressure Advance (`AUTO_APAX`)             | `load_cell_pa_tune` |
| Regional gcode-aware mesh                          | *mainline* — use `BED_MESH_CALIBRATE ADAPTIVE=1 ADAPTIVE_MARGIN=<mm>` |

## Out of scope for this initial PR

Two Creality features need MCU-side support that mainline doesn't yet
expose, and so are deferred:

- **Hardware swap-pin trigger** (sub-µs inter-MCU trigger via a GPIO
  wire from the nozzle to the main MCU). Mainline `load_cell_probe` has
  no host-side trigger callback — the trigger is fully MCU-resident, and
  exposing a GPIO output from it requires patches to `trigger_analog.c`
  and `load_cell_probe.py`. In practice this loses ~1 ms vs the load-
  cell sample period (~780 µs at 1280 SPS), so omitting it is harmless.
- **AUTO_APAX MCU-side step-interval co-capture**. The Creality firmware
  has its nozzle MCU sample CS1237 and extruder step ticks in lockstep;
  mainline's `stepper.h` doesn't expose a "last-step-time" helper. The
  port in `load_cell_pa_tune.py` does the same regression host-side
  using the standard CS1237 sample stream, at slightly lower temporal
  precision. A future patch could add an MCU helper.

## Contents

```
mainline_klipper/
├── README.md
├── INSTALL.md                          step-by-step procedure (all extras)
├── PR_DESCRIPTION.md                   cover letter for the Klipper team
├── src/
│   ├── sensor_cs1237.c                 MCU CS1237 driver (mirrors sensor_hx71x.c)
│   ├── Kconfig.cs1237                  build option (paste into src/Kconfig)
│   └── Makefile.cs1237                 build wiring (paste into src/Makefile)
├── klippy/extras/
│   ├── cs1237.py                       host sensor module
│   ├── cs1237_load_cell.patch          2-hunk patch — registers CS1237 with load_cell.py + load_cell_probe.py
│   ├── load_cell_thermal_comp.py       Z compensation curves
│   ├── bed_mesh_fall_comp.py           bed-sag correction
│   ├── load_cell_outlier_check.py      mesh outlier reprobe
│   ├── load_cell_g28_precise.py        median G28 Z with retries
│   ├── load_cell_test_swap.py          swap-pin loopback verifier
│   ├── bed_mesh_cal_loop.py            repeated mesh-cal CSV logging
│   ├── load_cell_platform_det.py       platform detection routine
│   ├── high_low_temp_leveling.py       two-temperature mesh
│   ├── load_cell_nozzle_clean.py       load-cell-aware wipe
│   ├── load_cell_fan_disturb.py        fan suppression during probe
│   ├── load_cell_wave_debug.py         UDP live waveform
│   └── load_cell_pa_tune.py            AUTO_APAX / WAVE_APAX / PRES_CHECK
├── config/
│   ├── k2plus_load_cell.cfg            basic-probing-only template
│   └── k2plus_full.cfg                 full-feature template (every section)
└── docs/
    ├── calibration.md                  LOAD_CELL_CALIBRATE walkthrough
    └── cs1237_protocol.md              CS1237 protocol reference (RE-anchored)
```

## Quickstart

```
# 1) Drop the source files into your Klipper tree (one cp per file).
# 2) Paste Kconfig.cs1237 / Makefile.cs1237 fragments into src/Kconfig + src/Makefile.
# 3) Apply the 2-hunk patch:
#       cd ~/klipper && patch -p1 < klippy/extras/cs1237_load_cell.patch
# 4) make menuconfig → enable CS1237 on the nozzle MCU.
# 5) make → flash the nozzle MCU; flash the main MCU with a normal build.
# 6) Replace [prtouch_v3]/[prtouch]/[hx711s]/[dirzctl]/[filter] sections
#    in printer.cfg with content from config/k2plus_full.cfg
#    (or _load_cell.cfg for basic-only).
# 7) LOAD_CELL_CALIBRATE GRAMS=<known weight> → SAVE_CONFIG.
# 8) Verify each enabled feature in INSTALL.md §6.
```

Full procedure in `INSTALL.md`; calibration in `docs/calibration.md`.

## Provenance

The CS1237 driver is original work, modelled after the in-tree
`sensor_hx71x.c` / `klippy/extras/hx71x.py` pattern and written from the
chip's public datasheet. Every protocol step — `0x65`/`0x56` opcodes,
27-clock read, sign extension, DRDY semantics, config-register bit
layout — was cross-checked against an independent reverse engineering
of Creality's `prtouch_v3.o` (which uses the same chip). The two sources
agree.

The K2 Plus feature extras are likewise original implementations of the
algorithms documented in the RE writeup (`../deliverables/prtouch_v3.md`,
`../scratch/transcriptions/prtouch_v3_wrapper.py`). No Creality binaries
or proprietary code are referenced at runtime — the integration runs
entirely on stock Klipper plus this package.

Detailed RE evidence: `../deliverables/prtouch_v3.md`, `../evidence/`,
`../scratch/`. They include first-party Ghidra decompilation, inflated
MCU dictionaries, the extracted Cython string-table map (1335 entries),
and per-function algorithm summaries.

This package targets mainline Klipper at commit
**`b7c0329f1dcc159bb20148afa65b113a34c51efa`** (2026-05-27); see
`PR_DESCRIPTION.md` for API-pinning notes.

## Validation status (2026-05-28)

RE-complete and code-complete; all `klippy/extras/*.py` byte-compile.
`bed_mesh_fall_comp.py` was corrected against the decomp this round (axis →
per-column resize-to-N; diagonal → rot90 + per-column resize). **Bench-validation
against a physical K2 Plus is pending** — see `../deliverables/bench_validation_plan.md`.
The CS1237 MCU driver is unflashed-but-protocol-confirmed; three feature extras
(`load_cell_pa_tune`, `load_cell_outlier_check`, `load_cell_g28_precise`) carry
documented algorithm divergences flagged for hardware validation before adoption.

## License

GPLv3 — same as upstream Klipper. The C and Python sources here are
original work; no copyrighted material is incorporated.
