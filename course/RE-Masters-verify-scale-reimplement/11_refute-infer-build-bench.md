# RE Masters · Chapter 11 — When the Binary Refutes You: the `high_low` / regional Arc

> **Objective.** After this chapter you can run the full *integrity arc* of a hard
> verification: take a model **you yourself wrote** in an earlier port, watch the binary
> **refute** it, **re-bound** the real feature from binary + shipped config, **build** a
> faithful re-implementation of the verified-different feature on a clean host, and then
> let read-only bench A/Bs **disprove** the gate you *inferred* — ending not at a triumphant
> "it does X" but at an honestly-labeled **UNDETERMINED**. You will do it on one real
> feature, `high_low_temp_leveling`, and learn why that endpoint is the *strong* result,
> not the weak one.

> **UPDATE (2026-05-29) — read the arc first, then the coda.** The `UNDETERMINED` endpoint
> this chapter lands on was, months later, **RESOLVED** by a method the arc had not yet
> applied (an exhaustive line-by-line transcription of *both arms* of the branch, not the
> mesh log). The whole journey below — including the honest `UNDETERMINED` — stands as a
> correct historical snapshot and is *vindicated* by what came next; read it as written.
> The resolution (and why it confirms rather than embarrasses the refusal to guess) is the
> coda in §9a. Canonical mechanism + the "honest endpoint reopens" lesson live in
> **RE PhD Ch. 12 §7a**.

---

## 1. Concept

Chapter 1 of this volume taught you to *grade* claims — CONFIRMED / INFERRED /
HYPOTHESIS — by counting independent evidence classes. Chapters 3–4 taught you to *scale*
that grading with adversarial verification and a multi-agent pipeline. This chapter
teaches the hardest verification move there is: **killing your own prior work when the
binary contradicts it, and staying honest all the way down to "I don't know."**

The naive verification loop is *confirmatory*: you have a model, you go looking for
evidence that supports it, you find some, you ship. That loop has a fatal asymmetry — it
can only ever *raise* your confidence. A model that is *wrong* sails straight through,
because you never pointed a test at the place it would break.

The discipline this chapter installs is the opposite: a **falsification loop**. Every
stage is built to *disprove* the current belief, and the belief only survives by failing
to die. The loop has six named stages, and the whole chapter is one feature walked
through all six:

> **REFUTE → INFER → BUILD → BENCH → DISPROVE → LABEL.**

- **REFUTE.** You hold a model (often one you wrote). You ask the binary the *one
  question* that would falsify it. If the binary says no, the model is dead — not
  "needs revision," *dead*. (Here: a two-temperature double-mesh model, killed because
  the decomp contains zero bed-heating calls and no second pass.)
- **INFER.** With the fiction gone, you re-bound the *real* feature from the two classes
  you trust most — the decompiled branch and the *shipped config* it lives in — to the
  honest grade INFERRED (structure solid, exact semantic not pinned).
- **BUILD.** You re-implement the *verified-different* feature on a clean host. You do
  **not** re-implement the part that's still INFERRED as if it were fact; you build the
  part the binary actually showed you and gate it on what you can defend.
- **BENCH.** You take the build (and the inferred gate) to the live device under
  read-only A/Bs, designed to *disprove* — toggle the one variable, hold everything else,
  diff the output.
- **DISPROVE.** The bench kills the *inferred gate*. The thing you thought turned the
  feature on does not.
- **LABEL.** You write down what is left as **UNDETERMINED** — and you correct the port
  so it no longer claims the disproven thing.

UNDETERMINED is not a seventh grade alongside ch.2's legend (CONFIRMED / INFERRED /
HYPOTHESIS / CORRECTED / RESOLVED / DEFERRED). It is the honest *endpoint* of a HYPOTHESIS
that a runtime class actively *disproved* in its expected role, leaving the true effect
un-pinned — distinct from DEFERRED, which marks something unattempted or not-yet-closed
rather than tried-and-disproven. Read every "UNDETERMINED" in this chapter as exactly
that: the gate hypothesis is dead, the branch's real effect is a bounded unknown.

The transferable principle: **verification is adversarial against your own beliefs,
including the ones you're most invested in.** The model you wrote is the *most* dangerous
input to a confirmatory loop, because you will read the binary charitably toward it. The
fix is to make the binary answer a yes/no question that your model *cannot* survive if it
is false. This chapter is the volume's thesis compressed into one feature.

---

## 2. The starting fiction — a model we wrote, about to be refuted

Before the arc starts, here is the belief on the table. An earlier pass had produced a
mainline port file, `high_low_temp_leveling.py`, built on a specific, confident, *wrong*
model. The findings file records exactly what that model was —
`scratch/transcriptions/workflow_findings_2026-05-28.md:322-329`:

```text
## Unknown #5c — high_low_temp_leveling — port model REFUTED (2026-05-28)

The mainline port `high_low_temp_leveling.py` was built on the model "run
BED_MESH_CALIBRATE at two bed temperatures (cold + hot), capture both matrices, fold
the per-cell delta into the active mesh." **The decomp does not support this.**

Ground truth: `high_low_temp_leveling` is referenced in only two places — the cdef
attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), where it is read once as a boolean at
**decomp L13010 / py source L1857**.
```

Notice *why* this model was seductive. The name is `high_low_temp_leveling`. "Temp." The
human reading that name in a config file fills in a story — *high temperature, low
temperature, level the bed at both* — and the story is coherent, plausible, and
implementable. So someone implemented it. That is the trap: **a name-consistent model
feels like a fact** (the exact pitfall Chapter 1 §5 warned about with `CUT_CONT`). The
only cure is to point a falsifying question at it.

---

## 3. REFUTE — the one question the fiction cannot survive

A two-temperature double-mesh has an *inescapable* observable signature in the code: to
mesh at two bed temperatures, the routine **must** set the bed temperature twice, and it
**must** run the mesh pass twice. Those are not optional implementation details — they
are what "two-temperature double-mesh" *means*. So the refuting question is mechanical:

> Does `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) contain bed-heating calls and a second
> mesh pass?

The findings record the answer, verbatim,
`scratch/transcriptions/workflow_findings_2026-05-28.md:331-341`:

```text
Crucially, `cmd_BED_MESH_CALIBRATE` contains:
- **NO bed-temp-setting** — zero `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode
  and zero `heater.set_temp`/`set_temperature` calls; and
- **NO second mesh pass**.
It only *reads* `heater_bed.target_temp` (3×, tied to the log string
`[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s`) to feed the **fall_comp
gate**. So the real feature branches on the *current* bed target temperature
(high vs low) inside a single calibration — it never heats to two temps or re-meshes.

**Consequence:** the port's two-temperature double-mesh is a fabricated reconstruction.
Flagged prominently in the module header as HYPOTHESIS-grade / not-Creality-faithful.
```

This is the REFUTE stage in its purest form. The question was binary, the evidence is an
**absence**, and the absence is *decisive* because the feature's definition *requires*
the missing thing. Three observations make this a model refutation and not merely a
"hmm, I don't see it":

1. **The negative is exhaustive, not lazy.** It is not "I didn't notice any heating." It
   is a named, enumerated checklist — `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` (the
   gcode forms) *and* `heater.set_temp`/`set_temperature` (the host-API forms). To refute
   a model by absence you must enumerate *every* form the present thing would take, then
   show all of them missing. A single un-searched alias and the refutation leaks.
2. **The one present thing is accounted for.** The decomp *does* touch the bed heater —
   it **reads** `heater_bed.target_temp` three times. A sloppy refutation would trip over
   that ("see, it does touch temperature!"). The honest one *explains* it: the reads feed
   the `fall_comp` gate (tied to a real log string, an independent `[STR]`-class
   corroboration), and *reading* a target is categorically not *setting* it. Distinguishing
   "reads `target_temp`" from "calls `set_temp`" is the whole refutation.
3. **The dead model is buried with a marker, not silently deleted.** "Flagged prominently
   in the module header as HYPOTHESIS-grade / not-Creality-faithful." A refuted model that
   vanishes without a tombstone invites the next person to re-derive the same fiction from
   the same seductive name. We will see the tombstone itself in §7.

> **The golden rule, working in its harshest direction.** Chapter 1 framed triangulation
> as *raising* a claim to fact when two classes agree. Here it runs the other way: a
> single-source claim (our own port's model — one evidence class, *the author's
> reasoning*) is **refuted** the instant a second, independent class (the decomp) is
> brought and *disagrees*. The findings doc says this in one line
> (`workflow_findings_2026-05-28.md:367-368`): *"a single-source (my own port's) model
> refuted by the binary, then the binary + shipped config used to bound the real
> feature."* Refutation is triangulation's teeth.

---

## 4. INFER — re-bound the real feature from binary + shipped config

The fiction is dead. What *is* `high_low_temp_leveling`? You do not get to leave it blank
and you do not get to guess freely — you re-bound it from the two classes you can still
trust: the **decompiled branch** and the **config cluster it ships in.** The findings
"figure it out" pass does exactly this,
`scratch/transcriptions/workflow_findings_2026-05-28.md:343-361`:

```text
**Deeper transcription (2026-05-28, "figure it out" pass) — what it actually is:**
- **Config ground truth:** `high_low_temp_leveling` is a boolean key, **default True**,
  and set `True` on the active K2 Plus profile
  (`rootfs/.../config/F008_CR0CN240319C13/printer.cfg:350`, also `GS_03_…`). It sits in
  the **thermal/region-leveling config cluster** — immediately above
  `bed_mesh_fall_comp_diagonal/axis` and beside `regional_prtouch_switch/_percentage`,
  `need_steady_regional`, `elevated_chamber_temp`. Not near any temperature setpoint.
- **Decomp ground truth:** the L13010 read is followed by `__Pyx_PyObject_IsTrue`
  (L13048); the conditional spans **py source lines 1857→1864→1866** (a ~10-line
  `if/else` that balloons to ~700 decompiled lines of refcount/exception cleanup). The
  branch's real operations are **mesh Y-bounds (`start_y`/`end_y`, py 1864)** and a
  **modulo `x % CONST`** (py 1866 — `FUN_0002d5b4` is a `PyNumber_Remainder`/small-int
  `%` helper; the `CONST` is a non-string PyLong I could not resolve statically). The
  `gcode_move`/`speed` accesses are function-wide, NOT part of this branch.
- **Verdict:** `high_low_temp_leveling` is a **single-pass probe-region/leveling MODE
  flag** evaluated in cmd_BED_MESH_CALIBRATE's grid-setup — most consistent with
  selecting probe rows/region (the modulo + start_y/end_y) for the temperature-aware
  leveling path, alongside the `regional_*` switches it's configured with. It is
  **definitively not** a two-temperature double-mesh (no temp-set, no 2nd pass).
```

This is a textbook INFER stage. Read what is graded how:

- **Config placement is real evidence, not decoration.** The flag is *not near any
  temperature setpoint*; it sits "immediately above `bed_mesh_fall_comp_diagonal/axis` and
  beside `regional_prtouch_switch/_percentage`." A config file is a `[CFG]`-class artifact
  (Chapter 1 §6): the *author of the firmware* grouped these keys, and that grouping is
  independent of how you read the decomp. The neighbors say "region/leveling," not
  "two temperatures." The dead model put it next to a thermostat; the config puts it next
  to `regional_prtouch_switch`. That relocation is half the new bound.
- **The branch's *structure* is confirmed; its *effect* is not.** The decomp pins the
  shape: a boolean read → `__Pyx_PyObject_IsTrue` → an `if/else` whose live operations are
  `start_y`/`end_y` (Y-bounds) and a `% CONST` modulo. That is solid. But — exactly as in
  Chapter 1 §4's `0.1` cap — **one operand is unrecovered**: "the `CONST` is a non-string
  PyLong I could not resolve statically." Structure CONFIRMED, constant INFERRED.
- **The verdict carries its own confidence honestly.** "most consistent with selecting
  probe rows/region" — *most consistent with*, not *is*. The author states what is
  **definitively** true (not a double-mesh) and what is **inferred** (a single-pass
  region/leveling mode flag) in the same breath, and never lets the second borrow the
  first's certainty.

And then the crucial move — naming the experiment that would close the residual,
`workflow_findings_2026-05-28.md:362-365`:

```text
- **Residual (HYPOTHESIS):** the exact True-vs-False difference (does True restrict the
  Y-band? change probe-row parity? widen the region?) is at the edge of reliable static
  transcription. Clean closure = a **bench A/B**: toggle `high_low_temp_leveling`, run
  `BED_MESH_CALIBRATE`, and diff the probed point set/order in klippy.log.
```

The INFER stage *ends by designing its own falsification.* It does not stop at "probably
a region mode flag." It names the residual HYPOTHESIS precisely (three candidate
behaviors), declares it "at the edge of reliable static transcription" — i.e. **the
decomp class is exhausted; staring harder won't help** — and specifies the **runtime
trace** (a class that fails differently) that would settle it. That handoff from static
to bench *is* the bridge into the rest of the arc.

---

## 5. The detour that makes BUILD possible — `get_regional_cal_data` RESOLVED

The INFER verdict pointed at the `regional_*` neighbors. Following that pointer, a
*sibling* unknown got fully resolved — and it is the thing we can actually build.
`get_regional_cal_data` is the real region-aware feature,
`scratch/transcriptions/workflow_findings_2026-05-28.md:279-296`:

```text
## Unknown #5a — get_regional_cal_data — RESOLVED (transcribed 2026-05-28)

Nested local of `cmd_BED_MESH_CALIBRATE`, impl **`FUN_000570c0`** (5895 lines,
already in `…_fully_annotated/`). **Regional (model-bounded) mesh calibration:** opens
the active print's gcode file (`GCODE_FILE` param; `sdcard_dirname`+`join`+`open` via
`__enter__/__exit__`, `readline`), and for each header line tests
`line.startswith("; MINX =")` (and `MINY/MAXX/MAXY`), then `line.removeprefix("; MINX =")`
→ `float` to recover the **slicer's model XY bounding box** (L740–1362). It clamps that
box to the configured `bed_mesh.mesh_min/mesh_max` (L618/663/1592/1740), recomputes the
probe-point grid (`floor`, `get_probed_matrix`, L2784/3562), and **re-issues
`BED_MESH_CALIBRATE` restricted to the region** — building a `(True,
"BED_MESH_CALIBRATE", region)` invocation (L4029–4035), gated by `check_reise`
(L3992). On extraction failure / degenerate full-bed box it raises
`PR_ERR_CODE_REGION_G29` (L4004/4013). Log: `[MINX, MINY, MAXX, MAXY] = [%.2f …]`
(L5621). Tied to config `regional_prtouch_switch` / `regional_prtouch_percentage` /
`need_steady_regional`. **Purpose:** probe only where the model prints → faster
calibration. **No mainline port** — an added Creality feature we did not adopt
(documented, not ported).
```

This is RESOLVED, not INFERRED — and the difference matters for what we are allowed to
build. The mechanism is line-cited end to end: header scan (L740–1362) → clamp to
`mesh_min/mesh_max` (L618/663/1592/1740) → recompute grid (L2784/3562) → re-issue a
restricted `BED_MESH_CALIBRATE` (L4029–4035). The log-string `[MINX, MINY, MAXX, MAXY]`
at L5621 is an independent `[STR]`-class anchor for the whole thing — and, foreshadowing
§6, it is *exactly the line we will read off the live printer.* Two evidence classes
(decomp + the shipped log string) agree, so the feature's behavior is **fact**.

The recognition that this maps onto a buildable mainline feature is recorded in the same
section — and so is the **inferred gate** the rest of the arc exists to test.
`workflow_findings_2026-05-28.md:412-415` (a deeper-decomp read of the same branch from §4):

```text
flag is **False** the code builds an args tuple with `start_y`/`end_y` at indices 3/4
and **calls a mesh routine** (`__Pyx_PyObject_Call`, DAT_0015cc04); when **True** it
skips that call → so `high_low_temp_leveling` is the **enable gate** for the region-aware
(`regional_prtouch`) path (INFERRED; the bench-inert result fits — standalone there's no
```

The buildable recognition follows two lines later (`workflow_findings_2026-05-28.md:416-419`):
*"mainline's `bed_mesh` already implements the regional math natively (`set_adaptive_mesh()`:
region+margin+clamp-to-bounds+ratio-scaled probe count — identical to Creality's
`get_regional_cal_data`)."* That is why we get to *build* rather than re-derive.

There it is, in writing, the **inferred gate** that the rest of the arc exists to test:
*"`high_low_temp_leveling` is the enable gate for the region-aware (`regional_prtouch`)
path (INFERRED)."* Note the parenthetical does the Chapter-1 work for us — it is tagged
**INFERRED**, single-class (this one decomp branch read), and the author even pre-registers
that the *standalone-inert* bench result (§6) is *consistent* with the gate without
*proving* it. That distinction — consistent-with vs proven — is what §6 is about to
exploit and then demolish.

---

## 6. BUILD — a faithful re-implementation of the verified-different feature

We do not build the INFERRED thing (`high_low`'s exact True/False effect). We build the
RESOLVED thing (`get_regional_cal_data`), because that is what the binary actually showed
us. The build is `mainline_klipper/klippy/extras/regional_bed_mesh.py`, and its header is a
model of carrying every grade forward into the code —
`regional_bed_mesh.py:1-45`:

```python
# Regional (model-bounded) bed-mesh calibration for the K2 Plus.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Faithful port of Creality's `regional_prtouch` feature (the host function
# `get_regional_cal_data`, FUN_000570c0, transcribed 2026-05-28 — see
# deliverables/prtouch_v3.md §10.6 and scratch/transcriptions/
# workflow_findings_2026-05-28.md §5a).
#
# The enable is `regional_prtouch_switch` (default True). NOTE: an earlier draft
# also gated this on `high_low_temp_leveling`, but a bench A/B (2026-05-28)
# DISPROVED that — a print with high_low_temp_leveling:False still
# regional-restricted identically. high_low does NOT gate regional; its real
# role is undetermined (no observable mesh effect in any tested condition).
#
# WHAT CREALITY DOES (decompiled, CONFIRMED):
#   During BED_MESH_CALIBRATE, if regional leveling is enabled, it opens the
#   ACTIVE PRINT's gcode file and parses the slicer header comments
#       ; MINX = ..   ; MINY = ..   ; MAXX = ..   ; MAXY = ..
#   to get the printed model's XY bounding box, clamps that box to the
#   configured [bed_mesh] mesh_min/mesh_max, recomputes the probe-point grid
#   for the smaller region, and meshes only that region (probe only where the
#   model prints -> faster, denser-where-it-matters calibration). On failure to
#   extract the box it raises PR_ERR_CODE_REGION_G29.
```

Two things in this header are the whole discipline of BUILD:

1. **The grade is in the comment.** "WHAT CREALITY DOES (decompiled, CONFIRMED)" — the
   code re-implements the *CONFIRMED* behavior, and says so. The reader inherits the grade
   without re-deriving it (Chapter 1 §8 step 6, propagation).
2. **The disproven gate is already recorded — at the top of the file we will spend §8
   disproving.** Lines 11–15: *"an earlier draft also gated this on
   `high_low_temp_leveling`, but a bench A/B (2026-05-28) DISPROVED that."* This header is
   the *finished* artifact; the disproof has already been folded back in. We are reading
   the end of the arc embedded in the build, which is exactly how a faithful port should
   read after the loop completes.

The header also tells you the *header scan* the build mirrors. Here is the actual parser —
`regional_bed_mesh.py:77-106` — the faithful mirror of `get_regional_cal_data`'s
L740–1362 header scan from §5:

```python
def _parse_model_box(path, max_header_lines=400):
    """Mirror get_regional_cal_data's header scan: read the gcode and pull the
    `; MINX/MINY/MAXX/MAXY =` slicer comments. Returns (minx,miny,maxx,maxy) or
    None if not all four were found. Tolerant of spacing/case."""
    keys = {"minx": None, "miny": None, "maxx": None, "maxy": None}
    try:
        with open(path, "r", errors="replace") as fh:
            for i, line in enumerate(fh):
                if i > max_header_lines and any(v is None for v in keys.values()):
                    # headers are at the top; keep scanning a bounded window
                    if i > max_header_lines * 8:
                        break
                s = line.strip()
                if not s.startswith(";"):
                    continue
                low = s.lower().replace(" ", "")
                for k in keys:
                    pref = ";" + k + "="
                    if low.startswith(pref):
                        try:
                            keys[k] = float(low[len(pref):])
                        except ValueError:
                            pass
                if all(v is not None for v in keys.values()):
                    break
    except (IOError, OSError):
        return None
    if any(v is None for v in keys.values()):
        return None
    return keys["minx"], keys["miny"], keys["maxx"], keys["maxy"]
```

Line up the Python against the §5 decomp finding: the decomp tested
`line.startswith("; MINX =")` and applied `removeprefix` → `float`; the port lowercases
and strips spaces (`low = s.lower().replace(" ", "")`), matches `";" + k + "="`, and
`float`s the tail. Same scan, made tolerant of slicer spacing. **This is what "faithful
port" means at the line level — the same algorithm, citing the decomp lines it mirrors.**

### 6a. The caught port bug — grid-snap, not a fresh grid

The BUILD stage did not get the algorithm right on the first try, and the *way* it was
caught is the lesson. The findings record both the bug and the catch,
`workflow_findings_2026-05-28.md:430-439`:

```text
**PRINT-CONTEXT VALIDATED 2026-05-28 (read-only live print of a small off-center model):**
firmware logged `[GCODE_FILE][MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53],
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4, PB_CNT=3` and probed the 2×2 standard
grid points 217.5/260 × 132.5/175. **Decoded the exact algorithm + CAUGHT A PORT BUG:**
Creality SNAPS the model box to enclosing grid INDICES (SX=floor((MINX-mesh_min)/spacing),
EX=ceil(...), clamp [0,N-1]; grid coord = mesh_min + i*spacing) and probes that subset of
the configured grid — it does NOT build a fresh grid (which is what mainline `ADAPTIVE=1`
and my first port version did). Rewrote regional_bed_mesh.py to grid-snap; self-test
reproduces `[5,3,6,4]` + exact coords.
```

This is a *second, smaller* refute→fix loop nested inside BUILD, and it is only catchable
because of the print-context A/B. The first port version did what *mainline* does — built
a fresh grid over the model box ±margin (`ADAPTIVE=1` style). The live log proved Creality
does something subtly but importantly different: it **snaps** the box to the enclosing
indices of the *existing* configured grid and probes that **subset**. The tell is the log
line itself: a box `[222.88, 135.03, 240.38, 152.53]` produced integer grid indices
`[5, 3, 6, 4]` — those are not fresh coordinates, they are *indices into the configured
grid.* Here is the corrected algorithm — `regional_bed_mesh.py:196-249`:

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

Walk the landmarks of the corrected build:

1. **`_snap()` — `floor`/`ceil` to enclosing indices.** `si = floor((lo - gmin)/step)`,
   `ei = ceil((hi - gmin)/step)`, both clamped `[0, count-1]`. This is the line that
   *reproduces* the bench observation `[5,3,6,4]` — and the self-test confirmed it does
   ("self-test reproduces `[5,3,6,4]` + exact coords", §6a). This is verification by
   **numeric reproduction**: the port is correct when it regenerates the exact integers
   the firmware logged. Two implementations (Creality's and ours) agreeing to the integer
   is the same byte-for-byte standard Chapter 1 §8 used for the string-tab extractor.
2. **`_ensure_min()` — the *documented* divergence.** The comment is the honesty: *"mainline
   BED_MESH_CALIBRATE enforces PROBE_COUNT >= 3 (Creality probed a 2x2 here)."* Creality's
   `[5,3,6,4]` span is a 2×2 (`RE_CNT=4`). Mainline's calibrate refuses fewer than 3 per
   axis. So the port *cannot* be bit-identical here — and rather than hide that, it
   widens the span to `min_probe_count` and labels the expansion a **necessary divergence**
   (`regional_bed_mesh.py:47-49`). A faithful port records where faithfulness is *impossible*,
   it doesn't paper over it.
3. **Re-dispatch the stock calibrate.** The final `run_script_from_command(...
   "BED_MESH_CALIBRATE MESH_MIN=... MESH_MAX=... PROBE_COUNT=...")` is the architectural
   payoff: instead of re-implementing probing, the shim *reuses mainline's tested
   calibrate*, exactly as Creality re-issues `BED_MESH_CALIBRATE` restricted to the region
   (§5, L4029–4035). The port mirrors not just the math but the *strategy.*

---

## 7. The no-op shim — what a refuted module looks like after the dust settles

Before the disproof, look at what became of the *refuted* module. `high_low_temp_leveling.py`
was not deleted — it was rewritten into a documented tombstone. Its header is the REFUTE
and the (pending) DISPROVE both written down — `high_low_temp_leveling.py:1-43`:

```python
# high_low_temp_leveling — SUPERSEDED. See [regional_bed_mesh].
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# WHAT THIS FLAG ACTUALLY IS (reverse-engineered + bench-verified 2026-05-28):
#   `high_low_temp_leveling` is a boolean Creality config flag (default True,
#   set True on the K2 Plus, config F008_CR0CN240319C13:350). In the decompiled
#   cmd_BED_MESH_CALIBRATE (FUN_000ddc1c) it has exactly ONE consumer, read once
#   at py source L1857 / decomp L13010. When False the code calls a mesh routine
#   parameterized by the configured Y-bounds (start_y/end_y); when True it skips
#   that and takes a start_y/end_y + modulo branch.
#
#   ROLE UNDETERMINED. It has NO observable effect on bed meshing in any tested
#   condition: standalone BED_MESH_CALIBRATE is identical True vs False (cold and
#   hot), AND a real print with it set False STILL regional-restricted the mesh
#   identically (2026-05-28 bench, findings §5a). So it is NOT the regional gate
#   either — `regional_prtouch_switch` (default True) drives regional meshing.
#   Whatever its decomp branch affects, it does not change the observable mesh.
#
# WHAT IT IS NOT:
#   NOT a two-temperature double-mesh. An earlier port here implemented that
#   ("mesh cold + mesh hot + fold the delta") — the decomp REFUTED it: the
#   calibrate does no bed-temp-setting (no M190/M140/SET_HEATER/heater.set_temp)
#   and no second mesh pass; it only *reads* heater_bed.target_temp for the
#   fall_comp gate. (findings doc §5c.)
```

This module is the arc in three labeled paragraphs:

- **"WHAT THIS FLAG ACTUALLY IS"** — the INFER bound (§4): one consumer, L1857/L13010,
  `start_y`/`end_y` + modulo. Stated as structure, no over-claim.
- **"ROLE UNDETERMINED"** — the LABEL endpoint (§8/§9), stated *before* we have even read
  the disproof, because the finished module embeds the conclusion.
- **"WHAT IT IS NOT"** — the REFUTE (§3), preserved as a tombstone so the seductive
  two-temp model can never be re-derived from the name.

And the code itself enforces the verdict — `high_low_temp_leveling.py:48-65`:

```python
class HighLowTempLeveling:
    def __init__(self, config):
        self.printer = config.get_printer()
        # Read the flag only so an existing config section is accepted. It is NOT
        # a gate for anything (bench-disproven 2026-05-28).
        self.enable = config.getboolean("enable", default=True)
        logging.info(
            "high_low_temp_leveling: SUPERSEDED no-op. Region-aware meshing lives "
            "in [regional_bed_mesh] (enabled by regional_prtouch_switch). This flag "
            "has no known mesh effect (bench-disproven as a gate); the former "
            "two-temperature routine was refuted by the decomp and removed.")

    def get_status(self, eventtime=None):
        return {"enable": self.enable, "superseded_by": "regional_bed_mesh"}


def load_config(config):
    return HighLowTempLeveling(config)
```

The class *does nothing* but accept the config key and log its own supersession. The
refuted two-temperature routine is **removed** (the comment says so), not commented out —
dead code that *runs* is a liability; a documented no-op that *accepts the section so
startup doesn't break* is a service. This is what discipline looks like when a model you
wrote turns out to be fiction: you keep the headstone, you delete the corpse.

---

## 8. BENCH → DISPROVE — read-only A/Bs kill the inferred gate

Now the experiments. The INFER stage left a single-class HYPOTHESIS (the gate) and named
the runtime A/B that would settle it. We run it in three escalating phases, each designed
to *disprove*.

### 8a. Standalone, cold AND hot — the flag is inert

First, isolate the flag in the simplest setting: a standalone `BED_MESH_CALIBRATE`, toggle
only `high_low_temp_leveling`, diff the probed points.
`workflow_findings_2026-05-28.md:370-389` records the cold pair; lines 391-409 the hot
pair. The verdict, verbatim, `workflow_findings_2026-05-28.md:403-409`:

```text
Verdict: **high_low_temp_leveling has NO detectable effect on standalone
BED_MESH_CALIBRATE, cold OR hot (≤110 °C)** — never changes probed points, order, or
region. Its decomp branch (start_y/end_y + modulo) does not manifest in standalone
calibration; the only untested gate is `regional_prtouch_switch:True` (commented out).
**Port consequence (now confirmed cold+hot):** `high_low_temp_leveling.py` is safely
droppable/disabled, zero behavioral loss in normal use. Full A/B matrix
(A cold-True, B cold-False, C hot-False, D hot-True) in `scratch/_logs/highlow_*.txt`.
```

The A/B/C/D matrix is the controlled-experiment backbone: cold-True (A), cold-False (B),
hot-False (C), hot-True (D). Toggling the *one* variable across two bed temperatures
changes **nothing** in the mesh — identical 81-point grid, identical center-out order,
compensation deltas at the *noise floor* (Δ0.46 µm cold) and, when hot, a *uniform*
thermal shift *with no spatial clustering* — the signature of temperature, not of a
region-selection branch. **Standalone, the inferred gate is inert.** It does not yet
*disprove* the gate (the INFER note pre-registered that standalone has no region to
restrict), but it narrows the live hypothesis to one untested condition: a print, with a
model to restrict to.

### 8b. The decisive test — Run F, in print context

§6 already showed the *print-context* validation produced the region restriction — but in
that run **both** `high_low_temp_leveling:True` **and** `regional_prtouch_switch` (default
True) were on, so it could not isolate which one caused the restriction. The findings
flag this confound explicitly, `workflow_findings_2026-05-28.md:443-449`:

```text
**GATE ROLE NOT YET VALIDATED:** this print had high_low=True AND
`regional_prtouch_switch` default-True, so the observed regional restriction does NOT
isolate high_low as the cause — `regional_prtouch_switch` (or the AND of both) could be
the actual driver. The gate claim remains INFERRED (decomp only). **Decisive test
(pending):** run a print with `high_low_temp_leveling:False` (switch left default-True);
if the mesh STILL restricts to the model → high_low is NOT the regional gate; if it
reverts to a full-bed mesh → it IS.
```

This is a *pre-registered* falsification test — the prediction under each outcome written
**before** the run, so the result cannot be rationalized after the fact. Then Run F,
`workflow_findings_2026-05-28.md:451-462`:

```text
**GATE TEST DONE — DISPROVEN (Run F, 2026-05-28, read-only).** Flipped
`high_low_temp_leveling:False` (verified at line 351), `regional_prtouch_switch` left
default-True, FIRMWARE_RESTART, printed the same model. The mesh **still
regional-restricted identically** — log: `[MINX..MAXY]=[222.88,135.03,240.38,152.53],
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4` (byte-identical to the True run).
Capture `scratch/_logs/highlow_runF_false_print.txt`. CONCLUSION: **`high_low_temp_leveling`
does NOT gate regional meshing** — `regional_prtouch_switch` (default True) is the driver.
Combined with the standalone-inert result, high_low has **no observable effect on bed
meshing in ANY tested condition** (standalone cold/hot, or print True/False); its real
role is **UNDETERMINED** (its decomp branch affects something not visible in the mesh).
**Port corrected:** `regional_bed_mesh.py` now gates on `regional_prtouch_switch` only;
`high_low_temp_leveling.py` shim + configs updated to stop calling it a gate.
```

And here is the raw capture that backs the claim — the decisive evidence, read straight
off the live printer in `scratch/_logs/highlow_runF_false_print.txt`. The file opens with
the config grep proving the flag was actually `False` for this run (lines 1-2):

```text
high_low_temp_leveling = False
need_steady_regional = 0.8
```

and then, in the calibrate output, the region marker (lines 16-17):

```text
[INFO] 2026-05-28 20:35:41,435 [root] [gcode:<lambda>:186] [GCODE_FILE] [MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
[INFO] 2026-05-28 20:35:41,437 [root] [gcode:respond_info:453] [GCODE_FILE][MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
```

That `[222.88, 135.03, 240.38, 152.53]` → `[5, 3, 6, 4]`, `RE_CNT=4` is **byte-identical**
to the `True`-run line quoted in the §6a build comment. The flag is `False`; the region
restriction happened anyway; the bounding box and the snapped grid indices are the same
integers. **The inferred gate is disproven.** Whatever turns regional meshing on, it is
not `high_low_temp_leveling` — and the only other candidate left on (`regional_prtouch_switch`,
default True) is, by elimination, the driver.

> **Why "byte-identical" is the proof and not just "similar."** A region-selection gate, if
> `high_low` were it, *had* to change the output when flipped to False — either revert to
> the full 81-point bed mesh, or restrict to a *different* region. The prediction was
> pre-registered (§8b): "if it reverts to a full-bed mesh → it IS [the gate]." It did not
> revert. It produced the *same bytes.* Identical output under the toggled variable is the
> cleanest possible refutation: the variable you toggled is not in the causal path of the
> thing you measured.

---

## 9. LABEL — UNDETERMINED, and why that is the strong answer

The arc does not end at "high_low does nothing." Read the conclusion again, precisely:
*"its real role is **UNDETERMINED** (its decomp branch affects something not visible in
the mesh)."* This is the distinction that separates a Masters-grade endpoint from a sloppy
one, and it is worth dwelling on:

- **"high_low does nothing" is an over-claim** — it asserts a *universal negative* about
  the binary. But §4 *saw* the branch in the decomp: a real `if/else` on the boolean, with
  `start_y`/`end_y` and a `% CONST` modulo. Code that exists *does* something. We did not
  observe an effect; that is not the same as proving there is none.
- **UNDETERMINED is the precise claim** — it says exactly two things, both supported:
  (1) the flag has **no observable effect on the mesh** in *every condition we tested*
  (standalone cold, standalone hot, print True, print False — the full matrix); and
  (2) its decomp branch **affects something we could not make visible** through the mesh.
  The "something" is genuinely unknown: the `CONST` in the modulo was never resolved (§4),
  and the branch's output may surface somewhere we did not instrument.

The honest endpoint is therefore a *bounded* unknown, not a blank. We can state, as fact:
the two-temperature model is refuted (§3); `high_low` is not the regional gate (§8b,
byte-identical Run F); the regional feature is `regional_prtouch_switch`, faithfully
ported (§6). And we state, as the residual: the flag's *actual* effect is UNDETERMINED,
with the experiment that *might* surface it noted (drive the unresolved `CONST` path —
likely a heated, region-enabled probe-row-parity case — and instrument beyond the mesh).
That residual is the seed of the next volume (RE PhD), where the question becomes whether
the binary alone can *ever* settle it, or whether only hardware can.

The port reflects the LABEL exactly. The build gates on what was *proven* and reads the
disproven flag *for status only* — `regional_bed_mesh.py:113-119`:

```python
        self.enable = config.getboolean("regional_prtouch_switch", default=True)
        # high_low_temp_leveling is read for status ONLY. A bench A/B (2026-05-28,
        # findings §5a) DISPROVED that it gates regional meshing: with it set False,
        # a print still regional-restricted identically. `regional_prtouch_switch`
        # is the actual driver; high_low's role is undetermined (no observable mesh
        # effect in any tested condition). So it is NOT part of the gate.
        self.high_low = config.getboolean("high_low_temp_leveling", default=True)
```

The enable is `regional_prtouch_switch`. `high_low` is read into `self.high_low` and never
consulted as a gate — the comment carries the full disproof so a future reader cannot
"helpfully" re-add the gate. **The grade is in the code, the experiment that set it is
cited, and the unknown is labeled, not hidden.** That is the deliverable-quality endpoint.

### 9a. The endpoint reopened (2026-05-29) — `high_low` is a probe-ORDER toggle

The arc above ended honestly at UNDETERMINED, and that label was correct *for the channels
it exhausted*: three bench A/Bs plus a partial static read. Months later a standing rule —
*if you have a legitimate chance to figure something out by transcription, take it* — sent us
back to the **one channel never finished**: a line-by-line read of *both arms* of the branch
(not the mesh log). The role fell out cleanly. **`high_low_temp_leveling` is a
probe-traversal-ORDER toggle** in `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`). It does **not**
gate leveling and does **not** change *which* points are probed — only the *order* a fixed
point set is visited:

- **Flag false** (`LAB_000e29a8`): a **Y-major serpentine** — outer `range(start_y, end_y+1)`,
  each row's X direction flipped by a `row % 2` **direction-parity** test (forward
  `range(start_x, end_x+1)` vs reversed `range(end_x, start_x-1, -1)`). The `% 2` is a
  parity flip, *not* an `N>1` stride.
- **Flag true**: reads `self.heater_bed.target_temp` (`DAT_0015e91c`→`DAT_0015dc84`, L14975)
  and tests `target_temp < 80` via `PyObject_RichCompare(target_temp, DAT_0015dbe0, 0)` —
  op `0` = `Py_LT`, and `DAT_0015dbe0 = PyLong_FromLong(0x50) = 80` (module-init
  `FUN_0001e2cc:161`). Only when `target_temp < 80` does it run the **X-major** serpentine
  (axes transposed). On a hot bed (`>= 80`) it executes `if (iVar3 == 0) goto LAB_000e29a8`
  (L15141) — i.e. it falls straight back into the **identical false-arm code**.

This is exactly **why every bench A/B in §8 saw nothing, and the §10 diagram's terminal
"effect not visible in the mesh" was literally true**: a serpentine and its transpose enumerate
the *same* set of (x, y) points, so the 81-point grid and the regional snap — everything
`klippy.log` reports for bed meshing — are invariant to the flag. On any hot leg the true arm
*is* the false code. The only thing the flag can change is probe **visit order**, which a
point-set comparison can never reveal. (Verified excerpt and full mechanism: **RE PhD Ch. 12
§7a**, cross-linked, not duplicated here; also deliverable `prtouch_v3.md` §10 item 7. Decomp:
`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`.)

> **LESSON 1 — a terminal verdict is provisional with respect to *method*, and refusing to
> guess is what keeps the slot open for the real answer.** Re-read §9's argument: it never
> claimed `high_low`'s effect was *unknowable*. It claimed the channels we had exhausted —
> standalone cold/hot, print True/False, a partial transcription — *could not expose it.*
> That is a statement about **method**, not about the world. When you later gain a new tool,
> a new rule, or the patience for a read you skipped, you **revisit** the UNDETERMINED. This
> one resolved the moment we did the full transcription we had earlier called "at the edge of
> reliable static transcription" (§4). And — this is the part that vindicates the whole arc —
> the true role, **probe order**, matched **neither** rejected story: not the two-temperature
> double-mesh (refuted in §3), not the regional enable-gate (re-inferred in §5, disproven in
> §8b). *Every* guess on the table was wrong. Had we "smoothed" UNDETERMINED into a confident
> answer — the exact §12 pitfall — we would have shipped a **third** fabrication. The honest
> UNDETERMINED was not a failure to conclude; it was the placeholder that kept the slot empty
> until the right answer could land in it. The endpoint is now **RESOLVED (mechanism)**, with
> one small `DEFERRED` bit: a read-only capture of `heater_bed.target_temp` at calibrate time
> would confirm *which* arm ran. Provisional, as every honest endpoint is.

---

## 10. Diagram — the integrity arc as a state machine

Each transition is labeled with the *evidence* that fired it — the same lattice idea as
Chapter 1, but unrolled along time: a belief enters each state, and only a specific class
of evidence can move it to the next.

```{mermaid}
flowchart TD
  FICTION["<b>FICTION</b> (a model we wrote)<br/>two-temperature double-mesh<br/>mesh cold + mesh hot + fold the delta"]

  FICTION -->|"decomp has ZERO M190/M140/SET_HEATER/<br/>heater.set_temp AND no 2nd mesh pass<br/>(only READS target_temp) — findings 331-341"| REFUTED
  REFUTED["<b>REFUTED</b><br/>the two-temp model is dead"]

  REFUTED -->|"re-bound from decomp branch +<br/>shipped config cluster (start_y/end_y +<br/>%CONST, py1857; beside regional_prtouch_switch)<br/>— findings 343-361"| INFERRED
  INFERRED["<b>INFERRED</b><br/>single-pass region/leveling MODE flag<br/>HYPOTHESIS gate for regional_prtouch (416-419)"]

  INFERRED -->|"regional math is RESOLVED (get_regional_cal_data<br/>FUN_000570c0, findings 279-296);<br/>mainline bed_mesh already has it"| BUILT
  BUILT["<b>BUILT</b><br/>regional_bed_mesh.py grid-snap shim<br/>(SX=floor, EX=ceil; reuse stock calibrate)"]

  BUILT -->|"read-only A/B/C/D, toggle ONLY the flag,<br/>cold + hot standalone — findings 370-409"| BENCH_ABCD
  BENCH_ABCD["<b>BENCH A/B/C/D</b><br/>flag INERT standalone (cold AND hot)<br/>identical grid/order; deltas = noise + thermal"]

  BENCH_ABCD -->|"live print w/ model headers;<br/>caught port bug (grid-snap, not fresh grid)<br/>— findings 430-439"| PRINT_CTX
  PRINT_CTX["<b>PRINT-CONTEXT</b><br/>region restriction CONFIRMED<br/>but high_low=True AND switch=True (confound)"]

  PRINT_CTX -->|"Run F — high_low:False, switch left True;<br/>mesh STILL restricts byte-identical<br/>[222.88,135.03,240.38,152.53]→[5,3,6,4]<br/>runF_false_print.txt — findings 451-462"| DISPROVEN
  DISPROVEN["<b>GATE DISPROVEN</b><br/>high_low does NOT gate regional;<br/>regional_prtouch_switch is the driver"]

  DISPROVEN -->|"no observable mesh effect in ANY tested<br/>condition; decomp branch affects something<br/>not visible in the mesh"| UNDETERMINED
  UNDETERMINED["<b>UNDETERMINED</b> (honest endpoint)<br/>port gates on regional_prtouch_switch only;<br/>high_low read for status; %CONST unresolved"]

  style REFUTED fill:#D55E00,color:#fff
  style INFERRED fill:#E69F00,color:#000
  style BUILT fill:#0072B2,color:#fff
  style DISPROVEN fill:#D55E00,color:#fff
  style UNDETERMINED fill:#999933,color:#000
```

Read it as a falsification pipeline, not a flowchart: a belief can only leave a state when
a *named, independent* class of evidence pushes it. FICTION → REFUTED needs the *decomp's
absence* (a class that fails differently from the author's reasoning). INFERRED → BUILT
needs a *separate* RESOLVED finding (`get_regional_cal_data`) plus the *mainline diff* class
(upstream already has the math). DISPROVEN needs the *runtime trace* — the only class that
could disprove a gate that the decomp *suggested*. And the terminal state is
UNDETERMINED, not "false," because no class we could bring made the branch's true effect
visible.

---

## 11. Recreate-anywhere recipe

The feature is K2-specific; the integrity arc is universal. For any model you hold
(especially one *you* wrote):

1. **Write the falsifying question, not the confirming one.** State the model as a claim
   with an *inescapable observable signature*, then ask whether that signature is present.
   "If this is a two-temperature mesh, it MUST set the temperature twice and mesh twice."
   A model with no falsifiable signature is not yet a model — it's a vibe.
2. **REFUTE by exhaustive absence.** Enumerate *every* form the present thing would take
   (every gcode alias, every host-API call, every opcode), then show all of them missing.
   Account for the *near-miss* present thing (here: *reads* `target_temp` ≠ *sets* it) so
   the refutation can't be tripped by a superficial match. Bury the dead model with a
   tombstone comment so it can't be re-derived.
3. **INFER from the surviving classes only.** Re-bound from the decompiled structure and
   the *shipped config grouping* (config placement is real `[CFG]`-class evidence). State
   structure as CONFIRMED, any unrecovered operand as INFERRED, and the net reading as
   "most consistent with…", never "is." **End the INFER stage by designing the experiment
   that would settle the residual.**
4. **BUILD the verified-different feature, not the inferred one.** Re-implement what the
   binary RESOLVED (here `get_regional_cal_data`), reuse the host's tested primitives
   instead of re-deriving them, and **carry every grade into the code comments.** Verify the
   build by *numeric reproduction* of a logged ground-truth value (the `[5,3,6,4]` indices).
   Document every place faithfulness is *impossible* (the `PROBE_COUNT>=3` divergence).
5. **BENCH to disprove, with the prediction pre-registered.** Toggle one variable, hold the
   rest, sweep the confounders (cold/hot, standalone/in-context). Write down, before the
   run, what each outcome would prove. Capture raw output to a file you cite.
6. **DISPROVE / accept on byte-level equality.** "Similar" is not a result; *byte-identical
   output under the toggled variable* disproves the variable's causal role. *Different*
   output in the predicted direction confirms it.
7. **LABEL the honest endpoint.** If no class made the effect visible, the answer is
   **UNDETERMINED** (a bounded unknown: "no observable effect in conditions X; true effect
   not surfaced"), not a universal negative. Correct the port to claim only what survived,
   read the disproven flag for status, and cite the disproof inline.

**What changes off-target.** A network protocol: the falsifying signature is a packet that
*must* appear (a handshake, a length field); REFUTE = capture and show it absent; BENCH =
a live capture with one option toggled. A game engine: the signature is an asset reference
or a call into a renderer; the "config cluster" becomes the asset manifest grouping. Malware:
the signature is a syscall/registry write; the runtime class is a sandbox trace. The
*arc* — refute your model, re-bound from surviving classes, build the proven part, let the
runtime disprove your inference, label the residual UNDETERMINED — is invariant across all of them.

---

## 12. Pitfalls

- **Confirmatory reading of your own model.** You will read the binary charitably toward
  the model you wrote — the two-temp model survived an entire port before anyone asked the
  falsifying question. *Symptom:* "I can see how this *could* be the two-temp routine."
  *Fix:* state the model's *inescapable* signature and search for its *absence*, not its
  plausibility. A model you can't state a falsifier for is unfalsifiable, not confirmed.
- **Refuting by lazy absence.** "I didn't see any heating" is not a refutation; "zero
  `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` *and* zero `heater.set_temp`/`set_temperature`"
  is. *Symptom:* a one-alias search standing in for an exhaustive one. *Fix:* enumerate every
  form the present thing would take before claiming it's absent — one missed alias and the
  refutation is void.
- **The confound that masquerades as proof.** The *first* print-context run showed regional
  restriction with high_low=True — and would have "confirmed" the gate, except
  `regional_prtouch_switch` was *also* True. *Symptom:* the variable of interest co-varies
  with another. *Fix:* identify confounders before celebrating; the decisive test (Run F)
  toggles *only* the variable in question and holds the confounder fixed.
- **Promoting "inert" to "does nothing."** Standalone-inert (§8a) does not mean the branch
  is dead — §4 *saw* it in the decomp. *Symptom:* "no observed effect" silently rewritten as
  "no effect." *Fix:* a universal negative needs a universal search; absent that, the honest
  word is UNDETERMINED. Code that exists does *something*; you only proved you couldn't see it.
- **Deleting the dead model instead of entombing it.** If you silently remove the refuted
  module, the next reader meets the seductive name `high_low_temp_leveling` and re-derives
  the two-temp fiction. *Symptom:* a clean repo with no memory of the wrong turn. *Fix:* keep
  a documented no-op shim with a "WHAT IT IS NOT" paragraph; delete the *corpse* (the refuted
  routine), keep the *headstone*.
- **Hardcoding an INFERRED operand into the port.** The branch's `% CONST` modulo had an
  *unrecovered* constant (§4). *Symptom:* a magic number copied into the build as if pinned.
  *Fix:* if you didn't recover it, don't ship it — gate on what's proven
  (`regional_prtouch_switch`), and leave the unresolved path out rather than guessing it in.

---

## 13. Exercise

**Reconstruct the decisive Run F test from the findings and the bench log, then defend the
endpoint.** Use only files in this repo; cite line numbers.

1. **State the hypothesis under test.** In one sentence, write the *inferred* claim Run F
   was built to disprove. (Source: `workflow_findings_2026-05-28.md:416-419` — the
   "enable gate for the region-aware (`regional_prtouch`) path (INFERRED)" line.)

2. **State the exact config change.** From `workflow_findings_2026-05-28.md:451-453` and
   the top of `scratch/_logs/highlow_runF_false_print.txt` (line 1: `high_low_temp_leveling
   = False`), write the one-line change made and the one variable *held fixed*. Why must
   `regional_prtouch_switch` be left at its default-True for this test to isolate `high_low`?
   (Hint: the §8b confound.)

3. **Pre-register the predictions.** Quote the pre-registered prediction from
   `workflow_findings_2026-05-28.md:447-449` ("if the mesh STILL restricts… → high_low is
   NOT the regional gate; if it reverts to a full-bed mesh → it IS"). For each of the two
   outcomes, write what it would prove.

4. **Read the result and say what it proves.** Find the region marker in
   `highlow_runF_false_print.txt` (lines 16-17) and compare its
   `[MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53]` /
   `[START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4]` to the True-run line quoted in the
   `regional_bed_mesh.py:30-32` build comment. They are byte-identical. **Argue precisely
   why byte-identical output (rather than merely a smaller mesh) is the proof, and what it
   eliminates.**

5. **Defend UNDETERMINED over "high_low does nothing."** Using §4's decomp finding (the
   branch *exists*: `start_y`/`end_y` + `% CONST`, py1857) and §8's full A/B/C/D + Run F
   matrix, explain in two sentences why the honest endpoint is **UNDETERMINED** and not the
   stronger-sounding "high_low has no effect." Name one experiment (and the class it
   belongs to) that *might* surface the branch's real effect, and explain why no experiment
   run so far could have. Compare your answer to the port's own wording at
   `high_low_temp_leveling.py:14-19` and `regional_bed_mesh.py:114-118`.

> **Checkpoint:** you can now run the full integrity arc on a feature you yourself modeled —
> ask the falsifying question, refute by exhaustive absence, re-bound from the surviving
> classes to INFERRED, build the *verified-different* feature with grades carried into the
> code and verified by numeric reproduction, design a confound-free bench A/B that
> *disproves* your inferred gate on byte-level equality, and land at a bounded, honestly-
> labeled **UNDETERMINED** rather than an over-claimed negative. The next volume (RE PhD)
> takes the residual — the unresolved `% CONST` branch whose effect no test surfaced — and
> asks the harder question: which unknowns can the binary *ever* settle, and which need
> hardware?
