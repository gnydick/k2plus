# Installing the full K2 Plus → stock Klipper integration

End-to-end procedure for replacing Creality's `prtouch_v3` stack with a
pure upstream-Klipper install that keeps every Creality feature available
as a modular Klipper extra. Each Creality behaviour becomes a `[…]`
section the user opts into.

Targets mainline Klipper commit
**`b7c0329f1dcc159bb20148afa65b113a34c51efa`** (2026-05-27).

## Two-tier package

The integration is structured in two layers:

1. **Core CS1237 driver** — the one piece mainline Klipper doesn't
   already have. Mirrors `sensor_hx71x.c` / `klippy/extras/hx71x.py`
   exactly, so existing `[load_cell]` and `[load_cell_probe]` consumers
   work with `sensor_type: cs1237` after a 2-line registration patch.
   This is what goes upstream as a PR (see `PR_DESCRIPTION.md`).
   Three files plus the patch:
   - `src/sensor_cs1237.c`
   - `klippy/extras/cs1237.py`
   - `klippy/extras/cs1237_load_cell.patch`  (2 hunks; 2 lines added to each
     of `load_cell.py` + `load_cell_probe.py`)

2. **K2 Plus feature extras** — one Klipper module per Creality feature.
   All depend only on the core driver + existing mainline infrastructure
   (`load_cell`, `load_cell_probe`, `bed_mesh`, `trsync`, `buttons`,
   `fan`). Drop in, opt into via printer.cfg, omit any you don't want.

| Feature | Module |
|---|---|
| 24-bit load-cell ADC                          | `cs1237` |
| Thermal Z compensation (linear + non-linear)  | `load_cell_thermal_comp` |
| Bed-sag (fall) compensation                   | `bed_mesh_fall_comp` |
| Mesh outlier reprobe                          | `load_cell_outlier_check` |
| Precise G28 Z (median + retries)              | `load_cell_g28_precise` |
| Hardware swap-pin loopback test               | `load_cell_test_swap` |
| Repeated mesh-cal logging                     | `bed_mesh_cal_loop` |
| Platform / build-plate detection              | `load_cell_platform_det` |
| Two-temperature levelling                     | `high_low_temp_leveling` |
| Load-cell-aware nozzle clean                  | `load_cell_nozzle_clean` |
| Fan-disturbance suppression                   | `load_cell_fan_disturb` |
| UDP live waveform debug                       | `load_cell_wave_debug` |
| Dynamic Pressure Advance (AUTO_APAX)          | `load_cell_pa_tune` |

> **Regional gcode-aware mesh**: use mainline's built-in
> `BED_MESH_CALIBRATE ADAPTIVE=1 ADAPTIVE_MARGIN=<mm>` — same result.
>
> **Hardware swap-pin trigger** and **AUTO_APAX MCU helper**: deferred
> (require MCU-side patches to `trigger_analog.c` / `stepper.h`). See
> `README.md` "Out of scope for this initial PR".

## Prerequisites

- A Klipper checkout (`~/klipper`) on the host that drives the K2 Plus.
- `arm-none-eabi-gcc` plus the standard Klipper Makefile toolchain.
- Your existing K2 Plus. **NOTE (2026-06-01):** this hardware has **no
  CanBoot/USB/CAN** MCU bootloader — MCUs are flashed by the host tool
  `/usr/bin/mcu_util` over on-board UART (`mcu0`=`/dev/ttyS2`,
  `noz0`=`/dev/ttyS3`). See Step 4.
- A `printer.cfg` backup before you start.

## Step 1 — Drop the source files into your Klipper tree

```
# Core CS1237 driver
cp src/sensor_cs1237.c                         ~/klipper/src/
cp klippy/extras/cs1237.py                     ~/klipper/klippy/extras/

# Feature extras — copy all, or pick what you want
cp klippy/extras/load_cell_thermal_comp.py     ~/klipper/klippy/extras/
cp klippy/extras/bed_mesh_fall_comp.py         ~/klipper/klippy/extras/
cp klippy/extras/load_cell_outlier_check.py    ~/klipper/klippy/extras/
cp klippy/extras/load_cell_g28_precise.py      ~/klipper/klippy/extras/
cp klippy/extras/load_cell_test_swap.py        ~/klipper/klippy/extras/
cp klippy/extras/bed_mesh_cal_loop.py          ~/klipper/klippy/extras/
cp klippy/extras/load_cell_platform_det.py     ~/klipper/klippy/extras/
cp klippy/extras/high_low_temp_leveling.py     ~/klipper/klippy/extras/
cp klippy/extras/load_cell_nozzle_clean.py     ~/klipper/klippy/extras/
cp klippy/extras/load_cell_fan_disturb.py      ~/klipper/klippy/extras/
cp klippy/extras/load_cell_wave_debug.py       ~/klipper/klippy/extras/
cp klippy/extras/load_cell_pa_tune.py          ~/klipper/klippy/extras/
```

## Step 2 — Register the CS1237 with mainline's load-cell modules

Apply the 2-hunk patch — it adds `from . import cs1237` and a
`sensors.update(cs1237.CS1237_SENSOR_TYPES)` line to each of
`load_cell.py` and `load_cell_probe.py`:

```
cd ~/klipper
patch -p1 < klippy/extras/cs1237_load_cell.patch
```

If the patch fails (your Klipper checkout has drifted), apply each hunk
by hand — the patch file contains the exact four lines.

## Step 3 — Wire the MCU driver into the build

Paste the Kconfig and Makefile fragments into the matching spots in
`~/klipper/src/Kconfig` (next to `WANT_HX71X`) and `~/klipper/src/Makefile`
(next to `src-$(CONFIG_WANT_HX71X) += sensor_hx71x.c`):

- `src/Kconfig.cs1237`  → adds `WANT_CS1237`
- `src/Makefile.cs1237` → adds `sensor_cs1237.c` to the build

## Step 4 — Build firmware

```
cd ~/klipper
make menuconfig
```

For the **nozzle MCU** (toolhead board) enable:
- Optional features → Support the CS1237 ADC sensor → Y

For the **main MCU** the new option can stay off — the main MCU doesn't
talk to the CS1237 directly.

> **GATE — mainline has no GD32 target (2026-06-01).** The K2 Plus MCUs are
> **GD32F303** (`gd32f303xb` nozzle / `gd32f303xe` main). Mainline Klipper has
> no `gd32` architecture / `MACH_GD32` (verified at the pinned commit), so no
> menuconfig option targets this chip. Realistic path: build under the
> **STM32F103** target (GD32F303 ≈ STM32F103 — community-run, **with caveats**:
> flash wait-states, ADC/timing, USB) — **unvalidated on this exact chip, verify
> before flashing** — or keep Creality's stock GD32 firmware on the MCU and run
> only the host modules on mainline. See `understanding/` migration 0016 +
> `deliverables/bench_validation_plan.md` "Deployment mechanism + the GD32 gate".

`make clean && make` for each. **Flashing is NOT CanBoot/USB/CAN** — this
hardware uses Creality's host flasher over on-board UART:

```
# nozzle MCU only (main untouched):
/usr/bin/mcu_util -i /dev/ttyS3 -u -f out/klipper.bin
```

Or stage the built `.bin` (named to match the `fw/F008/<hw>*` version scheme)
into `/usr/share/klipper/fw/F008/` and let the boot service `mcu_update` flash
it — the native, self-healing path. `FORCE=noz0` forces a reflash regardless
of the running version.

## Step 5 — Replace your printer.cfg's prtouch sections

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

## Step 6 — Calibrate

```
LOAD_CELL_DIAGNOSTIC LOAD_CELL=toolhead_load_cell
LOAD_CELL_TARE       LOAD_CELL=toolhead_load_cell
# hang a known weight from the nozzle
LOAD_CELL_CALIBRATE  LOAD_CELL=toolhead_load_cell GRAMS=200
SAVE_CONFIG
```

Full walkthrough in `docs/calibration.md`.

## Step 7 — Verify each feature you enabled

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
PRES_CHECK RUN=1                                   # arm pressure capture
PRES_CHECK RUN=0                                   #   …and finalise
AUTO_APAX RUN_TYPE=1                               # E-only PA sweep
WAVE_DEBUG TARGET=192.168.1.42:21021 ENABLE=1      # live UDP waveform
```

A healthy install:
- 20× `G28 Z` σ < 0.01 mm
- `BED_MESH_CALIBRATE` clean (no `klippy.log` overflow warnings)
- `TEST_SWAP` reports `---Swap Test Success---`
- `AUTO_APAX` converges within 20 iterations on a non-degenerate sweep

## Per-feature notes

### `load_cell_thermal_comp` (recommended on K2 Plus)
The K2 Plus's bed exhibits >1 mm thermal Z drift between cold and 100 °C.
Without this section, your mesh probed cold won't match what the bed
looks like at print temperature. Use the `linear_comp` values from the
template as a starting point; tune `not_linear_*` if you need a non-
linear curve. The module wraps `probe.start_probe_session` so every
probe result (G28 Z and BED_MESH_CALIBRATE alike) gets the offset
applied automatically.

### `bed_mesh_fall_comp` + `load_cell_outlier_check`
Both wrap mainline `BedMesh.set_mesh` / `BedMeshCalibrate.probe_finalize`
respectively. Order of operation per `BED_MESH_CALIBRATE`:
1. mainline builds the raw probed matrix
2. `load_cell_outlier_check` finds 3×3-neighbourhood outliers and
   re-probes them (uses the 5-row policy matrix from the Creality
   firmware)
3. `bed_mesh_fall_comp` adds the diagonal + axis corrections to the
   matrix
4. mainline interpolates the final z_mesh and installs it

### `load_cell_pa_tune` (AUTO_APAX)
Host-only port — no MCU helper required. Drives the extruder at the
configured speeds, samples the load cell during each priming run via
`load_cell.get_collector()`, and picks the `pressure_advance` value
that minimises pressure-vs-velocity overshoot. Less precise than the
Creality MCU-synchronised version, but uses only the in-tree CS1237
sample stream.

### `load_cell_test_swap`
Loads `[buttons]` automatically and uses it to read `step_in_pin`.
**Caveat**: a pin registered with `[buttons]` cannot also serve as an
endstop / probe input on the same Klipper run. After bring-up succeeds,
**remove this section** from printer.cfg if you want to reassign the pin.

## Rolling back

```
mv printer.cfg printer.cfg.bad
cp printer.cfg.backup printer.cfg
# restore stock MCU firmware: FORCE=noz0 re-run /etc/init.d/mcu_update
#   (flashes fw/F008/noz0_*.bin via mcu_util over /dev/ttyS3), or reflash the
#   full stock OTA (.img) to restore host + kernel + the fw/F008 staging
sudo systemctl restart klipper
```

No Klipper-tree files need to be removed — the modules are inert when
no config section references them, and the CS1237 driver compiles only
when `WANT_CS1237=y`.
