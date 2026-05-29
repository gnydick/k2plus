# RE PhD · Chapter 9 — The Numeric-Reproduction Limit: Recovered Shape, Deferred Bits

> **Objective.** After this chapter you can hold two claims about the *same* function
> apart and defend each at its own standard: "**I understand what this algorithm does**"
> (its shape — recoverable from the decompiler and citable line-by-line) versus "**I can
> reproduce its output to the LSB**" (its numbers — which is sometimes *structurally* not
> achievable from the data you actually captured). You'll learn to diagnose *why* a numeric
> reproduction plateaus instead of converging, to recognize the specific code structure
> that makes the plateau inevitable, and to mark the residual as **DEFERRED** — an honest,
> bounded endpoint — rather than fabricate closure. The case is `get_bst_time`
> (`FUN_0010d360`): shape fully recovered and cited, output *meaning* runtime-validated
> 169/169, and bit-exact numeric repro **deferred at 2/380** with the cost of closing it
> weighed and declined.

---

## 1. Concept — two different claims wearing one function's name

Chapter 1 taught you to split a claim into its *structural* and *behavioral* halves and
rank the supreme rung for each. This chapter sharpens a third axis, the one that bites
hardest at PhD level: even when a claim is purely about *what the code computes* — no
runtime branch, no hardware state, just arithmetic on data — there are **two distinct
claims** hiding inside it, and they have different success criteria and different evidence.

- **Claim Shape:** "This function performs *these operations in this order*: min-max scale,
  then an `atan` de-rotation by `theta = atan(dy/DEN)*K`, then a sliding-window min-filter,
  then a trimmed-mean baseline, then an `argmin`." This claim is settled the same way every
  structural claim is settled: read the decompiler, cite the line where each operation
  appears, name the constant. The supreme authority is the `.so` itself.

- **Claim Repro:** "Given the same *input* the firmware saw, my re-implementation of those
  operations produces the same *output* the firmware produced — to the last bit." This
  claim is **not** settled by reading code. It is settled by *running* your re-implementation
  against captured input and comparing output. Its supreme authority is a matched
  input/output pair from the live device.

The trap — and the reason this chapter exists — is that **Claim Shape can be 100% true and
Claim Repro can still fail**, not because you misread the code, but because the **input you
captured is not the input the operation actually consumed.** That sounds impossible until
you meet the structure that causes it: a function that does **multi-stage in-place mutation
of a buffer**. Each stage overwrites the same array; a later stage reads the array *as the
earlier stages left it*, an intermediate state that exists only transiently inside the
function. If the device logs the buffer's *first* state (the raw input) and its *last*
state (the final output) but none of the intermediates, then the input to the de-rotation
stage — the thing you must feed your formula — **was never captured.** You have the recipe
and you have the before-and-after photo, but you do not have the half-cooked dish the next
step seasons.

The transferable principle: **a faithful numeric reproduction of an in-place pipeline
requires replaying every stage in exact order against exact intermediate state.** If the
available data captures endpoints only, the reproduction has an irreducible gap that no
amount of re-reading the decompiler can fill — because the missing thing is not in the
decompiler, it is a *value that existed for microseconds at runtime and was overwritten.*
Recognizing this early stops you from grinding for days toward a closure the data forbids,
and from the worse sin: inventing a fudge factor to force agreement and shipping a number
you cannot defend.

---

## 2. The function, and why it is the canonical case

`get_bst_time` (`FUN_0010d360` in the host `.so`) takes the raw load-cell sample
waveform from a single probe tap and extracts the precise *contact time* — the instant the
nozzle touched the bed. Its output drives the per-probe Z refinement
`bst_zoft = bst_pose − tri_pose` (the `z_compensation` field, runtime-validated in Chapter 1
to 169/169). It is the single most arithmetic-dense function in the subsystem, and it is
**10,144 lines** of Ghidra decompilation:

```text
$ wc -l evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c
10144 evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c
```

The earlier draft of the project called it "a linear interpolation," by analogy to v1's
two-point `_get_linear2`. That was a HYPOTHESIS dressed as a finding, and it was **wrong**
(Chapter 13 of the source notes records the correction). The math in front of you outranks
the analogy in your head. Reading the actual arithmetic revealed a **trigonometric
de-rotation followed by an arg-min**, with a stack of filtering in between. The corrected
shape, as the deliverable now states it:

Source: `deliverables/prtouch_v3.md:652-660`

```text
   - **`get_bst_time` is NOT a tick→Z linear interpolation** (corrects §10.5's
     residual and the earlier `_get_linear2` analogy). It is a force-waveform
     **trigger-point extractor**: min-max feature scaling → atan **de-rotation**
     (`val = round(mean,0)*sin(-θ) + round(p,0)*cos(-θ)`, sin/cos verifier-corrected)
     → sliding-window **min-filter** (`pd[i]=min(pd[i:i+cal_fter[0]])`) → **trimmed-mean
     baseline** (`sum(sorted(pd)[n//3:2n//3])/len`) → **argmin** to pick the contact
     index/time. `tri_time` is a literal `0` (not `pres_time[-1]`). `cal_fter` =
     filter config (`[0]`=window, `[2]`=gain). It is the v3 analog of v1's
     `_cal_min_z`/`_check_trigger`, host-side.
```

That paragraph is **Claim Shape, settled.** Every operation is named, the order is fixed,
the trimmed-mean window (`n//3 : 2n//3`) is exact, the de-rotation rounding caveat is noted.
The rest of this chapter does two things the deliverable paragraph cannot: it **cites the
shape to the line** in the 10,144-line decomp so you can audit it yourself, and it explains
why feeding that exact formula the logged waveforms reproduces only **2 of 380** probes.

---

## 3. Walking the recovered shape — landmark by landmark in 10,144 lines

You do not read 10,144 lines of refcount-laden Cython linearly; you navigate to the
landmarks. The arithmetic of `get_bst_time` lives in a band roughly **L5500–L6260**, and
every operation in the shape claim has a precise home there. Below, each landmark is shown
with enough surrounding lines that you can orient — the walls of `local_b4 = 0x...; local_b0
= 0x...` are Cython's error-line bookkeeping (the `0x2a3e`-style numbers are the `.pyx`
source line of *that* operation), and the `puVarN = (undefined *)0x0` runs are refcount
teardown on the error path. They are noise for our purpose; the named C-API calls are the
signal.

### Landmark A — `atan` fetched (L5506)

The de-rotation begins by resolving `math.atan`. We join a few lines early so you can see it
arrives right after the `math` module is loaded (`puVar15` holds the `math` module here):

Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5505-5517`

```c
        else {
          local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar15,DAT_0015eddc/*=atan*/);
          if (local_3c == (undefined *)0x0) {
            local_b4 = 0x2a3e;
            local_b0 = 0xc4;
            puVar8 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar4 = (undefined *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(puVar15);
            puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
```

The annotations `/*=atan*/` and `/*=pres_data*/` are the recovered identifiers from the
RE-301 string-tab method (RE 301 Ch. 3), applied here. So L5506 is `math.atan`, and L5517
immediately fetches `self.pres_data` — the sample buffer we are about to operate on. **This
is the head of the de-rotation.**

### Landmark B — `dy = pres_data[ch][-1] − pres_data[ch][0]` then divide (L5537, L5577, L5588)

The de-rotation angle needs the waveform's endpoint slope. The code fetches element `-1`
and element `0` of the channel's sample list, subtracts, and divides by a constant `DEN`:

Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5536-5589`

```c
              else {
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                puVar15 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,0xffffffff,1);
/* … fetch of element 0 follows the same shape (puVar8 = pres_data[ch], GetItemInt …, 0) … */
                  /* … */
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(local_38);
                      local_38 = (undefined *)0x0;
                      local_38 = (undefined *)PyNumber_Subtract(puVar15,puVar8);
                      if (local_38 == (undefined *)0x0) {
                        local_b4 = 0x2a51;
                        local_b0 = 0xc4;
                        puVar9 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar4 = (undefined *)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(puVar15);
                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                        iVar6 = FUN_000abbb0(0,local_38,DAT_0015db14);
```

`__Pyx_GetItemInt(puVar8, 0xffffffff, 1)` at L5537 is `pres_data[ch][-1]` (`0xffffffff` =
−1). The matching `GetItemInt(…, 0)` fetches `[0]`. `PyNumber_Subtract` at L5577 forms
`dy = pres_data[ch][-1] − pres_data[ch][0]`. Then **L5588** is the divide:
`FUN_000abbb0(0, local_38, DAT_0015db14)` — `FUN_000abbb0` is the float-divide helper and
`DAT_0015db14` is the denominator constant `DEN`. So `iVar6 = dy / DEN`.

### Landmark C — multiply by K (L5633)

The quotient is then scaled by the constant `K`:

Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5631-5644`

```c
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                            local_3c = (undefined *)0x0;
                            local_3c = (undefined *)PyNumber_Multiply(puVar4,DAT_0015db1c);
                            if (local_3c == (undefined *)0x0) {
                              local_b4 = 0x2a68;
                              local_b0 = 0xc4;
                              puVar8 = (undefined *)0x0;
                              puVar9 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              local_3c = (undefined *)0x0;
                              puVar15 = (undefined *)0x0;
                            }
                            else {
```

`PyNumber_Multiply(puVar4, DAT_0015db1c)` at L5633 — `puVar4` carries the `atan(dy/DEN)`
result (the `atan` call sits between B and C, fetched at A), and `DAT_0015db1c` is `K`. So
`theta = atan(dy / DEN) * K`. (Why `K = 1.2` and not `−0.6` is the subject of §4 — it is a
constant resolved by *elimination*, and we will mark it as such.)

### Landmark D — `sin` and `cos` of `−theta` (L5672, L5751)

The per-sample rotation needs `sin(−theta)` and `cos(−theta)`. Both are fetched as
attributes of the `math` module; `PyNumber_Negative` forms `−theta`:

Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5671-5684` (sin)

```c
                              else {
                                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015edec/*=sin*/);
                                if (puVar8 == (undefined *)0x0) {
                                  local_ac = puVar2;
                                  local_b4 = 0x2a77;
                                  local_b0 = 0xc5;
                                  puVar9 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  puVar15 = (undefined *)0x0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                  iVar6 = PyNumber_Negative(puVar2);
```

Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5750-5763` (cos)

```c
                                      else {
                                        local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015edfc/*=cos*/);
                                        if (local_38 == (undefined *)0x0) {
                                          local_ac = puVar2;
                                          local_b4 = 0x2a8e;
                                          local_b0 = 0xc5;
                                          puVar8 = (undefined *)0x0;
                                          puVar9 = (undefined *)0x0;
                                          puVar7 = (undefined *)0x0;
                                          puVar15 = (undefined *)0x0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                          iVar6 = PyNumber_Negative(puVar2);
```

`/*=sin*/` at L5672 and `/*=cos*/` at L5751, each followed by `PyNumber_Negative(puVar2)`
(`puVar2` = `theta`). This is the per-sample term
`rot[i] = (i/N)*sin(−theta) + p*cos(−theta)`. **Note which sin/cos goes with which term was
verifier-corrected** — the first extraction had them swapped, and the RE Masters Ch. 3
adversarial-verification pass caught it. A "linear interpolation" and a "rotate-then-argmin" with the *right* sin/cos
produce different trigger points; a rotate-then-argmin with *swapped* sin/cos produces a
third, also-wrong point. Two corrections, both load-bearing.

### Landmark E — the argmin: `min(...)` then `.index(...)` (L6208, L6253)

After the rotation rewrites the buffer and the min-filter / trimmed-mean run, the contact
index is the **argmin** of the processed series — expressed in Python as `lst.index(min(lst))`:

Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:6206-6253`

```c
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015ee00/*=index*/);
  if (local_3c == (undefined *)0x0) {
    /* … error path: local_b4 = 0x2b1e; … */
    goto LAB_0010f534;
  }
  /* … re-fetch self.pres_data into puVar7 (the processed buffer) … */
  puVar7 = (undefined *)FUN_0002e468(local_38,local_94);
  /* … */
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,puVar7);
```

**L6208** fetches the `.index` method (`/*=index*/`); **L6253** is
`__Pyx_PyObject_CallOneArg(DAT_0015cc1c, puVar7)` where `DAT_0015cc1c` is the builtin `min`
(recorded in the findings as `DAT_0015cc1c=min`) and `puVar7` is the processed `pres_data`
buffer. The line after computes `lst.index(min_value)`. So `best_indx = rot.index(min(rot))`
— the argmin. The deliverable's blunt note: `best_indx` "is not a plain argmin" *of the raw
waveform* — it is the argmin of the **fully processed** waveform, which is the whole point.

That is the shape, line-cited end to end: A `atan`@5506 → B `dy/DEN`@5577/5588 → C `*K`@5633
→ D `sin/cos(−theta)`@5672/5751 → E `argmin`@6208/6253. **Claim Shape: settled.** Note what
the source notes condense this to, with the same line cites, after a full transcription pass:

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:214-221`

```text
dy = pres_data[ch][-1] - pres_data[ch][0]            # raw endpoints (L5577)
theta = atan( dy / DEN ) * K                         # K=1.2 (PINNED); DEN=DAT_0015db14 (divide via FUN_000abbb0)
for i, p in enumerate(pres_data[ch]):                # L5886 loop, N = len
    rot[i] = (i/N)*sin(-theta) + p*cos(-theta)       # NO round(); f=FUN_0002a26c is subtract-0 = identity
pres_data[ch] = rot                                  # in-place replace (L6162)
best_indx = rot.index( min(rot) )                    # ARGMIN (DAT_0015cc1c=min), L6208/6253/6269
```

The line `pres_data[ch] = rot  # in-place replace (L6162)` is the one that ends the
reproduction. Hold that thought for §5.

---

## 4. The constant resolved by elimination — `K = 1.2`, and how to mark it

One value in the shape is not read straight off a single line: the de-rotation gain `K`
(`DAT_0015db1c`). It is a float constant in `.rodata`, not an interned string, so it does
*not* appear in the RE-301 string-tab TSV (a grep for `0015db1c` against
`evidence/2026-05-27_prtouch_v3_so_strtab.tsv` returns nothing — these are numeric constants,
a different table). It was pinned a different way, and the way matters for how you report it.

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:222-224`

```text
Corrections to the first-pass extraction: it is **argmin** (not argmax); there is
**no round()** (the helper is subtract-0/identity); the "mean" term is the
**normalized index i/N**; K is **1.2** (file-scan {−0.6,1.2}; +1.2 fits, −0.6 ruled out).
```

The discipline here is worth naming. A file-scan turned up two candidate magnitudes in the
constant pool, `{−0.6, 1.2}`. Rather than guess, the analyst reasoned about which produces a
physically sensible de-rotation and **ruled `−0.6` out**, pinning `+1.2`. That is a
legitimate move — *resolution by elimination* — but it is **weaker** than reading a value off
a single decompiled line, and a PhD-grade writeup says so. The source notes mark `K=1.2` as
**PINNED** (resolved, with the elimination logic recorded) rather than asserting it as a bare
fact. The transferable rule: when a value comes from narrowing a candidate set rather than a
direct read, **report the candidate set and the elimination**, so a reader can re-judge the
elimination if they find new evidence. Do not launder "I ruled out the other one" into "the
constant is 1.2" with no trail.

---

## 5. The reproduction plateau — diagnosing why 2/380, not a typo

Here is the experiment that separates Claim Shape from Claim Repro. The printer logs, for
every probe, the **SRC** waveform (raw samples) and the **FTR** waveform (filtered/final),
plus the resulting `best_indx`. Feed the recovered formula the logged SRC/FTR and check
whether you recover the firmware's `best_indx`. The result did not converge — it **plateaued**:

Source: `course/13_deep_transcription_limits.md:28-41`

```text
## When you can read the algorithm but can't reproduce the numbers

I could describe `get_bst_time`'s algorithm (de-rotate, arg-min, edge handling) and
cite the lines — but a *numeric* reproduction (feed it a sample array, get the same
trigger index the firmware would) plateaued: first ~51% agreement, then 2 of 380
probes matching. The root cause is the Chapter 9 pitfall in its purest form:
**multi-stage in-place mutation of the sample buffer.** The function rewrites the same
array through several passes (smoothing, baseline removal, rotation, search), and the
result is faithful *only* if you replay every stage in the exact order with the exact
intermediate state. Miss one in-place rewrite and the numbers drift.

I made the honest call: **the algorithm shape is recovered and cited; the
bit-exact numeric reproduction is deferred** and marked as such.
```

Two numbers tell the diagnostic story. **~51%** on the first attempt and **2/380** after
correction is *not* the signature of "almost right, one bug left." A function with a single
off-by-one or a swapped constant tends to fail *systematically* — wrong by a fixed offset on
*every* probe, or right on a clean subset and wrong on a noisy one. A reproduction that lands
on ~2 of 380 and otherwise scatters is the signature of **reading state that the formula
never saw**: each probe's de-rotation consumed a *different* intermediate buffer, so each
probe's error is *different*, and only the handful of probes whose intermediate happened to
coincide with SRC (a near-flat baseline, say) land on the answer.

The mechanism is the in-place line from §3: `pres_data[ch] = rot  # in-place replace
(L6162)`. The pipeline overwrites the same `pres_data[ch]` list at each stage — scale, then
**de-rotate reads the scaled buffer and overwrites it**, then min-filter reads the rotated
buffer and overwrites it, then trimmed-mean, then argmin. The **SRC** log is the buffer
*before* stage 1; the **FTR** log is the buffer *after* the last stage. The de-rotation in
the middle reads neither: it reads the **min-max-scaled intermediate**, which exists only
transiently between L5527 (fetch `pres_data`) and L6162 (write back), and which **the device
never logged.** Feeding the de-rotation the SRC waveform is feeding it the wrong array; the
output drifts; the argmin lands on the wrong index for ~378 of 380 probes.

The bench data records the *symptom* of exactly this, independently, in the validation plan
— a single probe where the firmware's `best_indx` diverges from the naive argmin of the
logged filtered waveform:

Source: `deliverables/bench_validation_plan.md:70-74`

```text
- **`get_bst_time` does nontrivial processing** (not a plain argmin): for one probe
  `best_indx=53` while the filtered-waveform argmin was 65, and `FTR_TIME[best_indx]
  ≠ best_time` — consistent with the atan-de-rotation + baseline pipeline. The full
  pipeline (SRC→FTR→best_indx) is logged per-probe (`PRES_DATA_CH0_SRC_WAVE`/
  `FTR_WAVE` + `PRES_TIME_CH0_SRC/FTR`, 204 sets) for a future full reproduction.
```

`best_indx=53` against a filtered-argmin of `65` is the gap made concrete: twelve samples
apart on one probe. The firmware did *not* take the argmin of the FTR waveform you logged —
it took the argmin of an intermediate you did not. The note's last sentence is the honest
forward-pointer: the full SRC→FTR→best_indx triple is **captured per-probe** (204 sets) so a
*future* reproduction has the raw material to attempt the full replay — but the reproduction
from endpoints-only is structurally blocked **now**.

This is the plateau, diagnosed: not a bug, a **data-availability limit**. The formula is
right (Claim Shape, §3); the inputs to its middle stage were never recorded; therefore the
output cannot be reproduced from the available logs. No re-reading of the 10,144 lines
changes that, because the missing thing is a runtime value, not a line of code.

---

## 6. The output-meaning validation that *does* close

It would be a mistake to read §5 as "we know nothing about the output." We know its
**meaning** with certainty, because a *different* gap-closing source was available for the
*output* even though none was available for the *intermediate*. (That closure — the
`z_compensation == bst_zoft == bst_pose − tri_pose` 169/169 identity — is established in full
in Ch. 10; here it earns one mention to make the deferred-vs-validated *asymmetry* concrete.)
The live printer logs the function's downstream product, `z_compensation`, for every probe,
and it matches the predicted relation to 100%:

Source: `deliverables/bench_validation_plan.md:83-87`

```text
- **`z_compensation = bst_zoft = bst_pose − tri_pose` — 169/169 probes (100%).** The
  per-probe `z_compensation` field IS `bst_zoft`; the mesh point uses the refined
  `tri_pose` (= raw `bst_pose` − `bst_zoft`). Fully validates the get_bst_time →
  mesh-point refinement chain (and resolves the `get_bst_zoft` math: it's the
  bst_pose−tri_pose delta).
```

And a second output fact closes the same way — `tri_time` is a literal `0`, confirmed across
every probe event:

Source: `deliverables/bench_validation_plan.md:66-67`

```text
- **`tri_time = 0.000` confirmed in all 204 probe events** — validates the decomp
  finding that `get_bst_time` emits a literal-0 tri_time.
```

This is the crucial asymmetry. For the **output**, the device logged the thing you needed
(`z_compensation`, `tri_time`), so the output-meaning claim *climbs to the runtime rung* and
**closes 169/169 and 204/204**. For the **intermediate** that the de-rotation consumes, the
device logged endpoints but not the middle, so the bit-exact-repro claim **cannot climb** —
no rung is available for a value that was never recorded. *Same function, two claims, two
fates, and the difference is entirely whether the device happened to log the specific value
each claim depends on.* The honest writeup states both: meaning validated, bits deferred.

---

## 7. The cost/benefit call — why full closure was declined

A plateau is not automatically a stopping point; you have to *decide* whether to push
through it, and a PhD-grade writeup shows the decision, not just the verdict. Closing the
numeric repro is *possible* in principle — it requires transcribing the **entire** in-place
pipeline, all 10,144 lines, so you can replay every stage against its own intermediate (and,
ideally, capturing the intermediate buffers too, which needs instrumentation the read-only
SSH rung cannot reach). The source notes weigh that cost explicitly and decline it:

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:229-235`

```text
**Byte-exact numeric reproduction DEFERRED (not achievable from captured data):** feeding
the formula the logged SRC/FTR waveforms gives ~2/380, because `get_bst_time` does
multi-stage **in-place mutation of pres_data** across its 10K lines — the rotation reads
an unlogged intermediate state, not the SRC/FTR snapshots. Full numeric closure would
require transcribing the entire 10,144-line pres_data pipeline; deemed not worth it
(the mainline port triggers on the MCU via trigger_analog, doesn't use get_bst_time).
Status: algorithm SPEC complete + corrected; output chain validated; numeric repro deferred.
```

The decisive clause is the parenthetical: **the mainline port does not use this path.** The
re-implementation triggers the probe on the MCU via `trigger_analog` (the load-cell threshold
crossing detected in firmware), not by replaying `get_bst_time`'s host-side waveform
extraction. A bit-exact `get_bst_time` would be a faithful museum reproduction of Creality's
host-side trigger math — interesting, citable as *shape* — but it would feed nothing the port
ships. The cost (transcribe 10k lines + instrument the device for intermediates) buys no
capability the project needs. So the call is: **shape recovered and cited, output meaning
validated, bit-exact repro DEFERRED**, with the reason for deferral recorded so a future
analyst who *does* need it knows exactly what to capture (the per-stage intermediate buffers,
not just SRC/FTR) and how big the job is (the full pipeline).

`DEFERRED` here is the numeric-claim sibling of Chapter 1's `UNDETERMINED`. It is not a TODO
left vague; it is a *bounded* endpoint: the shape is closed, the blocker is named (unlogged
intermediate of an in-place pipeline), the cost of closing it is estimated (10,144 lines +
instrumentation), and the benefit is assessed (none, for the port). That is a defensible
research endpoint. A fabricated bit-exact reproduction — achieved by inventing the missing
intermediate, or by tuning `K` until 380/380 "agreed" — would be the opposite: a number you
cannot defend, worse than the honest gap.

---

## 8. The pipeline, drawn — with the gap marked

```{mermaid}
flowchart LR
    SRC["SRC waveform<br/>raw pres_data[ch]<br/>★ LOGGED (PRES_DATA_CH0_SRC_WAVE)"]
    S1["① min-max scale<br/>(feature scaling)"]
    S2["② de-rotate<br/>rot[i] = (i/N)·sin(−θ) + p·cos(−θ)<br/>θ = atan(dy/DEN)·K, K=1.2 PINNED<br/>atan@5506 ·/÷@5588 ·×K@5633 ·sin@5672 ·cos@5751"]
    S3["③ sliding-window min-filter<br/>pd[i]=min(pd[i:i+cal_fter[0]])"]
    S4["④ trimmed-mean baseline<br/>sum(sorted(pd)[n//3:2n//3])/len"]
    S5["⑤ argmin → best_indx<br/>rot.index(min(rot))<br/>index@6208 · min@6253"]
    FTR["FTR waveform + best_indx<br/>final pres_data[ch]<br/>★ LOGGED (FTR_WAVE / best_indx)"]

    SRC --> S1 --> S2 --> S3 --> S4 --> S5 --> FTR

    MID["⚠ INTERMEDIATE after ① that ② READS<br/>min-max-scaled buffer<br/>NEVER LOGGED — overwritten in place (L6162)"]
    S1 -. "transient, exists only in-flight" .-> MID
    MID == "② consumes THIS, not SRC" ==> S2

    REPRO["Repro from SRC/FTR only:<br/>② fed the WRONG array →<br/>2 / 380 probes match"]
    MID -. "missing input ⇒" .-> REPRO

    OUT["Endpoint:<br/>SHAPE recovered + line-cited (§3)<br/>OUTPUT meaning validated 169/169 (§6)<br/>BIT-EXACT REPRO = DEFERRED (§7)"]
    REPRO --> OUT
    FTR -.-> OUT

    classDef logged fill:#1b3a1b,stroke:#3fa34d,color:#d6f5d6;
    classDef gap fill:#3a1b1b,stroke:#d44,color:#f5d6d6;
    classDef defer fill:#3a331b,stroke:#caa43a,color:#f5edd6;
    class SRC,FTR logged;
    class MID,REPRO gap;
    class OUT defer;
```

Only two states are logged (green): SRC at the head, FTR at the tail. Stage ② (de-rotation)
reads the **min-max-scaled intermediate** (red) — produced by ① and overwritten in place
before FTR — which was never captured. That single missing array is why a faithful-formula
reproduction lands on **2/380** (red), and why the endpoint is **shape closed, output
validated, bits DEFERRED** (amber).

---

## 9. Recreate-anywhere recipe — separate "shape" from "repro," then diagnose the plateau

The function is specific; the discipline is universal. For any arithmetic-dense routine you
intend to reproduce:

1. **Write the two claims separately before you start.** Claim Shape ("these ops, this
   order, these constants") and Claim Repro ("same input → same output to the LSB"). They
   have different evidence and different success bars. Conflating them is how a recovered
   *understanding* gets oversold as a *reproduction*.
2. **Settle Claim Shape from the decompiler, line-cited.** Navigate to the arithmetic band;
   pin each operation to a line; name every constant. Mark constants resolved by *elimination*
   (candidate set + which you ruled out) distinctly from constants *read directly*. (Here:
   `atan`@5506 … `argmin`@6253; `K=1.2` PINNED by file-scan elimination.)
3. **Before attempting Claim Repro, audit for in-place mutation.** Grep the body for a
   write-back of the working buffer (`buf = transformed_buf`, `arr[:] = …`, an in-place
   library call). If the buffer is mutated across stages, **list which stage reads which
   version.** This is the single most important step and it is usually skipped.
4. **Map your captured data to those buffer versions.** For each *input* a stage consumes,
   ask: did the device/log/trace capture *that exact intermediate*, or only the first/last
   state? If a consumed intermediate is uncaptured, **Claim Repro is blocked from this data**
   — note it now, before burning days.
5. **If you attempt repro anyway, read the failure shape, not just the rate.** Systematic
   (constant offset on all cases) ⇒ a fixable bug; keep going. Scattered with a tiny match
   count (here 2/380) ⇒ you are feeding a stage the wrong intermediate; stop and re-check
   step 3. The *pattern* of failure diagnoses the cause.
6. **Close what a second source can close.** Even when the internal numeric path is blocked,
   the *output's meaning* may be confirmable by an independent rung (a logged downstream
   field, a known invariant). Reach for it — it closes Claim Shape's *consequence* even when
   Claim Repro is deferred. (Here: `z_compensation == bst_zoft`, 169/169.)
7. **Do the cost/benefit, then mark DEFERRED with a recipe to close it.** State what full
   closure costs (transcribe N lines, capture intermediates), what it buys, and why you did
   or didn't pay. Record *exactly what to capture next time* so the deferral is actionable,
   not vague.

**What changes off-target.** The structure recurs everywhere data is processed in place: a
DSP filter chain that overwrites its sample buffer; an image codec's in-loop deblock; a
crypto routine that mutates its state array across rounds (you log plaintext and ciphertext,
never the round-3 state the round-4 mix consumes); a game-physics solver iterating on the
same position array. The instruments differ — your "log" might be a JTAG memory dump, an
`strace` of a syscall buffer, a packet capture, or `printf`-instrumentation in a rebuild —
but the question is invariant: **did I capture the state the stage I want to reproduce
actually read, or only the endpoints?** If only endpoints, a faithful formula still cannot
reproduce the middle, and the honest endpoint is DEFERRED, not a tuned fudge factor.

---

## 10. Pitfalls

- **Reporting Claim Shape and calling it Claim Repro.** "I understand `get_bst_time`" (true,
  §3) silently becomes "I can reproduce `get_bst_time`" (false, §5) in a careless sentence.
  Symptom: a writeup that cites the algorithm's lines and then states an output number with
  no matched input/output pair behind it. Fix: any sentence asserting reproduced *numbers*
  needs a captured input *and* a captured output it was checked against — or it is `DEFERRED`.
- **Mistaking a plateau for a bug and grinding.** ~51% then 2/380 *feels* like "one more fix
  away," so you tweak constants for days. It is not a bug; it is missing input. Symptom:
  scattered (not systematic) failures, and each fix moves the match count by ±1. Fix:
  re-audit step 3 — you are almost certainly feeding a stage an endpoint instead of its
  intermediate. The *pattern* of failure (scatter vs offset) is the tell.
- **Forcing closure with an invented intermediate or a tuned constant.** The strongest
  temptation at the plateau is to *fabricate* the missing array (interpolate SRC→FTR) or tune
  `K` until 380/380 match. Both manufacture a number you cannot defend and corrupt every
  downstream claim that trusts it. The DEFERRED gap is the *correct* artifact; a forced 380/380
  is fraud with good intentions.
- **Treating a numeric constant like an interned string.** `K` and `DEN` are float constants
  in `.rodata`, *not* in the Cython string-tab (a grep for `0015db1c` against the strtab TSV
  is empty). Looking for them there and finding nothing is not "the value is unknown" — it is
  "wrong table." Read the constant pool / the immediate operands, and mark elimination-pinned
  values as such.
- **Reading the error-line bookkeeping as logic.** The `local_b4 = 0x2a3e; local_b0 = 0xc4;`
  walls are Cython's `(source_line, source_col)` for exception reporting, repeated on every
  error path. Mistaking them for computation buries the three or four real C-API calls per
  block. Fix: filter to the named calls (`PyNumber_*`, `__Pyx_GetAttrStr`, the math attrs);
  treat the `local_bN = 0x…` runs as noise (they are, however, useful as *line beacons* — see
  Chapter 13 source notes on using embedded `.py` lines to locate yourself).
- **Letting "the port doesn't use it" excuse a *shape* gap.** The cost/benefit decline in §7
  is legitimate *only because Claim Shape was already closed and the output validated*. "We
  don't ship this path" justifies skipping the expensive *bit-exact repro*; it never justifies
  skipping the cheap *shape* read. Decline the repro, never the understanding.

---

## 11. Exercise

You have `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c`
(10,144 lines), the deliverable, the bench plan, and the findings doc.

1. **Re-pin the shape yourself.** Open the decomp at L5506, L5588, L5633, L5672, L5751, and
   L6208/L6253. For each, write one sentence naming the operation and the operand
   (`atan`, `dy/DEN`, `*K`, `sin(−θ)`, `cos(−θ)`, `min`/`.index`). Confirm the order matches
   the §3 chain. State which single line (L6162's in-place write-back, per the findings)
   is the one that makes endpoint-only reproduction impossible — and explain why in one
   sentence.
2. **Classify the constant.** Grep `0015db1c` against
   `evidence/2026-05-27_prtouch_v3_so_strtab.tsv` and confirm it is *absent*. Explain why a
   numeric constant is absent from a string table, and how `K=1.2` was instead pinned. Write
   the value the way a PhD writeup should: with its candidate set and the elimination, not as
   a bare assertion.
3. **Diagnose a hypothetical plateau.** Suppose a colleague's `get_bst_time` re-implementation
   reproduces **370/380** probes, all 10 failures wrong by *exactly* +12 samples. Is that the
   §5 plateau (missing intermediate) or a different defect? Argue from the failure *pattern*
   (systematic vs scattered), and name the most likely cause and the cheapest check. (Hint:
   compare to the real 2/380 scatter and the single `best_indx=53 vs 65` divergence.)
4. **Write the DEFERRED entry.** In four lines, write the deliverable's Unknowns entry for
   `get_bst_time` repro: (a) what is closed, (b) the blocker named precisely, (c) the cost to
   close, (d) what to capture next time (the intermediate buffers, not SRC/FTR). Compare your
   wording to `workflow_findings_2026-05-28.md:229-235`. Then state, in one sentence, why this
   is a *contribution* and not a TODO — borrowing the Chapter 1 framing of `UNDETERMINED`.

> **Checkpoint:** you can take any arithmetic-dense routine, split "I understand its shape"
> from "I can reproduce its bits," settle the first from the decompiler with line cites,
> *predict* whether the second is even achievable by auditing for in-place mutation and
> mapping your captured data to the buffer versions each stage reads, diagnose a reproduction
> plateau from the *pattern* of its failures, and write the residual as a bounded `DEFERRED`
> with a recipe to close it — never a fabricated number. Next: the flip side of this wall —
> closing the *meaning* of an output you cannot compute, by validating it against a trace the
> device records for free.
