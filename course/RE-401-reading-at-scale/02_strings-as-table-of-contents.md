# RE 401 · Chapter 2 — The Table of Contents Hiding in `.rodata`

> **Objective.** After this chapter you can derive the *phase structure* of a giant
> function purely from its embedded string literals and recovered call names — turning
> a single `grep` over the decompile into a chapter outline of the algorithm **before
> you read any control flow**. You will build the outline first (error messages mark
> abort points, log strings mark phase boundaries, the gcode it emits marks side
> effects, and the *ordered set* of recovered method calls is the algorithm skeleton),
> then zoom into only the spans your spec actually needs.

---

## 1. Concept

In Chapter 1 you fixed the *frame* of `FUN_000ddc1c` — boundary, declaration wall,
null-init, first real statement, DECREF epilogue. That gave you a coordinate system:
"L6613" became "deep in the body, begin-calibration." But the body itself — ~32,480
lines — is still unread. You are standing at the edge of the city with a map of its
walls and no idea where downtown is.

This chapter is how you find downtown without walking every street. The transferable
principle is small and powerful:

> **A program cannot hide the strings it must print or compare, and — after RE 301
> name recovery — it cannot hide the names of the methods it calls. The *ordered set*
> of those two things is a literal table of contents for the algorithm.**

Why it works, by construction:

- **Error / abort strings are mandatory.** A function that raises `PR_ERR_CODE_REGION_G29`
  *must* carry those bytes in `.rodata` to print them. Every error string is therefore a
  signpost to an **abort point** — and the path that *doesn't* hit it is the happy path.
- **Log strings name their own phase.** A developer who writes
  `[BED_MESH_FALL_COMP] use comp mesh !!!` has, for free, *labelled the phase boundary*
  for you. The compiler keeps the bytes verbatim; the label survives stripping.
- **Emitted gcode marks side effects.** A literal `SET_PRESSURE_ADVANCE ADVANCE=%.3f`
  or `BED_MESH_CALIBRATE MESH_MIN=...` is a *thing the function does to the world*. Each
  one anchors a step that has an observable consequence (and is testable on a bench).
- **Recovered method-call names are the skeleton.** After RE 301 you annotated every
  `__Pyx_GetAttrStr(self, DAT_xxxx/*=name*/)` with the real Python identifier. The
  *sequence* of those `name`s, read top-to-bottom by line number, **is the order in
  which the algorithm calls its sub-steps.** You did not read the control flow; you read
  the call names in the order the compiler emitted them, and that order is (to first
  approximation) the execution order.

The skill is to treat `grep` output as an *outline generator*. You run two or three
greps, sort the hits by line number, and you have a numbered phase list of a function
you have not read. Then — and only then — you open the specific spans the outline tells
you matter for your spec. This is the discipline that let a solo reader produce a
deliverable-grade orchestration table of a 32,592-line function (`prtouch_v3.md:703-707`)
*after a multi-agent attempt to summarize it blind had failed*
(`workflow_findings_2026-05-28.md:178-180`).

> A caution that runs through the whole chapter: the table of contents is **call
> order in the linearized decompile**, which is an excellent *first* hypothesis for
> execution order but is not proof of it. Deep-nested branches can reorder. The
> findings doc flags this explicitly — "deep-nested-branch order may differ slightly"
> (`workflow_findings_2026-05-28.md:180`). Build the outline, then *confirm* the
> orderings your spec depends on (§8 exercise; §5's `isCalibrateFlg` bracket is one
> such confirmation).

---

## 2. What "the strings are the table of contents" looks like, concretely

Recall from RE 301 that the annotation pass (`scripts/annotate_decomp.ps1`) rewrote
every `DAT_xxxxxxxx` whose address was in the recovered string-tab map into
`DAT_xxxxxxxx/*=<identifier>*/`. That script is short, and its core is the regex that
makes this entire chapter possible:

```powershell
$newText = [regex]::Replace($text, 'DAT_([0-9a-fA-F]{8})', {
    param($m)
    $hex = $m.Groups[1].Value.ToLower()
    if ($map.ContainsKey($hex)) {
        $s = $map[$hex] -replace '\*/', '*\/' -replace "`r?`n", '\n'
        if ($s.Length -gt 60) { $s = $s.Substring(0, 57) + '...' }
        $script:annotatedRefs++
        "DAT_$hex/*=$s*/"
    } else {
        $m.Value
    }
})
```

> Source: `scripts/annotate_decomp.ps1:38-49`

The consequence: a method call that, raw, read

```c
FUN_00026ad8(*(undefined4 *)(local_a0 + 0x10), DAT_0015d604);
```

now reads, in the `_annotated/` twin,

```c
FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_a0 + 0x10), DAT_0015d604/*=probe_outlier_check*/);
```

— i.e. `self.probe_outlier_check`. **Both the helper (`__Pyx_GetAttrStr`) and the
attribute (`probe_outlier_check`) are now plain text inside a `.c` file.** That means
they are `grep`-able. The "table of contents" is not a metaphor: it is what you get when
you `grep` the annotated decompile for those comments and sort by line number.

Here is that grep, run for real against the file from Chapter 1, asking only for the
high-level method names this function dispatches to (the `DAT_*/*=name*/` pattern, for
a hand-picked set of orchestration steps):

```text
$ rg -n 'DAT_[0-9a-f]+/\*=(isCalibrateFlg|high_low_temp_leveling|probe_outlier_check|bed_mesh_fall_comp_diagonal|bed_mesh_fall_comp_axis|get_z_now_comp|prec_get_zeor_z)\*/' \
     evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
6613:   DAT_0015e5ac/*=isCalibrateFlg*/,
13010:  ,DAT_0015cfbc/*=high_low_temp_leveling*/);
18608:  ,DAT_0015d604/*=probe_outlier_check*/);
20187:  DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/);
20304:  DAT_0015d078/*=bed_mesh_fall_comp_axis*/);
25603:  DAT_0015e5ac/*=isCalibrateFlg*/,
29686:  ,DAT_0015d6ec/*=get_z_now_comp*/);
29798:  DAT_0015d708/*=prec_get_zeor_z*/);
```

> This is the actual tool output (whitespace trimmed for the page; the lead-in
> indentation in the file is the deep nesting Ghidra emits). Each hit is verified
> verbatim in §4.

Read those eight lines as an outline and you already have the spine of a 32,592-line
function: **set a calibration flag (6613) → check a leveling-mode flag (13010) → run
outlier check (18608) → run fall-comp diagonal then axis (20187, 20304) → clear the
calibration flag (25603) → apply a thermal Z offset (29686) → take a precise final Z
(29798).** You have not read one line of control flow. The names did the work.

---

## 3. The two kinds of landmark, and why each is reliable

The outline above used *recovered call names*. The other half of the table of contents
is *string literals* — and they confirm the same structure from an independent angle.
Three string sub-types, each with a different job:

| String kind | Example (this function) | What it marks |
|---|---|---|
| **Log / phase label** | `[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s` | a **phase boundary** — the dev named the phase for you |
| **Gate / progress log** | `[BED_MESH_FALL_COMP] use comp mesh !!!` | a **decision point** — "we are *about to* run fall-comp" |
| **Error / abort** | `PR_ERR_CODE_REGION_G29` (regional path, `prtouch_v3.md:717`) | an **abort edge** — happy path goes elsewhere |

The reliability argument is the same for all three and it is the heart of the chapter:
**the compiler had no choice.** To `logging.info("[BED_MESH_FALL_COMP] use comp mesh !!!")`
the program must hold those exact bytes; to compare or raise an error code it must hold
that code. Stripping removes `.symtab`; it does not — *cannot* — remove the operands of
the program's own I/O. So these strings are present in *every* build, optimized or not,
and Ghidra inlines them right at the call site. A log string is a phase label the author
wrote and the toolchain was forced to preserve. (This is the same "compilers leave
tables" principle from RE 301 Ch. 3 §1, applied to `.rodata` instead of `.rel.dyn`.)

> **Why we grep the `[BED_MESH_FALL_COMP]` *prefix*.** Creality prefixes its diagnostic
> logs with a bracketed subsystem tag. That convention turns one grep
> (`rg 'BED_MESH_FALL_COMP'`) into "show me every line of the fall-comp phase," which is
> exactly the clustering you want when building an outline. Recognizing a project's log
> prefix convention early (here `[BED_MESH_FALL_COMP]`, `PR_ERR_CODE_*`) is itself a
> reading-at-scale skill.

---

## 4. Landmark walkthrough — the spans behind the outline

Now we earn the outline by reading the ~10-line span around each grep hit *verbatim*,
in line order. Each excerpt carries enough lead-in/lead-out to orient (the deep nesting
is the body's natural indentation; nothing is reformatted).

### 4.1 The opening bracket — `isCalibrateFlg = True` (L6613)

```c
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                            local_50 = (undefined4 *******)0x0;
                                                            FUN_00026bb0/*=Py_DECREF*/(local_c8);
                                                            local_4c = (undefined4 *******)0x0;
                                                            iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)
                                                                                  (local_a0 + 0x10),
                                                                                 DAT_0015e5ac/*=isCalibrateFlg*/,
                                                                                 &_Py_TrueStruct);
                                                            if (iVar3 < 0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:6606-6615`

`__Pyx_SetAttrStr(self_obj, "isCalibrateFlg", True)` — i.e. `self.isCalibrateFlg = True`.
Note the operand: `&_Py_TrueStruct`. **This is a *write* of a boolean flag to `True`,
and it opens the calibration region.** It is also the same statement Chapter 1 used to
demonstrate that a line number can be read in isolation — here it earns a second role as
the *opening* of a bracket we close at §4.7.

### 4.2 The mode-flag *read* — `high_low_temp_leveling` (L13010)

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
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13003-13011`

`__Pyx_GetAttrStr(self, "high_low_temp_leveling")` — a *read* (`GetAttrStr`, not
`SetAttrStr`) of a flag. The outline already told us this is between the begin-flag and
the outlier check; the deliverable's investigation (`prtouch_v3.md:742-753`) used exactly
this single-read landmark to **refute** the port's two-temperature-mesh model: a name
read once as a boolean, in a function that does no `set_temp` and no second mesh pass, is
a *mode selector*, not a double-mesh. The table of contents not only outlines the
algorithm — its *absences* (no second `set_mesh` near here, no `M190`) are evidence too.

> **UPDATE (2026-05-29):** the "mode selector, not a double-mesh" reading the
> table-of-contents bought here aged correctly — and a later exhaustive read of *both arms
> of this branch* (not just the landmark line) named the mode exactly: `high_low_temp_leveling`
> is a **probe-traversal-ORDER toggle**, picking the serpentine raster *orientation*
> (`LAB_000e29a8`'s Y-major default vs an X-major transpose gated on `target_temp < 80`,
> `FUN_000ddc1c`). It still does *no* `set_temp` and runs *no* second mesh pass — so the
> absence-based refutation in this section was sound; the outline correctly told you "single
> read = mode flag," and only a deeper read could say *which* mode. The full verified
> mechanism (and the lesson that an honest `UNDETERMINED` endpoint stays provisional with
> respect to the read you haven't done yet) lives in PhD Ch. 12 §7a; transcription in
> deliverable `prtouch_v3.md` §10 item 7. The reading-at-scale takeaway is unchanged: the
> grep'd outline gave you the *position and kind* of this landmark for two greps, and that
> was enough to refute the wrong story long before the orientation question was settled.

### 4.3 The outlier check — `probe_outlier_check` (L18608)

```c
LAB_000e4008:
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppuVar23);
                                                  local_58 = (undefined4 *******)0x0;
                                                  pppppppuVar23 =
                                                       (undefined4 *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_a0 + 0x10)
                                                                    ,DAT_0015d604/*=probe_outlier_check*/);
                                                  local_48 = pppppppuVar23;
                                                  if (pppppppuVar23 == (undefined4 *******)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:18602-18610`

`self.probe_outlier_check` — fetched at L18608, **before** any fall-comp name appears.
This is one of the two landmarks that prove the ordering the port had to preserve
(§8). Hold its line number: **18608**.

### 4.4 The phase label — `[BED_MESH_FALL_COMP] ... target_temp is %s` (L18990, repeated to L19082)

```c
                                                        if (pppppppuVar2 != (undefined4 *******)0x0)
                                                        {
                                                          pppppppuVar8[3] = pppppppuVar2;
                                                          local_48 = (undefined4 *******)0x0;
                                                        }
                                                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/);
                                                        pppppppuVar8[iVar3 + 3] = DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/;
                                                        pppppppuVar8[iVar3 + 4] = pppppppuVar6;
                                                        local_4c = (undefined4 *******)0x0;
                                                        local_58 = (undefined4 *******)
                                                                   FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppuVar23,
                                                                                pppppppuVar8,0);
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:18985-18996`

This is a *log string used as a format argument* (`%s` for the bed target temp) being
packed into an argument tuple and handed to `__Pyx_PyObject_Call` (a `logging` call).
The literal **names the phase outright**: we have entered the fall-comp region. A grep
for the bare prefix shows the label clusters here and recurs as the phase proceeds —

```text
$ rg -no 'BED_MESH_FALL_COMP' evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
18990:BED_MESH_FALL_COMP
18991:BED_MESH_FALL_COMP
19038:BED_MESH_FALL_COMP
19082:BED_MESH_FALL_COMP
20099:BED_MESH_FALL_COMP
```

The span **18990–20099** is *the fall-comp phase*, bracketed by its own log strings. You
learned the phase exists, and roughly how long it is, without reading the math inside it.

### 4.5 The gate — `[BED_MESH_FALL_COMP] use comp mesh !!!` (L20099)

```c
                                                  pppppppuVar2 = local_54;
                                                  pppppppuVar23 = local_5c;
                                                  if (local_54 == (undefined4 *******)0x0) {
                                                    pppppppuVar6 = (undefined4 *******)
                                                                   FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_5c,
                                                  DAT_0015ec4c/*=[BED_MESH_FALL_COMP] use comp mesh !!!*/);
                                                  }
                                                  else {
                                                    pppppppuVar6 = (undefined4 *******)
                                                                   FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_5c,local_54);
                                                  }
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:20094-20104`

The `!!!` log sits inside an `if (local_54 == 0)` branch immediately before the two
`bed_mesh_fall_comp_*` calls below it. It is the *gate log* — the printer announcing
"use comp mesh" right at the decision to apply fall-comp. A gate log like this is gold:
it tells you the very next named calls are the thing the gate gates. (That `if` is the
linchpin of the next chapter's execution-order caveat — Ch. 3 §3.3 reads this same gate
span as the proof that the fall-comp tail is *conditional*, not unconditional.)

### 4.6 The fall-comp pair — diagonal (L20187) then axis (L20304)

```c
                                                  pppppppuVar2 = (undefined4 *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                               (local_a0 + 0x10),
                                                                              DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/);
                                                  local_5c = pppppppuVar2;
                                                  if (pppppppuVar2 == (undefined4 *******)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:20184-20189`

```c
                                                  pppppppuVar2 = (undefined4 *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                               (local_a0 + 0x10),
                                                                              DAT_0015d078/*=bed_mesh_fall_comp_axis*/);
                                                  local_58 = pppppppuVar2;
                                                  if (pppppppuVar2 == (undefined4 *******)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:20301-20306`

`self.bed_mesh_fall_comp_diagonal` at **20187**, then `self.bed_mesh_fall_comp_axis` at
**20304**. Two named calls, 117 lines apart, in order. The pair is the second half of the
ordering proof: outlier (18608) → fall-comp (20187/20304), and *within* fall-comp,
diagonal before axis. That `diagonal` numerically precedes `axis` is the kind of fact the
port had to honor (`workflow_findings_2026-05-28.md:206`).

### 4.7 The closing bracket — `isCalibrateFlg = False` (L25603)

```c
                                                          local_154 = pppppppuVar1;
LAB_000e5cfc:
                                                          iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)
                                                                                (local_a0 + 0x10),
                                                                               DAT_0015e5ac/*=isCalibrateFlg*/,
                                                                               &_Py_FalseStruct);
                                                          if (iVar3 < 0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:25600-25605`

Same attribute `DAT_0015e5ac/*=isCalibrateFlg*/`, same helper `__Pyx_SetAttrStr` — but
now the operand is `&_Py_FalseStruct`. **`self.isCalibrateFlg = False`.** Compare to
§4.1: the *identical name* is written `True` at L6613 and `False` at L25603. **That pair
is a bracket** — everything between L6613 and L25603 is "the calibration is in progress"
region, and the fall-comp phase (18990–20099) and outlier check (18608) sit *inside* it.
A flag written `True` early and `False` late, by the same `SetAttrStr`, is one of the
most useful structural landmarks there is: it delimits a region with two greps.

### 4.8 The tail — thermal offset then precise Z (L29686, L29798)

```c
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppuVar8);
                                                      ppppppuVar17 = (undefined4 ******)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                                   (local_a0 + 0x10)
                                                                                  ,DAT_0015d6ec/*=get_z_now_comp*/);
                                                      if (ppppppuVar17 == (undefined4 ******)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:29682-29687`

```c
                                                  else {
                                                    pppppppuVar23 =
                                                         (undefined4 *******)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                       (local_a0 + 0x10),
                                                                      DAT_0015d708/*=prec_get_zeor_z*/);
                                                    local_58 = pppppppuVar23;
                                                    if (pppppppuVar23 == (undefined4 *******)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:29793-29800`

`self.get_z_now_comp` (29686) then `self.prec_get_zeor_z` (29798) — these fall *after*
the calibration bracket closed (L25603), confirming they are the post-calibration Z
finalization, not part of the mesh build. Eight greps, eight spans, and the function's
whole skeleton is legible. Now compare to the shipped table.

---

## 5. The deliverable this reproduces

The outline you just built by grep is, line-for-line, the orchestration table that
shipped in the findings doc — the canonical "line → step" map this chapter teaches you
to regenerate (the next chapter, Ch. 3 §4, takes this same shipped table and classifies
every edge — method dispatch vs nested-closure call — so here we use it only to confirm
the grep'd outline matches what shipped):

```text
| line | step |
|---|---|
| L6613  | self.isCalibrateFlg = True (begin) |
| L8079  | bed_mesh.set_mesh(...) (clear/init) |
| L11489 | get_regional_cal_data(...) (nested local — regional-area filter) |
| L13010 | self.high_low_temp_leveling branch (...) |
| L14692, L16719 | probe_abnormal_retry(...) (nested local — bad-point reprobe) |
| L18608 | self.probe_outlier_check(...) (mesh outlier detect + reprobe) |
| L18990 | [BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s log |
| L19483/19657/19795 | build_mesh / set_mesh (matrix assembled) |
| L20099 | [BED_MESH_FALL_COMP] use comp mesh !!! |
| L20187 | self.bed_mesh_fall_comp_diagonal(matrix) |
| L20304 | self.bed_mesh_fall_comp_axis(matrix, comp_value) |
| L25603 | self.isCalibrateFlg (end of cal region) |
| L29686 | self.get_z_now_comp() (thermal Z offset) |
| L29798 | self.prec_get_zeor_z(...) (precise final Z) |
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:184-199`

That table was recovered, in the author's own words, "by call-site grep on the annotated
decomp … this is the solo line-ordered call graph"
(`workflow_findings_2026-05-28.md:178-180`). The greps in §2–§4 are that method, shown.
Note the rows §2's narrow grep did *not* surface — `set_mesh`, `get_regional_cal_data`,
`probe_abnormal_retry`, `build_mesh` — are reachable the same way with a wider pattern
(the nested-local closures `get_regional_cal_data`/`probe_abnormal_retry` are called
*directly* as `FUN_`, per `workflow_findings_2026-05-28.md:181-182`, so you also grep for
their function addresses). The method is identical; only the pattern widens.

The deliverable then states the *consequence* of this ordering for the port:

> "Orchestration order CONFIRMED to match: Creality's cmd_BED_MESH_CALIBRATE runs
> probe-grid → `probe_outlier_check` → `bed_mesh_fall_comp_diagonal` → `_axis` →
> final mesh install" — `prtouch_v3.md:703-707`.

The whole point of building the table of contents was to extract *that one ordering
constraint* (outlier before fall-comp, diagonal before axis) so the mainline port's hook
chain could preserve it. You did not need the math inside `probe_outlier_check`; you
needed its *position*. The table of contents gave you position for the cost of two greps.

---

## 6. Diagram — the outline, built only from grep'd landmarks

Every node below is a real grep hit from §2–§4; every arrow is tagged with the line
number that ordered it. This is the chapter's deliverable: a flowchart of a 32,592-line
function assembled without reading its control flow.

```{mermaid}
flowchart TB
    START["FUN_000ddc1c entry (self, gcmd)"]
    F1["L6613  self.isCalibrateFlg = True<br/><i>__Pyx_SetAttrStr(..., &_Py_TrueStruct)</i> — OPENS bracket"]
    HLT["L13010  read self.high_low_temp_leveling<br/><i>GetAttrStr → mode flag (single read)</i>"]
    OUT["L18608  self.probe_outlier_check(...)<br/><i>named call — outlier detect + reprobe</i>"]
    LOG1["L18990  [BED_MESH_FALL_COMP] ... target_temp is %s<br/><i>phase label — enter fall-comp</i>"]
    GATE["L20099  [BED_MESH_FALL_COMP] use comp mesh !!!<br/><i>gate log — about to apply fall-comp</i>"]
    DIAG["L20187  self.bed_mesh_fall_comp_diagonal(matrix)"]
    AXIS["L20304  self.bed_mesh_fall_comp_axis(matrix, comp_value)"]
    F0["L25603  self.isCalibrateFlg = False<br/><i>__Pyx_SetAttrStr(..., &_Py_FalseStruct)</i> — CLOSES bracket"]
    ZNOW["L29686  self.get_z_now_comp()<br/><i>thermal Z offset</i>"]
    ZPREC["L29798  self.prec_get_zeor_z(...)<br/><i>precise final Z</i>"]

    START --> F1
    F1 -->|"6613→13010"| HLT
    HLT -->|"13010→18608"| OUT
    OUT -->|"18608→18990"| LOG1
    LOG1 -->|"18990→20099"| GATE
    GATE -->|"20099→20187"| DIAG
    DIAG -->|"20187→20304"| AXIS
    AXIS -->|"20304→25603"| F0
    F0 -->|"25603→29686"| ZNOW
    ZNOW -->|"29686→29798"| ZPREC

    F1 -. "bracket: cal region" .-> F0
    OUT -. "ordering the port must preserve: 18608 < 20187" .-> DIAG
```

The dotted edges are the two relationships the outline *proves structurally*: the
`isCalibrateFlg` True/False **bracket** (same name, opposite boolean operands, L6613 vs
L25603) and the **outlier-before-fall-comp** ordering (L18608 < L20187). Everything
else is the call sequence read straight off the grep, in line order.

---

## 7. Recreate-anywhere recipe

The specific log prefix and the `__Pyx_GetAttrStr(self, "name")` shape are Cython/CPython;
the *move* is universal — every program leaks its phase structure through `.rodata` and
through whatever names survived your name-recovery pass.

1. **Annotate first (or confirm names are inline).** You cannot grep for `probe_outlier_check`
   until RE 301's recovery has rewritten `DAT_0015d604` to carry it. On a native C binary
   the inline strings are already there; on a stripped C++/Rust/Go binary, recover the
   names first (RTTI / `pclntab` / demangled `.dynsym`) so calls read as names.
2. **Grep the three string classes, separately.**
   - **Log/phase labels** — grep your project's log prefix convention (`[BED_MESH_FALL_COMP]`,
     `PR_ERR_CODE_`, `[INFO]`, `WARN:`). Cluster = phase.
   - **Emitted commands / I/O** — grep the side-effect vocabulary (gcode `G1`/`SET_*`,
     SQL, syscall wrappers, `printf` format strings). Each = an observable step.
   - **Error/abort strings** — grep error codes / `raise` / `panic!` operands. Each = an
     abort edge; the complement is the happy path.
3. **Grep the recovered call names.** Pattern the annotation comment
   (`/\*=<NAME>\*/` here; in IDA, the renamed call; in Binary Ninja, the symbol). Restrict
   to the high-level vocabulary you care about so the outline isn't drowned in `Py_DECREF`.
4. **Sort all hits by line/address.** The merged, sorted list is your table of contents.
   Annotate each hit with its one-line role (set-flag / read-flag / named-call / phase-log
   / gate / abort).
5. **Find the brackets.** A name written one value early and the opposite late (a
   `*_Flg = True … = False`, an `acquire … release`, an `open … close`) delimits a region
   for free. Two greps, one region.
6. **Extract only the orderings your spec needs**, then *confirm* them (don't trust call
   order blindly — §10). Open the verbatim spans for just those, ignore the rest.

What changes off-target: **no name recovery possible** (truly stripped, no metadata) →
fall back to string xrefs alone (still powerful — the logs and errors are always there).
**A talkative binary** (debug logging left in) gives a near-complete outline from strings
alone; **a terse release binary** leans more on recovered call names. **64-bit / other
arch** changes nothing about the method — grep is arch-agnostic; only the surrounding
decompiler idioms differ (next chapter).

---

## 8. Pitfalls

- **Mistaking call *order* for execution *order*.** The linearized decompile lists calls
  in source/emission order; a deeply nested branch can execute out of that order, and a
  call inside an `if` may not run at all. Symptom: your outline implies B always follows
  A, but at runtime A is in a branch B skips. Fix: the outline is a *hypothesis* of order
  — confirm any ordering your spec depends on with a second signal (a bracket flag like
  §4.7, a data dependency, or a runtime log). The findings doc states the caveat outright:
  "deep-nested-branch order may differ slightly" (`workflow_findings_2026-05-28.md:180`).

- **Reading the raw dump and getting no names.** Grep the `_annotated/` twin, not the raw
  one — in the raw file `DAT_0015d604` carries no `probe_outlier_check` comment and your
  call-name grep returns nothing. Symptom: "the table of contents is empty." Fix: point
  grep at `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/`, the post-301 output of
  `scripts/annotate_decomp.ps1`.

- **Over-reading a `%s` log as the computation.** `[BED_MESH_FALL_COMP] ... target_temp
  is %s` (§4.4) marks *that* the function logged the bed temp; it does **not** tell you
  what the temp does next. Symptom: you conclude the function *sets* temperature because a
  log mentions it. Fix: a log string names a *phase*, not an *algorithm* — read the span
  for the algorithm. (This is exactly the trap §4.2 sidesteps: `high_low_temp_leveling` is
  *read once*, with no `set_temp` nearby, so it's a mode flag — `prtouch_v3.md:742-753`.)

- **Letting `Py_DECREF`/`Py_INCREF`/`__Pyx_*` swamp the outline.** A naive grep for "every
  named call" returns thousands of refcount-housekeeping calls (every span above is full
  of `Py_DECREF`). Symptom: 4,000 hits, no signal. Fix: grep the *high-level method
  vocabulary* (the `self.<name>` attribute fetches), not the runtime helpers — restrict
  the pattern to the names that are your spec's vocabulary.

- **Trusting an absence too hard.** "No `M190` near `high_low_temp_leveling`, therefore no
  heating ever" is a strong inference but is still bounded by *what got inlined into this
  function*. A call could be in a nested closure (`get_regional_cal_data`,
  `probe_abnormal_retry` are separate `FUN_`s) the grep didn't cover. Fix: when arguing
  from absence, state the scope you grepped (this function vs the whole module).

---

## 9. Exercise

You have the annotated dump
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`) and
nothing else — no findings doc open.

1. **Reconstruct the orchestration table from scratch.** Using *only* `Grep` (`rg`)
   against `FUN_000ddc1c`, produce a two-column `(line, step)` table. Suggested greps:
   (a) `DAT_[0-9a-f]+/\*=...\*/` restricted to the method vocabulary
   (`isCalibrateFlg`, `probe_outlier_check`, `bed_mesh_fall_comp_diagonal`,
   `bed_mesh_fall_comp_axis`, `get_z_now_comp`, `prec_get_zeor_z`, `high_low_temp_leveling`);
   (b) the phase-label prefix `BED_MESH_FALL_COMP`. Sort all hits by line number and write
   the role of each. *Checkable result:* your table's ordered lines should be
   `6613, 13010, 18608, 18990, 20099, 20187, 20304, 25603, 29686, 29798` — matching §2's
   grep output exactly.

2. **Prove the ordering the port had to preserve.** State which **two** landmarks prove
   that the outlier check runs *before* fall-comp, citing your own line numbers.
   *Expected answer:* `self.probe_outlier_check` at **L18608** and
   `self.bed_mesh_fall_comp_diagonal` at **L20187**; since `18608 < 20187` in the
   linearized body, outlier precedes fall-comp. (Strengthen it: both sit inside the
   `isCalibrateFlg` bracket, `True`@L6613 … `False`@L25603, so both run within one
   calibration region — and diagonal@L20187 precedes axis@L20304.)

3. **Compare to the shipped deliverable.** Open the canonical line→step table at
   `scratch/transcriptions/workflow_findings_2026-05-28.md:184-199` and confirm your
   reconstructed table matches the orchestration sequence row-for-row. Then read
   `prtouch_v3.md:703-707` for the *consequence* of that ordering and state, in one
   sentence, why this ordering was the *only*
   thing the port needed from a 32,592-line function (answer: the port reproduces the
   sub-steps as independent opt-in extras, so the single binding constraint is their
   *order* — outlier→fall-comp, diagonal→axis — which the hook chain preserves).

4. **Generalize.** Take any sizable binary on your machine that still logs (compile a
   program with logging at `-O2`, or grab one with debug strings). Grep its log strings,
   sort by address, and write its phase outline *before* opening a decompiler. Then open
   the decompiler and argue how close the string-only outline was — and which phases were
   invisible because they emit no string.

> **Checkpoint:** you can now turn `grep` output into a chapter outline of a giant
> function — phase boundaries from log strings, abort edges from error strings, side
> effects from emitted commands, and the algorithm skeleton from the ordered set of
> recovered call names — and you know to *confirm* the orderings your spec leans on
> rather than trusting call order blind. Next chapter: **turning that landmark outline
> into a line-ordered call-graph spec** — classifying each edge as a method dispatch or a
> nested-closure call, and stating honestly the one thing source-line order cannot prove:
> execution order through deeply nested branches.
