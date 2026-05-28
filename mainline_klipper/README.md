# K2 Plus → stock Klipper — full feature port

This directory drives every load-cell-related behaviour on the Creality
K2 Plus from **pure upstream Klipper**, with no `prtouch_v3.py`, no
`prtouch_v3_wrapper.cpython-39.so`, and no `prtouch_v3.o` in the install
path. Every Creality feature is preserved as a small Klipper extra the
user opts into via printer.cfg sections.

## Two-tier package

| Tier | Files | Lines | Purpose |
|---|---|---|---|
| **Upstream PR** | `src/cs1237.c` + `klippy/extras/cs1237*.py` | ~620 | The one ADC mainline doesn't already support. Proposed for merge — see `PR_DESCRIPTION.md`. |
| **K2 Plus extras** | 13 `klippy/extras/load_cell_*.py` + 1 MCU helper | ~2500 | Per-feature Klipper modules that reproduce every Creality `[prtouch_v3]` behaviour. |

## Feature coverage

Every Creality `[prtouch_v3]` capability ports to one or more Klipper
extras. None are required for basic probing — drop in only the ones you
want.

| Creality feature | Mainline port (this package) |
|---|---|
| CS1237 ADC                                         | `cs1237` (core) |
| MCU trigger + swap-pin output                      | `load_cell_swap_trigger` |
| Step-side swap-pin watch                           | mainline `trsync` (no port needed) |
| Thermal Z compensation (linear + non-linear)       | `load_cell_thermal_comp` |
| Cumulative-heating-time buckets (`SET_CUMULATIVE_HEATING_TIME`) | `load_cell_thermal_comp` |
| `SET_TEMP_NOT_LINEAR`                              | `load_cell_thermal_comp` |
| Bed-sag (fall) compensation                        | `bed_mesh_fall_comp` |
| Probe outlier reprobe                              | `load_cell_outlier_check` |
| Precise G28 Z (multi-sample median + retry)        | `load_cell_g28_precise` |
| Hardware swap-pin loopback test (`TEST_SWAP`)      | `load_cell_test_swap` |
| Repeated mesh-cal (`BED_MESH_CAL_LOOP`)            | `bed_mesh_cal_loop` |
| Regional gcode-aware mesh                          | `regional_mesh` |
| Platform / build-plate detection                   | `load_cell_platform_det` |
| Two-temperature levelling                          | `high_low_temp_leveling` |
| Load-cell-aware nozzle clean                       | `load_cell_nozzle_clean` |
| Fan disturbance suppression                        | `load_cell_fan_disturb` |
| UDP live waveform debug                            | `load_cell_wave_debug` |
| Dynamic Pressure Advance (`AUTO_APAX`)             | `load_cell_pa_tune` + MCU helper `load_cell_apax.c` |

## Contents

```
mainline_klipper/
├── README.md
├── INSTALL.md                          step-by-step procedure (all extras)
├── PR_DESCRIPTION.md                   cover letter for the Klipper team
├── src/
│   ├── cs1237.c                        MCU CS1237 driver
│   ├── Kconfig.cs1237                  build option (paste into src/Kconfig)
│   ├── Makefile.cs1237                 build wiring (paste into src/Makefile)
│   ├── load_cell_apax.c                MCU helper for AUTO_APAX co-capture
│   ├── Kconfig.load_cell_apax
│   └── Makefile.load_cell_apax
├── klippy/extras/
│   ├── cs1237.py                       host sensor module
│   ├── cs1237_register.py              auto-registers with load_cell.py
│   ├── load_cell_swap_trigger.py       hardware GPIO trigger output
│   ├── load_cell_thermal_comp.py       Z compensation curves
│   ├── bed_mesh_fall_comp.py           bed-sag correction
│   ├── load_cell_outlier_check.py      mesh outlier reprobe
│   ├── load_cell_g28_precise.py        median G28 Z with retries
│   ├── load_cell_test_swap.py          swap-pin loopback verifier
│   ├── bed_mesh_cal_loop.py            repeated mesh-cal CSV logging
│   ├── regional_mesh.py                gcode-aware regional mesh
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
# 2) Paste Kconfig.* / Makefile.* fragments into src/Kconfig + src/Makefile.
# 3) make menuconfig → enable CS1237 (and optionally LOAD_CELL_APAX).
# 4) make → flash the nozzle MCU; flash the main MCU with a normal build.
# 5) Replace [prtouch_v3]/[prtouch]/[hx711s]/[dirzctl]/[filter] sections
#    in printer.cfg with content from config/k2plus_full.cfg
#    (or _load_cell.cfg for basic-only).
# 6) LOAD_CELL_CALIBRATE GRAMS=<known weight> → SAVE_CONFIG.
# 7) Verify each enabled feature in INSTALL.md §6.
```

Full procedure in `INSTALL.md`; calibration in `docs/calibration.md`.

## Provenance

The CS1237 protocol implementation is original work, written from the
chip's public datasheet and cross-checked against an end-to-end reverse
engineering of Creality's `prtouch_v3.o` (`pres_csx_w_cfg` /
`pres_csx_r_cfg` / `pres_get_datas` / `pres_tri_check` / `prtouch_pres_task`
all read first-party via Ghidra). Each protocol step — `0x65`/`0x56`
opcodes, 27-clock read, sign extension, DRDY semantics, config-register
bit layout — agrees between the datasheet and the production firmware.

The K2 Plus feature extras are likewise original implementations of the
algorithms documented in the RE writeup (`../deliverables/prtouch_v3.md`,
`../scratch/transcriptions/prtouch_v3_wrapper.py`). No Creality binaries
or proprietary code are referenced at runtime — the integration runs
entirely on stock Klipper plus this package.

Detailed RE evidence: `../deliverables/prtouch_v3.md`, `../evidence/`,
`../scratch/`. Among other things they include first-party Ghidra
decompilation, inflated MCU dictionaries, the extracted Cython
string-table map (1335 entries), and per-function algorithm summaries.

## License

GPLv3 — same as upstream Klipper. The C and Python sources here are
original work; no copyrighted material is incorporated.
