# Installing the full K2 Plus → stock Klipper integration

End-to-end procedure for replacing Creality's `prtouch_v3` stack with a
pure upstream-Klipper install that keeps every Creality feature available
as a modular Klipper extra. Nothing is dropped — each Creality behaviour
becomes a `[…]` section the user opts into.

## Two-tier package

The integration is structured in two layers:

1. **Core CS1237 driver** — the one piece mainline Klipper doesn't already
   have. This is what goes upstream as a PR (see `PR_DESCRIPTION.md`).
   Two files:
   - `src/cs1237.c`
   - `klippy/extras/cs1237.py` (+ `cs1237_register.py` auto-register)

2. **K2 Plus feature extras** — one Klipper module per Creality feature.
   All depend only on the core driver + existing mainline infrastructure
   (`load_cell`, `load_cell_probe`, `bed_mesh`, `trsync`). Drop in, opt
   into via printer.cfg, omit any you don't want.

| Feature | Module |
|---|---|
| 24-bit load-cell ADC                          | `cs1237` |
| Hardware swap-pin trigger output              | `load_cell_swap_trigger` |
| Thermal Z compensation (linear + non-linear)  | `load_cell_thermal_comp` |
| Bed-sag (fall) compensation                   | `bed_mesh_fall_comp` |
| Mesh outlier reprobe                          | `load_cell_outlier_check` |
| Precise G28 Z (median + retries)              | `load_cell_g28_precise` |
| Hardware swap-pin loopback test               | `load_cell_test_swap` |
| Repeated mesh-cal logging                     | `bed_mesh_cal_loop` |
| Regional (gcode-aware) mesh                   | `regional_mesh` |
| Platform / build-plate detection              | `load_cell_platform_det` |
| Two-temperature levelling                     | `high_low_temp_leveling` |
| Load-cell-aware nozzle clean                  | `load_cell_nozzle_clean` |
| Fan-disturbance suppression                   | `load_cell_fan_disturb` |
| UDP live waveform debug                       | `load_cell_wave_debug` |
| Dynamic Pressure Advance (AUTO_APAX)          | `load_cell_pa_tune` + `src/load_cell_apax.c` |

## Prerequisites

- A Klipper checkout (`~/klipper`) on the host that drives the K2 Plus.
- `arm-none-eabi-gcc` plus the standard Klipper Makefile toolchain.
- Your existing K2 Plus on its stock CanBoot bootloader.
- A `printer.cfg` backup before you start.

## Step 1 — Drop the source files into your Klipper tree

```
# Core CS1237 driver
cp src/cs1237.c                                ~/klipper/src/
cp klippy/extras/cs1237.py                     ~/klipper/klippy/extras/
cp klippy/extras/cs1237_register.py            ~/klipper/klippy/extras/

# Optional MCU helper for dynamic PA auto-tuning
cp src/load_cell_apax.c                        ~/klipper/src/

# Feature extras — copy all, or pick what you want
cp klippy/extras/load_cell_swap_trigger.py     ~/klipper/klippy/extras/
cp klippy/extras/load_cell_thermal_comp.py     ~/klipper/klippy/extras/
cp klippy/extras/bed_mesh_fall_comp.py         ~/klipper/klippy/extras/
cp klippy/extras/load_cell_outlier_check.py    ~/klipper/klippy/extras/
cp klippy/extras/load_cell_g28_precise.py      ~/klipper/klippy/extras/
cp klippy/extras/load_cell_test_swap.py        ~/klipper/klippy/extras/
cp klippy/extras/bed_mesh_cal_loop.py          ~/klipper/klippy/extras/
cp klippy/extras/regional_mesh.py              ~/klipper/klippy/extras/
cp klippy/extras/load_cell_platform_det.py     ~/klipper/klippy/extras/
cp klippy/extras/high_low_temp_leveling.py     ~/klipper/klippy/extras/
cp klippy/extras/load_cell_nozzle_clean.py     ~/klipper/klippy/extras/
cp klippy/extras/load_cell_fan_disturb.py      ~/klipper/klippy/extras/
cp klippy/extras/load_cell_wave_debug.py       ~/klipper/klippy/extras/
cp klippy/extras/load_cell_pa_tune.py          ~/klipper/klippy/extras/
```

## Step 2 — Wire the MCU drivers into the build

Two Kconfig fragments + two Makefile lines. Paste each into the matching
spot in `~/klipper/src/Kconfig` (Optional features section) and
`~/klipper/src/Makefile` (next to the existing sensor `src-$(CONFIG_…)`
lines):

- `src/Kconfig.cs1237`           → adds `WANT_SENSOR_CS1237`
- `src/Makefile.cs1237`          → adds `cs1237.c` to the build
- `src/Kconfig.load_cell_apax`   → adds `WANT_LOAD_CELL_APAX`
- `src/Makefile.load_cell_apax`  → adds `load_cell_apax.c` to the build

## Step 3 — Build firmware for both MCUs

```
cd ~/klipper
make menuconfig
```

For the **nozzle MCU** (toolhead board) enable:
- Optional features → Support the CS1237 ADC sensor → Y
- Optional features → Support load-cell-driven Pressure Advance → Y (only
  if you want AUTO_APAX)

For the **main MCU** the new options can stay off — the main MCU doesn't
talk to the CS1237 directly.

`make clean && make` for each, then flash each MCU via the existing
CanBoot bootloader path (USB or CAN, whichever your K2 Plus uses).

## Step 4 — Replace your printer.cfg's prtouch sections

Delete every section from your current printer.cfg listed under
"Cleanup" in `config/k2plus_full.cfg`:

```
[prtouch_v3]   [prtouch_v2]   [prtouch]
[hx711s]       [dirzctl]      [filter]
```

Copy in `config/k2plus_full.cfg` (or the smaller
`config/k2plus_load_cell.cfg` if you want the basic CS1237 path first
and will add features incrementally). For each `[…]` section in the
template:

- Fill in the printer-specific values (serial paths, slot positions, bed
  temps, fan names).
- Delete the whole `[…]` section if you don't want that feature.
- Or keep it and tune the per-feature config knobs.

Restart Klipper.

## Step 5 — Calibrate

```
LOAD_CELL_DIAGNOSTIC LOAD_CELL=toolhead_load_cell
LOAD_CELL_TARE       LOAD_CELL=toolhead_load_cell
# hang a known weight from the nozzle
LOAD_CELL_CALIBRATE  LOAD_CELL=toolhead_load_cell GRAMS=200
SAVE_CONFIG
```

Full walkthrough in `docs/calibration.md`.

## Step 6 — Verify each feature you enabled

Run each verifier in the order below. Skip the line if you didn't enable
the corresponding section.

```
LOAD_CELL_TEST_TAP LOAD_CELL=toolhead_load_cell    # basic trigger detection
TEST_SWAP                                          # hardware swap-pin loopback
PRECISE_HOME_Z                                     # multi-sample median G28 Z
G28                                                # full home
BED_MESH_CALIBRATE                                 # plain mesh — outlier check
                                                    # + fall comp fire automatically
BED_MESH_HIGH_LOW                                  # two-temperature mesh
BED_MESH_CAL_LOOP COUNT=5                          # stability log
NOZZLE_CLEAR                                       # wipe routine
PRTOUCH_PLATFORM_DET                               # platform detection
PRES_CHECK RUN=0                                   # pressure sanity readout
AUTO_APAX RUN_TYPE=1                               # E-only PA sweep
WAVE_DEBUG TARGET=192.168.1.42:21021 ENABLE=1      # live UDP waveform
```

A healthy install:
- 20× `G28 Z` σ < 0.01 mm
- `BED_MESH_CALIBRATE` clean (no `klippy.log` overflow warnings)
- `TEST_SWAP` reports `---Swap Test Success---`
- `AUTO_APAX` converges within 20 iterations on a non-degenerate sweep

## Per-feature notes

### `load_cell_swap_trigger` (optional, hardware-fast path)
If omitted, mainline's `trsync` provides the same trigger-to-stop
correctness at slightly higher latency (~1 ms vs <1 µs). For practical
probing the load-cell sample period (~780 µs at 1280 SPS) dominates the
latency budget anyway, so omitting this is fine for most users.

### `load_cell_thermal_comp` (recommended on K2 Plus)
The K2 Plus's bed exhibits >1 mm thermal Z drift between cold and 100 °C.
Without this section, your mesh probed cold won't match what the bed
looks like at print temperature. Use the `linear_comp` values from the
template as a starting point; tune `not_linear_*` if you need a non-
linear curve.

### `load_cell_pa_tune` (AUTO_APAX)
Requires the `WANT_LOAD_CELL_APAX` Kconfig option enabled on the nozzle
MCU firmware. Without that the section will be present but `AUTO_APAX`
will report it can't capture e-step-interval samples. The host can still
fall back to single-speed PA tuning by setting `iterations: 1`.

### `load_cell_test_swap`
Requires `[buttons]` to be configured so the step-side input pin's state
is readable from the host. If `klippy.log` reports the test couldn't
sample the input, add a `[buttons]` section pinning `!PC7` (or whatever
your `step_in_pin` is) as a button input.

## Rolling back

```
mv printer.cfg printer.cfg.bad
cp printer.cfg.backup printer.cfg
# re-flash Creality's firmware images via CanBoot
sudo systemctl restart klipper
```

No Klipper-tree files need to be removed — the modules are inert when
no config section references them.
