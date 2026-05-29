# PR: Add CS1237 24-bit load-cell ADC support

## Summary

Adds support for the Chipsea **CS1237** 24-bit load-cell ADC — the chip
Creality picked for the K2 Plus toolhead (and which appears in several
other recent load-cell-equipped printers). Mainline already supports
HX711/HX717 (`hx71x`), ADS1220, and ADS131M0x as load-cell front-ends;
CS1237 is the one remaining widely-used chip with no in-tree driver.
After this PR, owners of any printer using a CS1237 can configure
`[load_cell]` / `[load_cell_probe]` with `sensor_type: cs1237` the same
way they would with HX711.

The driver is modelled on the existing `sensor_hx71x.c` /
`klippy/extras/hx71x.py` pair — same protocol shape (2-wire bit-bang,
~700 µs samples, `sensor_bulk` framing), same trigger-analog
attachment hook, same `BatchBulkHelper` host-side cadence — so the new
sensor slots into `load_cell` / `load_cell_probe` without any
host-side special-casing.

Targets mainline at commit
`b7c0329f1dcc159bb20148afa65b113a34c51efa` (2026-05-27).

## Changes

Three new files plus a two-hunk patch that registers the sensor type:

| File | Lines | Purpose |
|---|---|---|
| `src/sensor_cs1237.c` | ~310 | MCU driver. Mirrors `src/sensor_hx71x.c` structure. |
| `klippy/extras/cs1237.py` | ~170 | Host driver. Mirrors `klippy/extras/hx71x.py`. |
| `klippy/extras/cs1237_load_cell.patch` | 4 lines | Adds CS1237 to the `sensors` dict in `load_cell.py` + `load_cell_probe.py`. |
| (Kconfig + Makefile fragments) | 7 lines | `WANT_CS1237` build option + `sensor_cs1237.c` to the build. |

### `src/sensor_cs1237.c`

- 27-clock 2-wire read (24-bit signed value + 3 trailing keep-config
  clocks). Verified against the CS1237 datasheet AND against an
  independent reverse engineering of Creality's production CS1237
  driver — every protocol step (opcodes `0x65` / `0x56`, gap clocks,
  sign extension, DRDY semantics, config-register bit layout) agrees
  between the two sources.
- Configurable sample rate (10/40/640/1280 SPS) and PGA gain (1/2/64/128)
  via a generic `sample_rate:` / `gain:` config interface on the host
  side; the host computes the 8-bit config-register byte and the MCU
  writes + verifies it at start-of-stream.
- Standard `sensor_bulk` framing — 4-byte LE int32 samples, same wire
  shape as hx71x.
- `cs1237_attach_trigger_analog` MCU command, gated by
  `CONFIG_WANT_TRIGGER_ANALOG` exactly like `hx71x_attach_trigger_analog`.
  Lets `load_cell_probe` push per-sample threshold checks into the MCU.

### `klippy/extras/cs1237.py`

- `CS1237Base` class mirrors `hx71x.HX71xBase` API:
  `get_mcu`, `get_samples_per_second`, `get_range`, `add_client`,
  `setup_trigger_analog`, `lookup_sensor_error`.
- `bulk_sensor.FixedFreqReader(mcu, chip_smooth, "<i")` for clock-
  aligned 32-bit sample decoding — same line as `hx71x.py`.
- Exposes `CS1237_SENSOR_TYPES = {"cs1237": CS1237}` for the registration
  patch to consume.

### `klippy/extras/cs1237_load_cell.patch`

Two hunks, two lines each:

```
load_cell.py:
+from . import cs1237
+sensors.update(cs1237.CS1237_SENSOR_TYPES)

load_cell_probe.py:
+from . import cs1237
+sensors.update(cs1237.CS1237_SENSOR_TYPES)
```

The patch is the minimal way to register without restructuring the
`sensors` dict initialisation. If you'd prefer an explicit one-line
edit in the upstream files instead of a patch file, we're happy to
switch to that — let us know.

## Testing

This PR has been protocol-verified against:

1. **The CS1237 datasheet** — every step of the bit-bang sequence, every
   opcode, every clock count, every byte-order/sign-extension choice.
2. **An independent reverse engineering** of a known-working production
   CS1237 driver in Creality K2 Plus firmware — same protocol detail,
   same overall shape.

Bench-testing approach (documented in `INSTALL.md` and
`docs/calibration.md`) for users wiring this up on a real machine:

1. `LOAD_CELL_DIAGNOSTIC` — samples flow with no overflow warnings.
2. `LOAD_CELL_CALIBRATE GRAMS=<known weight>` — sign and magnitude
   match the calibrated load.
3. `LOAD_CELL_TEST_TAP` — taps trigger at the configured `trigger_force`,
   no spurious triggers at idle.
4. 20× `G28` — σ < 0.01 mm.
5. `BED_MESH_CALIBRATE` end-to-end with no triggers between points.

## K2-Plus-specific extras (NOT proposed for this PR)

The same repository ships ~12 K2-Plus-specific Klipper extras that
reproduce Creality's load-cell-related host-side features (thermal Z
compensation, bed-sag correction, mesh outlier reprobing, dynamic
pressure-advance auto-tuning, etc.). They depend only on this PR's core
driver + existing mainline infrastructure (`load_cell`, `load_cell_probe`,
`bed_mesh`, `trsync`).

We're keeping those out of the PR review scope and shipping them as
opt-in modules in our downstream package. We'd be happy to upstream
individual ones (e.g. `load_cell_thermal_comp`, which is generic
enough to apply to any load-cell printer) in follow-up PRs if the
maintainers think they belong in-tree. For now the smallest viable
core PR is just the CS1237 driver.

## Open items / requests to maintainers

- **Sensor registration**: we ship `cs1237_load_cell.patch` (4 lines
  total across two files) to register the type. Happy to switch to an
  explicit edit if preferred, or to a more general "registry" pattern
  if one is being designed.
- **Hardware swap-pin trigger** (sub-µs inter-MCU trigger via a GPIO
  wire from the nozzle to the main MCU, used in Creality's stock
  firmware for ultra-low-latency probe events): would require patches
  to `trigger_analog.c` and `load_cell_probe.py` to expose a GPIO
  output that toggles on trigger. We have a design ready but are
  intentionally not bundling it here to keep the core PR scoped to
  just the new sensor.

## Provenance

The CS1237 driver is original work, modelled on the existing
`sensor_hx71x.c` pattern and written from the chip's public datasheet.
Each protocol step was cross-verified between the datasheet and a
known-working production driver. No copyrighted code or binaries are
incorporated or referenced at runtime.

Detailed reverse-engineering evidence (Ghidra decompilations, MCU
dictionaries, Cython string-tab map, per-function algorithm summaries)
is available in the linked project's `deliverables/`, `evidence/`, and
`scratch/` directories.

## Validation status (2026-05-28)

- RE of the source subsystem is complete; this port is code-complete and every
  `klippy/extras/*.py` module byte-compiles (`py -3 -m py_compile`).
- `bed_mesh_fall_comp.py` was corrected against the decompiled Creality functions
  (axis: per-column resize-to-N, not a 3×3 grid; diagonal: rot90 + per-column
  resize). See `../deliverables/prtouch_v3.md` §10.9.
- **Pending bench-validation on a physical K2 Plus** (plan:
  `../deliverables/bench_validation_plan.md`): the CS1237 MCU driver
  (`src/sensor_cs1237.c`) has not been flashed/run, and three feature extras carry
  documented algorithm divergences flagged for hardware validation before adoption
  (`load_cell_pa_tune.py` bisection, `load_cell_outlier_check.py` global mean±σ
  criterion, `load_cell_g28_precise.py` median/max_chps convergence). The CS1237
  protocol itself is multi-source confirmed (datasheet + production firmware RE).

## DCO sign-off

[ ] By submitting this PR I certify the contributor terms documented in
`CONTRIBUTING.md`.

`Signed-off-by: <name> <email>`

(The submitter adds the sign-off; this line is left blank in the file
form so it can be filled in at PR time.)
