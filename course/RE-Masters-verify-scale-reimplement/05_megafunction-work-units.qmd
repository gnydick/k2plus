# RE Masters · Chapter 5 — Carving Mega-Functions into Work Units

> **Objective.** After this chapter you can take a decompiled function so large no single
> read can hold it — 28,000 to 33,000 lines — and **partition it into overlapping
> line-range work units, each with one specific focus question carrying known landmark
> line numbers**, dispatch a reader (agent or human) per slice, and recombine the slice
> findings into one coherent algorithm. Critically, you will learn to recognize the
> **failure mode**: a deeply-branched *orchestrator* that resists chunk-summary entirely,
> where you must abandon slicing and fall back to a **line-ordered call-site grep**.
> Knowing *which* of the two a function needs — before you waste an hour on the wrong one
> — is the skill.

---

## 1. Concept

By Volume 401 (the landmark technique, esp. RE-401 ch.11, Reading the Hidden Impl) you
could read a 30k-line function to a spec by following landmarks. That volume assumed you
could at least *traverse* the function. This one
confronts the case where you cannot: the function is so large that even a competent
reader — and especially an LLM agent with a finite context window — cannot load it, let
alone summarize it, in one pass. The naive move is to feed the reader a blind chunk —
"here are lines 11,200–16,800, tell me what they do." Past a few thousand lines of
decompiled C, **that produces garbage**: the chunk has no entry, no exit, no idea what
state it inherited from the 11,199 lines above it. A blind-chunk summary is a confident
hallucination waiting to happen.

The fix has two halves, and the first is the obvious one:

> **Partition the function by line range, and give each partition a *specific focus*:
> what to look for, anchored to landmark line numbers you already know.**

The second half is the one beginners miss:

> **Overlap the partition boundaries, and carry forward the known landmarks** — so a slice
> isn't reading blind, it's reading *toward a target* it was told to expect.

A focus turns "summarize lines 16,800–22,400" (impossible) into "between L16800 and
L22400, find how captured pressure/velocity samples are *scored* to compare candidates;
the objective function is in here — capture the exact arithmetic" (tractable). The reader
now has a *question*, not a *region*, and a question can be answered from a slice even
when the slice's surrounding context is missing, because the question tells the reader
what the surrounding context *is*.

But there is a hard limit on this technique, and recognizing it is the masters-level
content of this chapter:

> **Slicing-with-focus works when the function is a *pipeline*: long linear stretches of
> real computation that each *do one thing*. It FAILS when the function is a deeply-nested
> *orchestrator*: a thin spine of dispatch logic buried under tens of thousands of lines
> of refcount/exception-cleanup boilerblock, where no contiguous 5,000-line slice contains
> a self-contained "thing" to summarize.** For an orchestrator you stop slicing and switch
> to a **line-ordered call-site grep**: scan for the call instruction pattern, read off the
> sequence of *callee names* in line order, and recover the algorithm as a **call graph**
> instead of a prose summary.

The transferable principle: **the right decomposition is dictated by the function's
*shape*, not its size.** A 27k-line pipeline and a 32k-line orchestrator are the same
*size* and demand *opposite* techniques. The skill is reading the shape early — from the
variable declarations, the decompiler's own warnings, and the ratio of computation to
cleanup — and committing to the technique the shape requires.

We will watch both play out on the two crown-jewel functions of the K2 Plus
`prtouch_v3` module: `cmd_AUTO_APAX` (27,874 lines — sliced into 5 focused work units,
**succeeded**) and `cmd_BED_MESH_CALIBRATE` (32,592 lines — sliced, **failed**, then
reduced to a call-graph by grep).

---

## 2. The artifact you are partitioning — and how big "too big" is

Here is the *entire prologue* of `cmd_AUTO_APAX` exactly as Ghidra renders it, from
`evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:1-40`.
This is the function we are about to carve:

```c
/* FUN_0011a248 @ 0011a248 */

undefined * FUN_0011a248(undefined4 param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  undefined4 *puVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  undefined4 *puVar16;
  undefined4 *puVar17;
  undefined4 *puVar18;
  undefined4 *puVar19;
  undefined4 *puVar20;
  int iVar21;
  undefined4 uVar22;
  undefined4 *puVar23;
  undefined *puVar24;
  undefined4 *puVar25;
  code *pcVar26;
  undefined4 *puVar27;
  undefined4 *local_138;
  code *local_134;
  undefined4 *local_130;
  undefined4 *local_12c;
  undefined4 *local_128;
  undefined4 *local_124;
  undefined4 *local_120;
  code *local_11c;
```

That is the *first 40 of 27,874 lines* — and it is *still inside the variable
declarations*. Two signposts already, before a single statement:

1. **`(param_1, param_2)`** — two args. Per the RE-301 calling-convention lesson, that's
   `(self, gcmd)`: a Klipper gcode-command method `cmd_<NAME>(self, gcmd)`. We know from
   the recovered name table (RE-301 ch.3) that `FUN_0011a248` is
   `PRTouchEndstopWrapper.cmd_AUTO_APAX`.
2. **The declaration block is flat and *singly*-indirect** — `undefined4 *puVarN`,
   `int iVarN`, plain `undefined4 *local_xx`. One level of pointer. Hold that thought:
   when we meet the *orchestrator* in §6 its declarations are seven levels deep
   (`undefined4 *******pppppppuVar1`). **The declaration shape is your first read of the
   function's shape**, and it is visible in the first 40 lines.

A 27,874-line function will not fit in any reader's working memory; a single Read tool
call caps at 2,000 lines, and an agent asked to "summarize lines 1–27,874" returns mush.
So we partition. The partition spec is not improvised — it is *written down as data*, in a
workflow file.

---

## 3. The partition spec — focus-carrying work units as code

The K2 Plus extraction harness defines its mega-function partitions in
`scratch/apax_extract_workflow.js`. Each entry in a `TARGETS` array is one **work unit**:
a `file`, a `[lo, hi]` line range, a `name` (the recovered identity), and — the part that
makes it work — a `focus` string. Here is the `cmd_AUTO_APAX` block verbatim,
`scratch/apax_extract_workflow.js:105-116` (the array head comment included so you see how
the author framed it):

```javascript
// Extraction targets. Mega-functions are split into line-range sections;
// `port` names the mainline_klipper file to cross-check in Phase 3.
const TARGETS = [
  // ---- cmd_AUTO_APAX (27874 lines) — the PA-search crown jewel, 5 sections
  { label: 'AUTO_APAX[1/5] arg-parse+init', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 1, hi: 5600,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'gcmd arg parsing (RUN_TYPE, CUT_CONT refs at L1003-1158), initial sys_pavl capture (L3748). What does RUN_TYPE 0/1/2/3 dispatch to? What exactly is CUT_CONT used for?' },
  { label: 'AUTO_APAX[2/5] per-iter PA update', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 5600, hi: 11200,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'sys_pavl rewrites (L5921,7162,7234,8898-9002) — the per-candidate PA value update + extruder move execution. How is each PA candidate generated?' },
  { label: 'AUTO_APAX[3/5] apa_limt guards', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 11200, hi: 16800,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'apa_limt upper-bound guards (start L11342). The candidate-generation / search loop body and its termination conditions.' },
  { label: 'AUTO_APAX[4/5] scoring', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 16800, hi: 22400,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'apa_limt tail (to L17685) + how captured pressure/velocity samples are SCORED to compare PA candidates. The objective function.' },
  { label: 'AUTO_APAX[5/5] converge+apply', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 22400, hi: 27874,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'AUTO_APAX_UPAS finalize state (L26956-26990), final sys_pavl write (L27315). Convergence criterion + final PA application (SET_PRESSURE_ADVANCE).' },
```

This is the chapter's central artifact, so dissect it field by field — these are the
**five-way split with per-section line ranges and focus questions**:

### 3.1 The line ranges tile the function — with deliberate overlap

Read the `lo`/`hi` pairs down the column:

| section | `lo` | `hi` | span |
|---|---|---|---|
| `[1/5] arg-parse+init` | 1 | 5600 | 5,600 |
| `[2/5] per-iter PA update` | 5600 | 11200 | 5,600 |
| `[3/5] apa_limt guards` | 11200 | 16800 | 5,600 |
| `[4/5] scoring` | 16800 | 22400 | 5,600 |
| `[5/5] converge+apply` | 22400 | 27874 | 5,474 |

Five tiles of ~5,600 lines each — sized so a slice is *readable* (a handful of Read calls
at 2,000 lines apiece). And note the boundaries **share a line**: section 1 ends at 5600,
section 2 *begins* at 5600. That one-line touch is the minimal form of overlap; in
practice the focus strings (next) carry landmark line numbers that fall *near* a boundary,
so a slice deliberately reads a little past its nominal range to land on the landmark. The
boundary is never a hard wall a finding can fall through.

### 3.2 The `focus` is a *question*, not a *region* — and it carries landmark line numbers

This is the move that makes blind chunks tractable. Compare two ways of dispatching
section 4:

- **Region only (fails):** "Summarize lines 16,800–22,400 of `cmd_AUTO_APAX`."
- **Focus, as actually written (works):** `apa_limt tail (to L17685) + how captured
  pressure/velocity samples are SCORED to compare PA candidates. The objective function.`

The focus does three things at once:

1. **States the deliverable** — "the objective function." The reader knows *what kind of
   answer* to return (a scoring formula), so it filters the 5,600 lines for arithmetic
   that combines per-sample values into one comparable number, and ignores the refcount
   noise.
2. **Carries a known landmark line into the slice** — `apa_limt tail (to L17685)`. The
   reader was *told* the `apa_limt` guard logic (the subject of section 3) spills a little
   past the 16,800 boundary and finishes at L17685. So section 4 doesn't rediscover it
   cold; it picks up a thread section 3 handed it. **The landmark line number is the baton
   in a relay.**
3. **Names the domain vocabulary** — `pressure/velocity samples`, `PA candidates`. These
   are the recovered identifiers the reader should expect to see (`apax_data`,
   `apax_espd`, `sys_pavl`), so a `DAT_` annotation that matches is a confirmation, not a
   surprise.

Look at how the *other* sections carry their own landmarks: `[1/5]` carries
`RUN_TYPE, CUT_CONT refs at L1003-1158` and `initial sys_pavl capture (L3748)`; `[2/5]`
carries `sys_pavl rewrites (L5921,7162,7234,8898-9002)`; `[5/5]` carries
`AUTO_APAX_UPAS finalize state (L26956-26990), final sys_pavl write (L27315)`. **Every
slice is pre-loaded with the line numbers of the landmarks it should expect to walk.**
Those numbers came from a cheap first pass (a grep for `sys_pavl`, for `RUN_TYPE`) *before*
the expensive per-slice read — you spend ten seconds locating landmarks so each
five-thousand-line slice arrives knowing where its signposts are.

### 3.3 The other two mega-functions: a 2-way and a 4-way split

The same file splits two more giants by the identical recipe. `get_bst_time` (10,144
lines) gets a **2-way split**, `scratch/apax_extract_workflow.js:118-122`:

```javascript
  // ---- get_bst_time (10144) — tick->Z interpolation, 2 sections
  { label: 'get_bst_time[1/2]', file: `${FULL}/FUN_0010d360@0010d360.c`, lo: 1, hi: 5100,
    name: 'PrtouchPres.get_bst_time', focus: 'the host-side tick->Z interpolation (calc_z analog). Is it built on a 2-point linear-interp primitive (like v1 _get_linear2: a=(z2-z1)/(t2-t1); z=a*t+b)? Capture the exact interpolation arithmetic.' },
  { label: 'get_bst_time[2/2]', file: `${FULL}/FUN_0010d360@0010d360.c`, lo: 5100, hi: 10144,
    name: 'PrtouchPres.get_bst_time', focus: 'continuation: edge handling, multi-sample aggregation, any clamping/thresholds applied to the interpolated Z.' },
```

Note the second focus literally says `continuation:` — it is *told* it is reading the back
half of something section 1 started, so it stitches rather than restarts. (Note too the
honest framing: `[1/2]`'s focus floats a *hypothesis* — "Is it built on a 2-point
linear-interp primitive…?" — which the run later **refuted**; the corrected algorithm is
in `workflow_findings_2026-05-28.md:211-235`. A focus may pose a question the slice then
answers *no* to — that's the point of asking.)

And `probe_outlier_check` (19,828 lines) gets a **4-way split**,
`scratch/apax_extract_workflow.js:124-133`:

```javascript
  // ---- probe_outlier_check (19828) — outlier matrix, 4 sections
  { label: 'outlier_check[1/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 1, hi: 5000,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'matrix setup + neighbourhood mean computation. How is each cell compared to neighbours? What is the outlier threshold?' },
  { label: 'outlier_check[2/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 5000, hi: 10000,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'outlier detection criterion + which cells get flagged for reprobe.' },
  { label: 'outlier_check[3/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 10000, hi: 15000,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'the reprobe policy matrix (Creality uses a 5-row direction/speed/retare matrix). Capture the EXACT 5 rows and which retry uses which policy.' },
  { label: 'outlier_check[4/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 15000, hi: 19828,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'reprobe loop termination + failure handling (how many retries, what happens on exhaustion).',
    port: 'mainline_klipper/klippy/extras/load_cell_outlier_check.py' },
```

Each section names a *distinct sub-question* — setup/mean, detection criterion, the
reprobe-policy matrix, loop termination — so the four slices partition the *problem*, not
just the line count. The split count tracks the number of *conceptually separable phases*,
which is why a 19,828-line function gets 4 sections and a 10,144-line one gets 2. **You
slice on phase boundaries you can guess from the focus, sized to fit the reader.**

---

## 4. Walking the landmarks the slices were sent to find

A focus is only as good as the landmarks it points at being *real*. Let us verify three
of them against the actual decomp — the relay batons from §3.2 — so you see that the
focus strings are anchored to genuine code, and what each slice actually found there.

### Landmark A — `[1/5]`'s `CUT_CONT` read, and the boilerplate that hides it

Section 1's focus says: *"What exactly is CUT_CONT used for?"* and points near L1003-1158.
The actual read it returns is the `gcmd.get_int('CUT_CONT', ...)` / `run_cont` access,
which lands here, `FUN_0011a248@0011a248.c:887-933` (lead-in and lead-out kept so you feel
the density):

```c
                                  puVar8 = (undefined4 *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
                                  if (puVar8 == (undefined4 *)0x0) {
                                    local_130 = (undefined4 *)0x59bd;
                                    local_12c = (undefined4 *)0x204;
                                    puVar17 = (undefined4 *)0x0;
                                    puVar18 = (undefined4 *)0x0;
                                    puVar23 = (undefined4 *)0x0;
/*  … ~40 lines of `local_xx = 0x0;` cleanup elided — every PyObject* the      */
/*      function holds is nulled on this error path … */
                                    local_b4 = (undefined4 *)0x0;
                                  }
                                  else {
                                    local_50 = (undefined4 *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d4fc/*=run_cont*/);
                                    if (local_50 == (undefined4 *)0x0) {
```

Two real attribute accesses (`param_2.get_int`, `param_1.run_cont`) wrapped in **~40 lines
of null-out cleanup per error branch**. This is the texture of *every* operation in the
function: one line of signal (`__Pyx_GetAttrStr(param_1, run_cont)`), forty lines of noise.
A focus-directed reader knows to keep `run_cont` and discard the `local_xx = 0x0;` wall.
The finding this slice produced is `workflow_findings_2026-05-28.md:20-23`: `self.run_cont =
gcmd.get_int('CUT_CONT', default=self.run_cont)` at L887/932/1053/1214 — exactly the relay
baton the focus promised, line-cited.

> **UPDATE (2026-05-29): the focus question is now fully answered — and the answer came
> from a slice this one handed its baton to.** Section 1 returned only the *definition* site:
> the `gcmd.get_int('CUT_CONT', default=self.run_cont)` relay (store L1214; the cdef instance
> attribute lives at `FUN_00019410` L320; config default key `apax_run_cont`). What that
> defines was settled only later, in the slices downstream: `CUT_CONT` → `self.run_cont` is a
> **scalar integer = the number of extrusion/measurement passes**. It is consumed as
> `range(self.run_cont)` (L18913 → L18955) whose loop body issues `run_script_from_command`
> plus the extruder `M82` (`DAT_0015ee50`) plus `wait_moves`/delay once per pass
> (L18955–19600), also as `range(ceil(self.run_cont / k))` (L14060/L14096), and is reported as
> `run_cnt=%d` (L9301/L27035). (Full transcription: PhD Ch.12 §7a's sibling update; deliverable
> `prtouch_v3.md` §10.1.)
>
> The methodological point belongs to *this* chapter, because it is the relay baton paying off
> across a slice boundary. Section 1's read of `run_cont` was a **definition** site; the value's
> **consumption** sites — the `range()` loop, the `M82` per-pass body, the `run_cnt=%d` report,
> the division — live in slices [2/5]/[5/5] downstream, and they are an *independent
> triangulation lane*. The earlier endpoint had marked `CUT_CONT`'s semantics a `HYPOTHESIS`
> because there was no v1/v2 precedent to cross-check; the lesson is that **"no second source"
> is itself a claim you keep testing.** A definition site and a consumption site are two lanes
> even when both live in the same binary — so the baton Section 1 hands forward ("keep
> `run_cont`") is not just continuity, it is the second source that promotes the hypothesis to
> CONFIRMED. Carry the baton; then read where it lands.

### Landmark B — `[2/5]`'s bisection midpoint: `(a+b)/2 + oft_rest`

Section 2's focus asks *"How is each PA candidate generated?"* and points at
`sys_pavl rewrites … 8898-9002`. The arithmetic is `FUN_0011a248@0011a248.c:8849-8924`,
and it is the **single most important payload in the whole function** — it is the proof
the PA search is a *bisection*, not a linear sweep:

```c
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  puVar8 = (undefined4 *)
                                                           PyNumber_Add(puVar17,puVar11);
/*  … error branch elided (8 lines) … */
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar17);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  puVar11 = (undefined4 *)
                                                            PyNumber_TrueDivide(puVar8,DAT_0015d0b4)
                                                  ;
/*  … error branch elided (8 lines) … */
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  puVar8 = (undefined4 *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed78/*=oft_rest*/);
/*  … error branch elided (8 lines) … */
                                                  puVar17 = (undefined4 *)
                                                            PyNumber_Add(puVar11,puVar8);
/*  … error branch elided (8 lines) … */
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/,puVar17)
                                                  ;
/*  … error branch elided (8 lines) … */
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar17);
                                                  puVar8 = (undefined4 *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/);
/*  … error branch elided (8 lines) … */
                                                  puVar11 = (undefined4 *)
                                                            PyObject_RichCompare
                                                                      (puVar8,DAT_0015cc98,0);
```

Strip the `Py_DECREF` boilerplate and the error branches (everything that `goto`s to a
cleanup label) and the surviving chain reads, top to bottom:

```python
puVar8  = PyNumber_Add(a, b)                #  a + b           (the up/down bounds)
puVar11 = PyNumber_TrueDivide(puVar8, 2)    #  (a + b) / 2     (DAT_0015d0b4 == the literal 2)
puVar8  = self.oft_rest                     #  __Pyx_GetAttrStr param_1, "oft_rest"
puVar17 = PyNumber_Add(puVar11, puVar8)     #  (a + b)/2 + self.oft_rest
self.sys_pavl = puVar17                     #  __Pyx_SetAttrStr param_1, "sys_pavl"
puVar8  = self.sys_pavl                     #  read it back
puVar11 = PyObject_RichCompare(puVar8, 0, 0)#  compare sys_pavl < 0  (DAT_0015cc98 == 0, op 0 == Py_LT)
```

That is `sys_pavl = (a + b)/2 + oft_rest`, then a clamp against zero — a **bisection
midpoint**. The finding recorded it as CONFIRMED, `workflow_findings_2026-05-28.md:33-37`:
"`sys_pavl = (a + b)/2 + self.oft_rest`, then clamp `<0 → 0` (Add L8851, TrueDivide-by-2
L8863, Add oft_rest L8887, RichCompare-vs-0 L8922). This is binary search … not
`pa += step`." Note the slice's reported lines (8851/8863/8887/8922) sit *inside* the span
we just read — the focus aimed it, the slice landed.

### Landmark C — `[5/5]`'s final apply

Section 5's focus points at `final sys_pavl write (L27315)` and `SET_PRESSURE_ADVANCE`.
There it is, `FUN_0011a248@0011a248.c:27315-27317`:

```c
                                          puVar17 = (undefined4 *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/)
                                          ;
                                          puVar24 = DAT_0015ee10/*=SET_PRESSURE_ADVANCE ADVANCE=%.3f*/;
```

The de-fogged names (`sys_pavl`, the gcode-template string `SET_PRESSURE_ADVANCE
ADVANCE=%.3f`) make the slice's job almost mechanical: this is where the converged PA is
read back and pushed to the extruder. The five slices, recombined, gave the complete
algorithm spine — arg-parse → per-candidate midpoint → guards → score → converge+apply —
that the deliverable states as `cmd_AUTO_APAX`'s behavior. **Five readable slices, one
coherent pipeline.**

---

## 5. Recombination — slices back into one algorithm

The slices do not produce five disconnected notes; they are written up *in line order*
into one section, `workflow_findings_2026-05-28.md:14-44`, where each bullet's evidence
lines fall in the next slice's range:

```text
## 1. cmd_AUTO_APAX (FUN_0011a248, 27,874 lines) — dynamic Pressure Advance

**Search is a BISECTION, not a linear sweep.**
- `RUN_TYPE` (CONFIRMED, embedded help string): 0=stop, 1=run E-only before
  print, 2=run XYZE before print, 3=adjust during printing. Dispatch via
  EQ comparisons (L1308/2640/5172/5262).
- `CUT_CONT` (RESOLVED): `self.run_cont = gcmd.get_int('CUT_CONT', default=self.run_cont)`
  (L887/932/1053/1214). …
- Baseline capture (CONFIRMED): `self.sys_pavl = extruder.extruder_stepper.pressure_advance`
  (L3748); …
- **Bisection midpoint (CONFIRMED ops)**: `sys_pavl = (a + b)/2 + self.oft_rest`,
  then clamp `<0 → 0` (Add L8851, TrueDivide-by-2 L8863, Add oft_rest L8887,
  RichCompare-vs-0 L8922). …
```

Trace the line numbers down the bullets: L887/932 (slice 1), L3748 (slice 1), L8851–8922
(slice 2), and on through scoring (L26300-26390, slice 5's neighbour) to the apply
(L27317, slice 5). **The recombined writeup is sorted by the same line numbers the slices
were partitioned on** — which is exactly what makes it auditable: a reader can re-open any
cited line in the original 27,874-line file and check, because the slice boundaries left a
visible trail. That is the whole payoff of slicing-with-focus: a function no one can read
in one sitting becomes a line-cited spec anyone can spot-check one bullet at a time.

---

## 6. The failure mode — when slicing produces nothing

Now the function that defeated the technique. `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) is
*larger* — 32,592 lines — but size is not why it failed. Read its prologue,
`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:1-30`:

```c
/* FUN_000ddc1c @ 000ddc1c — 1800s budget, took ~860s */

/* WARNING: Type propagation algorithm not settling */

undefined * FUN_000ddc1c(undefined4 param_1,undefined4 param_2)

{
  undefined4 *******pppppppuVar1;
  undefined4 *******pppppppuVar2;
  int iVar3;
  undefined4 *******pppppppuVar4;
  undefined4 *******pppppppuVar5;
  undefined4 *******pppppppuVar6;
  undefined4 *******pppppppuVar7;
  undefined4 *******pppppppuVar8;
  int iVar9;
  undefined4 *****pppppuVar10;
  undefined4 *******pppppppuVar11;
  undefined4 *******pppppppuVar12;
  undefined4 uVar13;
  undefined4 *******pppppppuVar14;
  int extraout_r1;
  int extraout_r1_00;
  undefined4 extraout_r2;
  undefined4 *******extraout_r2_00;
  undefined4 ******extraout_r2_01;
  int extraout_r2_02;
  int extraout_r2_03;
  undefined4 ******ppppppuVar15;
  undefined4 *******extraout_r3;
```

Three tells, all in the first 30 lines, that this is an **orchestrator, not a pipeline**:

1. **`/* WARNING: Type propagation algorithm not settling */`** — the decompiler itself is
   telling you it could not resolve the types. Compare `cmd_AUTO_APAX`, which had *no* such
   warning. When Ghidra can't settle types, every variable is `undefined4` of unknown
   indirection, and reading arithmetic off it is unreliable.
2. **`undefined4 *******pppppppuVar1`** — *seven* levels of pointer indirection. Versus
   `cmd_AUTO_APAX`'s single-level `undefined4 *puVar1` (§2). Seven-deep pointer soup means
   the function is mostly shuffling references to nested objects (lists of lists of
   matrices), not computing scalars. There is no "the arithmetic" to extract from a
   5,000-line slice because a slice is mostly *plumbing*.
3. **`1800s budget, took ~860s`** — the decompile alone took fourteen minutes (against a
   thirty-minute ceiling), and even the `RETRY_` filename prefix says this is a *second*
   attempt after a first decompile failed. A function this hostile to the decompiler is
   hostile to the reader.

This is the shape that breaks slicing. When the multi-agent harness was pointed at
`cmd_BED_MESH_CALIBRATE` with the same `[lo,hi]+focus` recipe that worked for
`cmd_AUTO_APAX`, **it failed**. The author recorded exactly why,
`workflow_findings_2026-05-28.md:176-183`:

```text
## cmd_BED_MESH_CALIBRATE orchestration sequence (FUN_000ddc1c, 32,592 lines)

Recovered by call-site grep on the annotated decomp (the multi-agent extraction
of this fn failed — agents couldn't summarize 5.5k-line blind chunks — so this is
the solo line-ordered call graph; deep-nested-branch order may differ slightly).
Real method calls are attribute lookups (`__Pyx_GetAttrStr(self, "name")`), not
direct `FUN_` calls — only the nested-local closures call directly.
```

"**agents couldn't summarize 5.5k-line blind chunks**" — even *with* a focus, because in an
orchestrator there is no contiguous 5,500-line stretch that *does one thing*. The real
work is dispatched to *other functions* (`probe_outlier_check`, `bed_mesh_fall_comp_*`,
`prec_get_zeor_z`); the 32,592 lines are the thin `if`-spine that calls them, drowned in
the seven-deep refcount cleanup you saw above. A slice of an orchestrator contains *part of
a dispatch* and *a lot of cleanup* and *no algorithm*. There is nothing to summarize.

---

## 7. The fallback — a line-ordered call-site grep

The recovery is to stop asking "what does this *slice* compute?" and start asking "what
does this function *call*, and in what *order*?" In a Cython orchestrator, a method call on
`self` is always the same instruction pattern — `__Pyx_GetAttrStr(self, "method_name")`,
fetch the bound method, then call it. After name recovery (RE-301 ch.3) that pattern is
*grep-able*, because the method name rides in the annotation. Verify the pattern is
uniform on three real call sites:

`probe_outlier_check`, `RETRY_FUN_000ddc1c@000ddc1c.c:18605-18608`:

```c
                                                  pppppppuVar23 =
                                                       (undefined4 *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_a0 + 0x10)
                                                                    ,DAT_0015d604/*=probe_outlier_check*/);
```

`bed_mesh_fall_comp_diagonal`, `RETRY_FUN_000ddc1c@000ddc1c.c:20184-20187`:

```c
                                                  pppppppuVar2 = (undefined4 *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                               (local_a0 + 0x10),
                                                                              DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/);
```

`prec_get_zeor_z`, `RETRY_FUN_000ddc1c@000ddc1c.c:29794-29798`:

```c
                                                    pppppppuVar23 =
                                                         (undefined4 *******)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                       (local_a0 + 0x10),
                                                                      DAT_0015d708/*=prec_get_zeor_z*/);
```

Three call sites, one identical fingerprint: `FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4
*)(local_a0 + 0x10), DAT_xxxxxxxx/*=<method>*/)`. The `local_a0 + 0x10` is `self`
(consistent across all three); the `DAT_` annotation is the callee name. So a single grep
for the annotated method names, **read in line order**, recovers the dispatch sequence
without ever summarizing a chunk. Confirm each name is a *unique* call site — one grep hit
each:

```text
$ rg 'DAT_0015d070|DAT_0015d604|DAT_0015d078|DAT_0015d708' \
     evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c -c
4
```

Four names, four hits, one each — so "line number → step" is unambiguous. The recovered
**call-graph table** is `workflow_findings_2026-05-28.md:184-199`:

```text
| line | step |
|---|---|
| L6613  | `self.isCalibrateFlg = True` (begin) |
| L8079  | `bed_mesh.set_mesh(...)` (clear/init) |
| L11489 | `get_regional_cal_data(...)` (nested local — regional-area filter) |
| L13010 | `self.high_low_temp_leveling` branch (two-temp logic; `chamber_temp`/`start_print_temp`) |
| L14692, L16719 | `probe_abnormal_retry(...)` (nested local — bad-point reprobe during grid) |
| L18608 | `self.probe_outlier_check(...)` (mesh outlier detect + reprobe) |
| L18990 | `[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s` log |
| L19483/19657/19795 | `build_mesh` / `set_mesh` (matrix assembled) |
| L20099 | `[BED_MESH_FALL_COMP] use comp mesh !!!` |
| L20187 | `self.bed_mesh_fall_comp_diagonal(matrix)` |
| L20304 | `self.bed_mesh_fall_comp_axis(matrix, comp_value)` |
| L25603 | `self.isCalibrateFlg` (end of cal region) |
| L29686 | `self.get_z_now_comp()` (thermal Z offset) |
| L29798 | `self.prec_get_zeor_z(...)` (precise final Z) |
```

The three call sites we just verified are rows L18608, L20187, and L29798 — the line
numbers match the decomp exactly. **The "algorithm" of an orchestrator *is* this ordered
call graph.** And it directly answered the integration question that mattered for the
port, `workflow_findings_2026-05-28.md:201-204`: `probe_outlier_check` (L18608) runs
*before* `bed_mesh_fall_comp_*` (L20187/20304), and `diagonal` (L20187) before `axis`
(L20304) — the ordering the mainline port had to preserve. A blind-chunk summary would
never have produced a *reliable ordering*; a line-ordered grep produces nothing *but*
ordering, which is precisely what an orchestrator's spec needs.

> **Why the order caveat is honest.** The finding says "deep-nested-branch order may differ
> slightly." Because the calls live at different `if`-nesting depths, *file* line order is
> not *guaranteed* runtime order — two calls in sibling branches can't both fire. The grep
> recovers the **textual** order, which approximates execution for a mostly-sequential
> pipeline but is flagged as approximate. That caveat is the call-graph technique's
> analog of the focused-slice's "INFERRED" tag: state the residual uncertainty, don't
> launder it.

---

## 8. Diagram — two giants, two techniques

```{mermaid}
flowchart TB
  subgraph APAX["cmd_AUTO_APAX — FUN_0011a248 — 27,874 lines"]
    direction TB
    note1["shape: PIPELINE<br/>decls: undefined4 *puVar (1-level)<br/>no decompiler warning"]
    S1["[1/5] L1–5600<br/>focus: arg-parse, RUN_TYPE, CUT_CONT<br/>landmarks L1003-1158, L3748"]
    S2["[2/5] L5600–11200<br/>focus: per-candidate PA update<br/>landmarks L5921,7162,8898-9002"]
    S3["[3/5] L11200–16800<br/>focus: apa_limt guards, loop term<br/>landmark L11342"]
    S4["[4/5] L16800–22400<br/>focus: SCORING / objective fn<br/>landmark L17685"]
    S5["[5/5] L22400–27874<br/>focus: converge+apply<br/>landmarks L26956, L27315"]
    S1 -->|"baton: run_cont, sys_pavl"| S2 -->|"baton: bounds a,b"| S3 -->|"baton: apa_limt tail"| S4 -->|"baton: best candidate"| S5
  end

  APAX ==>|"recombine slices in line order"| SPEC["ONE coherent pipeline spec<br/>arg-parse → (a+b)/2+oft_rest midpoint →<br/>guards → de-rotation score → SET_PRESSURE_ADVANCE<br/>(line-cited, auditable)"]

  subgraph BMC["cmd_BED_MESH_CALIBRATE — FUN_000ddc1c — 32,592 lines"]
    direction TB
    note2["shape: ORCHESTRATOR<br/>decls: undefined4 *******ppppppp (7-level)<br/>WARNING: type propagation not settling<br/>decompile took ~860s (RETRY)"]
    FAIL["slice-with-focus ATTEMPTED → FAILED<br/>'agents couldn't summarize 5.5k-line blind chunks'<br/>(no contiguous slice does one thing)"]
    GREP["FALLBACK: line-ordered call-site grep<br/>rg '__Pyx_GetAttrStr(self, DAT_*/=method*/)'<br/>read callee names in line order"]
    note2 --> FAIL -.->|"abandon slicing"| GREP
  end

  BMC ==>|"recover as call graph"| TABLE["ORDERED CALL-GRAPH TABLE<br/>L6613 begin … L18608 probe_outlier_check …<br/>L20187 fall_comp_diagonal → L20304 axis …<br/>L29798 prec_get_zeor_z<br/>(textual order; nested-branch caveat)"]

  CHOOSE{"Read the SHAPE first:<br/>pointer depth + decompiler<br/>warning + compute:cleanup ratio"}
  CHOOSE -->|"pipeline"| APAX
  CHOOSE -->|"orchestrator"| BMC

  style APAX fill:#117733,color:#fff
  style BMC fill:#882255,color:#fff
  style SPEC fill:#117733,color:#fff
  style TABLE fill:#882255,color:#fff
  style FAIL fill:#D55E00,color:#fff
  style CHOOSE fill:#332288,color:#fff
```

Read the diagram as a decision, not a picture: the diamond at the bottom is the move you
make *first*. You read the function's *shape* — pointer-indirection depth in the
declarations, presence of a decompiler "not settling" warning, and the ratio of real
computation to refcount cleanup — and that shape routes you to the left (pipeline → slice
with focus, recombine in line order) or the right (orchestrator → abandon slicing, grep
the call sites in line order). Same input size (~30k lines), opposite technique, decided
in the first 30 lines.

---

## 9. Recreate-anywhere recipe

The toolchain changes; the shape-read and the two techniques do not.

1. **Read the shape before you partition.** Open the function's *declarations and any
   decompiler warnings only*. Three signals: (a) **pointer-indirection depth** — flat
   `T *x` suggests scalar computation (pipeline); deep `T *******x` suggests reference
   plumbing (orchestrator); (b) **decompiler health warnings** ("type propagation not
   settling", long/retry decompile times) flag orchestrators; (c) **compute-to-cleanup
   ratio** — skim 200 lines; if it's mostly real ops, pipeline; if it's mostly
   null-out/cleanup around a few calls, orchestrator.
2. **If pipeline — slice with focus.** Tile the line range into reader-sized chunks
   (whatever your reader can hold — ~5k lines for an LLM agent, less for a human). For
   *each* chunk write: (a) a one-line **deliverable** (what kind of answer to return);
   (b) the **landmark line numbers** the chunk should expect to walk (get them from a
   cheap prior grep for the domain identifiers); (c) the **domain vocabulary** to watch
   for. **Overlap** boundaries by carrying the prior chunk's trailing landmark forward as
   a relay baton ("continuation:", "X tail to L…").
3. **Recombine in line order.** Write the findings sorted by the line numbers each slice
   cited, so the spec is auditable against the original file one bullet at a time.
4. **If orchestrator — line-ordered call-site grep.** Identify the *call instruction
   pattern* for your toolchain (Cython: `__Pyx_GetAttrStr(self, name)` then call; C++
   vtable: `MOV/CALL [reg+offset]`; Go: the `runtime.call` shape; plain C: direct `CALL`s).
   Grep the function for that pattern, read the **callee names in source-line order**, and
   record a `line → callee` table. The table *is* the spec.
5. **State the residual uncertainty of whichever technique you used.** Focused-slice:
   tag unpinned constants INFERRED. Call-graph: flag that file line order ≈ execution
   order only for a mostly-linear spine (nested-branch caveat).

**What changes off-target.** A non-PIE C++ binary's orchestrator dispatches through
vtables, so the "name" you grep is a vtable-slot offset you resolve via RTTI (RE-301
ch.3's C++ branch) rather than an inline `DAT_` annotation — same technique, different
fingerprint. A Go binary's giant `main.main` is grep-able by the `CALL runtime.*` /
direct-call names that survive in `.gopclntab`. A hand-written assembly monster has no
"cleanup boilerplate" to strip, so the compute-to-cleanup signal is absent — fall back to
basic-block count and branch density as your shape read. The constant in all of them: a
function that *computes* yields to focused slicing; a function that *dispatches* yields to
a call-graph grep.

---

## 10. Pitfalls

- **Sending a region instead of a question.** "Summarize lines 16,800–22,400" gets you a
  confident hallucination. *Symptom:* slice summaries that are vague ("this section does
  some processing and error handling") or that invent arithmetic not in the lines. *Fix:*
  every slice gets a *focus* — a deliverable, landmark line numbers, and domain vocabulary
  — exactly as in §3.2. A reader with a question beats a reader with a range.
- **Hard, non-overlapping boundaries.** If section 1 ends at exactly L5600 and a key
  formula straddles L5598–5604, *neither* slice sees it whole. *Symptom:* a finding that
  "trails off" at a boundary, or two slices each reporting half a formula. *Fix:* share the
  boundary line and carry the trailing landmark forward as a baton ("X tail to L17685").
- **Forcing the slice technique on an orchestrator.** Burning five agent-hours slicing a
  seven-deep-pointer dispatch spine that has nothing to summarize. *Symptom:* slices come
  back saying "mostly refcount cleanup and method dispatch, no clear algorithm" — *that is
  the orchestrator telling you to switch techniques*, not a sign your slices are too big.
  *Fix:* read the shape first (§1 of the recipe); the moment a slice reports "no
  algorithm here, just dispatch," stop and grep the call sites.
- **Trusting file line order as execution order in the call graph.** Two calls in sibling
  `if`/`else` branches both appear in the text but only one fires at runtime. *Symptom:* a
  "sequence" that includes mutually exclusive steps as if consecutive. *Fix:* flag the
  order as *textual* and approximate (the §7 caveat); confirm the load-bearing orderings
  (here: outlier-check *before* fall-comp) by the nesting structure, not just line number.
- **Stale or wrong landmark line numbers in the focus.** If your cheap prior-grep targeted
  the wrong identifier, the focus sends the slice to the wrong place. *Symptom:* a slice
  reports the landmark "isn't at L3748." *Fix:* the focus carries *expected* lines; the
  slice *verifies* them and reports the real ones (as §4's slices did — the focus said
  "~L3748," the finding pinned L887/932/1053/1214). The number in the focus is a hint, not
  a contract.

---

## 11. Exercise

Two functions from this repo, one technique each. Use only files here; cite line numbers.

1. **The scoring slice — argue it needed *focused-slice*.** Open `AUTO_APAX[4/5]` —
   `scratch/apax_extract_workflow.js:113-114`, the `scoring` section, L16800–22400 — and
   read its real payload at
   `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:26300-26390`
   (the de-rotation chain: `PyNumber_TrueDivide` → `PyNumber_Multiply` → `FUN_0002e468`
   subscript → `PyNumber_Multiply` → `PyNumber_Add`). State the **structural property**
   that made focused-slicing the right call. *(Answer sketch: it is a contiguous run of
   real arithmetic on named domain values (`local_f4`, `local_ec`, `local_4c`) that
   *computes one comparable number per candidate* — a self-contained "thing" a focus can
   name and a slice can extract whole. Single-level pointers, no decompiler warning.)*

2. **The orchestrator — argue it needed *call-site grep*.** Open the call-graph table for
   `cmd_BED_MESH_CALIBRATE` (`workflow_findings_2026-05-28.md:184-199`) and the prologue
   `RETRY_FUN_000ddc1c@000ddc1c.c:1-30`. State the **structural property** that made
   focused-slicing *fail* and the grep succeed. *(Answer sketch: seven-deep pointer
   declarations + "type propagation not settling" + 860s decompile = an orchestrator whose
   32k lines are dispatch-spine-plus-cleanup with no contiguous algorithm to summarize; the
   real work is in the *callees*, so the recoverable spec is the ordered list of callee
   names — `L18608 probe_outlier_check`, `L20187 fall_comp_diagonal`, `L20304 axis`,
   `L29798 prec_get_zeor_z` — which a grep yields directly and a blind-chunk summary
   cannot.)*

3. **Generalize the shape-read.** For each function, write the *one signal in the first 30
   lines* that, on its own, would have told you which technique to reach for — and explain
   why that signal is more reliable than the line count. (Hint: compare `undefined4 *puVar1`
   to `undefined4 *******pppppppuVar1`, and recall both functions are ~30k lines.)

> **Checkpoint:** you can read a mega-function's *shape* from its declarations and
> decompiler warnings, choose **focused-slicing** for a pipeline (overlapping line ranges,
> a focus-question per slice carrying known landmark lines, recombined in line order) or a
> **line-ordered call-site grep** for an orchestrator (read callee names in source order
> into a call-graph table), and state the residual uncertainty of whichever you used. Next
> chapter: turning a recombined spec into a faithful re-implementation on a clean host —
> mirror upstream, verify every API, document every divergence.
