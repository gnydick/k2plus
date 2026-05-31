> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 11 — Re-implementing on stock Klipper

Understanding the firmware is half the job; the deliverable is a working
re-implementation on **stock open-source Klipper**. This chapter is about turning
verified RE findings into code that runs — and the discipline that keeps the port
honest: *verify every upstream API you call, and mirror an existing module rather
than inventing structure.*

The port lives in `mainline_klipper/`. Structure: one module per
*added-or-changed* behavior (the Ch. 3 triage), plus the MCU C driver and a patch to
register the new sensor.

## Principle 1: mirror the closest upstream module exactly

Don't invent a sensor framework — copy the shape of the nearest mainline one. The
CS1237 is electrically just like the HX711, so `cs1237.py` mirrors `hx71x.py`
*structurally, line for line*: same `bulk_sensor.FixedFreqReader(mcu, smooth, "<i")`
for decoding 4-byte little-endian samples, same `BatchBulkHelper` cadence, same
`add_client` / `get_range` / `get_samples_per_second` API surface, same
`setup_trigger_analog` hook that `load_cell_probe` expects.

```python
# cs1237.py — same decoding as hx71x.py: 4-byte LE int32 stream
self.ffreader = bulk_sensor.FixedFreqReader(mcu, chip_smooth, "<i")
self.batch_bulk = bulk_sensor.BatchBulkHelper(
    self.printer, self._process_batch,
    self._start_measurements, self._finish_measurements, UPDATE_INTERVAL)
```

The *only* CS1237-specific code is `_encode_cfg` (Ch. 4). Everything else is "do what
HX711 does," which means it inherits years of upstream correctness for free and slots
into `load_cell.py` / `load_cell_probe.py` through the standard sensor protocol.
Registration is a two-line patch (`cs1237_load_cell.patch`) adding `cs1237` to each
file's sensor-type dict — not a fork of those files.

> **An early failure exactly here:** my first CS1237 driver used wrong `sensor_bulk`
> API names, the wrong sample format, and was missing required sensor methods —
> because I invented the structure instead of mirroring `hx71x.py`. The rewrite to
> *mirror* fixed all of it at once. When mainline already has a near-twin, copy it.

## Principle 2: verify every API against the real Klipper source

A port that calls `mesh.build_mesh(...)` or wraps `BedMesh.set_mesh` is only correct
if those methods *exist with that signature* in the Klipper you target. We pinned a
specific Klipper checkout (`reference/klipper/`, commit `b7c0329`) and verified each
hook against it, citing line numbers in the code comments:

```python
# Hook point: `BedMesh.set_mesh(z_mesh)` (verified at bed_mesh.py:137).
# `ZMesh.build_mesh(z_matrix)` (bed_mesh.py:1405) rewrites both
# `probed_matrix` and the interpolated `mesh_matrix`.
```

Comments that cite `file:line` aren't decoration — they're the audit trail that lets
the next person confirm the hook still exists after a Klipper upgrade. (This is the
same evidence-citing discipline as the deliverable, applied to source code.)

## Principle 3: integrate by wrapping, not forking

`bed_mesh_fall_comp.py` doesn't fork `bed_mesh.py`. It registers a `klippy:connect`
handler, finds `bed_mesh`, and **monkey-wraps** `set_mesh`:

```python
orig_set_mesh = bed_mesh.set_mesh
def wrapped_set_mesh(mesh):
    if mesh is not None:
        try: fc._apply_to(mesh)
        except Exception: logging.exception("...failed to apply compensation")
    return orig_set_mesh(mesh)
bed_mesh.set_mesh = wrapped_set_mesh
```

Wrapping keeps the port as a drop-in `[bed_mesh_fall_comp]` config section the user
opts into, with zero edits to upstream files — so a Klipper update doesn't conflict.

## The fall_comp bug: the case study of this whole book

The RE (Ch. 10) refuted two of my earlier guesses about the sag-compensation math:

- I'd implemented `diagonal:` as adding `diagonal[(i+j) % N]` (a modulo "band"
  wrapping around anti-diagonals).
- I'd implemented `axis:` as a **3×3 quantized grid** (`axis[3*i_q + j_q]`).

The verified decompile of `FUN_000516f0` (diagonal) and `FUN_00054250` (axis) showed
both were wrong. The truth:

- **axis** is a **per-column constant**: resize the comp vector to N columns
  (pad with 0.0 / truncate), then `z[:, j] += fit[j]`.
- **diagonal** is: rotate the probed matrix 90°, add the (resized) vector as a
  per-column constant on the rotated matrix, rotate back.

The corrected code, with the resize primitive the decompile revealed:

```python
@staticmethod
def _resize(vec, n):
    # Creality FUN_00054250 L361-460 / FUN_000516f0 L652-685:
    # if len(comp) < N: comp = list(comp)+[0]*(N-len); else: comp = comp[:N]
    return (list(vec) + [0.0] * max(0, n - len(vec)))[:n]

def _apply_axis(self, probed):          # per-column, NOT a 3x3 grid
    N = len(probed[0])
    fit = self._resize(self.axis, N)
    for i in range(len(probed)):
        for j in range(N):
            probed[i][j] += fit[j]
    return probed
```

The K2 Plus ships **9** axis values for a **9-column** mesh — they map 1:1 as an
X-axis sag profile, which is the tell that "per-column" is right and "3×3" was a
coincidence of small numbers. A second source (the real config) confirmed the
decompile.

## Principle 4: document divergences instead of hiding them

Where the port deliberately differs from Creality, say so in a `NOTE` with the
evidence. `bed_mesh_fall_comp.py` carries one: stock firmware **gates** fall-comp on
chamber temperature (only applies when `chamber_temp_now > start_print_temp`, i.e. a
real chamber-heated print). The port applies it unconditionally when configured — a
deliberate simplification, flagged for the reader who wants bug-for-bug parity. Three
other modules (`load_cell_pa_tune`, `load_cell_outlier_check`,
`load_cell_g28_precise`) carry similar evidence-citing `NOTE` blocks for divergences
that are *pending bench-validation* — which is the next chapter.

## Principle 5: the strongest port reuses the upstream feature you didn't know existed

Late in the project we set out to port Creality's *regional* meshing
(`get_regional_cal_data`: probe only the model's footprint, read from the gcode's
`; MINX/MAXX` headers). Before writing a line, the Ch. 11 reflex — *does upstream
already do this?* — paid off enormously: mainline Klipper has **adaptive bed meshing**
(`bed_mesh.set_adaptive_mesh()`), whose math is *identical* to Creality's — region
from object bounds, the same margin, the same clamp-to-configured-bounds, the same
ratio-scaled probe count. The only difference is the **input source**: mainline reads
`exclude_object`; Creality reads the gcode headers.

So the "port" collapsed from a from-scratch reimplementation to a **thin compat shim**
(`regional_bed_mesh.py`, ~180 lines): parse the `; MINX/MAXX` headers, compute the
region exactly as both sides do, then re-dispatch the *stock*
`BED_MESH_CALIBRATE MESH_MIN=… MESH_MAX=… PROBE_COUNT=…` — reusing upstream's tested,
maintained calibrate via its public gcode params, with no reach into internals.
Discovering the upstream twin turned a risky build into a 30-line region calculation
around battle-tested code. Always check upstream *before* you implement; the best port
is the one you barely had to write.

## Principle 6: when the model was wrong, replace it honestly — don't leave the corpse

The same investigation killed an earlier port module: `high_low_temp_leveling.py` had
implemented a guessed "two-temperature double-mesh," which the decomp + a cold-and-hot
bench A/B both refuted (Ch. 13). The honest fix wasn't to quietly leave the wrong code
or silently delete it — it was to **rewrite the module into a documented no-op shim**
that (a) records the full RE story and the bench result, (b) states plainly what the
flag really is (the enable gate for the regional path), and (c) points at the module
that now does the real thing. A refuted implementation left running is worse than no
implementation; a refuted implementation *relabelled with its evidence* is a teaching
artifact.

Every `.py` in the port compiles clean (`py -3 -m py_compile`); compiling is the
floor, not the proof. The proof is hardware (Ch. 12) — and the regional shim's proof
specifically needs a **print-context** run (a sliced model with `; MINX/MAXX` headers),
since region-restriction does nothing without a model to restrict to.

Next: [Chapter 12 — Validating against live hardware (read-only)](12_bench_validation.md)
