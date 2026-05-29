# RE Masters · Chapter 10 — Reading the Orchestrator: Preserving Order Across the Port

> **Objective.** After this chapter you can recover the **control-flow order** of a
> giant orchestrator routine by *line-ordered call-site grep* — turning a 32k-line
> decompiled function into a short ordered call-graph without reading the whole body —
> and then **prove** that a set of independently-wrapped, opt-in "extras" fires in the
> same *relative order* as the monolith's inline sequence. You'll do it on the real
> `cmd_BED_MESH_CALIBRATE` orchestrator (`FUN_000ddc1c`, 32,592 lines) and its mainline
> port, and you'll learn to spot the one failure mode that line-order alone cannot
> guard against.

---

## 1. Concept

When you re-implement a proprietary subsystem on a clean host, the instinct (and the
right instinct — see this volume's Chapter 7, Mirror Upstream, for the re-implementation
discipline, with RE-401 ch.12 the spec-vs-port-divergence bridge that leads into it) is
to **decompose**: turn one giant inline routine into several small, independent, opt-in
modules. Each
module does one thing, can be enabled or disabled in config, and wraps a single upstream
hook. That is good engineering — but it hides a contract you signed without reading.

> **The hidden contract of decomposition is *ordering*.** A monolith encodes the order
> of its steps *implicitly*, in the straight-line sequence of its body: step B runs
> after step A because the call to B is physically below the call to A. When you split A
> and B into two independent modules, that physical adjacency is gone. Nothing *makes* B
> run after A any more — unless you arranged for it. The order is now an emergent
> property of *which upstream hook each module wraps and when those hooks fire*.

So the Masters-level skill is two moves, in sequence:

1. **Recover the ground-truth order from the orchestrator.** You do *not* need to read
   32,592 lines. The order of the named sub-steps is recoverable mechanically: each
   call to a method is a *located* event in the decomp (a `__Pyx_GetAttrStr(self,
   "name")` at a specific line), and **source line number is a faithful proxy for
   execution order** along the dominant path. A line-ordered grep of the call sites *is*
   the call graph.
2. **Prove your port reproduces that order.** Your modules don't call each other; they
   each wrap one upstream hook. So the proof reduces to: *do the hooks fire in the same
   relative order as the monolith's inline steps?* If hook-of-A fires before hook-of-B,
   and A precedes B in the monolith, the order is preserved — for free, structurally,
   with no explicit sequencing code.

The transferable principle: **order is evidence, and evidence has a locator.** In a
monolith the locator is the line number; in a hook-based port it is the documented fire
order of the framework's events. Recover the first, map it onto the second, and you have
*proven* — not hoped — that the decomposed system behaves like the original in the one
dimension decomposition silently threatens.

This chapter is the order-preservation counterpart to the rest of the volume: ch.1
taught you to *grade* a claim; here the claim is "the port runs the stages in the right
order," and we grade it CONFIRMED by triangulating two evidence classes (the decomp's
line order and the port's hook order) that fail differently.

---

## 2. What you are actually staring at

The orchestrator is `FUN_000ddc1c` — identified in `deliverables/prtouch_v3.md:514-516`
as `PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE`, the top-level bed-mesh calibration
routine:

```text
5b. **`FUN_000ddc1c` identified** (2026-05-28, supersedes the earlier "low-value helper,
   timed out" note). It is **`PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE` (impl)** — the
   top-level bed-mesh-calibration orchestrator, and the single main method that was absent
   from the address map ...
```
*(`deliverables/prtouch_v3.md:514-516`)*

It is **32,592 lines** of decompiled C (confirmed: `wc -l` on
`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`
reports `32592`). This is a function so large that Ghidra's *default* 50 MB decompiler
payload could not render it at all — the deliverable records it failing with "Response
buffer size exceeded" after ~859 s, and the annotated `.c` you're reading exists only
because it was re-run with `setMaxPayloadMBytes(512)` via
`ghidra_scripts/DumpThunksAndRetryDecomp.java` (`deliverables/prtouch_v3.md:522-526`).

You cannot read it top to bottom. Even the multi-agent extraction machinery from
Chapters 4–5 (the verification pipeline and the mega-function carving) **failed** on it —
the findings doc says so plainly
(`scratch/transcriptions/workflow_findings_2026-05-28.md:178-182`):

```text
Recovered by call-site grep on the annotated decomp (the multi-agent extraction
of this fn failed — agents couldn't summarize 5.5k-line blind chunks — so this is
the solo line-ordered call graph; deep-nested-branch order may differ slightly).
Real method calls are attribute lookups (`__Pyx_GetAttrStr(self, "name")`), not
direct `FUN_` calls — only the nested-local closures call directly.
```

Read that last sentence twice, because it is the lever the whole chapter turns on. Chapter
5 §6–§7 established *why* this orchestrator defeats blind slicing and how the
line-ordered call-site grep recovers its sequence instead — including the same
`__Pyx_GetAttrStr(self, DAT_/*=name*/)` fingerprint and the same "agents couldn't
summarize 5.5k-line blind chunks" failure. We take that recovered order as *input* here.
In brief: in Cython-compiled host code a Python method call `self.foo(...)` compiles not to
a direct `FUN_xxxx` call but to an *attribute lookup* — `__Pyx_GetAttrStr(self, "foo")` —
and thanks to the name-recovery work from RE-301 ch.3, the string argument is *already
annotated inline*. So every method invocation in this 32k-line monster is a grep-able,
line-located event of the exact form:

```c
FUN_00026ad8/*=__Pyx_GetAttrStr*/(self, DAT_xxxxxxxx/*=method_name*/);
```

That is the structure that lets you skip 32,000 lines and read only the ~10 that matter.

Here is one such site, *verbatim and in context*, so you can see what the grep will
match — the `probe_outlier_check` call at line 18608
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:18600-18611`):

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

Note the texture: `local_a0 + 0x10` is `self`, the deep `(undefined4 *******)` casts are
Ghidra's way of typing an opaque `PyObject *`, and the `if (... == 0x0)` immediately
after is the standard Cython "did the attribute lookup return NULL?" error check. You do
**not** need to understand any of it. You need exactly one thing from this 12-line span:
**at line 18608, the orchestrator looks up its `probe_outlier_check` method**, and 18608
is its position in execution order.

The landmarks that make this tractable, then, are not loops or epilogues — they are the
**named method-call sites**, and the technique is to enumerate them by line.

---

## 3. The grep that recovers the order

The four mesh-stage methods we care about — outlier rejection, the two fall-comp curves,
and the final precise-Z — each appear as a single annotated `DAT_` comment. One grep
over the annotated `.c` recovers all four *with their line numbers*, and because grep
emits matches in file order, the **output is already sorted into execution order**:

```text
$ grep -nE '/\*=(probe_outlier_check|bed_mesh_fall_comp_diagonal|bed_mesh_fall_comp_axis|prec_get_zeor_z)\*/' \
      evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
18608:                                                                    ,DAT_0015d604/*=probe_outlier_check*/);
20187:                                                                              DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/);
20304:                                                                              DAT_0015d078/*=bed_mesh_fall_comp_axis*/);
29798:                                                                      DAT_0015d708/*=prec_get_zeor_z*/);
```

That is the entire call graph for the stages that matter, recovered from a 32,592-line
function in one command. Read it as a timeline:

| line | method (recovered name) | stage |
|---|---|---|
| **18608** | `probe_outlier_check` | mesh outlier detect + reprobe |
| **20187** | `bed_mesh_fall_comp_diagonal` | sag comp, diagonal curve |
| **20304** | `bed_mesh_fall_comp_axis` | sag comp, per-axis curve |
| **29798** | `prec_get_zeor_z` | precise final Z |

The ordering invariants fall straight out of the line numbers, no body-reading required:

- **`probe_outlier_check` (18608) runs *before* fall-comp (20187/20304).** Outlier
  rejection happens on the freshly-built matrix; the sag curves are applied to the
  *cleaned* matrix afterward. Get this backwards and you'd be smoothing sag corrections
  into your outlier statistics.
- **diagonal (20187) runs *before* axis (20304).** Within fall-comp, the diagonal curve
  is applied first, then the axis curve on top — only 117 lines apart, but ordered.
- **`prec_get_zeor_z` (29798) runs last**, ~9,500 lines after the mesh is finalized.

This is the same line-as-locator discipline the whole project runs on: the findings
doc's call-graph table (`scratch/transcriptions/workflow_findings_2026-05-28.md:184-199`)
is *literally this grep widened to all the named steps*, and it states the begin/end
bookends — `L6613` (`self.isCalibrateFlg = True`, begin) through `L29798`
(`prec_get_zeor_z`, the precise final Z). The "begin" bookend is itself a grep-able event;
here it is at line 6613, verbatim
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:6611-6615`):

```c
                                                            iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)
                                                                                  (local_a0 + 0x10),
                                                                                 DAT_0015e5ac/*=isCalibrateFlg*/,
                                                                                 &_Py_TrueStruct);
                                                            if (iVar3 < 0) {
```

`__Pyx_SetAttrStr(self, "isCalibrateFlg", &_Py_TrueStruct)` is the compiled form of
`self.isCalibrateFlg = True` — the routine raising its own "calibration in progress"
flag at line 6613. The orchestrator's whole arc, then, spans **L6613 begin →
… → L18608 outlier → L20187 diagonal → L20304 axis → … → L29798 precise-Z.**

> **Why a `SetAttr`, not a `GetAttr`?** The begin marker *writes* an attribute (sets the
> flag True), so it compiles to `__Pyx_SetAttrStr`; the step calls *read* a method off
> `self`, so they compile to `__Pyx_GetAttrStr`. When you widen your grep to find
> *everything* an orchestrator does, match both — and `__Pyx_PyObject_Call*` for the
> places a looked-up callable is then invoked (you'll see one in §5).

---

## 4. The ordering anchors that aren't calls — the log strings

Line-ordered call grep gives you the *call* events. But a giant orchestrator also emits
**log strings**, and those are a second, independent ordering anchor — they survive in
`.rodata` (RE-301 ch.3: strings are free names) and they bracket the stages with
human-readable mile-markers. The `[BED_MESH_FALL_COMP]` family is exactly this. Grep
them out:

```text
$ grep -n 'BED_MESH_FALL_COMP' evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
18990:  ... DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/ ...
18991:  ... DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/ ...
19038:  ... DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/ ...
19082:  ... DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/ ...
20099:  ... DAT_0015ec4c/*=[BED_MESH_FALL_COMP] use comp mesh !!!*/ ...
```
*(addresses elided for width; the two distinct strings are `DAT_0015ec3c` and `DAT_0015ec4c`)*

Place these against the call sites from §3 and they **interleave exactly as the
semantics demand**:

```
L18608  call probe_outlier_check          ← outlier stage
L18990  log "...target_temp is %s"        ← fall-comp gate is being evaluated
L20099  log "use comp mesh !!!"           ← decision: corrected mesh will be used
L20187  call bed_mesh_fall_comp_diagonal  ← fall-comp stage begins
L20304  call bed_mesh_fall_comp_axis
```

Here is the `"use comp mesh !!!"` anchor in context at line 20099
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:20094-20100`):

```c
                                                  pppppppuVar2 = local_54;
                                                  pppppppuVar23 = local_5c;
                                                  if (local_54 == (undefined4 *******)0x0) {
                                                    pppppppuVar6 = (undefined4 *******)
                                                                   FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_5c,
                                                  DAT_0015ec4c/*=[BED_MESH_FALL_COMP] use comp mesh !!!*/);
                                                  }
```

That `__Pyx_PyObject_CallOneArg(logger, "[BED_MESH_FALL_COMP] use comp mesh !!!")` at line
20099 sits **between** the outlier call (18608) and the diagonal call (20187) — a third
party (the log subsystem) independently testifying that the "decide to apply fall-comp"
moment falls after outlier rejection and before the curves are applied. This is the
triangulation rule from ch.1 doing order-recovery work: the *call grep* and the *string
grep* are two evidence classes that fail differently (a misread call site is a different
error than a stale log string), and they agree on the ordering. That makes "outlier
before fall-comp" **CONFIRMED**, not inferred.

The findings doc records exactly this interleave in its call-graph table
(`scratch/transcriptions/workflow_findings_2026-05-28.md:191-196`), with `L18990` and
`L20099` as the `[BED_MESH_FALL_COMP]` log anchors flanking the diagonal/axis calls.

---

## 5. The port side — order through hook choice, not sequencing code

Now the second move: prove the decomposed port preserves L18608→L20187→L20304. The port
splits these stages into **two independent, opt-in extras**:

- `mainline_klipper/klippy/extras/load_cell_outlier_check.py` — the outlier stage.
- `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py` — *both* fall-comp curves.

Neither extra knows the other exists. There is no line in either that says "run me after
the other one." So how is the order preserved? **By which upstream hook each one wraps.**
(The monkeypatch-wrap *mechanics* themselves — saving the bound method, the late-binding
install, and the pre- vs post-wrap choice dictated by what state the port needs — are
established in Chapter 7 §3–§4; here we are after one thing only: how the *fire order* of
those wraps reproduces the monolith's sequence. The wrap bodies are quoted below as the
order-bearing evidence, not re-derived.)

The outlier extra wraps `bmc.probe_finalize` — the upstream callback that fires *when the
probed matrix has just been built*. Its own header documents both the hook and the timing
(`mainline_klipper/klippy/extras/load_cell_outlier_check.py:20-24`):

```python
#   max_retries:  5
#
# Hook point: wraps `BedMeshCalibrate.probe_finalize` (verified at
# bed_mesh.py:654). The wrap fires AFTER the matrix is built and the
# initial mesh is set, then re-runs `mesh.build_mesh(corrected)` if any
```

And the wrap itself, verbatim — the extra grabs the original method and substitutes its
own that calls the original *then* runs the outlier pass
(`mainline_klipper/klippy/extras/load_cell_outlier_check.py:105-116`):

```python
        bmc = bed_mesh.bmc
        if not hasattr(bmc, "probe_finalize") or self._installed:
            return
        self.bed_mesh = bed_mesh
        self.bmc = bmc
        orig = bmc.probe_finalize
        outlier = self

        def wrapped_probe_finalize(positions):
            orig(positions)
            try:
                outlier._check_and_reprobe()
```

The fall-comp extra wraps a *different, later* hook — `BedMesh.set_mesh`, which fires
when the finished mesh is *installed*. Its header is explicit that this is downstream of
`probe_finalize` (`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:39-42`):

```python
# Hook point: `BedMesh.set_mesh(z_mesh)` (verified at bed_mesh.py:137).
# We wrap it so the corrections are applied just before the mesh is
# committed; that means GET_MESH / print-path consumers see the
# corrected interpolated surface, not the raw probed one.
```

And its wrap (`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:109-121`):

```python
        orig_set_mesh = bed_mesh.set_mesh
        fc = self

        def wrapped_set_mesh(mesh):
            if mesh is not None:
                try:
                    fc._apply_to(mesh)
                except Exception:
                    logging.exception(
                        "bed_mesh_fall_comp: failed to apply compensation")
            return orig_set_mesh(mesh)

        bed_mesh.set_mesh = wrapped_set_mesh
```

Here is the cross-check, the crux of the chapter. In upstream Klipper's
`BED_MESH_CALIBRATE`, **`probe_finalize` runs before `set_mesh`** — the matrix must be
finalized before a mesh can be installed from it. Therefore:

- outlier (wraps `probe_finalize`) fires **before** fall-comp (wraps `set_mesh`),
- which reproduces the monolith's L18608 (outlier) **before** L20187/20304 (fall-comp),
- **with no explicit ordering code in either extra.** The order is an emergent
  consequence of *hook choice*. Wrap the earlier hook for the earlier stage; the
  framework's own event order does the sequencing for you.

That is precisely the claim the deliverable grades CONFIRMED
(`deliverables/prtouch_v3.md:703-707`):

```text
   - **Orchestration order CONFIRMED to match**: Creality's cmd_BED_MESH_CALIBRATE runs
     probe-grid → `probe_outlier_check` → `bed_mesh_fall_comp_diagonal` → `_axis` →
     final mesh install; my integration's hook chain (`load_cell_outlier_check` on
     `bmc.probe_finalize`, then `bed_mesh_fall_comp` on `BedMesh.set_mesh`) preserves
     outlier→fall-comp and diagonal→axis ordering.
```

### The sub-order inside one hook

The line-grep also said **diagonal (20187) before axis (20304)**. But *both* of those are
inside the *same* port extra (`bed_mesh_fall_comp`), wrapping the *same* hook
(`set_mesh`). Hook choice cannot order two stages that share a hook — so this sub-order
must be enforced *explicitly*, inside the extra. And it is, in `_apply_to`
(`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:133-138`):

```python
        new_probed = [list(row) for row in probed]
        if self.diagonal:
            new_probed = self._apply_diagonal(new_probed)
        if self.axis:
            new_probed = self._apply_axis(new_probed)
        if self.add_comp:
            new_probed = self._apply_band(new_probed)
```

`_apply_diagonal` is called before `_apply_axis` — the same straight-line ordering the
monolith uses, now living in *one* small function where it is visible and reviewable. This
is the key distinction of the whole chapter: **cross-hook order is structural (free, from
hook choice); same-hook order is explicit (must be coded, line by line, like the
monolith).** The findings doc states both halves
(`scratch/transcriptions/workflow_findings_2026-05-28.md:201-207`):

```text
**Order that matters for the mainline integration:** `probe_outlier_check` (L18608)
runs BEFORE `bed_mesh_fall_comp_*` (L20187/20304), and fall-comp runs on the built
matrix before the final mesh install. My port preserves this: `load_cell_outlier_check`
wraps `bmc.probe_finalize` (fires when the matrix is built) and `bed_mesh_fall_comp`
wraps `BedMesh.set_mesh` (fires at install, i.e. after probe_finalize) — so
outlier → fall-comp ordering is correct. **diagonal runs before axis** — my port
applies them in that order too.
```

---

## 6. Diagram — two timelines, order preserved

The Creality orchestrator's inline call sequence (left, by decomp line number) beside the
port's hook-firing order (right). Solid vertical arrows are *time within each world*;
dashed horizontal arrows map each Creality stage to the port event that reproduces it.
The dashed box marks the one place order is *not* free (two stages under one hook) and
must be coded.

```{mermaid}
flowchart TB
  subgraph CR["Creality orchestrator — FUN_000ddc1c (inline, by line)"]
    direction TB
    C0["L6613  isCalibrateFlg = True (begin)"]
    C1["L18608  probe_outlier_check"]
    CL1["L18990  log: target_temp is %s"]
    CL2["L20099  log: use comp mesh !!!"]
    C2["L20187  bed_mesh_fall_comp_diagonal"]
    C3["L20304  bed_mesh_fall_comp_axis"]
    C4["L29798  prec_get_zeor_z (precise final Z)"]
    C0 --> C1 --> CL1 --> CL2 --> C2 --> C3 --> C4
  end

  subgraph PT["Mainline port — independent opt-in extras (by hook fire order)"]
    direction TB
    P0["BED_MESH_CALIBRATE begins"]
    P1["probe_finalize fires<br/>→ load_cell_outlier_check._check_and_reprobe"]
    P2["set_mesh fires<br/>→ bed_mesh_fall_comp._apply_to"]
    subgraph SAMEHOOK["one hook, explicit sub-order"]
      direction TB
      P2a["_apply_diagonal"]
      P2b["_apply_axis"]
      P2a --> P2b
    end
    P3["probe Z (precise final Z)"]
    P0 --> P1 --> P2 --> SAMEHOOK --> P3
  end

  C1 -. "wraps probe_finalize (earlier hook)" .-> P1
  C2 -. "wraps set_mesh (later hook)" .-> P2a
  C3 -. "same extra, same hook → coded order" .-> P2b
  C4 -. "final Z probe" .-> P3

  style SAMEHOOK fill:#E69F00,color:#000
  style P1 fill:#117733,color:#fff
  style P2 fill:#117733,color:#fff
```

Read the figure as the proof: the cross-hook edges (C1→P1, C2→P2) preserve order
**structurally** because `probe_finalize` is an earlier upstream event than `set_mesh`;
the amber box (C2,C3 → P2a,P2b) is the *only* place order had to be written out, because
both stages share `set_mesh`.

---

## 7. Recreate-anywhere recipe

The target changes; the two moves do not.

1. **Identify the orchestrator and confirm its identity.** Find the top-level routine that
   sequences the stages you're porting (here: the `__pyx_pw` arg-parser tail-called into
   `FUN_000ddc1c`, `deliverables/prtouch_v3.md:519-522`). Confirm by its name string /
   gcode command, not by guessing.
2. **Render it even if it's too big.** A 32k-line function may exceed your decompiler's
   default limits — raise them (Ghidra: `DecompileOptions.setMaxPayloadMBytes`,
   `ghidra_scripts/DumpThunksAndRetryDecomp.java`) rather than giving up. You need the
   *whole* body so call sites aren't truncated.
3. **Make the call sites grep-able.** Recover names first (RE-301 ch.3) and annotate the
   decomp inline, so each method call carries its identifier. In Cython that's
   `__Pyx_GetAttrStr(self, DAT_xxxx/*=name*/)`; in a C++ vtable target it's an indirect
   call through a named vtable slot; in a C target it's a direct `CALL name`.
4. **Grep the call sites in line order.** `grep -nE '<stage-name-alternation>' file` —
   grep emits in file order, so the output *is* the execution order along the dominant
   path. Add the log-string grep (`§4`) as an independent ordering anchor.
5. **Build the ordered call-graph table.** Line number → stage. Note the invariants that
   matter for correctness (X before Y) and *why* each matters.
6. **Map each stage to a port hook.** For each stage pick the upstream hook that fires at
   that stage's moment. **Order stages across hooks by choosing the right hook;** they
   sequence themselves.
7. **For stages that must share a hook, code the order explicitly** and put it in *one*
   reviewable function (`§5`, `_apply_to`). Two extras wrapping the *same* hook would need
   an explicit priority (see Pitfalls) — prefer one extra owning both ordered stages.
8. **Cross-check and grade.** Two evidence classes (decomp line order + framework hook
   order) agreeing on the sequence is a CONFIRMED order claim; a runtime trace
   (`klippy.log` stage markers) is the third class that promotes it past any doubt.

**What changes off-target.** *No name annotations yet* → you grep raw `FUN_`/`CALL`
targets and resolve them after. *Direct calls instead of attribute lookups* (a plain C
orchestrator) → grep the `CALL`/`bl` mnemonics; line order still proxies execution order.
*Vtable/computed dispatch* (C++/Swift) → the call site names a slot, not a function;
recover the slot→impl map first (Vol 401), then grep slot uses. *No hook framework in
your port* (you're writing a fresh monolith) → you don't *have* the order problem; you
keep the inline sequence, and this chapter's value is just the recovery half (§3–4).

---

## 8. Pitfalls

- **Line order ≠ execution order inside conditionals.** The grep gives the order along
  the *dominant straight-line path*. A stage guarded by an `if` may not run, and a stage
  inside a loop runs many times. The findings doc flags exactly this caveat —
  *"deep-nested-branch order may differ slightly"*
  (`scratch/transcriptions/workflow_findings_2026-05-28.md:181`). *Symptom:* two stages
  that look adjacent by line are actually on mutually-exclusive branches. *Fix:* for any
  invariant you'll rely on, read the ~20 lines around *both* call sites to confirm
  they're on the same path (as we did for the `if (... == 0x0)` error-check texture in
  §2), and corroborate with a log-string anchor (§4) or a runtime trace.

- **Two extras wrapping the SAME hook have *undefined* relative order.** Cross-hook order
  is free; *same-hook* order is not. If you had split diagonal and axis into two separate
  extras both wrapping `set_mesh`, their fire order would depend on **load order**
  (whichever installed its wrapper last runs first or last, depending on wrap direction)
  — an accident, not a contract. *Symptom:* correct order on your machine, wrong order on
  someone else's after a config reorder. *Fix:* either keep co-ordered stages in **one
  extra** with an explicit sequence (what the port does, §5), or add an explicit priority
  mechanism so the order doesn't ride on load order.

- **Wrap direction silently flips before/after.** `wrapped(): orig(); mystuff()` runs your
  code *after* the original; `wrapped(): mystuff(); orig()` runs it *before*. Both port
  wraps here run the original first then their addition (`load_cell_outlier_check.py:114`
  `orig(positions)` then `_check_and_reprobe`), matching "fire when the matrix is built."
  *Symptom:* your stage runs against stale/empty data because you ran before the hook's
  own work. *Fix:* decide before/after deliberately and document it next to the wrap, as
  both extras do.

- **Trusting a single ordering class.** The call grep alone is one evidence class; a
  misread or a branch could fool it. *Symptom:* an order claim resting only on "line A <
  line B." *Fix:* triangulate — the `[BED_MESH_FALL_COMP]` log strings (§4) are an
  independent class; a `klippy.log` stage-marker trace is a third. Two agreeing →
  CONFIRMED (ch.1).

- **Grepping the un-annotated decomp.** Before name recovery, `DAT_0015d604` means nothing
  and the call site is invisible. *Symptom:* your grep returns nothing useful on a 32k-line
  file. *Fix:* annotate first (RE-301 ch.3 / `scripts/annotate_decomp.ps1`), then grep the
  `/*=name*/` comments.

---

## 9. Exercise

Use only files in this repo; cite line numbers as you go.

1. **Recover the full firing order of the four mesh-stage steps.** Run the §3 grep
   yourself on
   `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c` and
   confirm you get the four lines `18608 / 20187 / 20304 / 29798`. Write the firing order
   as a list: *(outlier, diagonal, axis, precise-Z)*. Then widen the alternation to also
   match `get_regional_cal_data` and `set_mesh` and re-derive the longer table in
   `scratch/transcriptions/workflow_findings_2026-05-28.md:184-199` — does your grep's line
   order reproduce the table's row order?

2. **For each of the four stages, name the port hook (or lack of one) that reproduces its
   position, and argue whether the hook choice *guarantees* the order.**
   - *outlier* → wraps `probe_finalize` (`load_cell_outlier_check.py:106-110`). Argue why
     "earlier hook" guarantees it runs before fall-comp.
   - *diagonal* and *axis* → **same** extra, **same** hook (`set_mesh`,
     `bed_mesh_fall_comp.py:109`). Argue why hook choice *cannot* order these two, and
     point to the line that *does* (`bed_mesh_fall_comp.py:133-136`).
   - *precise-Z* → which mainline mechanism reproduces L29798's "probe Z last"? (Hint: it's
     not one of these two extras — see `load_cell_g28_precise.py` and the port-divergence
     table, `scratch/transcriptions/workflow_findings_2026-05-28.md:173`.)

3. **Design the same-hook hazard.** Suppose a future contributor splits `diagonal` and
   `axis` into *two separate* extras, each wrapping `set_mesh`. Write down (a) what
   determines their relative fire order now, (b) a concrete config/load-order change that
   would silently flip diagonal and axis, and (c) the minimal explicit-priority mechanism
   that would make the order a contract again. Compare your answer to why the actual port
   keeps both curves in *one* extra.

4. **Promote the order claim to a third class.** The order is currently CONFIRMED by two
   *static* classes (call grep + log strings). Design the read-only runtime A/B on the live
   `k2plus` that would supply a *behavioral* third class: which `klippy.log` markers, in
   what order, would prove outlier-before-fall-comp at runtime? (You already have the anchor
   strings — `[BED_MESH_FALL_COMP] ...` — from §4.) State what observation would *refute*
   the order.

> **Checkpoint:** you can take a 32k-line orchestrator you cannot read in full, recover the
> execution order of its named stages with a single line-ordered call-site grep
> (corroborated by log-string anchors), and *prove* a decomposed, hook-based port
> reproduces that order — distinguishing the order you get for free from hook choice
> (cross-hook) from the order you must write out by hand (same-hook). Next: feeding this
> static order claim to the bench, where a runtime trace turns CONFIRMED-by-two-static-classes
> into CONFIRMED-by-behavior (Vol PhD).
