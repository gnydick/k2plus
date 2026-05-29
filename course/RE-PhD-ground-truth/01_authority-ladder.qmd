# RE PhD · Chapter 1 — The Authority Ladder: When the Binary Is No Longer the Top Source

> **Objective.** After this chapter you can (a) rank evidence sources by *authority for a
> given claim-class* rather than treating "two sources agree" as a flat rule; (b)
> recognize the exact class of question static RE **structurally cannot settle** —
> "*which* branch executes," as opposed to "*a* branch exists"; and (c) decide, with a
> defensible threshold, when to stop reading the decompiler and escalate to a live
> experiment. You'll watch one real claim — `high_low_temp_leveling` — climb every rung
> of the ladder, and you'll see the binary "win" the existence question and *lose* the
> behavior question to a bench A/B.

---

## 1. Concept — authority is per-claim, not per-source

Volume 101 gave you the golden rule, and it is good: a claim is solid when **two
independent sources agree**. The project's own charter states it (CLAUDE.md §6,
"Triangulate every non-trivial claim", lines 97–106):

> Single-source claims are HYPOTHESIS, not facts. A claim is acceptable in a deliverable
> when at least two of these agree:
> - Decompiled MCU code
> - Strings in the binary
> - Python host-side calling pattern
> - Runtime trace from the printer (if accessible via SSH)
> - Comparison against mainline Klipper or community RE (cryoz, hudrucan, jamincollins)
>
> If only one source supports a claim, mark it `HYPOTHESIS:` and explain what would
> confirm or refute it.

At PhD level you outgrow the flat reading of that rule. Two sources agreeing is necessary
but it is not the *interesting* part. The interesting part is that **the five sources are
not interchangeable** — each is *supreme* for one class of claim and *mute* on another.
The decompiler is the supreme authority on the question "does the program *contain* a
branch that reads this flag?" It is *structurally incapable* of answering "does that
branch ever *fire* on real hardware, and if it does, is the effect *observable*?" No
amount of re-reading the `.so` settles a runtime question, because the `.so` does not
encode the runtime inputs — the bed temperature, the chamber temperature, the sliced
model's bounding box, the value of a *sibling* config flag the branch also depends on.

So we replace "two sources agree" with an **authority ladder**: a partial order of
sources, where for each claim you ask *which rung is supreme for this claim-class* and
*which rungs are merely consistent with it*. A source low on the ladder for one claim can
be the top rung for another. The skill is naming the claim-class first, then reaching for
the rung that can actually settle it — and recognizing the moment the binary is **no
longer the top source**.

This chapter is the hinge of the PhD volume because every later chapter (experiment
design, honest endpoints, the taxonomy of unknown) depends on you internalizing one
thing: **the decompiler is the supreme authority on structure and the lowest authority on
behavior.**

---

## 2. The claim we will rank — `high_low_temp_leveling`

We need a real claim with a documented history of being *wrong at one rung and corrected
at another*. The project hands us a perfect one. `high_low_temp_leveling` is a Creality
config flag the port author chased for days. Its history (from
`scratch/transcriptions/workflow_findings_2026-05-28.md`, "Unknown #5c") is a four-act
arc the curriculum names explicitly: **refute → infer → refute → undetermined.** Each act
is a move on the ladder. We'll establish what each rung says, in the order of increasing
authority *for the specific claim* "what does this flag actually do to bed meshing."

The claims at stake, kept distinct (conflating them is the central pitfall):

- **Claim S (structural):** "`cmd_BED_MESH_CALIBRATE` contains a branch that reads
  `high_low_temp_leveling` as a boolean and does something with mesh Y-bounds." 
- **Claim B (behavioral):** "Toggling `high_low_temp_leveling` changes the bed mesh a
  user could observe (probed points, order, or compensation)."

These look like the same claim. They are not, and the whole chapter is the gap between
them.

---

## 3. Rung 1 — the decompiler: supreme for "a branch exists," mute on "it fires"

Here is the single decompiled consumer of the flag, verbatim from the annotated
Ghidra dump of `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`). The flag is fetched at L13010
and tested for truth at L13048. I show the surrounding cleanup so you can see *where in
the 32,592-line function you are*: this sits inside the function's exception-cleanup
lattice (the walls of `local_xx = 0x0` are Cython refcount teardown, elided where noted),
right after a `Py_DECREF` chain at L13004–13006.

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13003-13050`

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
                                                        /* … ~30 lines of refcount-cleanup
                                                           local_xx = 0x0 elided … */
                                                      }
                                                      else {
                                                        iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                        pppppppuVar23 = (undefined4 *******)0x0;
                                                        if (iVar3 < 0) {
```

Two landmarks, and *only* two, carry the structural claim:

1. **L13010 — the lone read.** `FUN_00026ad8/*=__Pyx_GetAttrStr*/( … , DAT_0015cfbc )`.
   The `DAT_0015cfbc` annotation is not a guess — it was recovered by the RE 301 Ch. 3
   string-tab method and is in the map verbatim:

   Source: `evidence/2026-05-27_prtouch_v3_so_strtab.tsv:775`
   ```text
   0x0015cfbc	0x0014cfbc	0x0012ecca	23	high_low_temp_leveling
   ```

   So this line is `getattr(self, "high_low_temp_leveling")`. A repo-wide xref pass found
   this is the **only** consumer outside the cdef attribute-declaration helper
   (`FUN_00019410`) — recorded in the findings doc: "*referenced in only two places — the
   cdef attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
   `cmd_BED_MESH_CALIBRATE` … read once as a boolean at decomp L13010 / py source
   L1857*" (`workflow_findings_2026-05-28.md`, Unknown #5c).

2. **L13048 — the truth test.** `iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();`. The
   read is immediately coerced to a boolean. So the flag is used as a *mode bit*, not a
   numeric parameter — `if high_low_temp_leveling:`.

What the decompiler then shows is that the `else` (truthy) path falls into mesh-bounds
logic. The very next named operation in that branch references `start_y` —
Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13085-13103`

```c
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(pppppppuVar2);
                                                          pppppppuVar4 = local_d0;
                                                          pppppppuVar6 = local_d0;
                                                          pppppppuVar5 = local_cc;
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
                                                              local_148 = local_cc;
                                                              local_140 = local_cc;
                                                              local_13c = local_cc;
                                                              local_128 = local_cc;
```

Note `0x748 = 1864` — the Python source line, matching the findings-doc claim that "the
conditional spans **py source lines 1857→1864→1866**" and "the branch's real operations
are **mesh Y-bounds (`start_y`/`end_y`, py 1864)** and a **modulo `x % CONST`** (py 1866)."

**What Rung 1 has now proven, and the wall it hits.** Claim S is *settled* — supremely,
by the supreme authority for it. There is, beyond doubt, a branch keyed on a boolean
`high_low_temp_leveling` that, on one side, manipulates `start_y`/`end_y` and a modulo.
The decompiler is the *only* rung that can prove a branch exists with this certainty:
strings, config, and runtime logs can all be consistent with a branch without proving the
branch is *there in the code*.

But read the two landmarks again and notice what is **absent**. There is no condition
attached that you can evaluate statically. Whether `iVar3` (the truth of the flag) leads
anywhere *observable* depends on `local_cc` (`start_y`) being non-NULL, on sibling state,
on inputs the `.so` does not contain. The findings doc is explicit and honest about this
limit: "*the exact True-vs-False difference (does True restrict the Y-band? change
probe-row parity? widen the region?) is at the edge of reliable static transcription.*"
The decompiler is **mute on Claim B.** It can show you the door; it cannot tell you the
door is ever walked through, or that walking through it changes anything you could
measure. That muteness is not a tooling deficiency — it is structural. The runtime
condition is simply not in the file.

---

## 4. Rung 2 — the shipped config: bounds *meaning*, cannot prove *behavior*

The next rung up *for some sub-questions* is the firmware Creality actually ships. The
flag's **default and shipped value** live in the printer profile, in a specific
neighborhood that bounds what the flag is *about*:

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

This rung tells you three things the decompiler couldn't, and *cannot* tell you a fourth:

- **It is set, and set True** (line 350) on the live K2 Plus profile. So the branch isn't
  dead config — the shipped machine takes the truthy path. (Confirms a fact decomp can't:
  what value the *device* uses.)
- **Its neighbors fix its semantic domain.** It is wedged between `regional_prtouch_switch`
  / `regional_prtouch_percentage` (the region-aware meshing switches) and
  `bed_mesh_fall_comp_diagonal/axis` (the thermal fall-compensation tables), and just
  above `need_steady_regional`. It is **not** near any temperature setpoint. The
  Comments even tag the regional switch "区域调平开关" (*regional leveling switch*). So
  the flag lives in the **thermal/region-leveling cluster** — strong evidence its job is
  leveling/region selection, *not* a two-temperature re-mesh.
- **`regional_prtouch_switch` is commented out** (line 348) on this profile — i.e. it
  takes its *default*, which the comment says is True ("默认True开启").

This rung did real work. It **refuted** the port author's first reconstruction. The
original `high_low_temp_leveling.py` port implemented a "run BED_MESH at two bed
temperatures and fold the delta" model. The decomp showed `cmd_BED_MESH_CALIBRATE` does
**no** temp-setting and **no** second pass (findings doc Unknown #5c: "*zero
`M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` … and zero `heater.set_temp` … and NO
second mesh pass*"), and the config placement confirmed the flag's domain is leveling, not
temperature. Two rungs (decomp + config) agreed → the two-temp model died. That is the
golden rule doing exactly its job.

**But here is the rung's ceiling.** The config can tell you the flag is True, and what
*kind* of thing it configures. It is **mute on whether True vs False produces a different
mesh.** A default value is not a behavior. You can know a switch is "on" and still not
know whether the wire behind it goes anywhere. The author, reasoning from decomp + config,
*inferred* (act two of the arc) that `high_low_temp_leveling` was "the **enable gate** for
the region-aware path." A defensible inference — it survived the decomp *and* a careful
config reading. It was also, as the top rung would later show, **wrong.**

---

## 5. Rung 3 — the runtime log: a value the binary could never self-confirm

Above structure-and-meaning sits **the running device**. The bench-validation source note
states the principle flat-out (`course/12_bench_validation.md:1-8`):

> Static RE tells you what the code *should* do. The live printer tells you what it
> *actually* does. The runtime device is the highest-authority second source in the
> golden rule — and using it caught the CS1237 config-byte bug (Ch. 4) that no amount
> of code-reading would have. This chapter is how to extract ground truth from a
> running printer **safely**: read-only, no command execution, no flashing.

Why is the runtime *higher* authority than the binary for behavioral claims? Because some
facts are **only** observable at runtime and the binary literally cannot encode them. The
sharpest example in the whole project is a single equality that the static read predicted
but could never *confirm by itself* — the fall-comp gate:

Source: `deliverables/bench_validation_plan.md:83-94`

```text
- **`z_compensation = bst_zoft = bst_pose − tri_pose` — 169/169 probes (100%).** The
  per-probe `z_compensation` field IS `bst_zoft`; the mesh point uses the refined
  `tri_pose` (= raw `bst_pose` − `bst_zoft`). Fully validates the get_bst_time →
  mesh-point refinement chain (and resolves the `get_bst_zoft` math: it's the
  bst_pose−tri_pose delta).
- **fall-comp gate proven unreachable standalone.** `start_print_temp` re-captures the
  current chamber temp at every cal start — confirmed across 4 chamber states:
  26.6/26.6, 26.6/26.6, 32.83/32.83, **39.58/39.58** (chamber_temp_now / start_print_temp
  always equal). So `chamber_temp_now > start_print_temp` is structurally never true for
  a standalone `BED_MESH_CALIBRATE`. fall-comp is exclusively a print-time feature
  (start_print_temp set cold at print start, chamber rises over a long enclosed print,
  later re-mesh sees the delta). No standalone cal can trigger it regardless of heating.
```

Look at what the runtime settled that no decompiler pass could. The decomp shows a gate
`chamber_temp_now > start_print_temp`. From the code alone you cannot know that
`start_print_temp` is *re-captured equal to* `chamber_temp_now` at the start of a
standalone cal — that depends on a runtime assignment ordering and the printer's state
machine, not on any byte in the `.so`. The log shows it: 169/169 probes,
`z_compensation == bst_zoft`, and four chamber states each with
`chamber_temp_now == start_print_temp` (the `39.58/39.58` is the loudest). **A value the
binary could never self-confirm**, confirmed to 100%. The runtime is the top rung for
"what value does this field actually hold." (The `z_compensation == bst_zoft` closure is
worked out in full in Ch. 10; here it is one illustration of the runtime rung's power.)

> **The safety contract that lets you climb this rung at all.** The runtime rung is only
> available because the project carries explicit, narrow authorization. CLAUDE.md, "When
> to stop and ask" (lines 168–172):
>
> > The work would require **writing to / executing commands on / flashing** the live
> > printer. NOTE (2026-05-28): **read-only SSH is now authorized** — hostname `k2plus`,
> > user `root`, the standard default credentials for this machine type (dropbear);
> > reading klippy.log + configs is fine. Gcode execution and firmware flashing still
> > require explicit per-step approval.
>
> Read-only SSH gets you the *log* rung. It does **not** get you the *experiment* rung by
> itself — running a calibration is command execution. In this project the **user** ran
> the calibrations and we read the resulting logs (Ch. 12). Know which rung your
> authorization actually reaches.

**Where even the log rung stops.** Reading *existing* logs validated observational claims
— register values, recorded compensations, which MCU. But a log only shows you the
conditions that *happened to occur*. For `high_low_temp_leveling`, the shipped device runs
with the flag True; the standing log shows regional restriction — but that log cannot tell
you whether the flag *caused* it, because the flag was never *varied*. Observing a feature
while a flag is on is **correlation**. To climb the last rung you must **flip the flag**.

---

## 6. Rung 4 — the experiment: the only rung that settles "which path executes"

The top rung is a designed A/B: hold everything fixed, toggle exactly one variable,
diff the observable. This is the only rung that can settle Claim B, and it does so by
*overturning* the inference Rungs 1–3 had jointly supported. (The decisive toggle itself —
the confound it had to break, and why a co-occurrence is not a cause — is the full subject of
Ch. 7; here we use only its one-line result to finish the ladder.)

The bench-validation source note narrates the discipline and the result
(`course/12_bench_validation.md:104-116`, the confound warning and the decisive test):

> **But mind the confound — one observation rarely isolates one cause.** That print
> restricted the mesh with `high_low_temp_leveling:True` *and* `regional_prtouch_switch`
> at its default (also True). It's tempting to write "high_low gates regional — proven."
> It isn't: *either* flag could be the driver. To call something a gate you must toggle
> *it specifically* with everything else held fixed — a second print with
> `high_low_temp_leveling:False`, switch still True. **We ran it, and the result
> reversed the conclusion:** the mesh *still* regional-restricted, byte-identically
> (`[5,3,6,4]` again). So `high_low_temp_leveling` is **not** the gate —
> `regional_prtouch_switch` is.

The findings doc records the experiment's mechanics — the held-fixed variables, the
verification between runs, the byte-identical output that refuted the inference
(`workflow_findings_2026-05-28.md`, Unknown #5c, "GATE TEST DONE — DISPROVEN"):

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
```

Trace the climb one last time. The decompiler proved **Claim S**: a `start_y`/`end_y`
branch keyed on the flag *exists* (L13010 read, L13048 IsTrue). The config bounded its
*meaning* (thermal/region cluster, default True). Those two rungs jointly supported the
*inference* that the flag gated the region path. The experiment — the one rung that can
isolate a cause by varying it — **falsified Claim B**: with the flag flipped and
everything else held, the mesh was byte-identical (`[5,3,6,4]`). The branch the
decompiler unmistakably *contains* produces **no observable effect** on bed meshing in any
condition tested (standalone cold, standalone hot ≤110 °C, print True, print False).

This is the chapter's whole lesson in one arc. The binary won the existence question
outright — it is the supreme authority there. It *lost* the behavior question to the
experiment — and it was *right to lose*, because the behavior question was never in its
jurisdiction. The deliverable closes the loop honestly (`deliverables/prtouch_v3.md:773-776`):

```text
   2026-05-28):** a print with `high_low_temp_leveling:False` (switch left default-True)
   STILL regional-restricted identically (`[5,3,6,4]`), so high_low does NOT gate
   regional — `regional_prtouch_switch` is the driver. Net across standalone (cold/hot)
   + print (True/False): high_low has **no observable effect on bed meshing**; role
   UNDETERMINED.
```

`UNDETERMINED` is not a failure. It is the *correct* terminal state when the supreme
authority for existence and the supreme authority for behavior disagree about what
matters: the branch is real (decomp), the behavior is null (experiment), and the residual
"what *does* that branch do, somewhere not visible in the mesh" is honestly deferred. A
PhD-grade writeup reports exactly that, and no more.

> **UPDATE (2026-05-29) — the ladder verdict reopened, and the bottom rung had the
> answer all along.** `UNDETERMINED` was the right terminal state *for the rungs that had
> been climbed* — three bench A/Bs and a *partial* read of Rung 1. It was never a claim
> that the flag's role is unknowable; it states what the **exhausted** channels cannot
> expose. Returning to the supreme structural authority (the decompiler) and reading
> **both arms of the branch line-by-line** — the read this chapter had stopped short of —
> resolved it: `high_low_temp_leveling` is a **probe-traversal-ORDER toggle** in
> `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`). The false arm (`LAB_000e29a8`) runs a Y-major
> serpentine; the true arm reads `self.heater_bed.target_temp` and, *only* when
> `target_temp < 80` (`PyObject_RichCompare(..., DAT_0015dbe0, 0)`, op 0 = `Py_LT`, with
> `DAT_0015dbe0 = PyLong_FromLong(0x50) = 80` set at `FUN_0001e2cc:161`), runs the
> **transposed X-major** serpentine; on a hot bed (`≥ 80`) it falls straight back into the
> identical false-arm code (`if (iVar3 == 0) goto LAB_000e29a8;`, L15141). It does **not**
> gate leveling and does **not** change *which* points are probed — only their **visit
> order**. That is exactly why every bench rung saw nothing (Run F's `[5,3,6,4]`): a
> serpentine and its transpose enumerate the **same** (x, y) set, so the grid and the
> regional snap — everything `klippy.log` reports — are invariant to the flag, and the hot
> legs literally execute the false code. The branch was never mute *to the binary*; it was
> mute to the *mesh observable* the experiment rung reads.
>
> **The lesson this sharpens (LESSON 1 — provisional endpoints).** A terminal verdict is
> provisional *with respect to method*: `UNDETERMINED` named what the climbed rungs could
> not show, not a truth beyond reach. Revisit it when you gain a new tool, a new rule, or
> the patience for a read you skipped — here, the exhaustive transcription of Rung 1's
> *other* arm. And note *why marking it honestly mattered*: the true role (probe order)
> matched **neither** rejected story — not the two-temp re-mesh (refuted at Rung 2), not
> the regional enable-gate (inferred from Rungs 1–3, falsified at Rung 4). Any confident
> guess would have been a **third** fabrication; the honest `UNDETERMINED` is what kept the
> slot open for the real answer to land. This does not weaken the chapter's thesis — it
> completes it: the decompiler *was* the supreme authority on this branch's behavior too,
> once read in full; what lost the behavior question to the experiment was a **premature
> stop** on the bottom rung, not the rung's competence. Full mechanism and the
> "honest-endpoint-reopens" lesson live in **PhD Ch. 12 §7a** (verified excerpt there — do
> not duplicate it); the endpoint transcription is in `deliverables/prtouch_v3.md` §10
> item 7.

---

## 7. The ladder, drawn

```{mermaid}
flowchart TB
    subgraph LADDER["The Authority Ladder — ranked per claim-class"]
        direction TB
        R4["RUNG 4 · EXPERIMENT (designed A/B, one variable toggled)<br/>SUPREME for: 'which path executes' / cause<br/>Run F: high_low=False, switch=True → mesh [5,3,6,4] identical"]
        R3["RUNG 3 · RUNTIME LOG (read-only, conditions that happened)<br/>SUPREME for: 'what value does a field hold'<br/>MUTE on: cause (flag never varied → correlation only)<br/>z_compensation==bst_zoft 169/169; chamber 39.58/39.58"]
        R2["RUNG 2 · SHIPPED CONFIG (default + neighborhood)<br/>BOUNDS: the claim's meaning / domain<br/>MUTE on: behavior (a default is not an effect)<br/>printer.cfg:350 high_low_temp_leveling:True, in region/thermal cluster"]
        R1["RUNG 1 · DECOMPILER (the .so itself)<br/>SUPREME for: 'a branch EXISTS'<br/>MUTE on: 'it ever fires' / observable effect<br/>L13010 GetAttrStr(DAT_0015cfbc); L13048 IsTrue → start_y/end_y branch"]
        R4 --- R3 --- R2 --- R1
    end

    S["Claim S (structural):<br/>'a high_low branch exists'"] -->|settled here, supremely| R1
    B["Claim B (behavioral):<br/>'toggling it changes the mesh'"] -.->|decomp is MUTE| R1
    R1 -.->|infer: 'maybe the regional gate'| R2
    R2 -.->|config consistent, still inferred| R3
    R3 -.->|log: regional WHILE flag True = correlation| R4
    R4 ==>|FALSIFIES the inference: no observable effect → UNDETERMINED| OUT["Honest endpoint:<br/>branch real, behavior null, role UNDETERMINED"]
```

The solid edge (Claim S → Rung 1) is the binary winning its jurisdiction. The dotted
climb is Claim B *rising past* the binary because the binary is mute on it — through
config (meaning), through log (a True observation that's only correlation), to the
experiment that finally settles it by *overturning* the inference the lower rungs
supported.

---

## 8. Recreate-anywhere recipe — rank a claim before you defend it

The flag is specific to this firmware; the ranking move is universal. For any non-trivial
claim about any target:

1. **Write the claim, then split it.** Force it into a *structural* claim ("the code
   contains X") and a *behavioral* claim ("X happens / has effect Y at runtime"). If you
   can't separate them, you don't yet understand which one you're actually asserting.
   (Here: Claim S vs Claim B.)
2. **Name the supreme rung for each.** Structural → the disassembler/decompiler (or the
   format's own tables). Behavioral → a runtime observation, and ultimately a *controlled*
   one. Off-target this maps cleanly: a Go scheduler decision, a kernel driver's
   interrupt path, a game's anti-cheat trigger, a malware C2 beacon condition — the static
   image proves the branch *exists*; only running it under the right inputs proves it
   *fires*.
3. **Read the bottom rung first (it's cheapest and supreme for structure).** Pin the exact
   site: address, the recovered identifier, the truth-test. Stop there for Claim S.
4. **Climb for Claim B, and label each rung's verdict honestly:** *settles*, *bounds*, or
   merely *consistent-with*. A config default *bounds* meaning; it never *settles*
   behavior. A log of unvaried conditions is *consistent-with*; it is not a cause.
5. **Detect the correlation trap.** If your behavioral evidence comes from a condition
   where the variable of interest was *not* independently varied, you have correlation,
   not cause — even if every rung "agrees." Mark it INFERRED, not CONFIRMED.
6. **Design the one-variable experiment** only when (a) the claim is behavioral, (b) lower
   rungs left it INFERRED or contradicted, and (c) you have authorization for the channel
   the experiment needs. Hold everything else fixed; verify the held variables *between*
   runs; diff the observable; accept that the result may *overturn* the inference.
7. **Report the terminal state precisely.** CONFIRMED (rung settled it), INFERRED (lower
   rungs only, experiment not run), or UNDETERMINED (supreme rungs disagree about what
   matters). `UNDETERMINED` is a valid, honest endpoint — not a TODO.

**What changes off-target.** The *rungs* are stable; their *instruments* change. No SSH?
Your runtime rung might be a JTAG trace, an `strace`/`dtrace`/`eBPF` capture, a sandbox
detonation log, a packet capture, or printf-instrumentation in a rebuild. No source for
the format's tables? Rung 1 costs more (hand-reverse one record) but is unchanged in
authority. A target you may *modify* (you own the box) unlocks a stronger experiment rung
than read-only: you can patch the branch to NOP and observe — the cleanest one-variable
toggle there is. The ladder's shape is invariant; pick the highest rung your access and
ethics actually reach.

---

## 9. Pitfalls

- **Treating "two sources agree" as the finish line.** Two rungs that are both *mute* on
  your claim-class can "agree" and still tell you nothing. Decomp + config agreed that
  `high_low_temp_leveling` was a region/leveling flag — and *both* were silent on whether
  toggling it changes anything. The fix: before counting agreements, check each source is
  *competent* for the claim-class, not merely consistent with it.
- **Letting the decompiler's certainty bleed into the behavior claim.** The L13010/L13048
  branch is *unmistakably there*. The pull to write "and therefore it does X at runtime"
  is enormous precisely *because* the structural read is so clean. Symptom: a deliverable
  sentence that starts in the decompiler ("the branch reads `start_y`…") and ends in
  behavior ("…so True restricts the mesh") with no runtime evidence between. Fix: any
  behavioral verb (*fires, restricts, gates, changes*) requires a runtime rung or an
  explicit `HYPOTHESIS:`/`INFERRED` tag.
- **The correlation-as-cause trap (the one that bit this project).** A print with the flag
  True *and* `regional_prtouch_switch` True showed regional restriction. Writing "high_low
  gates regional" felt earned — it survived decomp and a careful read. It was wrong: the
  *sibling* flag was the driver. Symptom: "we observed Y while X was set, so X causes Y."
  Fix: vary X *alone*. Until you've flipped exactly X with everything else pinned, you
  have not run the experiment.
- **Mistaking "inert under my stimulus" for "inert."** The flag looked dead in cold
  standalone calibration. The discipline (Ch. 6): when a flag seems to do nothing, you've
  shown *your stimulus was wrong*, not that the flag is dead — escalate the stimulus
  (cold → hot → real print) before concluding. Here even the escalation ended in
  UNDETERMINED, which is the honest result — but only *after* exhausting the reachable
  stimuli.
- **Validating the wrong artifact.** The live K2 Plus runs *Creality's* firmware, not your
  port. The bench validates the *reference behavior your port targets*, not the port
  itself (Ch. 12, "your port is not what the printer runs"). Confusing the two lets a
  green bench run vouch for code the printer never executed.
- **Forgetting the address space when you cite Rung 1.** The decomp says `DAT_0015cfbc`
  (Ghidra-rebased); the strtab row's ELF column is `0x0014cfbc` (+0x10000 apart). Cite the
  space you mean, or your "lone consumer" claim points at the wrong global.

---

## 10. Exercise

You have the four cited artifacts: the decomp dump, the strtab TSV, the shipped
`printer.cfg`, and the findings doc.

1. **Pin Claim S yourself.** Open
   `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c` at
   L13010 and L13048. Confirm the read uses `DAT_0015cfbc` and the next op is
   `__Pyx_PyObject_IsTrue`. Then confirm `DAT_0015cfbc → high_low_temp_leveling` in
   `evidence/2026-05-27_prtouch_v3_so_strtab.tsv` and note **both** address columns. Write
   the structural claim in one sentence with both citations. This is the only claim the
   binary settles alone — say why.
2. **Bound the meaning at Rung 2.** In
   `rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg`, list the flag's two
   neighbors above and below (lines 348–355). Argue from placement alone what *domain* the
   flag is in — and state the one thing this rung *cannot* tell you.
3. **Spot the correlation trap.** In the findings doc, find the print run that had the
   flag True *and* the switch default-True. Write the tempting (wrong) one-sentence
   conclusion, then write the experiment that would have to be run to earn it. Compare
   against "Run F."
4. **Rank a fresh claim.** Pick `tri_time == 0` (Ch. 10 confirms it as a runtime-confirmed
   branch prediction, 204/204). Which rung *predicted* it? Which rung *settled* it? Could the
   binary alone have settled it — why or why not? Classify the final state (CONFIRMED /
   INFERRED / UNDETERMINED) and defend the label.

> **Checkpoint:** you can take any claim, split it into structural and behavioral halves,
> name the supreme rung for each, and recognize the exact moment the binary stops being
> the top source — the moment a question becomes "which path *executes*," which only an
> experiment can answer. Next chapter: designing that experiment so it isolates *one*
> variable.
