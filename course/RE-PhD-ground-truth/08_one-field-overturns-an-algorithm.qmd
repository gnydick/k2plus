# RE PhD · Chapter 8 — One Logged Field Overturns a Tested Algorithm: The Grid-Snap Bench

> **Objective.** After this chapter you can use a *single high-information runtime
> observation* to discriminate between two algorithm hypotheses that produce
> indistinguishable outputs in almost every case — and then turn that one observation into
> a corrected, **self-tested** re-implementation. You'll watch one field in one log line —
> `[START_X,START_Y,END_X,END_Y]=[5,3,6,4]` — settle a question that a year of reading the
> `.so` could not, kill a reasonable and *already-passing* port, and hand you the exact
> formula to rewrite it. You'll then reproduce `[5,3,6,4]` and the probed coordinates
> `217.5/260 × 132.5/175` from first principles, so the fix carries its own proof.

---

## 1. Concept — the discriminating observation

Chapter 1 ranked evidence by *authority for a claim-class* and showed the binary losing a
behavior question to a bench A/B. Chapter 2 built the controlled experiment. This chapter
sharpens both into a single move you will reach for again and again at PhD level: **finding
the one observable on which two surviving hypotheses must disagree, and reading exactly that
observable.**

Here is the situation that creates the need. You have reverse-engineered a subsystem far
enough that two distinct algorithms both fit *everything you have read*. They are not sloppy
guesses — each is internally consistent with the decompiler, the config, and the bulk of the
runtime logs. Worse, they produce the **same coarse output** in the common case. If you stop
at "the output looks right," you cannot tell them apart, and you will ship one of them on a
coin-flip. The trap is that the coin-flip *feels* like a decision, because both candidates
are defensible.

The escape is **information-theoretic, not effort-theoretic.** You do not settle this by
reading more decompilation — both hypotheses already survived the decompilation. You settle
it by asking: *on what single observable do these two hypotheses make different predictions,
and how do I get the device to print that observable?* The richest bench result is rarely a
megabyte of trace. It is **one field** — chosen because it is the field on which the
candidates diverge. Everything else in the log is confirmation of what you already knew; the
discriminating field is the only part carrying new bits.

The transferable skill has four parts:

1. **State both hypotheses crisply enough that they make a *differing prediction.*** Vague
   hypotheses ("it restricts the mesh somehow") cannot be discriminated; sharp ones ("the
   reported region is *coordinates*" vs. "the reported region is *grid indices*") can.
2. **Locate the field where they diverge** — ideally one the firmware already logs, so you
   need no new instrumentation.
3. **Read that field's *type and value*, not just its presence.** The bits live in whether a
   number is `222.88` (a float coordinate) or `5` (a small integer index).
4. **Convert the winning hypothesis into a re-implementation and a self-test** that
   regenerates the discriminating field, so "I decoded it" becomes "here is the code, and
   here is it reproducing the exact observation."

This is the same engine as Chapter 1's authority ladder, run at higher resolution: instead of
"structural vs. behavioral," the split is now *between two structurally-plausible behaviors*,
and the deciding rung is a single logged field.

---

## 2. The two hypotheses that agree on the coarse output

The target is Creality's **regional bed-mesh** feature. The reverse-engineering and port are
done (the re-implementation discipline that built `regional_bed_mesh.py` is RE Masters Ch. 7
mirror-upstream / Ch. 8 encoding-the-algorithm; the high_low/regional integrity arc is RE
Masters Ch. 11); the deliverable describes what the host function
`get_regional_cal_data` (`FUN_000570c0`) does at a high level — verbatim:

Source: `deliverables/prtouch_v3.md:715-733`

```text
     L740–1362), clamps to `bed_mesh.mesh_min/max`, recomputes the probe grid, and
     re-issues `BED_MESH_CALIBRATE` restricted to that region (L4029–4035, gated by
     `check_reise`; `PR_ERR_CODE_REGION_G29` on failure). Config:
     `regional_prtouch_switch`/`_percentage`, `need_steady_regional`. **NOW PORTED
     (2026-05-28):** `mainline_klipper/klippy/extras/regional_bed_mesh.py` —
     `REGIONAL_BED_MESH_CALIBRATE` parses the `; MINX/MAXX` headers and re-dispatches the
     stock `BED_MESH_CALIBRATE MESH_MIN/MESH_MAX/PROBE_COUNT`, reusing mainline's tested
     calibrate. **PRINT-CONTEXT VALIDATED 2026-05-28 (read-only, live print):** the
     firmware logged `[MINX..MAXY]=[222.88,135.03,240.38,152.53]` →
     `[START_X,START_Y,END_X,END_Y]=[5,3,6,4]` (grid INDICES) and probed the standard grid
     points 217.5/260 × 132.5/175. This **caught + fixed a port bug**: Creality SNAPS the
     box to the enclosing cells of the configured grid (probes a subset of the standard
     points) — it does NOT build a fresh grid like mainline `ADAPTIVE=1`. The port was
     rewritten to grid-snap; a self-test reproduces `[5,3,6,4]` and the exact coords.
     Forced divergence: mainline needs PROBE_COUNT≥3, so Creality's 2×2 snap → 3×3.
```

Read past the "FIXED" framing for a moment and recover the *pre-decision* state — the moment
when both algorithms were live. The decompiler told us, with certainty: regional meshing
reads the sliced model's bounding box from the `; MINX/MINY/MAXX/MAXY` slicer header
comments, clamps it to the configured `[bed_mesh]` bounds, and meshes a *smaller* region near
the model. That much is Claim-S-grade structure (Chapter 1) — settled, supreme authority.

But "mesh a smaller region near the model" admits **two concrete algorithms**, and the
decompiler's clamping-and-recompute code is consistent with both:

- **Hypothesis A — fresh grid (ADAPTIVE).** Take the raw model box
  `[222.88, 135.03, 240.38, 152.53]`, optionally pad it, and build a *brand-new* probe grid
  *over that box*: pick `MESH_MIN = (222.88, 135.03)`, `MESH_MAX = (240.38, 152.53)` (or
  padded), choose a point count, and probe a fresh lattice inside the model footprint. This is
  exactly what mainline Klipper's `BED_MESH_CALIBRATE ADAPTIVE=1` does, and it is what the
  **port's first version** did. It is the obvious, clean design.
- **Hypothesis B — snap to existing cells (Creality).** Do *not* invent new probe points.
  Take the configured full-bed grid (the one in `[bed_mesh]`), find which of its *existing*
  cells enclose the model box, and probe **that subset** of the standard points — i.e. snap
  the float box outward to integer grid indices and mesh the lattice you already had.

Both restrict the mesh to a smaller area near the model. Both are faster than a full-bed mesh.
Both probe "where the model prints." If you slice a model and watch the coarse outcome — "a
smaller mesh appeared near the part" — **A and B are indistinguishable.** A reviewer signing
off on either would be reasonable. The port shipped A, and A *passed* its print-context test
in the sense that the mesh did shrink to the model region.

The deliverable's `prtouch_v3.md:715-733` quietly records that A was wrong. The rest of this
chapter is *how one field proved it* — and why that is a method, not a lucky catch.

---

## 3. The single discriminating field

The two hypotheses make the *same* coarse prediction (a small mesh near the model). Where do
they make a *different* prediction? Ask what each would *report* if it logged its decision.

- Hypothesis A operates in **coordinates**. Its natural log of the region it chose would be a
  quadruple of **floats** in millimetres — the model box (or a padded version of it):
  numbers like `222.88, 135.03, 240.38, 152.53`, possibly nudged by a margin.
- Hypothesis B operates in **grid indices**. Its natural log of the region it chose would be a
  quadruple of **small integers** — *which columns and rows* of the existing grid it snapped
  to: numbers like `5, 3, 6, 4`, each in `[0, count-1]`.

That is the discriminating observable: **is the reported region a coordinate quadruple
(floats, mm) or an index quadruple (small ints)?** It is one field, and its *type* — not even
its value — carries the deciding bit. Now read what the live firmware actually logged. This is
the capture from the gate-test print run (Run F), the decisive two lines around the
center-Z reference probes that precede region selection:

Source: `scratch/_logs/highlow_runF_false_print.txt:14-19`

```text
[INFO] 2026-05-28 20:35:35,661 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=-0.016750 z_compensation=0.015000
[INFO] 2026-05-28 20:35:37,076 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=-0.019250 z_compensation=0.025000
[INFO] 2026-05-28 20:35:41,435 [root] [gcode:<lambda>:186] [GCODE_FILE] [MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
[INFO] 2026-05-28 20:35:41,437 [root] [gcode:respond_info:453] [GCODE_FILE][MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
```

Look at the line logged at `20:35:41,435` — it carries **both** quadruples side by side, which
is exactly what makes it decisive:

- `[MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53]` — the **float box**, four
  coordinates in mm. This is the slicer header, read straight from the gcode. It is consistent
  with *both* hypotheses (both start from the box), so it carries **zero** discriminating bits.
- `[START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4]` — **four small integers.** This is the
  region Creality actually selected. A coordinate-space algorithm (Hypothesis A) would have no
  reason to ever produce `5, 3, 6, 4`: its region is the float box, not a quadruple of
  single-digit integers. Small integers in `[0, count-1]` are **grid indices** — column 5 to
  column 6, row 3 to row 4. This field is *only* explicable under Hypothesis B.

One field. Its *type* (integer, not float) and its *magnitude* (single digits, not hundreds of
mm) jointly select **snap-to-existing-cells** and falsify **fresh-grid**. Note the corroborating
field on the same line: `RE_CNT=4` — the count of selected points — equals
`(END_X−START_X+1) × (END_Y−START_Y+1) = (6−5+1)×(4−3+1) = 2×2 = 4`. A fresh-grid algorithm
choosing its own point count has no reason to land on exactly the product of two
index-spans-plus-one. Under Hypothesis B it is forced.

> **Why this is a *method*, not a lucky log.** The firmware happened to log the indices, but
> you should not depend on luck. The general move is: before you run, write down *which field,
> at what type/units, distinguishes your candidates*, and design the capture to surface it. Had
> the firmware not logged indices, the same bits live in the **probed coordinates** themselves
> (next section): fresh-grid probes points *inside* `[222.88, 240.38]`; grid-snap probes the
> *configured* grid points, which lie *outside* the box on the snap-outward side. Either field
> discriminates; you only need one.

---

## 4. Decoding the snap formula — and proving it on the real grid

A discriminating observation is only half the prize. The other half is that it usually hands
you the **exact algorithm**, because to *reproduce* the field you must write down the formula
that generates it. Here the field is `[5, 3, 6, 4]`, and reproducing it forces out the snap math.

The port author decoded it and recorded the formula compactly. Verbatim, from the corrected
module's header (note this is the *fix*, written after the bench caught the bug):

Source: `mainline_klipper/klippy/extras/regional_bed_mesh.py:27-45`

```python
# HOW CREALITY PICKS THE REGION (bench-confirmed 2026-05-28 on the live printer):
#   It does NOT build a fresh grid over the raw model box. It SNAPS the box to
#   the enclosing cells of the *configured* grid and probes those existing grid
#   points (a subset of the full mesh). Decoded from the live log:
#       [MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53]
#       -> [START_X,START_Y,END_X,END_Y]=[5,3,6,4] (grid indices), RE_CNT=4
#   i.e. SX=floor((MINX-mesh_min)/spacing), EX=ceil((MAXX-mesh_min)/spacing),
#   clamped to [0, count-1]; probe grid points SX..EX x SY..EY.
#   This module reproduces that exactly, then re-dispatches the *stock*
#   BED_MESH_CALIBRATE with MESH_MIN=/MESH_MAX=/PROBE_COUNT= snapped to those
#   grid coords — reusing the tested upstream calibrate, no internal hooks.

# NOTE vs mainline's native `BED_MESH_CALIBRATE ADAPTIVE=1`: that path also
#   restricts to the print area but makes a *fresh* grid (model box +/- margin,
#   ratio-scaled count) from `exclude_object`. It's the better choice if your
#   slicer emits exclude_object. This module is the Creality-faithful, grid-
#   ALIGNED variant driven by the `; MINX/MAXX` headers. (An earlier version of
#   this file used the adaptive-style fresh-grid math; the bench A/B above showed
#   Creality grid-snaps, so it was corrected.)
```

The formula, isolated:

```
spacing  = (mesh_max - mesh_min) / (count - 1)        # the configured grid step, per axis
START_i  = clamp( floor((BOX_min - mesh_min) / spacing), 0, count-1 )   # snap LOW edge down
END_i    = clamp( ceil ((BOX_max - mesh_min) / spacing), 0, count-1 )   # snap HIGH edge up
grid_coord(i) = mesh_min + i * spacing                # index -> probe coordinate
```

`floor` on the low edge and `ceil` on the high edge is the load-bearing detail: it snaps the
box **outward** to the *enclosing* cells, guaranteeing the snapped region fully contains the
model. That asymmetry is the signature of "snap to enclosing cells," and it is exactly what
makes the result a pair of integers rather than a pair of coordinates.

Now prove the formula reproduces the log. The decisive subtlety: **which grid?** The port's
own bundled config (`mainline_klipper/config/k2plus_full.cfg:225-229`) ships
`mesh_min: 20,20 / mesh_max: 330,330 / probe_count: 9,9`, but the *live printer that produced
the log* runs a different `[bed_mesh]`. You must reproduce against the grid the device actually
had, which is the shipped Creality profile:

Source: `rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:357-361`

```ini
[bed_mesh]
speed: 100
mesh_min: 5,5
mesh_max: 345,345
probe_count:9,9
```

So `mesh_min = 5`, `mesh_max = 345`, `count = 9` per axis, and the model box from the log is
`[222.88, 135.03, 240.38, 152.53]`. Work it by hand:

```
spacing = (345 - 5) / (9 - 1) = 340 / 8 = 42.5 mm

START_X = floor((222.88 - 5) / 42.5) = floor(217.88 / 42.5) = floor(5.126) = 5
END_X   = ceil ((240.38 - 5) / 42.5) = ceil (235.38 / 42.5) = ceil (5.538) = 6
START_Y = floor((135.03 - 5) / 42.5) = floor(130.03 / 42.5) = floor(3.060) = 3
END_Y   = ceil ((152.53 - 5) / 42.5) = ceil (147.53 / 42.5) = ceil (3.471) = 4
```

`[START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4]` — **the logged quadruple, exactly.** And the
probe coordinates, `grid_coord(i) = 5 + i*42.5`:

```
X: index 5 -> 5 + 5*42.5 = 217.5      index 6 -> 5 + 6*42.5 = 260.0
Y: index 3 -> 5 + 3*42.5 = 132.5      index 4 -> 5 + 4*42.5 = 175.0
```

`217.5 / 260` in X and `132.5 / 175` in Y — and those are precisely the probe points the same
log reports the firmware visiting next:

Source: `scratch/_logs/highlow_runF_false_print.txt:18-21`

```text
[INFO] 2026-05-28 20:35:44,669 [root] [gcode:respond_info:453] probe at 260.000,132.500 is z=-0.070250 z_compensation=0.017000
[INFO] 2026-05-28 20:35:47,596 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=-0.107750 z_compensation=0.037000
[INFO] 2026-05-28 20:35:48,855 [root] [gcode:respond_info:453] probe at 217.250,132.750 is z=-0.110250 z_compensation=0.027000
[INFO] 2026-05-28 20:35:51,788 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=-0.042750 z_compensation=0.010000
```

Read the coordinates: `260.000,132.500`, `217.500,132.500`, `217.500,175.000` — these are the
corners `{217.5, 260} × {132.5, 175}`, the *configured* grid points at indices `{5,6} × {3,4}`.
(The `217.250,132.750` line at `20:35:48` is a re-touch / settle probe a quarter-millimetre off
the grid point — the load-cell contact routine's own jitter, not a new region point; it does not
change the index decode.) **Three independent fields agree:** the index quadruple `[5,3,6,4]`,
the count `RE_CNT=4`, and the actual probed coordinates `217.5/260 × 132.5/175`. There is no
float-box, fresh-grid interpretation under which the device probes `260.0` — a point *outside*
the model's `MAXX=240.38` — yet snap-to-enclosing-cells *requires* it, because cell index 6 sits
at `260.0`. The fresh-grid hypothesis is not merely unsupported; it is **contradicted** by where
the nozzle went.

---

## 5. The port-bug catch — what the field overturned

This is the part that makes the chapter a PhD lesson rather than a decode exercise. The fresh-grid
algorithm was not a strawman. It was the **shipped port**, it matched **mainline's own
`ADAPTIVE=1`**, and it had **passed** its print-context check in the only sense the author had
tested (the mesh shrank to the model). The findings doc records the exact moment one field
reversed it:

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:430-439`

```text
**PRINT-CONTEXT VALIDATED 2026-05-28 (read-only live print of a small off-center model):**
firmware logged `[GCODE_FILE][MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53],
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4, PB_CNT=3` and probed the 2×2 standard
grid points 217.5/260 × 132.5/175. **Decoded the exact algorithm + CAUGHT A PORT BUG:**
Creality SNAPS the model box to enclosing grid INDICES (SX=floor((MINX-mesh_min)/spacing),
EX=ceil(...), clamp [0,N-1]; grid coord = mesh_min + i*spacing) and probes that subset of
the configured grid — it does NOT build a fresh grid (which is what mainline `ADAPTIVE=1`
and my first port version did). Rewrote regional_bed_mesh.py to grid-snap; self-test
reproduces `[5,3,6,4]` + exact coords. Forced divergence: mainline BED_MESH_CALIBRATE
needs PROBE_COUNT≥3 so the 2×2 → 3×3. Capture: scratch/_logs/klippy_tail_E.txt.
```

Three things to internalize from `it does NOT build a fresh grid (which is what mainline
ADAPTIVE=1 and my first port version did)`:

1. **A passing test did not protect the wrong algorithm.** The port produced a smaller mesh near
   the model; that is what a casual check looks for, and Hypothesis A passed it. The coarse
   output was *right*; the algorithm underneath was *wrong*. A test that only checks the coarse
   output cannot catch this class of bug — only the discriminating field can.
2. **"Matches mainline" is not "matches the target."** Hypothesis A was endorsed by upstream
   Klipper's own adaptive code. That endorsement is irrelevant to *what Creality does*. When you
   port a proprietary behavior, the spec is the proprietary device, not the open-source analog
   that happens to solve a similar problem differently. (This is the Chapter-1 pitfall
   "Validating the wrong artifact" in a new dress.)
3. **The bug was invisible until exactly the right model.** A model whose box snapped to the
   *same* region a fresh grid would have built (e.g. a part filling whole cells edge-to-edge)
   would have made A and B agree even on the probed coordinates. The author needed a **small,
   off-center** model — one whose box falls *partway* across cells — so that snap-outward and
   build-fresh land on visibly different points (`260.0`, outside the box, is the tell). Choosing
   the stimulus that *maximizes* the divergence is part of the method; a centred full-bed part
   would have hidden it.

The fix changed the port's region selection from coordinate-space to index-space. The corrected
re-implementation, verbatim — the `_snap` helper that encodes the decoded formula, the
`PROBE_COUNT≥3` expansion that handles the one honest divergence, and the re-dispatch to stock
`BED_MESH_CALIBRATE`:

Source: `mainline_klipper/klippy/extras/regional_bed_mesh.py:196-249`

```python
        # CREALITY-FAITHFUL region (bench-confirmed 2026-05-28 against the live
        # printer). Creality does NOT mesh a fresh grid over the raw model box
        # (that is mainline's `ADAPTIVE=1`); it SNAPS the box to the enclosing
        # cells of the configured grid and probes the existing grid points.
        # Decoded from the live log line:
        #   [MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53]
        #   -> [START_X,START_Y,END_X,END_Y]=[5,3,6,4] (grid indices), RE_CNT=4
        #   SX=floor((MINX-mesh_min)/dx); EX=ceil((MAXX-mesh_min)/dx); clamp[0,N-1]
        #   grid coord(i) = mesh_min + i*spacing; spacing = (mesh_max-mesh_min)/(N-1)
        dx = (omxx - omnx) / (oxc - 1) if oxc > 1 else 1.0
        dy = (omxy - omny) / (oyc - 1) if oyc > 1 else 1.0

        def _snap(lo, hi, gmin, step, count):
            si = max(0, min(count - 1, int(math.floor((lo - gmin) / step))))
            ei = max(0, min(count - 1, int(math.ceil((hi - gmin) / step))))
            if ei <= si:
                ei = min(count - 1, si + 1)
            return si, ei

        sx, ex_i = _snap(minx, maxx, omnx, dx, oxc)
        sy, ey_i = _snap(miny, maxy, omny, dy, oyc)
        if pad_cells:
            sx = max(0, sx - pad_cells); ex_i = min(oxc - 1, ex_i + pad_cells)
            sy = max(0, sy - pad_cells); ey_i = min(oyc - 1, ey_i + pad_cells)

        # mainline BED_MESH_CALIBRATE enforces PROBE_COUNT >= 3 (Creality probed a
        # 2x2 here); expand the index span (centered, clamped) to min_probe_count.
        def _ensure_min(si, ei, count, need):
            need = min(need, count)
            while (ei - si + 1) < need:
                if si > 0:
                    si -= 1
                elif ei < count - 1:
                    ei += 1
                else:
                    break
            return si, ei

        sx, ex_i = _ensure_min(sx, ex_i, oxc, self.min_probe_count)
        sy, ey_i = _ensure_min(sy, ey_i, oyc, self.min_probe_count)

        amnx = omnx + sx * dx; amxx = omnx + ex_i * dx
        amny = omny + sy * dy; amxy = omny + ey_i * dy
        nx = ex_i - sx + 1; ny = ey_i - sy + 1

        gcmd.respond_info(
            "regional_bed_mesh: model box (%.1f,%.1f)-(%.1f,%.1f) -> grid idx "
            "[%d,%d]-[%d,%d] -> mesh (%.1f,%.1f)-(%.1f,%.1f) probe_count=%d,%d"
            % (box[0], box[1], box[2], box[3], sx, sy, ex_i, ey_i,
               amnx, amny, amxx, amxy, nx, ny))
        self.gcode.run_script_from_command(
            "BED_MESH_CALIBRATE MESH_MIN=%.3f,%.3f MESH_MAX=%.3f,%.3f "
            "PROBE_COUNT=%d,%d %s"
            % (amnx, amny, amxx, amxy, nx, ny, extra))
```

Three landmarks tie this code back to the field that produced it:

1. **`_snap` is the decoded formula, line for line.** `int(math.floor((lo - gmin) / step))` is
   `START_i = floor((BOX_min − mesh_min) / spacing)`; `int(math.ceil(...))` is the `ceil` on the
   high edge; the `max(0, min(count - 1, …))` is the `clamp [0, count-1]`. This is the *direct
   transcription of the observation into code* — the field told you the operations, and the
   operations are right here. The earlier fresh-grid version had no `floor`/`ceil`-to-index step
   at all; it carried floats straight into `MESH_MIN/MESH_MAX`.
2. **`_ensure_min` is the one honest divergence, isolated and labelled.** Creality probed a `2×2`
   (`RE_CNT=4`). Mainline's `BED_MESH_CALIBRATE` refuses `PROBE_COUNT < 3`. Rather than silently
   diverge, the port *expands* the snapped span to `min_probe_count` and the comment states why
   (`Creality probed a 2x2 here`). A PhD-grade port records the place where faithful replication
   is impossible and explains the compromise — it does not paper over it. (Chapter 1's `UNDETERMINED`
   discipline applied to a *forced* difference rather than an unknown one.)
3. **The re-dispatch reuses the tested upstream calibrate.** Having snapped to grid coords, the
   module hands `MESH_MIN/MESH_MAX/PROBE_COUNT` to stock `BED_MESH_CALIBRATE` rather than
   re-implementing probing. The novel, RE-derived logic is *only* the region selection; the
   well-tested part is borrowed. This keeps the surface of the fix small and the blast radius of a
   mistake confined to the eight lines of `_snap`.

---

## 6. The self-test that closes the loop

A decode you cannot re-run is a claim, not a result. The corrected algorithm earns the word
"validated" only by **regenerating the discriminating field from scratch.** Here is that
self-test — the `_snap` formula applied to the *live* grid and model box, asserting it reproduces
`[5,3,6,4]` and the probed coordinates. It is the same logic as the module's `_snap`, with the
exact numbers from `rootfs/.../printer.cfg` and the Run-F log:

```python
import math

# Live K2 Plus grid, verbatim from
#   rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:357-361
mesh_min, mesh_max, count = (5.0, 5.0), (345.0, 345.0), (9, 9)

# Model box, verbatim from
#   scratch/_logs/highlow_runF_false_print.txt:16  ([MINX,MINY,MAXX,MAXY])
minx, miny, maxx, maxy = 222.88, 135.03, 240.38, 152.53

dx = (mesh_max[0] - mesh_min[0]) / (count[0] - 1)   # 42.5
dy = (mesh_max[1] - mesh_min[1]) / (count[1] - 1)   # 42.5

def snap(lo, hi, gmin, step, n):
    si = max(0, min(n - 1, int(math.floor((lo - gmin) / step))))
    ei = max(0, min(n - 1, int(math.ceil ((hi - gmin) / step))))
    if ei <= si:
        ei = min(n - 1, si + 1)
    return si, ei

sx, ex = snap(minx, maxx, mesh_min[0], dx, count[0])
sy, ey = snap(miny, maxy, mesh_min[1], dy, count[1])
coord = lambda i, gmin, step: gmin + i * step

assert [sx, sy, ex, ey] == [5, 3, 6, 4]                       # the logged indices
assert (coord(sx, mesh_min[0], dx), coord(ex, mesh_min[0], dx)) == (217.5, 260.0)
assert (coord(sy, mesh_min[1], dy), coord(ey, mesh_min[1], dy)) == (132.5, 175.0)
assert (ex - sx + 1) * (ey - sy + 1) == 4                      # RE_CNT
print("[START_X,START_Y,END_X,END_Y] =", [sx, sy, ex, ey])
print("X grid coords:", coord(sx, mesh_min[0], dx), coord(ex, mesh_min[0], dx))
print("Y grid coords:", coord(sy, mesh_min[1], dy), coord(ey, mesh_min[1], dy))
print("RE_CNT =", (ex - sx + 1) * (ey - sy + 1))
print("OK: reproduced [5,3,6,4] and coords 217.5/260 x 132.5/175")
```

Run it, and read the **exact output** (run in this repo, `py -3`):

```text
[START_X,START_Y,END_X,END_Y] = [5, 3, 6, 4]
X grid coords: 217.5 260.0
Y grid coords: 132.5 175.0
RE_CNT = 4
OK: reproduced [5,3,6,4] and coords 217.5/260 x 132.5/175
```

Every `assert` passed: the indices, both pairs of grid coordinates, and the count. The decode is
no longer a story about a log line — it is an executable that produces the firmware's observed
output from first principles. That is the discriminating-observation method run to completion:
*find the field → read its type → decode the algorithm that explains it → re-implement →
regenerate the field.* If the assertion had failed on the live grid (it does, silently, on the
*port's bundled* `mesh_min:20` grid — see the Pitfalls), you would know your decode was wrong
before you ever flashed anything.

---

## 7. The discriminating-observation diagram

```{mermaid}
flowchart TB
    DEC["Decompiler (Claim-S, settled):<br/>regional meshing reads the model box from<br/>; MINX/MINY/MAXX/MAXY headers, clamps to<br/>[bed_mesh] bounds, meshes a smaller region"]

    DEC --> HA["HYPOTHESIS A — fresh grid (ADAPTIVE)<br/>build a NEW lattice over the model box<br/>(= mainline ADAPTIVE=1 = port v1)<br/>reports region in COORDINATES (floats, mm)"]
    DEC --> HB["HYPOTHESIS B — snap to existing cells (Creality)<br/>snap box to enclosing grid INDICES,<br/>probe that subset of the configured grid<br/>reports region in INDICES (small ints)"]

    HA --> COARSE["SHARED COARSE OUTPUT:<br/>'a smaller mesh appeared near the model'<br/>(indistinguishable — both pass a casual check)"]
    HB --> COARSE

    COARSE --> FIELD{"THE ONE DISCRIMINATING FIELD:<br/>is the reported region<br/>COORDINATES or INDICES?"}

    LOG["Run F live log (read-only):<br/>[MINX..MAXY]=[222.88,135.03,240.38,152.53]  (floats — 0 bits)<br/>[START_X,START_Y,END_X,END_Y]=[5,3,6,4]  (small ints!)<br/>RE_CNT=4; probed 217.5/260 x 132.5/175"]
    LOG ==>|"the quadruple is INTEGERS"| FIELD

    FIELD ==>|"integers -> selects B, falsifies A"| WIN["WINNER: grid-snap (Creality)<br/>port v1 (fresh grid) was a BUG"]
    FIELD -. "floats would have selected A" .-> HA

    WIN --> FORMULA["Decoded formula:<br/>spacing=(mesh_max-mesh_min)/(count-1)<br/>SX=floor((MINX-mesh_min)/spacing)<br/>EX=ceil((MAXX-mesh_min)/spacing), clamp[0,count-1]<br/>coord(i)=mesh_min+i*spacing"]

    FORMULA --> FIX["Rewritten regional_bed_mesh.py _snap/_ensure_min<br/>(+ PROBE_COUNT>=3 honest divergence: 2x2 -> 3x3)"]
    FIX --> TEST["Self-test on the LIVE grid (5/345/9):<br/>asserts [5,3,6,4], coords 217.5/260 x 132.5/175, RE_CNT=4<br/>ALL PASS"]
    TEST ==> TRUTH(["Ground truth:<br/>Creality grid-snaps; the port is corrected and self-proving"])
```

The solid spine is the decisive path: the shared coarse output forks at the one field, the
integer quadruple from the live log selects B, the decoded formula and the passing self-test close
the loop. The dotted edge is the counterfactual — *had* the field been floats, it would have
selected A — which is what makes the field discriminating rather than merely confirmatory.

---

## 8. Recreate-anywhere recipe — discriminate two surviving hypotheses with one field

The target is a 3-D-printer mesh; the move is universal — it applies any time two
algorithm hypotheses survive your static analysis and agree on the common-case output.

1. **State both hypotheses until they make a *differing prediction.*** "It restricts the region"
   is not enough. Push each candidate to a concrete behavior whose *report* would differ:
   coordinates vs. indices, eager vs. lazy, big-endian vs. little, signed vs. unsigned, retry-3×
   vs. retry-forever. If you cannot name a field on which they differ, you have one hypothesis
   stated two ways — keep refining.
2. **Choose the field that maximizes the divergence and minimizes interpretation.** Prefer a field
   the system *already* emits (a log line, a status field, a register) over new instrumentation.
   Prefer a field whose **type or units** carries the bit (a float vs. an int is unambiguous; a
   value that "looks plausible either way" carries less).
3. **Choose the stimulus that *separates* the candidates.** A small, off-center model split the
   snap-outward and fresh-grid predictions; a centred full-bed part would have hidden them. Design
   the input so the two algorithms are forced to disagree, then look for the disagreement.
4. **Read the field's *type and value*, against the *real* environment.** Reproduce against the
   configuration the device actually ran (here: the shipped `printer.cfg` grid, *not* your port's
   bundled config). A reproduction against the wrong constants will "fail" a correct decode.
5. **Decode by reproduction.** Write the formula that *generates* the discriminating field, then
   compute it by hand against the captured inputs and confirm it lands on the observed value.
   Reproducing the field *is* the decode.
6. **Re-implement, isolating any forced divergence.** Transcribe the decoded formula into code;
   where faithful replication is impossible (a downstream constraint like `PROBE_COUNT≥3`),
   isolate the compromise in a named, commented step rather than smearing it through the logic.
7. **Self-test by regenerating the field.** The re-implementation must reproduce the
   discriminating observation (and its corroborators — here `RE_CNT` and the probed coords) under
   assertion. A decode without a regenerating test is a hypothesis wearing a result's clothes.

**What changes off-target.** The *field* changes with the domain: a protocol RE discriminates
"length-prefixed vs. delimiter-terminated" by one captured packet's framing byte; a scheduler RE
discriminates "FIFO vs. priority" by the *order* of two logged wakeups; a crypto RE discriminates
"CBC vs. CTR" by whether two identical plaintext blocks produce identical ciphertext (one field:
are blocks 3 and 7 equal?); a malware RE discriminates "domain-generation vs. hardcoded C2" by one
DNS query's *shape*. The instrument changes (log, pcap, trace, debugger watch); the move — *find
the one observable on which surviving hypotheses must disagree, read exactly that, and reproduce
it* — does not.

---

## 9. Pitfalls

- **Stopping at the coarse output ("it looks right").** Hypotheses A and B both produced "a smaller
  mesh near the model," and A *shipped* on that basis. Symptom: a test that asserts only the gross
  shape of the result ("mesh count went down," "the region is near the part"). Fix: before you
  trust a passing test, ask *which wrong algorithm would also pass it* — if you can name one, your
  test does not discriminate, and you must read the field that does.
- **Reproducing against the wrong configuration.** The snap math reproduces `[5,3,6,4]` on the live
  grid `mesh_min:5 / mesh_max:345 / count:9` (`rootfs/.../printer.cfg:357-361`). On the port's
  *bundled* `mesh_min:20 / mesh_max:330 / count:9` (`k2plus_full.cfg:225-229`) it does **not** —
  `spacing=38.75`, and `floor((135.03−20)/38.75)=floor(2.968)=2`, giving `START_Y=2`, not `3`. Same
  correct formula, wrong constants, "failed" reproduction. Symptom: your decode is right but the
  numbers won't line up. Fix: always reproduce against the environment that *produced the log*, not
  the environment you happen to be developing in. (This is Chapter 1's address-space gotcha in a new
  guise — know which world your numbers live in.)
- **Mistaking a settle/jitter sample for a region point.** The log shows `217.250,132.750` between
  the clean grid points — a quarter-mm off `217.5,132.5`. That is the load-cell contact routine
  re-touching, not a 5th region point; counting it would corrupt your index decode and your
  `RE_CNT`. Symptom: more probed coordinates than `RE_CNT` predicts. Fix: separate region-selection
  points (on the grid, integer-indexable) from probing-mechanism artefacts (sub-mm offsets, repeats)
  before you reverse the algorithm.
- **Letting "matches mainline / matches the textbook" stand in for "matches the target."** Hypothesis
  A was endorsed by upstream `ADAPTIVE=1`; the endorsement was irrelevant. Symptom: "this is how
  Klipper/glibc/the RFC does it, so the firmware must too." Fix: the spec is the *actual artifact*
  under study; an analog that solves a similar problem differently is a *third* hypothesis, not
  evidence for either of yours.
- **Choosing a stimulus that hides the divergence.** A part filling whole cells edge-to-edge would
  have made snap-to-cells and fresh-grid agree on the probed coordinates, and the field would not
  have discriminated. Symptom: you ran the experiment, the candidates still agree. Fix: the input
  is part of the experiment — pick the one that *forces* divergence (small, off-center, falling
  partway across cells), and if your first stimulus didn't separate them, change the stimulus, not
  the conclusion.
- **Declaring victory without regenerating the field.** "I decoded it" is a hypothesis until an
  executable reproduces the observation. Symptom: a deliverable that *describes* the formula but
  ships no self-test. Fix: the §6 assert-on-`[5,3,6,4]` test — a decode that cannot regenerate its
  own discriminating observation has not been validated, only narrated.

---

## 10. Exercise

You have the four cited artifacts: the Run-F log (`scratch/_logs/highlow_runF_false_print.txt`),
the corrected module (`mainline_klipper/klippy/extras/regional_bed_mesh.py`), the live grid
(`rootfs/.../F008_CR0CN240319C13/printer.cfg`), and the findings doc.

1. **State the differing prediction yourself.** In one sentence each, write what Hypothesis A
   (fresh grid) and Hypothesis B (grid-snap) would *report as the chosen region* for the model box
   `[222.88, 135.03, 240.38, 152.53]`. Then name the single field in
   `highlow_runF_false_print.txt:16` whose **type** decides between them, and say how many
   discriminating bits the *other* quadruple on that line carries (answer: zero — both hypotheses
   start from it).
2. **Reproduce the indices by hand, then break them.** Compute `spacing`, `START_X`, `END_X`,
   `START_Y`, `END_Y` from the §4 formula against the *live* grid (`mesh_min:5, mesh_max:345,
   count:9`) and confirm `[5,3,6,4]`. Now recompute against the *port's bundled* grid
   (`k2plus_full.cfg`: `mesh_min:20, mesh_max:330, count:9`) and show which index changes and why.
   Which pitfall did you just demonstrate?
3. **Confirm the field selects B from the *coordinates*, not just the indices.** Using only the
   probed-coordinate lines (`highlow_runF_false_print.txt:18-21`), argue that the device probed a
   point *outside* the model's `MAXX=240.38` (`260.0`). Explain why fresh-grid (A) cannot produce
   that and snap-outward (B) requires it — i.e. show the coordinates alone discriminate even if the
   index quadruple had never been logged.
4. **Run the self-test and make it fail honestly.** Run the §6 self-test as written (expect all
   asserts to pass). Then change *only* `mesh_max` to `330.0` and re-run; record which assert fires
   first and the wrong indices it produced. Write the one-sentence postmortem distinguishing "the
   decode is wrong" from "the reproduction used the wrong constants."

> **Checkpoint:** you can take two algorithm hypotheses that survive static analysis and agree on
> the common-case output, name the single observable on which they *must* disagree, design a
> stimulus and read exactly that field's type/value to select the winner, decode the formula by
> reproducing the field, and ship a self-test that regenerates it — `[5,3,6,4]`, `RE_CNT=4`, and
> `217.5/260 × 132.5/175` — from first principles. Next: when you can read an algorithm's shape
> but the data you captured structurally cannot reproduce its numbers — the recovered-shape /
> `DEFERRED`-bits limit.
