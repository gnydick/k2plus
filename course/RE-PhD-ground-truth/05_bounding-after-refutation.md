# RE PhD · Chapter 5 — Bounding the Truth After Refutation: Config + Source-Line Triangulation

> **Objective.** After this chapter you can, having *refuted* a wrong model of a feature,
> **constructively bound the right one** from two cheap, always-available sources — the
> shipped config's *neighborhood*, and the *embedded source-line numbers* the decompiler
> exposes in its error/abort calls — even when the branch's actual logic is buried under
> hundreds of lines of refcount-cleanup noise. You'll bound what the feature **is** and,
> just as importantly, what it **isn't**, and name the one experiment that closes the
> residual. The deliverable verb you earn here is **INFERRED**: a tighter, defensible
> statement than a guess and an honest step short of CONFIRMED.

---

## 1. Concept — a refutation leaves a vacuum; fill it with bounds, not a new guess

Chapter 4 just refuted a finished-looking model with one cheap grep, and left a vacuum: if
the feature is *not* what the story said, what *is* it? This chapter teaches the constructive
move that fills that vacuum — the act the curriculum names "infer" in the four-act arc
*refute → infer → refute → undetermined*. (The arc's *logical* order is refute → bound → name
the experiment; the volume *presents* the experiment's design earlier, in Ch. 2, and details
its runs in Ch. 6/Ch. 7 — so the "experiment" this chapter points forward to is one the volume
has already shown you how to build.) Chapter 1's ladder is the backdrop: the binary *won* the
existence question for `high_low_temp_leveling` and *lost* the behavior question to a bench
A/B, which is *when the decompiler stops being the top source*.

The situation is universal. You had a tidy model of what a feature does. You checked it
against the binary and it **failed** — the code does not do what your model said. Good:
refutation is progress. But now there is a *vacuum*. The wrong feeling is to immediately
substitute a *new* tidy story ("oh, then it must do *this* instead") — that just replaces
one single-source guess with another. The PhD-grade move is to **bound** the truth: state
the smallest region the right answer must live in, from evidence you already have, and
*stop there* with the bound explicitly labelled.

Two sources do most of the bounding cheaply, and neither requires you to fully read the
branch:

1. **The shipped config's neighborhood.** A flag's *placement* among its siblings is
   semantic evidence. A default-`True` boolean wedged into the thermal/region-leveling
   cluster — beside `bed_mesh_fall_comp_*` and `regional_prtouch_*` — is, by placement
   alone, a *leveling mode*, not a heating routine. Config authors group by concern;
   adjacency is a witness to *domain*.

2. **The decompiler's embedded source-line numbers.** Many runtimes pass the original
   source line into their error/exception helpers (so a raised exception can report where
   it came from). Those integers survive into the decompilation as ordinary constants. If
   you can read them, then even through ~700 lines of cleanup noise you can see that "the
   conditional spans py source lines 1857 → 1864 → 1866" — i.e. the live logic is a
   **~10-line block**, and the *named operations* inside it (an attribute fetch, a modulo)
   bound *what kind* of computation the branch performs.

Stack those two and you get a *bound*, not a story: the feature **is** an X (a single-pass
region-mode flag), it **is not** a Y (a two-temperature re-mesh), and the residual — the
exact True-vs-False difference — is precisely one named experiment away. Bound, don't
guess.

> The target-agnostic kernel: **a refuted model is not replaced; it is bracketed.** You
> bracket from the outside in — domain from config placement, shape from source-line span,
> kind-of-op from the few named calls that survive — and you publish the bracket with the
> residual marked. The reader of your deliverable should be able to see exactly how wide
> your remaining uncertainty is.

---

## 2. The vacuum we are filling — and the model that was refuted

The refuted model is on record. The port author's `high_low_temp_leveling.py` implemented
this story (from the project's own retrospective,
`scratch/transcriptions/workflow_findings_2026-05-28.md`, Unknown #5c):

```text
The mainline port `high_low_temp_leveling.py` was built on the model "run
BED_MESH_CALIBRATE at two bed temperatures (cold + hot), capture both matrices, fold
the per-cell delta into the active mesh." **The decomp does not support this.**
```

The refutation was a thirty-second grep, narrated in `course/13_deep_transcription_limits.md`:
the lone consumer, `cmd_BED_MESH_CALIBRATE`, contains *no* bed-temp-setting gcode
(`M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT`), *no* `heater.set_temp`, and *no* second
mesh pass. The two-temperature double-mesh premise had exactly one source — the author's
own head — and the binary said no.

That is where most write-ups would stop, with a `REFUTED` tag and a shrug. The vacuum is
now open: *if it isn't a two-temperature re-mesh, what is it?* The rest of this chapter is
the disciplined fill — and it is the **act-two "infer"** the arc names. (Spoiler the
curriculum already gave away in Chapter 1: act-two's inference is itself later refuted by a
bench A/B, landing the feature at `UNDETERMINED`. That does **not** make the bounding move
wrong or wasted — §8 is explicit about why a correctly-bounded INFERRED claim is good
science even when the experiment overturns it. The point of bounding is to make the claim
*small and falsifiable enough that an experiment can overturn it* — which is exactly what
happened.)

> **UPDATE (2026-05-29):** that `UNDETERMINED` was not the end either. A later exhaustive
> transcription read — the one channel this arc never spent — `RESOLVED` the feature: it is a
> probe-traversal-**ORDER** toggle (a serpentine vs its transpose), matching *neither* the
> refuted two-temp story nor the region-gating inference. The terminal verdict was a **floor,
> not a tombstone**. See the coda at the end of §8 for what this teaches, and PhD Ch. 12 §7a
> for the full verified mechanism.

---

## 3. Source A — the shipped config's neighborhood bounds the *domain*

The cheapest source is the firmware Creality actually ships. Here is the flag in its native
habitat — the full cluster, with two lines of lead-in (the `prth_*` probe-tuning keys
above) and lead-out (`need_steady_regional` below), so you can see *where in the profile you
are* and who the flag's neighbors are:

Source: `rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:344-355`

```ini
# prth_gas_calr:0.001 # 高斯滤波标准差的开方，0.001 ~ 10，值越小，网床平滑滤波程序越弱,注释为关闭
prth_max_chps:8
prth_tri_zacc:1000
prth_min_fans:0.6
# regional_prtouch_switch: False # 区域调平开关，默认True开启
# regional_prtouch_percentage:0.8
high_low_temp_leveling:True
bed_mesh_fall_comp_diagonal: -0.045, -0.045, -0.025, -0.025, -0.02
bed_mesh_fall_comp_axis:-0.055, -0.055, -0.035, 0, 0, 0, -0.025, -0.025, -0.035
# bed_mesh_add_comp: 0.035, 0.020, 0
# horizontal_move_z_quick: 1 # mm 探测时的抬升高度 
need_steady_regional:0.8 # 需要热床稳定区域
```

Read this as a *map*, not a value-list. Four bounds fall out of placement alone:

1. **It is set, and set `True`** (line 350) on the live K2 Plus profile. So the truthy
   branch is the one the shipped device takes — not dead config. (Source A's unique power:
   it tells you the *device's* value, which the `.so` cannot.)
2. **Its upstairs neighbors are the region switches.** Two lines above sit
   `regional_prtouch_switch` and `regional_prtouch_percentage` (lines 348–349), commented
   out — and the inline comment on the switch is "区域调平开关，默认True开启" =
   *"regional leveling switch, default True / enabled."* So the flag is grouped with
   **region-aware leveling**.
3. **Its downstairs neighbors are the thermal fall-comp tables.** Immediately below
   (lines 351–352) are `bed_mesh_fall_comp_diagonal` and `bed_mesh_fall_comp_axis` — the
   per-cell thermal-droop compensation arrays — and `need_steady_regional` ("需要热床稳定
   区域" = *"requires bed-steady region"*) just after. So the flag sits in the **thermal /
   region-leveling cluster**.
4. **It is *nowhere near* a temperature setpoint.** There is no `M190`, no bed/chamber
   target, no heater key anywhere in this neighborhood. A "run at two bed temperatures"
   feature would live beside heating configuration; this one does not.

That fourth bound is the load-bearing one. **Config adjacency refutes the heating story a
second, independent way:** a two-temperature re-mesh flag would be grouped with
temperature configuration; `high_low_temp_leveling` is grouped with *leveling and region*
configuration. The decomp already said "no temp-setting"; the config placement says "and it
doesn't even *live* with the temperature settings." Two independent witnesses → the heating
model is dead and the domain is bounded: **this is a leveling/region-selection mode flag.**

> **Why this counts as evidence and not vibes.** The skeptic's objection — "you're reading
> tea-leaves from file ordering" — is answered by *independence and convergence*. The
> config author and the Cython compiler are different processes with no shared incentive to
> agree. When the config's *placement* and the decomp's *absence of temp-setting* both
> point at "leveling, not heating," that is the golden rule (two independent sources) doing
> its job — on the **domain** sub-claim, which is all we are asserting here. We are *not*
> yet claiming behavior. (Chapter 1's whole lesson: config *bounds meaning*; it is mute on
> *behavior*.)

---

## 4. Source B — the embedded source-line numbers bound the *shape*

The second cheap source is hiding in plain sight inside the decompilation. Cython's
error/abort helpers take the original `.py` line number as an argument so a raised
exception can name its origin — and Ghidra renders those line numbers as ordinary integer
constants on the cleanup paths. Read them and the ~700-line refcount swamp collapses to a
**~10-line source block**.

### 4.1 The read site — py line 1857

Here is the lone consumer, verbatim, with lead-in (the `Py_DECREF` chain that precedes it)
so you can orient inside the 32k-line function. The flag is fetched at L13010 and the
*failure* path sets the line constant at L13013:

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13003-13048`

```c
LAB_000e15d4:
                                                      FUN_00026bb0/*=Py_DECREF*/(local_5c);
                                                      local_5c = (undefined4 *******)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(local_150);
                                                      pppppppuVar2 = (undefined4 *******)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                                   (local_a0 + 0x10)
                                                                                  ,DAT_0015cfbc/*=high_low_temp_leveling*/);
                                                      if (pppppppuVar2 == (undefined4 *******)0x0) {
                                                        pcVar20 = "\a";
                                                        local_144 = 0x741;
                                                        local_150 = (undefined4 *******)0x0;
                                                        /* … ~30 lines of refcount-cleanup
                                                           local_xx = 0x0 elided … */
                                                      }
                                                      else {
                                                        iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
```

`DAT_0015cfbc` is the recovered identifier — not a guess; it is row 775 of the string-tab
map produced by the RE 301 Ch. 3 method:

Source: `evidence/2026-05-27_prtouch_v3_so_strtab.tsv:775`

```text
0x0015cfbc	0x0014cfbc	0x0012ecca	23	high_low_temp_leveling
```

So L13010 is `getattr(self, "high_low_temp_leveling")`, and L13048
(`__Pyx_PyObject_IsTrue`) coerces it to a boolean — `if high_low_temp_leveling:` — the same
lone read Ch. 1 §3 established. What's new *here* is the source-line decode: the landmark for
this section is **`local_144 = 0x741`** on the read's failure path (L13013).
`local_144` is the local Cython stuffs the current source line into before calling its
exception-propagation helper. And `0x741 = 1857`. So the *read* of the flag happens at
**py source line 1857.**

### 4.2 The body — py line 1864 touches `start_y` / `end_y`

The truthy branch falls into mesh-Y-bounds logic. Here is the `start_y` arm, verbatim, with
the `if (iVar3 == 0)` lead-in that selects it and the start of the parallel `end_y` arm as
lead-out:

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
                                                              local_e8 = local_cc;
                                                              local_e0 = local_cc;
                                                              /* … ~20 lines of `local_xx = local_cc`
                                                                 refcount fan-out elided … */
                                                            }
                                                            else if (local_bc ==
                                                                     (undefined4 *******)0x0) {
                                                              pcVar20 = "";
                                                              FUN_00026758("end_y");
                                                              local_144 = 0x748;
                                                              local_104 = local_bc;
```

Two landmarks here. First, `FUN_00026758("start_y")` and `FUN_00026758("end_y")` — a helper
called with the *literal attribute names* `start_y` and `end_y`. (The helper itself is
**not** in the resolved-thunk table — see §6 — so we know it touches `start_y`/`end_y` by
its string arguments, not by a recovered helper name.) Second, **`local_144 = 0x748`** on
both arms, and `0x748 = 1864`. So the branch's *mesh-bound operations* live at **py source
line 1864.** The thing the truthy flag gates is computation over the mesh's **Y bounds.**

### 4.3 The tail — py line 1866 is a modulo against an unresolved constant

A little further down, the same branch performs a `%`:

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13400-13411`

```c
                                                  pppppppuVar23 = local_5c;
                                                  local_114 = local_5c;
                                                  FUN_00027104/*=Py_XDECREF*/(local_98);
                                                  local_5c = (undefined4 *******)0x0;
                                                  pppppppuVar2 = (undefined4 *******)
                                                                 FUN_0002d5b4(pppppppuVar23,
                                                                              DAT_0015d0b4);
                                                  local_4c = pppppppuVar2;
                                                  if (pppppppuVar2 == (undefined4 *******)0x0) {
                                                    pcVar20 = "";
                                                    local_144 = 0x74a;
```

`FUN_0002d5b4(pppppppuVar23, DAT_0015d0b4)` is a two-argument numeric helper whose result is
NULL-checked exactly like a `PyNumber_*` op, and **`local_144 = 0x74a`** on its failure path
gives `0x74a = 1866`. So at **py source line 1866** the branch computes `something %
DAT_0015d0b4`. `DAT_0015d0b4` is a non-string `PyLong` constant — it is *not* in the
string-tab map (string-tab only interns identifiers/str literals), so its *value* is
unresolved statically. A modulo against a small integer constant, inside a `start_y`/`end_y`
branch, is the fingerprint of **probe-row / region selection** (e.g. "take every Nth row,"
or "rows where `index % N == r`").

### 4.4 What the three line numbers bought us

Pin the constants and the shape is no longer a swamp:

| Decomp landmark | `local_144` | py line | what the source does there |
|---|---|---|---|
| L13013 (read failure path) | `0x741` | **1857** | `getattr(self, high_low_temp_leveling)`; `IsTrue` (L13048) |
| L13096 / L13134 (start_y/end_y arms) | `0x748` | **1864** | operate on mesh Y-bounds `start_y` / `end_y` |
| L13410 (modulo failure path) | `0x74a` | **1866** | `something % DAT_0015d0b4` (probe-row/region modulo) |

The live conditional spans **py 1857 → 1864 → 1866** — about ten source lines that
ballooned to ~700 decompiled lines of `local_xx = 0x0` / `local_xx = local_cc` refcount
teardown. The source-line numbers let you *see through* the cleanup to the real shape **of
the original, without recovering the original.** That is the whole trick of Source B.

> **The address-space and base reminder (it bites here too).** The decomp addresses are
> Ghidra-rebased (`DAT_0015cfbc`); the strtab row's ELF column is `0x0014cfbc`, `+0x10000`
> apart (RE 301 Ch. 3 §7). And the line constants are **hex** (`0x748`), the py lines are
> **decimal** (1864). Convert before you cite — quoting `0x748` as "line 0x748" is how a
> source-line bound silently goes wrong.

---

## 5. The bounded verdict — what it IS, what it ISN'T, and the residual

Stack Source A and Source B and the vacuum is filled — with a *bracket*, not a story. The
deliverable states it exactly this way:

Source: `deliverables/prtouch_v3.md:748-753`

```text
   `heater_bed.target_temp` for the fall_comp gate. Bounded via decomp + shipped config:
   it's a boolean MODE flag (default True, set True on K2 Plus
   `config/F008_CR0CN240319C13:350`, in the fall_comp/regional cluster); the conditional
   (py source 1857→1864→1866) operates on mesh Y-bounds (`start_y`/`end_y`) and a modulo
   (`x % CONST`, probe-row/region selection) — i.e. a single-pass probe-region selector,
   NOT a two-temperature mesh. Port header flags HYPOTHESIS-grade.
```

Decompose that into the three parts every bound must have:

- **What it IS (bounded, INFERRED):** a *single-pass* boolean **mode flag** that, when
  truthy, selects a probe region/row set via `start_y`/`end_y` and a modulo. Domain fixed by
  Source A (region/leveling cluster), shape fixed by Source B (py 1857→1864→1866, Y-bounds +
  modulo).
- **What it ISN'T (refuted; CONFIRMED as a negative claim):** a two-temperature double-mesh. Refuted
  twice independently — by the *absence* in the decomp (no temp-set, no second pass) and by
  the config *placement* (not in the temperature neighborhood). A confident negative is
  often easier to defend than a positive, and is worth stating loudly.
- **The residual (named, not guessed):** the exact True-vs-False difference. The findings
  doc names it precisely (`workflow_findings_2026-05-28.md`, Unknown #5c):

  ```text
  - **Residual (HYPOTHESIS):** the exact True-vs-False difference (does True restrict the
    Y-band? change probe-row parity? widen the region?) is at the edge of reliable static
    transcription. Clean closure = a **bench A/B**: toggle `high_low_temp_leveling`, run
    `BED_MESH_CALIBRATE`, and diff the probed point set/order in klippy.log.
  ```

The residual is *bounded too*: it is not "what does this flag do" (wide open) but "which of
{restrict Y-band, change row parity, widen region} does True pick" (three named
alternatives). A bounded residual is what lets you write down the **one experiment** that
closes it — exactly the bench A/B the volume designs in Ch. 2 and runs out across Ch. 2
(cold), Ch. 6 (hot), and Ch. 7 (the print toggle) (and which, as §8 discusses, overturned
the inference and landed the feature at `UNDETERMINED`).

The course's casual note frames the whole sequence in one breath
(`course/13_deep_transcription_limits.md:137-150`):

```text
Then comes the *constructive* half: once you've refuted the wrong story, bound the
right one. Two cheap sources did most of the work. (1) **The shipped config**: the key
is a boolean, default `True`, set `True` on the K2 Plus, sitting in the
thermal/region-leveling cluster right next to `bed_mesh_fall_comp_*` and
`regional_prtouch_*` — so it's a *leveling mode*, not a heating routine. (2) **Source
line numbers in the decomp**: the error-reporting calls embed the `.py` line, so even
through 700 lines of cleanup noise you can see the conditional is a ~10-line block (py
1857→1864→1866) that touches the mesh Y-bounds (`start_y`/`end_y`) and a modulo
(`x % CONST` — probe-row/region selection). That's enough to state what the feature
*is* (a single-pass probe-region mode flag) and what it *isn't* (a two-temperature
mesh), and to write down the one clean way left to nail the exact branch: a **bench
A/B** — flip the flag, re-run calibrate, diff the probed points in the log. Refute,
then bound, then name the experiment that closes it.
```

---

## 6. Landmark walkthrough — reading the bound off the artifacts

Walk the artifacts as signposts, in the order you'd actually use them:

1. **`high_low_temp_leveling:True`, `printer.cfg:350` — the placement landmark.** The value
   (`True`) tells you the device's setting; the *line it's on* tells you the domain. Read
   the two keys above (region switches) and two below (fall-comp tables). This is the entire
   Source-A bound, and it costs one screen of a text config.
2. **`DAT_0015cfbc /*=high_low_temp_leveling*/`, decomp L13010 — the single consumer.** The
   recovered annotation (from `strtab.tsv:775`) is what makes the rest legible. A repo-wide
   xref established this is the *only* consumer outside the cdef declaration helper — so you
   are reading the whole story of the flag, not one of many sites.
3. **`local_144 = 0x741` / `0x748` / `0x74a` — the source-line anchors.** These three
   constants are the chapter's keystone. They are *not* addresses, *not* offsets, *not*
   error codes — they are the original `.py` line numbers Cython baked into its exception
   path. Recognizing `local_144 = <hex>` as "the source line about to be reported" is the
   transferable eye-training. (How to confirm what `local_144` is: it's the argument that
   flows into Cython's traceback-adding helper alongside the qualname and `.py` filename —
   the same pattern RE 301 Ch. 3 showed in `FUN_00028ae4(qualname, line, filename)`.)
4. **`FUN_00026758("start_y")` / `("end_y")` — operations named by their string arguments.**
   You don't need the helper's identity to know the branch touches `start_y`/`end_y`: the
   *literal attribute names* are right there as arguments. This is the same "inline string
   literals are free names" principle from RE 301 Ch. 3, applied to *operands* rather than
   the function itself.
5. **`FUN_0002d5b4(pppppppuVar23, DAT_0015d0b4)` — the modulo, with an unresolved CONST.**
   This is the honest edge of the bound. The helper is a two-arg numeric op with a NULL-check
   epilogue (PyNumber-style) — **but it is not in the resolved-thunk table**
   (`evidence/2026-05-28_plt_thunks.tsv` has 0 rows for `0002d5b4`), and `DAT_0015d0b4` is a
   `PyLong` whose value the string-tab cannot give you. So "modulo" is *inferred from call
   shape*, and the divisor is *unknown*. Marking this — rather than papering over it — is
   what keeps the bound a bound and not a guess.

The two unresolved pieces (`FUN_0002d5b4`'s exact identity, `DAT_0015d0b4`'s value) are
*precisely* the residual. They are why the verdict is INFERRED and not CONFIRMED, and they
are what the bench A/B exists to settle.

---

## 7. Diagram — two cheap sources converging on a bounded claim

```{mermaid}
flowchart TB
    subgraph A["SOURCE A · shipped config NEIGHBORHOOD (cheap, supreme for DOMAIN)"]
        direction TB
        A1["printer.cfg:350  high_low_temp_leveling:True"]
        A2["↑ neighbors: regional_prtouch_switch / _percentage (348-349)<br/>↓ neighbors: bed_mesh_fall_comp_diagonal/axis (351-352)<br/>need_steady_regional (355)"]
        A3["NOT near any temperature setpoint"]
        A1 --- A2 --- A3
    end

    subgraph B["SOURCE B · decomp EMBEDDED SOURCE-LINE NUMBERS (cheap, supreme for SHAPE)"]
        direction TB
        B1["L13013 local_144=0x741 → py 1857<br/>read getattr(self,high_low_temp_leveling); IsTrue"]
        B2["L13096/13134 local_144=0x748 → py 1864<br/>FUN_00026758(start_y/end_y) — mesh Y-bounds"]
        B3["L13410 local_144=0x74a → py 1866<br/>FUN_0002d5b4(.., DAT_0015d0b4) — x % CONST"]
        B1 --> B2 --> B3
    end

    A3 ==>|domain: region/leveling, NOT heating| CLAIM
    B3 ==>|shape: ~10-line single-pass block, Y-bounds + modulo| CLAIM

    CLAIM["BOUNDED CLAIM (INFERRED):<br/>single-pass probe-REGION mode flag<br/>IS: selects probe rows via start_y/end_y + modulo<br/>ISN'T: a two-temperature double-mesh (refuted ×2)"]

    CLAIM -.->|RESIDUAL — unresolved statically| RES
    RES["DAT_0015d0b4 = unknown PyLong (the modulo CONST)<br/>FUN_0002d5b4 not in resolved-thunk table<br/>exact True-vs-False diff: {restrict Y-band? row parity? widen region?}"]
    RES ==>|the ONE experiment that closes it| EXP["BENCH A/B: toggle the flag,<br/>re-run BED_MESH_CALIBRATE,<br/>diff probed point set/order in klippy.log"]
```

The two subgraphs are the two cheap sources; the double arrows are what each *settles*
(domain vs shape); the dotted edge is the residual each source could **not** reach; and the
final node is the experiment the residual *names*. Note the diagram does not claim the flag
*does* restrict the mesh — it brackets the possibilities and hands them to the bench. (That
the bench then found the effect *null* is Chapter 1's payoff; here we earn the bracket the
bench tested.)

---

## 8. Why INFERRED-then-overturned is still good science

It is tempting to read the arc — *bound it carefully, then the experiment says "no
effect"* — as proof the bounding was a waste. It is the opposite, and the distinction is the
heart of PhD-grade method:

- **The bound was small and falsifiable.** "Single-pass region-mode flag that selects probe
  rows via Y-bounds + modulo" makes a *testable prediction*: toggling it should change the
  probed point set or order. That prediction is exactly what the bench A/B measured. A vague
  guess ("it does something thermal, probably") would not have told the experimenter *what
  to diff*. **The bound designed the experiment.**
- **The negative half held.** The experiment overturned the *positive* inference (region
  gating) but **confirmed the negative** that bounding established: it is *not* a
  two-temperature re-mesh, and the bench never had to test that because the bound had already
  killed it twice over (decomp absence + config placement).
- **`UNDETERMINED` is the honest terminal, and it is *reachable* only because the bound was
  precise.** Had the model stayed the woolly two-temp story, the bench result would have been
  uninterpretable. Because the bound was tight, the bench could say exactly which part
  survived (the negative) and which fell (the region-gating inference), leaving a *named*
  residual ("its decomp branch affects something not visible in the mesh") rather than a
  shrug.

So: bounding is not a lesser substitute for the experiment. It is the step that makes the
experiment *worth running and possible to interpret*. Refute → **bound** → name the
experiment → run it. The bound is load-bearing even when — especially when — the experiment
overturns its positive half.

> **UPDATE (2026-05-29): the `UNDETERMINED` terminal was provisional — and it reopened.**
> A standing rule ("if a legitimate transcription read is still open, do it") sent us back
> to the one channel this whole arc never exhausted: a line-by-line read of *both* arms of
> the branch, not the mesh log. The bound's residual is now `RESOLVED`. `high_low_temp_leveling`
> is a **probe-traversal-ORDER toggle** in `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`): the
> false arm (`LAB_000e29a8`) runs a Y-major serpentine; the true arm reads
> `heater_bed.target_temp` and only when `target_temp < 80` (Py_LT against
> `DAT_0015dbe0 = 80`) runs the *transposed* X-major serpentine — on a hot bed (`≥ 80`) it
> jumps straight back into the identical false-arm code. The `% DAT_0015d0b4` from §4.3 is a
> **direction-parity test (`row % 2`)**, not a row-stride. A serpentine and its transpose
> enumerate the **same** (x,y) set, so the grid and the regional snap — everything
> `klippy.log` reports — are invariant to the flag; the only thing it changes is probe
> **visit order**, which a point-set diff (the very experiment this chapter named) can never
> reveal. *That is why the bench saw nothing.* The full verified mechanism + excerpt lives in
> **PhD Ch. 12 §7a**; transcription in deliverable `prtouch_v3.md` §10 item 7. Cross-link
> there — do not re-derive it here.
>
> This does not retract §8's thesis; it is the cleanest possible proof of it. A terminal
> verdict like `UNDETERMINED` is provisional *with respect to method* — it states what the
> channels you exhausted cannot show, not that the truth is unknowable. The bench A/B and the
> partial static read were honest about their own reach; a different channel (exhaustive
> transcription) reached further. So: a bound is a **floor, not a tombstone** — revisit your
> `UNDETERMINED`s when you gain a new tool, a new rule, or the patience for a read you skipped.
> And note what the refusal to guess bought: the true role (probe *order*) matched **neither**
> rejected story — not the two-temperature re-mesh (refuted in §2), not the region-gating
> inference this chapter bounded and §8 says the bench overturned. Any confident substitute
> would have been a *third* fabrication. The honest `UNDETERMINED` was the placeholder that
> kept the slot empty until the real answer could land in it.

---

## 9. Recreate-anywhere recipe — bound a feature after refuting its model

The flag is specific; the move is universal. After any model of a feature fails against the
binary:

1. **State the refutation precisely, and what survives it.** Not "the model is wrong" but
   "the model claimed X; the binary lacks X (cite the *absence* — the grep that found no
   `M190`/`set_temp`); therefore the feature is *not* in the X family." A clean negative is
   itself a bound.
2. **Read Source A — the config/manifest neighborhood.** Find where the flag/option is
   *declared and defaulted* (config file, plist, registry, `Cargo.toml`/`web.config`/kernel
   `Kconfig`, env-var docs). Note its **default** and, critically, its **neighbors**. Group
   membership bounds *domain*. Confirm it is *not* grouped with the family your refuted model
   assumed.
3. **Read Source B — the embedded source positions.** Most runtimes leak original positions
   into error/assert/exception machinery. Find the constant your toolchain passes there and
   recover the *line span* of the live block:
   - **Cython / CPython:** the line int handed to `__Pyx_AddTraceback` (this chapter:
     `local_144 = <hex>`).
   - **Go:** `runtime.Caller` / panic frames carry file:line; `.gopclntab` maps PC→line.
   - **C/C++ with frame info:** `__LINE__` baked into `assert`/`abort` messages and strings;
     DWARF `.debug_line` if present.
   - **Rust:** `core::panic::Location` (`file()/line()`) embedded at panic sites.
   - **.NET/JVM:** PDB / `LineNumberTable` map IL/bytecode offsets to source lines.
4. **Convert bases and address spaces before citing.** Line constants are often hex in the
   tool, decimal in source; tool addresses are often rebased vs the ELF/PE on disk. A
   source-line bound quoted in the wrong base is silently false.
5. **Name the surviving operations by their free operands.** Inline string literals passed
   to helpers (`"start_y"`) name the *operands* even when the helper is unresolved. Numeric
   helpers with a NULL-checked epilogue name the *kind* of op (`PyNumber_*`-style). Use these
   to bound *what kind of computation* the block does.
6. **Write the three-part bound: IS / ISN'T / RESIDUAL.** State what the feature is (INFERRED,
   from A+B), what it is not (CONFIRMED as a negative claim, from the refutation + A), and the residual —
   *and bound the residual too* (a short list of named alternatives, not "unknown").
7. **Name the one experiment that closes the residual.** Derive it *from* the bound: the
   experiment should distinguish exactly the named alternatives in step 6. If you can't name
   the experiment, your bound isn't tight enough yet — tighten it.

**What changes off-target.** Source A's form changes (a binary protocol has no text config —
its "neighborhood" is field *adjacency in the struct/packet*, which bounds a field's domain
the same way). Source B's instrument changes per the table in step 3, but the *move* — read
the leaked source position to collapse cleanup noise to a line span — is invariant wherever
the toolchain emits position info. A non-PIE or fully-stripped target with *no* line info
loses Source B entirely; then you bound shape from control-flow structure alone (block
count, loop nesting), which is weaker — say so, and lean harder on Source A and the
experiment.

---

## 10. Pitfalls

- **Filling the vacuum with a new guess instead of a bound.** The instant after refutation,
  the mind wants a fresh tidy story ("then it must gate the regional path"). That *feels*
  like progress but it is a single-source claim wearing a refutation's clothes. Symptom: a
  sentence that asserts new positive behavior with only the refuted model's evidence
  re-pointed. Fix: force the IS/ISN'T/RESIDUAL structure; if the "IS" has no independent
  support, demote it to the residual's alternative list.
- **Quoting the source line in the wrong base.** `local_144 = 0x748` is **py line 1864**, not
  "line 1864 hex" and not "line 0x748." Convert hex→decimal every time. (Cross-check: the
  three lines must be *monotonic and close* — 1857 < 1864 < 1866 — for a single ~10-line
  block; if your converted numbers aren't ordered, you've mis-mapped a constant.)
- **Treating an unresolved helper/CONST as resolved.** `FUN_0002d5b4` is *modulo-shaped*,
  not *confirmed modulo*; `DAT_0015d0b4` is an *unknown* PyLong, not "probably the row
  count." It is not in the resolved-thunk TSV, full stop. Symptom: the divisor sprouts a
  concrete value in your write-up that no source gives. Fix: carry the unknown into the
  residual verbatim — the unknown CONST *is* part of what the experiment must reveal.
- **Over-reading config adjacency.** Placement bounds *domain*, not *behavior*. "It's beside
  the regional keys" earns "it is region/leveling-domain," **not** "it enables the regional
  path." That second step is the inference that the bench A/B *overturned* (Ch. 1, Run F).
  Symptom: adjacency promoted from domain-evidence to cause. Fix: tag any cause-claim
  INFERRED and route it to an experiment.
- **Mistaking a tight bound for a finished answer.** A good bracket reads almost like a
  conclusion, which tempts you to drop the `INFERRED` tag and the residual. Don't. The bound
  is a *frame around the experiment*, not a replacement for it — and here the experiment
  changed the answer inside the frame. Keep the verb honest: INFERRED until a competent rung
  settles it.
- **Letting the decompiler's certainty about the *block* bleed into certainty about the
  *effect*.** You can be 100% sure the `start_y`/`end_y`/modulo block *exists* (the line
  numbers prove it) and still have *zero* evidence it changes a user-visible mesh. The block
  being real (Claim S, Ch. 1) is not the effect being real (Claim B). Keep them in separate
  sentences with separate evidence.

---

## 11. Exercise

You have the four artifacts: the annotated decomp
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`), the
strtab TSV (`evidence/2026-05-27_prtouch_v3_so_strtab.tsv`), the shipped
`rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg`, and the findings doc.

1. **Recover the three source lines yourself.** Open the decomp at L13013, L13096, and
   L13410. Read each `local_144 = 0x…` constant, convert hex→decimal, and confirm you get
   **1857, 1864, 1866**. Then verify they are monotonic (the single-block sanity check).
   State in one sentence why these constants are *source lines* and not addresses or error
   codes — cite the helper-argument pattern from RE 301 Ch. 3.
2. **Bound the domain from Source A.** In `printer.cfg`, list the flag's two neighbors above
   and two below (lines 348–355). Argue from *placement alone* what domain the flag is in,
   and write the one-sentence **negative** bound (what it is *not*) that the placement
   supports. State the one thing Source A *cannot* tell you.
3. **Mark the residual honestly.** Find `FUN_0002d5b4` and `DAT_0015d0b4` at L13405. Confirm
   `FUN_0002d5b4` is **absent** from `evidence/2026-05-28_plt_thunks.tsv` (0 rows). Write the
   residual as a *bounded* statement: name the operation's inferred *kind*, the unknown, and
   the short list of True-vs-False alternatives the findings doc gives.
4. **Derive the experiment from your bound.** Without looking at Chapter 1's result, write
   the single A/B that would distinguish your step-3 alternatives — what you hold fixed, what
   you toggle, what you diff. Then read the actual outcome (`deliverables/prtouch_v3.md:770-775`,
   "Bench-DISPROVEN (Run F)") and answer: which half of your bound (IS / ISN'T) did the
   experiment *confirm*, which did it *overturn*, and why is `UNDETERMINED` the correct
   terminal verb rather than `REFUTED` or `CONFIRMED`?

> **Checkpoint:** given a refuted model, you can fill the vacuum with a three-part bound —
> IS (INFERRED, from config neighborhood + source-line shape), ISN'T (CONFIRMED as a negative
> claim, from the refutation), RESIDUAL (named, bounded, and unresolved) — read source-line numbers
> out of a runtime's error machinery to collapse cleanup noise to a line span, and derive
> the one experiment that closes the residual. You've now done act two of the *refute →
> infer → refute → undetermined* arc deliberately and on purpose. Next: running that bounded
> experiment up a stimulus ladder — cold, hot, real workload — and reading a difference's
> *shape in space* to tell a real effect from the confound each escalation drags in.
