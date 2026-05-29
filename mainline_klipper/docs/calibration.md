# Calibrating the CS1237 load cell on the K2 Plus

This is a one-time procedure per physical machine. The CS1237 reports
24-bit signed raw counts; the `load_cell` framework needs to know how
many counts equal one gram of force on the nozzle so that `trigger_force`
(in grams) and `force_safety_limit` map to meaningful raw thresholds.

You'll need:
- A calibrated weight in the 100 g – 1 kg range. A kitchen scale's
  calibration weight, a known mass, or a stack of known-mass items work.
- About 5 minutes of probe-free machine time.
- Optional: a printed or 3D-printed adapter to hang the weight cleanly
  from the nozzle. A piece of stiff wire bent into a hook works fine.

## 1. Confirm samples are flowing

```
LOAD_CELL_DIAGNOSTIC LOAD_CELL=toolhead_load_cell
```

You should see a stream of raw counts. A healthy sensor sitting idle
reports values in a narrow range (typically a few thousand counts wide)
with no large discontinuities and no overflow warnings in `klippy.log`.

If the response is "command refused" or you see no samples for several
seconds, double-check:
- The `[mcu nozzle_mcu]` section's serial path is correct
- The `[cs1237 …]` section's pins match your hardware
- Both MCUs have the new Klipper firmware flashed (from INSTALL.md
  steps 3–4)
- `klippy.log` shows `cs1237 toolhead_load_cell: starting measurements`
  shortly after boot (if not, confirm `cs1237_load_cell.patch` was
  applied — see INSTALL.md step 2)

## 2. Tare with nothing on the bed

The nozzle should be unloaded. Make sure no probe is touching anything.

```
LOAD_CELL_TARE LOAD_CELL=toolhead_load_cell
```

This captures the current count as the zero reference. From here on the
sensor reports relative grams (after `counts_per_gram` is set).

## 3. Apply a known weight and run the calibration wizard

Hang the calibrated weight from the nozzle assembly. Aim for the weight
to apply force straight down through the nozzle tip — sideways tension
will give a calibrated value that's off-axis.

```
LOAD_CELL_CALIBRATE LOAD_CELL=toolhead_load_cell GRAMS=200
```

(Use whatever your weight actually is — replace `200` with the real
value in grams.)

Klipper will record the current count delta, divide by the supplied
grams, and write the resulting `counts_per_gram` value back into the
config via the standard `SAVE_CONFIG` flow. Run:

```
SAVE_CONFIG
```

to make the calibration permanent. Klipper restarts; the
`counts_per_gram` value is now persisted in the `[load_cell …]` section.

## 4. Verify the calibration

```
LOAD_CELL_READ LOAD_CELL=toolhead_load_cell
```

Should report ≈0 g with nothing hanging. Re-hang the weight and confirm
it reads close to the calibrated grams (±few %).

If the value is consistently **negative** with the weight applied:
the load cell wiring is inverted relative to mainline's convention.
Edit `[load_cell toolhead_load_cell]` and set:

```
sensor_orientation: inverted
```

Restart Klipper and re-run `LOAD_CELL_TARE` then `LOAD_CELL_CALIBRATE`.
The number sign flips and the calibration succeeds normally.

## 5. Tap-detection sanity check

Lightly tap the nozzle with your finger. With the standard
`trigger_force: 75` g this should:
- not trigger spuriously from idle vibration
- trigger reliably on a deliberate tap
- log the trigger event to `klippy.log`

To validate end-to-end:

```
LOAD_CELL_TEST_TAP LOAD_CELL=toolhead_load_cell
```

This arms the probe, waits for a tap, reports the measured peak force,
and disarms. Run it a few times to confirm reproducibility.

If `LOAD_CELL_TEST_TAP` fires on its own (no tap), either:
- Lower `trigger_force` is too low — raise it (try 100, then 150)
- Ambient vibration is high — check fans / belts / nearby motors
- Notch out a noise spike: open `LOAD_CELL_DIAGNOSTIC` traces (the file
  written to `/tmp/`) and look for a periodic component. If you see one
  at 50 or 60 Hz, set `notch_filter_frequencies: 50` (or 60) on
  `[load_cell_probe]`.

If `LOAD_CELL_TEST_TAP` doesn't fire on a deliberate tap:
- `trigger_force` is too high — lower it (try 50, then 30)
- The load cell's mechanical mount has too much give — check the
  toolhead assembly for play
- Counts are saturating — `LOAD_CELL_DIAGNOSTIC` showing values pinned
  at ±8388607 (24-bit limits) means the PGA gain is too high; lower the
  `gain:` value on `[cs1237 …]` (try 64 instead of 128) and re-calibrate

## 6. End-to-end probe verification

```
G28                                    # full home, including Z via load cell
BED_MESH_CALIBRATE                     # full bed-mesh probe
```

Healthy thresholds (rough):
- 20× repeated G28 Z: standard deviation < 0.01 mm
- BED_MESH_CALIBRATE: completes without spurious triggers
- `klippy.log`: no `cs1237 … overflows` warnings

If repeatability is worse than 0.01 mm σ:
- Tighten the toolhead mechanical mount
- Reduce probe speed (e.g. `speed: 3` on `[load_cell_probe]`)
- Increase `samples: 3` and `samples_result: average` to median-filter
  spurious triggers in software

If repeatability is much worse (>0.05 mm σ):
- Check that the load cell is not mechanically coupled to the toolhead
  fans (vibration ingress)
- Inspect the SCK / SDO traces with a scope; capacitive coupling on the
  CS1237 lines can show up as a noise floor in `LOAD_CELL_DIAGNOSTIC`

## Troubleshooting reference

| Symptom | Likely cause | Action |
|---|---|---|
| Samples not flowing | Wrong pins, wrong MCU, missing firmware build flag | INSTALL.md §3 |
| `counts_per_gram` negative | Wiring inversion | `sensor_orientation: inverted` |
| Counts pinned at limits | PGA gain too high | Lower `[cs1237].gain` |
| Spurious triggers | `trigger_force` too low or noise | Raise threshold or add notch filter |
| Misses on deliberate tap | `trigger_force` too high or mechanical play | Lower threshold; check mount |
| Periodic noise at mains freq | Mains hum coupling | `notch_filter_frequencies: 50` / `60` |
| Poor repeatability | Mechanical / vibration | Tighten mount; reduce probe speed |
