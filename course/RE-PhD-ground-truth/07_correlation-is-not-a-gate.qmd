# RE PhD · Chapter 7 — Correlation Is Not a Gate: The Toggle Is the Experiment

> **Objective.** After this chapter you can refuse to promote a *co-occurrence* into a
> *causal gate*; you can design the **decisive single-variable toggle** that holds every
> other candidate driver fixed while flipping exactly the one you suspect; and you can
> accept — without flinching — that the experiment may **overturn an inference that
> survived both the decompiler and a careful re-reading of it.** You'll watch the project's
> sharpest near-miss: a print that restricted the mesh to the model region with *two*
> candidate drivers on at once (`high_low_temp_leveling:True` **and**
> `regional_prtouch_switch` default-True), an inference the decomp itself appeared to
> support, and a one-line toggle (Run F) that reversed the conclusion to *byte-identical*.

---

## 1. Concept — the gap between "X happened while F was on" and "F causes X"

By this point in the volume you have the authority ladder (Ch. 1), the experiment-design
ritual (Ch. 2), and refutation-by-absence (Ch. 4). This chapter isolates the single
sharpest trap inside all of them, the one that bites *hardest* precisely because every
earlier check passed.

State it plainly. Observing feature **X** occur while flag **F** is set to True is a
**correlation**. It tells you the two were present together in one run. It does *not* tell
you that F *caused* X, for one reason that no amount of staring will fix: **in that run, F
was not the only thing that was True.** If a *second* candidate driver, G, was also True —
and especially if G's default is True so it is quietly on unless you went out of your way
to turn it off — then either F, or G, or the *conjunction* `F AND G`, could be the actual
cause. The single observation is consistent with all three. It discriminates among none.

The experiment that *does* discriminate is the **single-variable toggle**: flip F to
False, hold **G fixed at True**, hold everything else fixed, re-run the identical stimulus,
and diff the observable. If X *disappears*, F was a gate (or part of one). If X *persists*
— byte-for-byte — then F is **not** the gate: whatever still produces X with F off must be
something you did *not* toggle, i.e. G (or something else you held fixed). The toggle does
not "support" or "strengthen" the causal claim; it is the only operation that can *settle
the direction of causation at all.* Everything below the toggle is correlation wearing a
lab coat.

Here is the part that makes this a PhD-level lesson rather than a freshman one. The trap is
not that the inference was lazy. **The inference can be excellent** — it can be built from
the decompiled branch structure, cross-checked against the shipped config, and re-read
carefully a second time — and *still be wrong*, because every one of those sources is
*structurally mute on causation under a confound* (Ch. 1: the decomp is supreme on "a
branch exists," mute on "which branch fires and why"). A confounded observation does not
become un-confounded by being examined harder. **The only cure for a confound is to remove
it, and you remove it by toggling one variable.** That is the whole chapter.

---

## 2. The confounded observation — two drivers on at once

The setup is a real print, and it is a *good* observation — that is what makes it
dangerous. A small off-center model was printed; Creality's firmware restricted the bed
mesh to the model's footprint and logged the region it chose. Chapter 1 and the bench
findings record the marker line verbatim. Here it is from the **True** print capture
(Run E), read straight from the live log:

Source: `scratch/_logs/klippy_tail_E.txt:131912-131913`

```text
[INFO] 2026-05-28 20:16:45,930 [root] [gcode:<lambda>:186] [GCODE_FILE] [MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
[INFO] 2026-05-28 20:16:45,932 [root] [gcode:respond_info:453] [GCODE_FILE][MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
```

The model's bounding box `[222.88, 135.03, 240.38, 152.53]` was snapped to grid indices
`[START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4]` and only that sub-grid was probed
(`RE_CNT=4`, `PB_CNT=3`). **Regional restriction, observed.** This is X — the effect we
want a cause for.

Now read the run's *inputs* and notice the problem. The findings doc states the confound in
its own words (`scratch/transcriptions/workflow_findings_2026-05-28.md:443-446`):

```text
**GATE ROLE NOT YET VALIDATED:** this print had high_low=True AND
`regional_prtouch_switch` default-True, so the observed regional restriction does NOT
isolate high_low as the cause — `regional_prtouch_switch` (or the AND of both) could be
the actual driver. The gate claim remains INFERRED (decomp only).
```

Two candidate drivers were True in the same run:

- **F = `high_low_temp_leveling`** — set `True` on the shipped K2 Plus profile.
- **G = `regional_prtouch_switch`** — *commented out* in the profile, so it takes its
  **default, which is True** (the config comment reads "默认True开启", *default True
  enabled*; see Ch. 1 §4, `printer.cfg:348`).

So the run that produced `[5,3,6,4]` had `F = True` and `G = True` simultaneously. The
effect X (regional restriction) is correlated with F — and *equally* correlated with G,
and with `F AND G`. A single run with two switches up cannot say which switch did the
work. This is the confounded observation in its purest form: **not a sloppy measurement, a
clean measurement of an ambiguous configuration.**

---

## 3. The seductive part — the decompiler appeared to back the inference

What turns a confound into a *trap* is when a second source seems to break the tie. Here it
did, and convincingly. The decompiled `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) reads
`high_low_temp_leveling` once as a boolean (Ch. 1 §3, Ch. 4 §3: L13010 `__Pyx_GetAttrStr`,
L13048 `__Pyx_PyObject_IsTrue`) and then *branches*. On one side of that branch the code
builds an argument tuple whose slots 3 and 4 are the mesh Y-bounds `start_y`/`end_y`, and
**calls a mesh routine**. The findings doc records the read
(`scratch/transcriptions/workflow_findings_2026-05-28.md:411-416`):

```text
**BUILT THE REAL FEATURE (2026-05-28).** Decomp branch read (L13085-13260): when the
flag is **False** the code builds an args tuple with `start_y`/`end_y` at indices 3/4
and **calls a mesh routine** (`__Pyx_PyObject_Call`, DAT_0015cc04); when **True** it
skips that call → so `high_low_temp_leveling` is the **enable gate** for the region-aware
(`regional_prtouch`) path (INFERRED; the bench-inert result fits — standalone there's no
region, so both collapse to the full grid).
```

This is not a hand-wave; the branch is *right there in the decomp*. The `start_y`/`end_y`
names are recovered by Cython's argument-error helper (`FUN_00026758`, which embeds the
keyword literal), each tagged with the embedded Python source line `0x748 = 1864`:

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13090-13135`

```c
                                                          if (iVar3 == 0) {
LAB_000e29a8:
                                                            if (local_cc == (undefined4 *******)0x0)
                                                            {
                                                              pcVar20 = "";
                                                              FUN_00026758("start_y");
                                                              local_144 = 0x748;
                                                              local_104 = local_cc;
                                                              /* … ~30 lines of refcount-cleanup
                                                                 local_xx = local_cc elided (L13098–13128) … */
                                                            }
                                                            else if (local_bc ==
                                                                     (undefined4 *******)0x0) {
                                                              pcVar20 = "";
                                                              FUN_00026758("end_y");
                                                              local_144 = 0x748;
                                                              local_104 = local_bc;
```

And the call site the inference leaned on — the args tuple loaded at slots `[3]` and `[4]`
and handed to a callable (`DAT_0015cc04`) via `__Pyx_PyObject_Call` — is just below, at
L13253–13260:

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13253-13262`

```c
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/(local_cc);
                                                      uVar13 = DAT_0015cc04;
                                                      pppppppuVar2[3] = local_cc;
                                                      pppppppuVar2[4] = pppppppuVar23;
                                                      pppppppuVar23 =
                                                           (undefined4 *******)
                                                           FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar13,pppppppuVar2,0);
                                                      local_5c = pppppppuVar23;
                                                      if (pppppppuVar23 == (undefined4 *******)0x0)
                                                      {
```

Read it the way the author did, and the inference feels *earned*: the flag is read as a
boolean; on one truth-value the code assembles `start_y`/`end_y` and calls a mesh routine,
on the other it skips that call. "False → calls a `start_y`/`end_y` mesh routine; True →
skips" is a clean **enable-gate shape**. Pair it with the confounded print (regional
happened while the flag was set) and you have what *looks like* two-source agreement: the
binary shows a flag-keyed branch into mesh-bounds logic, and the live print shows
mesh-bounds logic happening while the flag was on. The author wrote it down — and hedged it
correctly as `INFERRED`, but wrote it down: **"`high_low_temp_leveling` is the enable
gate."**

Here is the precise reason this is the chapter's trap and not just Chapter 4 again.
Chapter 4 refuted a story the binary had *no* trace of (zero `set_temp`, zero second
mesh-pass). This inference is the *opposite*: the binary has a trace that is **completely
real**. The branch exists. It touches exactly the right variables (`start_y`/`end_y` — mesh
region bounds). It calls a routine. Nothing about reading the decomp harder will dislodge
it, because **the decomp is not wrong about the branch — it is mute on whether that branch
is what drove the *observed* regional restriction**, given that a *sibling* flag (`G`) was
also on and could drive the same observable. A real branch + a confounded observation is a
far more convincing illusion than a fabricated story, and it survived a re-read for exactly
that reason.

---

## 4. The decisive toggle — flip F, hold G, re-run, diff

The confound has one and only one cure: vary F *alone*. The findings doc names the
experiment before it is run, and it names the held-fixed variable explicitly
(`scratch/transcriptions/workflow_findings_2026-05-28.md:446-449`):

```text
**Decisive test
(pending):** run a print with `high_low_temp_leveling:False` (switch left default-True);
if the mesh STILL restricts to the model → high_low is NOT the regional gate; if it
reverts to a full-bed mesh → it IS.
```

That is a *pre-registered prediction* (Ch. 2 §6) for a *single-variable toggle*. Read its
structure against §1:

- **Independent variable:** `high_low_temp_leveling`, True → **False**. One key.
- **Held fixed (the candidate driver G):** `regional_prtouch_switch` left at its default
  (True). This is the load-bearing control. The whole point is to flip F *while G stays
  exactly where it was in the confounded run.* If you "also turned off the regional switch
  to be safe," you would have changed two variables and learned nothing — the exact mistake
  Ch. 2 warns against.
- **Held fixed (everything else):** the *same model*, re-sliced identically, same printer,
  same probe routine.
- **Dependent variable:** the region marker `[START_X, START_Y, END_X, END_Y]` in the log —
  a machine-readable line you can diff against the True run.
- **The two pre-registered outcomes, written before running:** mesh *still* restricts →
  high_low is **NOT** the gate; mesh reverts to full-bed → high_low **IS** the gate.

The manipulation check (Ch. 2 §5) is in the protocol too: the flag was flipped, verified at
its config line, and Klipper restarted before the run. The findings doc records it
(`scratch/transcriptions/workflow_findings_2026-05-28.md:451-455`):

```text
**GATE TEST DONE — DISPROVEN (Run F, 2026-05-28, read-only).** Flipped
`high_low_temp_leveling:False` (verified at line 351), `regional_prtouch_switch` left
default-True, FIRMWARE_RESTART, printed the same model. The mesh **still
regional-restricted identically** — log: `[MINX..MAXY]=[222.88,135.03,240.38,152.53],
[START_X, START_Y, END_X, END_Y]=[5,3,6,4], RE_CNT=4` (byte-identical to the True run).
```

"Verified at line 351" is the manipulation check (the live config really read False; the
protocol's "line 351" is the edit point — the `high_low_temp_leveling` key itself is at
`printer.cfg:350`, the form Ch. 1/Ch. 5 cite, one comment/blank line above);
"`regional_prtouch_switch` left default-True" is the held variable (G unchanged);
"FIRMWARE_RESTART" forced the new value into the running process; "printed the same model"
holds the stimulus fixed. One variable moved. Now read the result.

---

## 5. The result — byte-identical, and the inference reverses

Here is the dependent variable straight from the **False** run, captured to its own file so
the comparison is a literal `diff`:

Source: `scratch/_logs/highlow_runF_false_print.txt:16-17`

```text
[INFO] 2026-05-28 20:35:41,435 [root] [gcode:<lambda>:186] [GCODE_FILE] [MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
[INFO] 2026-05-28 20:35:41,437 [root] [gcode:respond_info:453] [GCODE_FILE][MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
```

Lay it beside the True run from §2 (`klippy_tail_E.txt:131912`) and the only thing that
changed is the **timestamp**:

```text
TRUE  (Run E, 20:16:45):  [MINX..MAXY]=[222.88, 135.03, 240.38, 152.53]  [START..END]=[5, 3, 6, 4]  RE_CNT=4  PB_CNT=3
FALSE (Run F, 20:35:41):  [MINX..MAXY]=[222.88, 135.03, 240.38, 152.53]  [START..END]=[5, 3, 6, 4]  RE_CNT=4  PB_CNT=3
                                       └──────── identical box ────────┘  └─ identical grid ─┘  └ identical ┘
```

The mesh restricted to the model region **with the flag off**, to the same grid indices,
the same probe counts, the same model box. This is **Outcome 1 of the pre-registration:
mesh STILL restricts → high_low is NOT the gate.** The findings doc draws it
(`scratch/transcriptions/workflow_findings_2026-05-28.md:456-460`):

```text
Capture `scratch/_logs/highlow_runF_false_print.txt`. CONCLUSION: **`high_low_temp_leveling`
does NOT gate regional meshing** — `regional_prtouch_switch` (default True) is the driver.
Combined with the standalone-inert result, high_low has **no observable effect on bed
meshing in ANY tested condition** (standalone cold/hot, or print True/False); its real
role is **UNDETERMINED** (its decomp branch affects something not visible in the mesh).
```

Trace exactly what fell. The inference was: *"high_low is the enable gate for the regional
path."* It was built from a real decompiled branch (§3) and a real print observation (§2).
It was hedged as `INFERRED`, re-read, and it held up — twice the author "tentatively called
[it] the enable gate" (Ch. 12). The single toggle did not *refine* it, did not *narrow* it,
did not add a caveat. It **reversed** it. With F off and G held on, X still happened →
**F is not the cause; G is.** The deliverable closes the loop at the right grade
(`deliverables/prtouch_v3.md:769-776`):

```text
   I inferred it was the **enable gate** for the region-aware path (decomp L13010:
   False→calls a start_y/end_y mesh routine, True→skips). **Bench-DISPROVEN (Run F,
   2026-05-28):** a print with `high_low_temp_leveling:False` (switch left default-True)
   STILL regional-restricted identically (`[5,3,6,4]`), so high_low does NOT gate
   regional — `regional_prtouch_switch` is the driver. Net across standalone (cold/hot)
   + print (True/False): high_low has **no observable effect on bed meshing**; role
   UNDETERMINED. The real region-aware feature is in `regional_bed_mesh.py` (§10.6),
   gated on `regional_prtouch_switch` only.
```

Note the discipline in the terminal verdict. Disproving F-as-gate did **not** entitle a
positive new story about what F *does*. F's branch is real (the decomp is supreme on that);
F's observable effect on the mesh is null in every tested condition (the experiment is
supreme on that); the residual — *what does that real branch affect, somewhere not visible
in the mesh* — is honestly marked **UNDETERMINED**. The toggle settled the *causal
direction of the gate* and nothing more. That is exactly the right amount of conclusion.

> **UPDATE (2026-05-29) — the residual was later RESOLVED, and it confirms this chapter.**
> A line-by-line read of the branch (full mechanism in Ch. 12 §7a) showed F
> (`high_low_temp_leveling`) is a **probe-traversal-ORDER toggle** — Y-major vs X-major
> serpentine. That is *exactly consistent with this chapter's verdict*: an order toggle is
> **not** a gate, so "F does not gate regional" stands and is reinforced. The "something
> not visible in the mesh" turned out to be probe *visit order* — invisible to a point-set
> comparison because a serpentine and its transpose probe the **same** points. The lesson
> is undamaged and sharper: by marking F `UNDETERMINED` instead of inventing a positive
> story, we left the slot open for the *correct* answer (order), which matched neither the
> two-temp story nor the gate story. A confident guess here would have been a third
> fabrication.

---

## 6. The landmark walkthrough — five signposts of a confound-killed inference

Walk the arc by its landmarks; each is a signpost you will see again on other targets.

**Landmark A — the confounded run (two switches up).** §2: a single print with
`high_low=True` **and** `regional_prtouch_switch` default-True. The tell of a confound is
*structural*, not statistical: you can name **two** inputs that were both in their
effect-producing state in the run that produced the effect. The moment you can write "F was
True **and** G was True" about the run, you do not have a cause — you have a candidate set.
The default-True of G is the subtle part: G was never *typed* into the config, so it is easy
to forget it was on at all. **A confound you didn't name is a confound you didn't control**
(Ch. 2 §4).

**Landmark B — the real branch that backs the wrong cause.** §3, L13090–13135 and
L13253–13260: a genuine, flag-keyed branch that builds `start_y`/`end_y` and calls a mesh
routine. This is the most dangerous landmark in the whole volume, because it is *true*. It
is not a fabricated story (Ch. 4); it is a correct structural reading that is simply
**mute on the confound.** The signpost: when the decomp shows F's branch touching the same
variables the effect concerns, your confidence in "F causes the effect" spikes — and that
spike is the trap, because G's branch could touch them too, and the decomp cannot tell you
which one *the observed run* went through.

**Landmark C — the held variable named in the experiment spec.** §4,
"`regional_prtouch_switch` left default-True." The decisive design choice is the *negative*
one: the variable you deliberately **did not** touch. An experiment that proves F isn't the
gate is only valid if G was held at the value it had in the confounded run — flip F, *pin G
at True*. If you had also set G False, a reverted mesh would be unattributable (was it F or
G?). The signpost: in any toggle experiment, the held-fixed candidate driver is as
load-bearing as the toggled one. Write it into the spec.

**Landmark D — byte-identical output.** §5: `[5,3,6,4]`, same box, same `RE_CNT`/`PB_CNT`,
two captures twenty minutes apart, differing only in timestamp. *Byte-identical* is the
strongest possible form of "no effect" — stronger than "statistically indistinguishable"
(the cold A/B's verdict, Ch. 2 §8, where `z_compensation` jittered within noise). Here
there is *nothing to attribute to noise*: the region selection is a deterministic integer
snap, and it landed on the identical integers with F off. A continuous dependent variable
forces a noise-floor argument; a discrete, deterministic one like grid indices lets the
toggle deliver a clean binary verdict. The signpost: prefer a *discrete, deterministic*
dependent variable when you can get one — it turns "settle the cause" into "compare two
integers."

**Landmark E — the reversal, and the honest residual.** §5: the inference did not survive
in weakened form; it inverted (F-is-the-gate → F-is-NOT-the-gate, G-is). And the writeup
did not over-correct into a new story about F — it marked F's role `UNDETERMINED`. The
signpost: a toggle can *reverse* a well-built inference, not merely qualify it; and the
correct response to a reversal is to assert only what the experiment settled (the causal
direction) and to mark the rest at its true grade.

---

## 7. The causal-isolation diagram

```{mermaid}
flowchart TB
    subgraph OBS["THE CONFOUNDED OBSERVATION (Run E, print, True)"]
      direction LR
      F1["F = high_low_temp_leveling = TRUE"]
      G1["G = regional_prtouch_switch = TRUE (default, commented out)"]
      X1["EFFECT X: mesh regional-restricted<br/>[START..END]=[5,3,6,4], RE_CNT=4"]
      F1 -. "candidate cause?" .-> X1
      G1 -. "candidate cause?" .-> X1
    end

    OBS --> TRAP["THE SEDUCTIVE INFERENCE (decomp-backed)<br/>L13090: start_y / L13133: end_y / L13253: __Pyx_PyObject_Call(DAT_0015cc04)<br/>'False → calls a start_y/end_y mesh routine; True → skips'<br/>⇒ read as: F is the enable gate (INFERRED, survived a re-read)"]

    TRAP --> TOGGLE

    subgraph TOGGLE["THE DECISIVE TOGGLE (Run F, print)"]
      direction LR
      F0["F = high_low_temp_leveling := FALSE  ← the ONE variable flipped<br/>(verified line 351 + FIRMWARE_RESTART)"]
      G0["G = regional_prtouch_switch = TRUE  ← HELD FIXED (not touched)"]
      X0["EFFECT X: mesh STILL regional-restricted<br/>[START..END]=[5,3,6,4], RE_CNT=4  (BYTE-IDENTICAL)"]
      F0 -- "edge CUT: X persists with F off" --x X0
      G0 == "surviving edge: X persists ⇒ G is the driver" ==> X0
    end

    TOGGLE ==> OUT["VERDICT: F does NOT gate regional — G (regional_prtouch_switch) does.<br/>Inference REVERSED, not refined. F's role = UNDETERMINED."]
```

Read it top to bottom. The confounded observation has *two* dotted candidate edges into the
effect — that ambiguity is the entire problem. The decomp-backed inference picks the F edge
and feels justified. The toggle cuts F (sets it False) while holding G, and the effect
*persists byte-identically* — which **severs the F→X edge** (X happens without F) and leaves
**G→X as the only edge that survives the experiment.** The surviving edge is the cause.

---

## 8. Recreate-anywhere recipe — turn a co-occurrence into a settled cause

The flag and the printer are specific; the move is universal. Whenever you are about to
write "F causes / gates / enables X":

1. **Audit the run that showed X for *other* True inputs.** List every flag, mode bit,
   default, environment variable, and sibling setting that was in its effect-producing state
   during the observation. **Defaults count** — an option you never set is still "on" if its
   default is on (here: `regional_prtouch_switch`, default True, commented out). If two or
   more candidates were active, you have a **confound**, not a cause.
2. **Refuse the upgrade from the decomp alone.** A real, flag-keyed branch that touches the
   right variables (§3) is *consistent with* F causing X — it does not *settle* it, because a
   sibling's branch can touch the same variables and the static image cannot tell you which
   path the *observed* run took. Treat a decomp-backed causal inference under a confound as
   `INFERRED`, never `CONFIRMED`, no matter how clean the branch reads.
3. **Design the single-variable toggle.** Flip **F only**. Explicitly **hold the other
   candidate(s) at the value they had in the confounded run** — most importantly, do *not*
   "also turn G off to be safe" (that re-introduces the confound by changing two things).
   Same stimulus, same inputs, same environment.
4. **Add a manipulation check.** Prove F actually changed in the *running* system (re-read
   the live value; restart/reload if the runtime caches config). A toggle that never took
   effect is two runs of the same configuration.
5. **Pre-register both outcomes.** *X persists* → F is **not** the gate (something held fixed
   is). *X disappears* → F gates X. Write both before running; the persist branch is a real,
   informative result, not a failure.
6. **Prefer a discrete, deterministic dependent variable.** If the effect can be read as a
   set of integers (grid indices, a chosen mode, a count) rather than a noisy continuous
   measurement, the verdict becomes a byte-compare instead of a statistics argument (§6
   Landmark D).
7. **Report only what the toggle settled.** If the inference reverses, assert the causal
   direction the experiment proved and mark the *rest* (what F actually does, if anything) at
   its true grade — `UNDETERMINED` is correct when the branch is real but its effect is null.

**What changes off-target.** The *logic* is invariant; the *toggle* and *observable* move.

- **Feature flags in a server:** two flags both default-on, a behavior appears. Toggle one
  via the flag service (the manipulation check is reading it back from `/debug` or the
  config endpoint), hold the other, diff the response. Same trap, same cure.
- **Malware "this registry key triggers the payload":** the sample ran with the key *and*
  a mutex *and* a date check all satisfied. You cannot credit the key from one detonation —
  vary the key alone in the sandbox, hold the mutex and clock, re-detonate, diff the
  behavior.
- **A kernel/driver "this sysctl enables the fast path":** two sysctls and a CPU-feature
  bit were all set. Toggle the one sysctl (`/proc/sys`), pin the others, re-bench, diff the
  trace. A target you can patch lets you NOP F's branch directly — the cleanest possible
  toggle (Ch. 1 §8) — but the *discipline* (hold the others) is identical.
- **A game "this option causes the exploit":** options interact. Flip one in the settings
  file, keep the rest, replay the identical input, diff the outcome.

The constant: **a co-occurrence under two-plus active candidates is settled only by varying
one candidate with the others held — and the result may invert your best inference.**

---

## 9. Pitfalls

- **Promoting a confounded co-occurrence to a cause.** The headline trap. "We saw X while F
  was True, so F causes X" — when G was *also* True (often by default). *Symptom:* your
  causal sentence cites a single run in which more than one driver was active. *Fix:* name
  every active candidate in that run; if there's more than one, you have a candidate set,
  and only a toggle reduces it.
- **Forgetting the default-on sibling.** `regional_prtouch_switch` was *commented out*, so it
  was easy to treat as "off / not in play." It defaulted to True and was the actual driver.
  *Symptom:* you reason only about the flags you explicitly set. *Fix:* enumerate *effective*
  values, not *written* ones — a commented-out option still has its default.
- **Letting a real decomp branch over-certify a causal claim.** Unlike Chapter 4's
  fabricated story, here the branch genuinely exists and touches the right variables — which
  makes the wrong cause *more* convincing. *Symptom:* "the decomp shows F's branch builds
  `start_y`/`end_y`, therefore F drove the observed restriction." *Fix:* the decomp settles
  *that a branch exists* (Ch. 1, Rung 1); it is mute on *which* of two flag-keyed branches
  the observed run executed. Keep it `INFERRED` until a toggle isolates F.
- **Changing two things in the "decisive" test.** Flipping F *and* turning G off "to be
  clean" destroys attribution: a reverted mesh could be either. *Symptom:* you can't state
  what differs between the confounded run and the toggle run in one clause without "and."
  *Fix:* flip F, hold G at its confounded-run value. One variable.
- **Skipping the manipulation check on the toggle.** If `FIRMWARE_RESTART` (or the
  equivalent reload) never ran, both prints used the same live F and the byte-identical
  result would be *meaningless* — it would prove nothing about F. *Symptom:* "no change" with
  no evidence F's new value reached the running process. *Fix:* re-read the live value at run
  time ("verified at line 351") before trusting the diff.
- **Treating the reversal as a refinement.** The toggle did not say "F gates regional under
  some narrower condition"; it said F does **not** gate it. *Symptom:* writing "F is the gate
  *when …*" after a byte-identical persist. *Fix:* a persist-with-F-off is a clean negation of
  the gate claim; report the negation, not a salvaged version.
- **Over-claiming after the reversal.** Disproving "F gates regional" does not tell you what
  F *does*. *Symptom:* "F isn't the gate, so it must do Y." *Fix:* assert only the causal
  direction the toggle settled; mark F's real role `UNDETERMINED` (its branch is real, its
  mesh effect is null in every tested condition).

---

## 10. Exercise

You have the two print captures (`scratch/_logs/klippy_tail_E.txt` for the True run,
`scratch/_logs/highlow_runF_false_print.txt` for the False run), the annotated decomp
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`), the
findings doc (`scratch/transcriptions/workflow_findings_2026-05-28.md`, Unknown #5c), and
the port (`mainline_klipper/klippy/extras/regional_bed_mesh.py`).

1. **Name the confound from the artifacts alone.** From the findings doc's "GATE ROLE NOT
   YET VALIDATED" note (`:443-446`), list the *two* candidate drivers that were True in the
   confounded print and state, in one sentence each, why neither the print nor the decomp can
   discriminate between them. Which candidate is the easy-to-forget one, and why (hint: how
   was it set in the config)?
2. **Reconstruct the decomp inference — and find its blind spot.** Open the annotated decomp
   at L13090 (`FUN_00026758("start_y")`), L13133 (`end_y`), and L13253–13260 (the
   `pppppppuVar2[3]`/`[4]` loads and `__Pyx_PyObject_Call(DAT_0015cc04, …)`). Write the
   enable-gate reading the author wrote down. Then state, in one sentence, the precise thing
   this branch *cannot* tell you that only the toggle can.
3. **Verify the byte-identical result yourself.** Compare `klippy_tail_E.txt:131912` to
   `highlow_runF_false_print.txt:16`. List every field on the marker line and mark each
   `same`/`differs`. Confirm the only difference is the timestamp. Then argue why
   *byte-identical on a discrete deterministic field* is a stronger negation than the cold
   A/B's "statistically indistinguishable" (Ch. 2 §8).
4. **Audit the held variable.** In Run F (`:451-455`), which variable was deliberately *not*
   toggled, and what would the result have meant if the experimenter had *also* set it False?
   Write the (wrong) two-variable design and explain in one sentence why its result would be
   unattributable.
5. **Trace the correction into the port.** In `regional_bed_mesh.py`, read lines 11–15 and
   113–119. Quote the line that records what the gate is, and the line(s) that record what it
   is *not*. Then explain why the module still *reads* `high_low_temp_leveling` at all
   (`self.high_low = config.getboolean(...)`, L119) even though it isn't the gate.

> **Checkpoint:** you can spot a confounded observation by naming two-plus active candidates
> in the run that showed the effect (defaults included); you can refuse to let even a real,
> decomp-backed branch upgrade a co-occurrence to a cause; you can design the single-variable
> toggle that flips F while *holding the sibling driver fixed*, with a manipulation check and
> a pre-registered persist/disappear prediction; and you can accept that the experiment may
> **reverse** an inference that survived the binary and a careful re-read, reporting only the
> causal direction it settled and marking the rest `UNDETERMINED`. Next: the *same* Run F log
> line carries one more field — `[5,3,6,4]` — and reading its type alone overturns a tested
> port algorithm, the discriminating-observation move.
