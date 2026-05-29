# RE 401 · Chapter 8 — In-Place Mutation Across Stages: the Idiom That Defeats Reproduction

> **Objective.** After this chapter you can track a *single logical buffer* as it is
> rewritten **in place** across several algorithm stages — feature-scale, then
> de-rotate, then min-filter, then trim-mean — and never make the rookie mistake of
> assuming that `pres_data` (or `local_1f8`) means the same thing at line 6162 that it
> meant at line 800. You will learn to read such code by **staging**: name each
> transform, fix its order, and treat the storage as a moving target. And you will learn
> the hard limit this idiom imposes: when the *intermediate states are never logged*, you
> can recover the algorithm **spec** but you **cannot** reproduce the exact numbers from
> captured input/output — and you will learn to write that limit down honestly, because
> saying so is part of the deliverable.

---

## 1. Concept

In Chapter 1 you established a coordinate frame for a 32k-line giant; in the chapters
between, you navigated the body by landmarks. There is a trap waiting in that body that
no amount of orientation defends against on its own, and it is the subject of this
chapter.

Real numerical code is *thrifty with storage*. An algorithm that runs four passes over a
sample array does not usually allocate four arrays — it allocates one and **rewrites it
in place** at each stage. After pass 1 the buffer holds *feature-scaled* samples; after
pass 2 it holds *de-rotated* samples; after pass 3, *min-filtered* values; after pass 4,
a *trimmed-mean baseline*. The **same storage** — same variable name in the decompile,
same `self.pres_data[ch]` at the Python level — holds **different logical quantities at
different points in the function's lifetime.**

The transferable principle: **a variable's name is constant but its meaning is not.**
This is the single most dangerous property of large numerical functions, because every
other reading instinct you have is built on the assumption that a name denotes one thing.
At 56 lines that assumption is safe. At 10,000 lines it is false, and believing it
produces confident, wrong reconstructions. State the principle this chapter is built on
bluntly:

> "A value named `local_1f8` at line 4000 is not the same logical quantity it was at line
> 800. This is exactly what defeated a *numeric* reproduction of `get_bst_time` … the
> multi-stage in-place rewriting of the sample buffer is faithful only if you replay every
> stage in order."
>
> (The `get_bst_time` numeric-reproduction limit this paraphrases is recorded in the repo
> at `scratch/transcriptions/workflow_findings_2026-05-28.md:229-235`.)

The defensive technique is **staging**:

1. **Find every write-back to the buffer.** Each in-place replacement is a *stage
   boundary* — before it the buffer means one thing, after it another.
2. **Name each stage by its transform**, in order, never by the storage it lives in.
3. **Track values, not slots.** When you reason about "the buffer at line N," anchor N to
   *which stage it is past*, exactly as Chapter 1 taught you to anchor a line number to a
   region.

And there is a second-order consequence that this chapter makes its centerpiece: if a
stage reads an **intermediate** state of the buffer that is *never logged* by the
firmware, then no amount of captured input/output lets you reproduce that stage's exact
arithmetic — because you don't *have* the number it read. The spec is recoverable (you
can see every operation); the bytes are not (you can't see the operand). Recognizing
that gap, and stating it precisely, is the deliverable-grade skill.

---

## 2. The target — `get_bst_time` and the buffer that is `self.pres_data`

Our target this chapter is `FUN_0010d360`, the Cython impl of the K2 Plus load-cell
**trigger-point extractor** `get_bst_time` — the routine that takes a probe's raw
force waveform and computes *when* the nozzle actually touched the bed. Measure it first,
the way Chapter 1 taught:

```text
$ wc -l evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c
  10144 .../FUN_0010d360@0010d360.c
```

**10,144 lines.** Its header and entry confirm it is one of the module's giants, with
the same Cython skeleton you learned to recognize:

```c
/* FUN_0010d360 @ 0010d360 */

int FUN_0010d360(undefined4 param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:1-12`

The **one logical buffer** this whole chapter is about is the Python attribute
`self.pres_data[ch]` — the per-channel list of pressure samples. In the decompile it is
reached over and over by the *same* recovered name, `DAT_0015e198/*=pres_data*/`, off
`param_1` (which is `self`). The deliverable's one-line summary of the pipeline names the
four stages and their order:

> "min-max feature scaling → atan **de-rotation** … → sliding-window **min-filter**
> (`pd[i]=min(pd[i:i+cal_fter[0]])`) → **trimmed-mean baseline**
> (`sum(sorted(pd)[n//3:2n//3])/len`) → **argmin** to pick the contact index/time."
>
> Source: `deliverables/prtouch_v3.md:654-658`

That is the staging map. The rest of this chapter walks the **de-rotation** stage
verbatim — the one whose in-place write-back (§5) is the stage boundary that breaks
numeric reproduction — and then states the limit (§7) the way a deliverable must.

---

## 3. Worked example — the de-rotation stage, read verbatim

De-rotation is the second stage. Conceptually it computes a rotation angle from the
waveform's overall slope and rotates every sample by `−θ` so that the (sloped) baseline
becomes flat and the contact dip becomes a clean minimum. The transcribed spec from the
adversarial-verification pass states it compactly:

```
dy = pres_data[ch][-1] - pres_data[ch][0]            # raw endpoints (L5577)
theta = atan( dy / DEN ) * K                         # K=1.2 (PINNED); DEN=DAT_0015db14 (divide via FUN_000abbb0)
for i, p in enumerate(pres_data[ch]):                # L5886 loop, N = len
    rot[i] = (i/N)*sin(-theta) + p*cos(-theta)       # NO round(); f=FUN_0002a26c is subtract-0 = identity
pres_data[ch] = rot                                  # in-place replace (L6162)
best_indx = rot.index( min(rot) )                    # ARGMIN (DAT_0015cc1c=min), L6208/6253/6269
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:215-220`

Now the *real code* behind that spec. Here is the head of the de-rotation stage exactly
as Ghidra renders it (with the RE 301 name and thunk annotations applied). I show a
generous span — about 100 lines, lead-in through the `atan` call — so you can see the
Cython error-handling lattice these stages are embedded in and orient inside it. The
landmarks are the **named math attribute fetches** and the **arithmetic calls**; the
deeply-nested `if (… == 0x0) { local_b4 = 0x….; }` blocks are Cython's
exception-propagation scaffolding (each sets a source-line code into `local_b4` and bails)
— skip them the way you skip a `Py_XDECREF` wall.

```c
      else {
        puVar15 = (undefined *)FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015edd0,&DAT_0015edd8);
      }
      if (puVar15 == (undefined *)0x0) {
        local_b4 = 0x2a3c;
        local_b0 = 0xc4;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
      }
      else {
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar15,DAT_0015eddc/*=atan*/);
        if (local_3c == (undefined *)0x0) {
          local_b4 = 0x2a3e;
          local_b0 = 0xc4;
          /* … 4 null-outs … */
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar15);
          puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
          /* … fetch self.pres_data, index it … */
            puVar8 = (undefined *)FUN_0002e468(puVar15,local_94);
            /* … puVar8 = pres_data[ch]  (local_94 = ch) … */
              puVar15 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,0xffffffff,1);
              /* … puVar15 = pres_data[ch][-1]  (index 0xffffffff = -1) … */
                  local_38 = (undefined *)FUN_0002e468(puVar8,local_94);
                    puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_38,0);
                    /* … puVar8 = pres_data[ch][0]  (index 0) … */
                      FUN_00026bb0/*=Py_DECREF*/(local_38);
                      local_38 = (undefined *)0x0;
                      local_38 = (undefined *)PyNumber_Subtract(puVar15,puVar8);
                      /* … local_38 = pres_data[ch][-1] - pres_data[ch][0]  = dy  (raw endpoints) … */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5494-5577`
> (the inner `if (… == 0x0) { local_b4 = …; … }` error bodies are elided to the first line
> each and replaced with a `/* … */` gloss; the verbatim block runs L5494–L5577 with every
> error arm expanded — they are all the same null-out-and-set-line-code shape).

Read the landmarks in order and the spec line falls out:

1. **`__Pyx_GetAttrStr(puVar15, DAT_0015eddc/*=atan*/)` (L5506)** — fetch `math.atan`.
   `puVar15` came from `FUN_000283f4(DAT_0015daa4/*=math*/, …)` two lines up, the module's
   cached-global accessor for `math`. So `local_3c` is the bound `atan` function. **This is
   the start of the de-rotation stage** — the first time the function reaches for
   trigonometry.
2. **`__Pyx_GetAttrStr(param_1, DAT_0015e198/*=pres_data*/)` (L5517)** — fetch
   `self.pres_data`. Note `param_1` is `self`. This is the buffer, by name.
3. **`__Pyx_GetItemInt(puVar8, 0xffffffff, 1)` (L5537)** — `pres_data[ch][-1]`
   (`0xffffffff` = index `-1`); and a few lines down `__Pyx_GetItemInt(local_38, 0)` (L5566)
   is `pres_data[ch][0]`. The **last and first samples**.
4. **`PyNumber_Subtract(puVar15, puVar8)` (L5577)** — `dy = pres_data[ch][-1] -
   pres_data[ch][0]`. **The raw-endpoint slope.** This matches the spec's L5577 cite
   exactly.

That is the *numerator* of the rotation angle, and a critical detail for §7: it is read
from the buffer **as it stands right now** — whatever stage the buffer is in at this
moment. Hold that thought.

---

## 4. Worked example — the angle, the ×K, and the rotation kernel

Continue down. The next landmarks compute the angle and rotate. From the same file:

The **divide by `DEN`** — `dy / DEN`:

```c
                        iVar6 = FUN_000abbb0(0,local_38,DAT_0015db14);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5588`

`FUN_000abbb0` is the module's division helper (it returns the quotient object `iVar6`);
`local_38` is the `dy` we just computed, and `DAT_0015db14` is the denominator constant
`DEN`. So `iVar6 = dy / DEN`. This quotient is then passed to the `atan` we fetched at
L5506 (via `__Pyx_PyObject_Call*` a few lines below), giving `atan(dy/DEN)`.

The **×K** step — `atan(dy/DEN) * K`:

```c
                            local_3c = (undefined *)PyNumber_Multiply(puVar4,DAT_0015db1c);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5633`

`puVar4` holds `atan(dy/DEN)` (the result of the call); `DAT_0015db1c` is the gain
constant `K`. So `local_3c = theta = atan(dy/DEN) * K`. **This is the landmark that the
verifier had to pin a value to**, and the pinning is a model of honest framing — keep its
qualifiers intact:

> "K is **1.2** (file-scan {−0.6,1.2}; +1.2 fits, −0.6 ruled out)."
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:224`

The first-pass transcription note records the *raw evidence* before the pin, and you must
preserve that this is a **pinned** value, not an asserted one:

> "×K L5633; K = DAT_0015db1c, exact value unresolved — low word 0x33333333"
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:70`

In other words: Ghidra showed the IEEE-754 double `DAT_0015db1c` with low word
`0x33333333`, which is consistent with either `−0.6` or `1.2`; a scan of the file's
float constants found those two candidates; and the sign was resolved (`−0.6` ruled out)
to **pin** `K = 1.2`. Write it `K = 1.2 (PINNED; −0.6 ruled out)`, never `K = 1.2`
bare — the qualifier is the difference between a derived constant and a guess.

The **rotation kernel** — `sin(−θ)` and `cos(−θ)`:

```c
                                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015edec/*=sin*/);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5672`

```c
                                        local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015edfc/*=cos*/);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5751`

These two `__Pyx_GetAttrStr(math, "sin")` / `…"cos"` fetches are the rotation kernel. In
between each fetch and its use is a `PyNumber_Negative(puVar2)` (L5683 for the sin path,
L5763 for the cos path) — that is the `−θ` (the argument is `puVar2`, a saved copy of
`theta`). The per-sample combination `rot[i] = (i/N)*sin(−θ) + p*cos(−θ)` is assembled in
the loop that follows (the spec's L5886 loop).

> **A verification landmark, not just a code landmark.** The sin/cos **assignment** here —
> which term multiplies `sin(−θ)` and which multiplies `cos(−θ)` — was one of the six
> errors the adversarial verifier caught and **corrected** in the first-pass extraction.
> The deliverable flags it: the de-rotation formula is recorded as
> "`val = round(mean,0)*sin(-θ) + round(p,0)*cos(-θ)`, **sin/cos verifier-corrected**"
> (`deliverables/prtouch_v3.md:655`). The "don't trust your own summary" principle —
> Chapter 1's pitfall list, and the adversarial-verification discipline of RE Masters
> Ch. 3 — is concrete here:
> a one-character swap of which factor gets `sin` versus `cos` survives a casual read and
> is only caught by a second pass reading the indexing/operand order. The spec's other
> first-pass corrections were recorded the same way: it is **argmin** not argmax, there is
> **no `round()`** (the helper `FUN_0002a26c` is a subtract-0 identity), and the "mean"
> term is the **normalized index `i/N`** (`workflow_findings_2026-05-28.md:222-224`).

---

## 5. The stage boundary — the in-place replace at L6162

Here is the line this whole chapter pivots on. After the rotation loop builds a fresh
list `puVar8` (created by `PyList_New(0)` back at L5812 and filled in the L5886 loop), the
function writes it **back over `self.pres_data[ch]`**:

```c
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_3c == (undefined *)0x0) {
    /* … error arm: set local_b4 = 0x2b0c and bail … */
    goto LAB_0010f534;
  }
  iVar6 = PyObject_SetItem(local_3c,local_94,puVar8);
  if (iVar6 < 0) {
    /* … error arm: set local_b4 = 0x2b0e and bail … */
    goto LAB_0010f534;
  }
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:6149-6174`
> (the two `if (…) { … }` error arms are glossed to one line each; verbatim they are
> L6150–L6161 and L6163–L6174, the standard null-out-and-set-line-code shape from §3).

Decode it with the recovered names: `local_3c` = `self.pres_data` (fetched again at
L6149, the same `DAT_0015e198/*=pres_data*/`); `local_94` = `ch`; `puVar8` = the rotated
list. So **L6162 is `self.pres_data[ch] = rot`** — `PyObject_SetItem(pres_data, ch, rot)`.
This matches the spec's `# in-place replace (L6162)` cite exactly
(`workflow_findings_2026-05-28.md:219`).

**This is a stage boundary.** Before L6162, `self.pres_data[ch]` held the *feature-scaled*
samples (the output of stage 1, which stage 2's `atan`/`sin`/`cos` consumed). After L6162,
the *same attribute, same name* holds the *de-rotated* samples. If you grep the function
for `DAT_0015e198/*=pres_data*/` you will find it fetched many times — at L5517, L5547,
L6149, L6178, L6224, and more — and **it does not mean the same thing at each fetch.** The
fetch at L5517 reads pre-rotation data; the fetch at L6178 (just after the write) reads
post-rotation data. Treating "`pres_data`" as one quantity across those lines is exactly
the mistake §1 warned about.

The **argmin pick** that follows confirms the buffer is now in its post-rotation meaning.
The fetches at L6178/L6224 pull `self.pres_data[ch]` (now rotated), `min()` is applied,
and `.index()` finds the contact index:

```c
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015ee00/*=index*/);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:6208`

```c
  local_38 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,puVar7);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:6253`

`DAT_0015cc1c` is the recovered builtin `min`; `puVar7` is the (post-rotation) list;
`DAT_0015ee00/*=index*/` is the list's `.index` method. Together, L6253 + L6208 read as
`best_indx = rot.index(min(rot))` — **argmin**, exactly the spec's
`L6208/6253/6269` cite. (The min-filter and trimmed-mean stages of the deliverable's
pipeline run on `pres_data` further along, each with its own in-place write-back; the same
"same name, new meaning" rule applies at every one.)

---

## 6. Diagram — one buffer, four meanings, and the unlogged operand

```{mermaid}
flowchart TB
    subgraph LIFE["self.pres_data[ch] — ONE storage, FOUR logical meanings over get_bst_time's lifetime"]
        direction TB
        RAW["RAW samples<br/><i>(as ingested)</i>"]
        S1["STAGE 1 — min-max feature scale<br/><i>pres_data now = scaled samples</i><br/>(deliverable prtouch_v3.md:654)"]
        DY["dy = pres_data[ch][-1] - pres_data[ch][0]  (L5577)<br/>theta = atan(dy / DEN) * K   (DEN=DAT_0015db14 @ L5588; ×K @ L5633)<br/><b>K = 1.2 (PINNED; -0.6 ruled out)</b>"]
        S2["STAGE 2 — atan de-rotation<br/>rot[i] = (i/N)*sin(-theta) + p*cos(-theta)<br/>sin @ L5672, cos @ L5751 (sin/cos VERIFIER-CORRECTED)"]
        WB["IN-PLACE REPLACE — PyObject_SetItem(pres_data, ch, rot)  (L6162)<br/><b>STAGE BOUNDARY: same name, new meaning</b>"]
        S2B["pres_data now = de-rotated samples"]
        PICK["argmin pick — best_indx = rot.index(min(rot))<br/>min=DAT_0015cc1c @ L6253, .index @ L6208"]
        S3["STAGE 3 — sliding-window min-filter (pd[i]=min(pd[i:i+cal_fter[0]]))"]
        S4["STAGE 4 — trimmed-mean baseline (sum(sorted(pd)[n//3:2n//3])/len)"]
        RAW --> S1 --> DY --> S2 --> WB --> S2B --> PICK
        S2B -.-> S3 -.-> S4
    end

    CALLOUT["WHY NUMERIC REPRO IS DEFERRED:<br/>the de-rotation (L5577 endpoints) reads the buffer in its<br/>STAGE-1 (feature-scaled) state — an UNLOGGED intermediate.<br/>The firmware logs SRC (raw) and FTR (final) waveforms, NOT this.<br/>So the recovered formula has no operand to consume:<br/>feeding logged SRC/FTR reproduces ~2/380 probes."]
    DY -.-> CALLOUT
```

The diagram's point: the four stages share one storage, and the **operand** that stage 2
reads at L5577 is the buffer in its *stage-1* state — a number the firmware never writes
to any log. That single fact is the bridge from "we read the code" to "we cannot
reproduce the numbers," which is §7.

---

## 7. The limit — spec recovered, bytes not, and how to say so

You have now read the de-rotation stage line by line. You know every operation: subtract
endpoints, divide by `DEN`, `atan`, multiply by `K = 1.2`, rotate with `sin(−θ)`/`cos(−θ)`,
write back, argmin. The **spec is closed.** The verifier even validated the *output chain*
on the live printer: `bst_zoft = bst_pose − tri_pose`, `z_compensation = bst_zoft` (100% of
probes), `tri_time = 0` (204/204) — see `workflow_findings_2026-05-28.md:226-228`.

And yet you **cannot reproduce the exact `best_indx` numbers** from the printer's captured
data. Here is the transcribed statement of why, verbatim — this paragraph is the model for
what such a caveat looks like in a real deliverable:

> "**Byte-exact numeric reproduction DEFERRED (not achievable from captured data):**
> feeding the formula the logged SRC/FTR waveforms gives ~2/380, because `get_bst_time`
> does multi-stage **in-place mutation of pres_data** across its 10K lines — the rotation
> reads an unlogged intermediate state, not the SRC/FTR snapshots. Full numeric closure
> would require transcribing the entire 10,144-line pres_data pipeline; deemed not worth it
> (the mainline port triggers on the MCU via trigger_analog, doesn't use get_bst_time).
> Status: algorithm SPEC complete + corrected; output chain validated; numeric repro
> deferred."
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:229-235`

Read what that paragraph *does*, because you will write paragraphs like it:

- **It names the cause precisely** — not "it's complicated," but "in-place mutation of
  `pres_data`; the rotation reads an *unlogged intermediate state*." The firmware logs two
  snapshots, `SRC` (the raw input waveform) and `FTR` (a filtered/final waveform) — the
  evidence-key entries for them are in the deliverable — but it logs *neither* the
  feature-scaled stage-1 buffer that L5577 actually reads. The operand is simply not in the
  capture.
- **It quantifies the failure** — "~2/380 probes." When you feed the recovered formula the
  data you *do* have (SRC/FTR), it matches only about 2 of 380 probes. That number is itself
  evidence: a formula that matched *nothing* might be wrong; one that matches ~2/380 is
  *right but mis-fed* — it occasionally coincides when a probe's stage-1 buffer happened to
  be close to a logged snapshot. The near-total miss is the signature of a correct spec
  starved of its true intermediate operand, not of a wrong spec.
- **It separates what is closed from what is deferred** — "SPEC complete + corrected;
  output chain validated; numeric repro deferred." Three distinct claims at three distinct
  confidence levels. This is the taxonomy of honesty: don't let "we couldn't reproduce the
  bytes" contaminate "we fully recovered the algorithm," and don't let "we recovered the
  algorithm" inflate into "we reproduced the bytes."
- **It justifies the decision not to close it** — full numeric closure needs the entire
  10,144-line pipeline transcribed, and the mainline port doesn't even use `get_bst_time`
  (it triggers on the MCU via `trigger_analog`), so the cost isn't worth the value. A
  deferral is defensible when you say *what it would take* and *why it isn't worth it*.

This is the chapter's deepest lesson. The in-place-mutation idiom is not just a *reading*
hazard (§1–§5) — it is an *epistemic* one. It quietly determines **what is knowable from a
given dataset.** If a stage's operand is an intermediate that no log captures, then I/O
replay is mathematically incapable of reproducing that stage, no matter how perfectly you
read the code. The mature move is to recognize that boundary *before* you waste a week
chasing a reproduction that the data cannot support, and to write the boundary down as a
first-class result.

---

## 8. Recreate-anywhere recipe

The target (Cython/CPython, a `self.pres_data` list) is incidental; the move is universal.
To track an in-place-mutated buffer and decide honestly whether numeric reproduction is
possible:

1. **Identify the one logical buffer.** Find the storage the algorithm rewrites repeatedly
   — a Python attribute (`self.pres_data`), a C array, a register, a file region. In a
   decompile, it is the operand that appears on the *left* of many write-backs.
2. **Find every write-back.** Each in-place store (`PyObject_SetItem`, `arr[i] = …`,
   `memcpy(buf, …)`) is a **stage boundary**. Grep the recovered name; list the stores in
   source order. (Here: `PyObject_SetItem(pres_data, ch, rot)` at L6162 is the boundary
   between feature-scaled and de-rotated.)
3. **Name each stage by its transform, in order** — never by the storage. Produce the
   staging map (§2: feature-scale → de-rotate → min-filter → trim-mean → argmin).
4. **For every *read* of the buffer, label which stage it is past.** A read before the
   first write-back sees stage-0 data; a read after the Nth write-back sees stage-N data.
   This is how you avoid "but it was the mesh earlier!" — track the *value's* stage, not the
   *slot's* name (Chapter 1, pitfall 3).
5. **Locate each stage's true operands.** For the stage you care about, write down *exactly
   which buffer-state it reads* (here: L5577 reads the feature-scaled, stage-1 buffer).
6. **Check the operands against your logs.** For each true operand, ask: *is this state
   captured anywhere?* If every operand of the stage chain is logged, byte-exact
   reproduction is possible. If any stage reads an **unlogged intermediate**, it is not —
   and you stop and write the §7 caveat.
7. **State spec, validation, and reproduction separately**, each at its own confidence (§7):
   "spec complete," "output chain validated on N samples," "numeric repro deferred — needs
   X, worth it because/not because Y."

What changes off-target: **languages without a refcount lattice** make the stage boundaries
*easier* to see (a Rust `vec` reassignment, a NumPy `arr[:] = …`, a C `memmove` are plain) —
the Cython error-handling scaffolding (§3) is the noisiest version of this. **A pure-SSA
IR** (LLVM, some decompilers) *renames* each stage's buffer to a fresh value, which can
*help* (the names differ) or *mislead* (you may not realize they alias the same storage) —
follow the store/load addresses, not the names. **Logged intermediates change the verdict:**
if the firmware happened to dump the stage-1 buffer, numeric reproduction flips from
"deferred" to "achievable," with no change to the code — proof that the limit is about the
*data*, not the *reading*.

---

## 9. Pitfalls

- **Assuming a buffer's meaning is constant across the function.** The whole chapter.
  Symptom: you write "`pres_data` is the rotated samples" and apply it to a line *before*
  L6162, where it's still feature-scaled. Fix: anchor every read to the last write-back that
  precedes it; build the staging map first.

- **Reading the spec as reproducible because it's complete.** A complete, correct spec does
  *not* imply you can reproduce the numbers — if a stage reads an unlogged intermediate, you
  can't (§7). Symptom: you promise byte-exact reproduction in the deliverable, then burn a
  week getting ~2/380. Fix: do the operand-vs-logs check (recipe step 6) *before*
  committing to a reproduction.

- **Stating `K = 1.2` (or any pinned constant) as if read directly.** `DAT_0015db1c` showed
  only IEEE low word `0x33333333`, consistent with `−0.6` *or* `1.2`; `1.2` was **pinned**
  by a file-scan with `−0.6` ruled out (`workflow_findings_2026-05-28.md:70`,
  `workflow_findings_2026-05-28.md:224`). Symptom: a reader trusts `1.2` as ground truth and
  builds on it without the qualifier. Fix: carry the framing — `K = 1.2 (PINNED; −0.6 ruled
  out)` — every time.

- **Trusting your first-pass term assignment in the rotation.** Which factor gets `sin(−θ)`
  vs `cos(−θ)` was a first-pass error the verifier corrected (`prtouch_v3.md:655`). Symptom:
  a plausible-looking rotation that's transposed. Fix: a second reader (or a second pass)
  reads the operand order at L5672/L5751 against the loop body, exactly as the
  "don't trust your own summary" / adversarial-verification discipline (RE Masters Ch. 3)
  prescribes.

- **Mistaking the Cython error lattice for algorithm.** The nested `if (… == 0x0) { local_b4
  = 0x2a3c; … }` blocks (§3) are exception propagation, not computation — `local_b4` is a
  source-line code, not a value. Symptom: you try to give `local_b4 = 0x2a3c` a numerical
  meaning. Fix: recognize the null-out-and-set-line-code shape and skip it, like a
  `Py_XDECREF` wall.

---

## 10. Exercise

You have `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c`,
the spec in `scratch/transcriptions/workflow_findings_2026-05-28.md:211-235`, and the
pipeline summary in `deliverables/prtouch_v3.md:652-660`.

1. **Trace `pres_data` through `get_bst_time` and list the stages in order, one line cite
   each.** Produce a staging table: (raw) → feature-scale → de-rotation → in-place replace →
   argmin (and note the later min-filter / trim-mean stages). Your cites should land on,
   at minimum: the `dy` subtraction (**L5577**), the divide-by-`DEN` (**L5588**), the ×K
   (**L5633**), the `sin`/`cos` fetches (**L5672 / L5751**), the in-place
   `PyObject_SetItem` (**L6162**), and the `min`/`index` argmin (**L6253 / L6208**).
   *Checkable result:* your table's order and cites match the spec block at
   `workflow_findings_2026-05-28.md:215-220`.

2. **Explain, in two sentences, why feeding the logged SRC/FTR waveforms into the recovered
   formula reproduces only ~2/380 probes.** (Expected: because the de-rotation reads the
   buffer in its *feature-scaled, stage-1* state — an in-place intermediate the firmware
   never logs — so the formula is fed the wrong operand; SRC is the raw input and FTR the
   final waveform, neither being the stage-1 buffer L5577 actually reads.)

3. **Write the exact "numeric repro DEFERRED" caveat you would put in a deliverable.** Name
   the cause (in-place mutation; unlogged intermediate), quantify the miss (~2/380), separate
   spec/validation/reproduction into three confidence levels, and justify the deferral
   (cost = transcribe the 10,144-line pipeline; value = low, since the port uses MCU
   `trigger_analog` not `get_bst_time`). Compare yours against
   `workflow_findings_2026-05-28.md:229-235`.

4. **Preserve the `K = 1.2` framing.** In your write-up, state `K` exactly as **PINNED**
   (file-scan `{−0.6, 1.2}`, `−0.6` ruled out), not asserted. Then explain in one sentence
   what evidence would *upgrade* the pin to a direct read (answer: recovering the full 8
   bytes of the `DAT_0015db1c` double, e.g. by reading both words at its `.rodata` address,
   would distinguish `1.2` from `−0.6` outright).

5. **Generalize.** Take any numerical routine on your own machine that does multiple passes
   over an array in place (write one at `-O2` and decompile it, or pick a NumPy-heavy
   function). Build its staging map (recipe steps 1–4), then do the operand-vs-logs check
   (step 6) for a hypothetical log that captures only the input and final output. Argue
   whether byte-exact reproduction is possible, and if not, write the §7-style caveat.

> **Checkpoint:** you can now track one storage location through several in-place
> transforms, refuse to let a variable's name fool you about its meaning, and — the harder
> skill — decide and *state* when a spec is recoverable but the numbers are not, because the
> operand a stage reads was never logged. Next: following indirection (method tables /
> computed calls) from a wrapper to the hidden implementation body the call really lands on.
