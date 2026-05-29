# RE 401 · Chapter 3 — From Skeleton to Spec: Reconstructing the Ordered Call Graph

> **Objective.** After this chapter you can take the landmark *outline* of a giant
> function (Ch. 1's frame + Ch. 2's catalog of named call sites) and turn it into a
> **deliverable-grade orchestration spec**: a line-ordered call graph in which every
> step is a real, cited line of the decompile, every edge is correctly classified as
> either a *method dispatch* or a *direct closure call*, and the whole thing ships with
> an **honest caveat** about the one thing source-line order cannot prove — execution
> order through deeply nested branches. You will produce the artifact that a
> re-implementer can actually port against, and you will know precisely how far to
> trust it.

---

## 1. Concept

Chapter 1 fixed the *frame* of `FUN_000ddc1c` (= `PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE`):
boundary, declaration wall, body, epilogue. Chapter 2 walked the *body* by landmarks —
the named `__Pyx_GetAttrStr(self, "…")` lookups, the gating log strings, the MCU sends —
and produced a table of "here are the interesting call sites, and here is roughly where
each one is." That table answers **WHAT happens**. It does not yet answer **WHEN**.

The move this chapter teaches is the bridge from *what* to *when*: **order the landmarks
by source line and call the result a hypothesis about execution order.** This is the
cheapest reconstruction of control flow that exists — you don't trace data flow, you
don't model the branch tree, you just read the line numbers off your landmark table and
sort. And it is *usually right*, because a decompiler emits statements in roughly the
order the compiler laid them out, which is roughly the order the source wrote them.

But "usually right" is not "proven," and a textbook-grade spec says exactly which it is.
The two hard truths that make this a *skill* and not just a `sort`:

1. **A method call in Cython output is not an edge — it is two operations.** A Python
   `self.foo(x)` compiles to an **attribute lookup** that *resolves* the bound method
   (`__Pyx_GetAttrStr(self, "foo")` → a `PyObject *`), followed *later* (often many
   lines later, after arguments are built) by a **call** of that object
   (`__Pyx_PyObject_CallOneArg(method, x)`). So the `FUN_` you see at the call site is a
   *generic CPython dispatcher*, never `FUN_<address-of-foo>`. The **name** of the method
   lives in the recovered `DAT_` string from RE 301, *at the lookup*, not at the call.
   The only call sites that are genuine direct `FUN_<addr>` edges are **nested-local
   closures** — functions Cython defined *inside* the method, which it can call directly
   because it knows their address. Telling these two apart is what makes your call graph
   *correct* rather than merely *plausible*.

2. **Line order ≠ execution order in deeply nested code.** A landmark at L20187 textually
   precedes one at L20304, but if L20187 lives inside a branch that the L20099 gate can
   skip, the *runtime* sequence diverges from the *textual* sequence. In a 32,592-line
   function nested 30 braces deep, you cannot eyeball the full predicate tree. So the
   reconstruction is a **strong first approximation**, and the deliverable must say so —
   in writing, attached to the artifact, every time.

The transferable principle: **a line-ordered call graph is a testable hypothesis, and
its honesty is part of the deliverable.** You reconstruct the order, you classify every
edge, you cite every line, and then you write the one sentence that keeps the next
reader from over-trusting it.

---

## 2. The honesty framing this chapter preserves

Before any reconstruction, read the actual caveat that ships with the real artifact.
This is the lead-in to the orchestration table in the findings doc — the exact words the
RE author chose, and the reason they chose them:

```text
## cmd_BED_MESH_CALIBRATE orchestration sequence (FUN_000ddc1c, 32,592 lines)

Recovered by call-site grep on the annotated decomp (the multi-agent extraction
of this fn failed — agents couldn't summarize 5.5k-line blind chunks — so this is
the solo line-ordered call graph; deep-nested-branch order may differ slightly).
Real method calls are attribute lookups (`__Pyx_GetAttrStr(self, "name")`), not
direct `FUN_` calls — only the nested-local closures call directly.
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:176-182`

Notice three things this five-line preamble does, all of which you will reproduce:

- **It states the method.** "call-site grep on the annotated decomp." Not intuition —
  a mechanical scan for the named landmarks (the RE 301 / Ch. 2 annotations) across the
  one file. Reproducible.
- **It states why the *better* method failed.** The Masters-level play (RE Masters Ch. 5,
  carving a mega-function into agent-readable work units) was to fan the function out to
  multiple agents and have them summarize chunks; it *failed here* because 5.5k-line blind
  chunks are not summarizable without the frame. So the author **fell back** to the solo line-order scan and *said so*. The
  caveat is not hand-wringing; it is a record of which tool was used and which was
  abandoned.
- **It pre-states the two hard truths from §1** — "deep-nested-branch order may differ
  slightly" (truth #2) and "real method calls are attribute lookups … only the
  nested-local closures call directly" (truth #1). The spec leads with its own limits.

This is the bar. A reconstructed call graph that *doesn't* carry these three sentences is
not wrong, but it is **dishonest about its confidence**, and that is the failure mode
this chapter exists to prevent.

---

## 3. The two call shapes, read verbatim off the decompile

You cannot order edges you can't classify. So first, look at both shapes in the *actual*
file, with enough surrounding lines to see how they differ structurally.

### 3.1 Method dispatch — attribute-lookup-then-call

This is the overwhelmingly common shape. Here is the `probe_outlier_check` landmark
(table row `L18608`) with its lead-in — the cleanup of the previous step, then the
lookup:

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

Read it with the RE 301 annotations applied. `FUN_00026ad8` is `__Pyx_GetAttrStr` (the
thunk recovery from RE 301 Ch. 4); its first argument `*(undefined4 *)(local_a0 + 0x10)`
is `self` reached through the closure cell at `local_a0+0x10` (the same `self` handle
Ch. 1 pinned); its second argument is the **recovered name** `DAT_0015d604` =
`probe_outlier_check`. So this line is:

```python
_tmp = self.probe_outlier_check          # bind the method object — NOT a call yet
if _tmp is None: ...                      # the AttributeError guard
```

**No method body runs here.** This line *resolves* the bound method into
`pppppppuVar23`/`local_48`; the actual invocation (a later `__Pyx_PyObject_Call…`)
happens after the argument tuple is built. For call-graph purposes, **the lookup line is
the landmark** — it carries the name, and it is where the step "begins" in source order.

You see the call half of the same pattern a couple thousand lines later at the
`use comp mesh` gate (§3.3): there the `FUN_` *is* the dispatcher
(`__Pyx_PyObject_CallOneArg`) and the method object is in a register. Lookup carries the
*name*; call carries the *arguments*. Keep the landmark on the lookup.

### 3.2 Direct closure call — a genuine `FUN_<addr>` edge

Now the *other* shape — the one that looks like a real edge because it **is** one. The
`get_regional_cal_data` landmark (table row `L11489`):

```c
                                                          FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                          if (puVar16 == &_Py_NoneStruct) {
                                                            local_c0 = (undefined4 *******)0x0;
                                                            /* … five more null-inits … */
                                                            goto LAB_000e0d4c;
                                                          }
                                                          pppppppuVar2 = (undefined4 *******)
                                                                         FUN_000570c0(local_c4,
                                                  local_94);
                                                  if (pppppppuVar2 == (undefined4 *******)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:11478-11491`
> (five identical `local_xx = …0x0;` null-inits elided inside the `if` block)

Look at the difference from §3.1. There is **no `__Pyx_GetAttrStr`, no `DAT_` name, no
`self`**. It is a bare `FUN_000570c0(local_c4, local_94)` — a *concrete address* called
directly with two positional arguments. That is the fingerprint of a **nested-local
function**: Cython defined `get_regional_cal_data` *inside* `cmd_BED_MESH_CALIBRATE`, so
it knows the callee's address at compile time and emits a direct call, exactly like any
ordinary C function call.

How do we know `FUN_000570c0` *is* `get_regional_cal_data` and that it's nested inside
this method? Because it was decompiled separately, and its own qualname literal says so:

```c
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data"
               ,uVar21,uVar14,"klippy/extras/prtouch_v3_wrapper.py");
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000570c0@000570c0.c:1463-1464`
> (the same qualname recurs at L3970-3971 and L5868 — every error/exception epilogue in
> the closure re-emits it)

The **dotted qualname** is the proof: `…PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data`
— the `cmd_BED_MESH_CALIBRATE.` segment in the middle means this function is *lexically
nested inside* the calibrate handler. That is precisely the class of call that compiles
to a direct `FUN_` edge. (RE 301 Ch. 3 §2 met this exact pattern at the *wrapper* level —
landmark #7, the `__pyx_pw` arg-parser tail-calling the impl by a computed address; here
it's the *closure* level, but the tell is the same: a `FUN_`/computed address with no
attribute lookup in front of it.)

So the classification rule, stated mechanically:

| You see… | It is… | Landmark line | Name comes from |
|---|---|---|---|
| `FUN_…/*=__Pyx_GetAttrStr*/(self, DAT_xxx/*=name*/)` | a **method dispatch** (resolve, then call later) | the **lookup** line | the `DAT_` annotation |
| a bare `FUN_<addr>(args)` with no preceding `GetAttrStr`/`DAT_` name | a **direct nested-closure call** | the **call** line | the callee's own qualname literal |

### 3.3 The gate that proves fall-comp is conditional

One more verbatim span, because it is the linchpin of the §1 truth #2 ("line order ≠
execution order"). Between the mesh-build landmarks and the fall-comp landmarks sits a
log call whose *text* is the gate:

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

This is the call-half of a method dispatch (the bound logger is in `local_5c`,
resolved earlier; `FUN_00030290` = `__Pyx_PyObject_CallOneArg` is the dispatcher), and
its single argument is the recovered string literal
`DAT_0015ec4c` = `[BED_MESH_FALL_COMP] use comp mesh !!!`. The log fires *inside an `if`*
(`if (local_54 == 0x0)`). That `if` is the structural proof that **the fall-comp branch
is conditional, not unconditional**: there is a path that logs "use comp mesh !!!" and
proceeds to fall-comp, and an `else` path that does something else. So when your
line-ordered table lists `L20099 [use comp mesh]` immediately before `L20187
fall_comp_diagonal`, that adjacency is *textual* — at runtime, fall-comp only runs *if
the gate is taken*. (The bench observation that the gate is chamber-temperature-dependent
is recorded in the port; see §6.) This single `if` is why the chapter's whole second half
exists.

---

## 4. The reconstructed artifact — the ordered call graph, every row cited

Now assemble it. The method is exactly what the preamble (§2) claimed: scan the one
annotated file for the named landmarks (the `DAT_`/string annotations from RE 301 and the
closure qualnames), read each one's line number, and sort ascending. Here is the real
result — the orchestration table from the findings doc, reproduced verbatim:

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

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:184-199`

Every row is verifiable against the decompile, and several we have already opened in this
chapter:

- **L11489** `get_regional_cal_data` — the direct closure edge of §3.2, confirmed by the
  bare `FUN_000570c0(...)` call and the nested qualname.
- **L13010** `high_low_temp_leveling` — a method dispatch; open it and you see the
  §3.1 shape exactly:
  ```c
                                                      pppppppuVar2 = (undefined4 *******)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                                   (local_a0 + 0x10)
                                                                                  ,DAT_0015cfbc/*=high_low_temp_leveling*/);
  ```
  > Source: `…RETRY_FUN_000ddc1c@000ddc1c.c:13007-13010`

  `self.high_low_temp_leveling` resolved by name — a config/attribute the *two-temp
  branch* reads. (This is the branch flagged elsewhere as the `high_low_temp_leveling`
  refute→infer arc, deliverable `prtouch_v3.md` §4.)

  > **UPDATE (2026-05-29):** the "two-temp branch" label above was the working story at
  > the time of writing and has since been **refuted**. The L13010 attribute read is real
  > and it *does* fork the path (so this chapter's whole point — that a single landmark
  > line can be a runtime fork — stands and is in fact vindicated). But the fork is **not**
  > two-temp-vs-single-temp leveling. `high_low_temp_leveling` is a **probe-traversal-ORDER
  > toggle**: it picks the serpentine raster orientation (Y-major when false; X-major,
  > axes transposed, when true *and* `heater_bed.target_temp < 80` — the `0x50`/`Py_LT`
  > test, else it falls straight back into the false-arm code). It does not gate leveling
  > and does not change which (x, y) points are probed — only their *visit order*. The
  > full verified mechanism (`FUN_000ddc1c`, `LAB_000e29a8`, `DAT_0015dbe0`) and the
  > "honest endpoint reopens" lesson it carries live in PhD Ch. 12 §7a; see also
  > deliverable `prtouch_v3.md` §10 item 7. Read this chapter's two-temp framing as an
  > honest historical snapshot of what the landmark scan could see at the time.
- **L18608** `probe_outlier_check` — the §3.1 lead-in we read line for line.
- **L20099 / L20187 / L20304** — the gate (§3.3) and the two fall-comp dispatches. Both
  fall-comp rows are method dispatches; verbatim:
  ```c
                                                  pppppppuVar2 = (undefined4 *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                               (local_a0 + 0x10),
                                                                              DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/);
  ```
  > Source: `…RETRY_FUN_000ddc1c@000ddc1c.c:20184-20187`
  ```c
                                                  pppppppuVar2 = (undefined4 *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                               (local_a0 + 0x10),
                                                                              DAT_0015d078/*=bed_mesh_fall_comp_axis*/);
  ```
  > Source: `…RETRY_FUN_000ddc1c@000ddc1c.c:20301-20304`

  `diagonal` (L20187) resolves before `axis` (L20304) in source order → **diagonal runs
  before axis**. That ordering survives into the port (§6).

That table is the **deliverable of this chapter**: a line-ordered call graph in which
every step is a cited line, every edge classified (method dispatch vs nested closure),
and the gate that conditionalizes the fall-comp tail is identified.

### The "Order that matters" paragraph — distilling the load-bearing edges

A 14-row table is not yet a *spec*; a re-implementer needs to know **which orderings are
load-bearing** versus incidental. The findings doc distills exactly that:

```text
**Order that matters for the mainline integration:** `probe_outlier_check` (L18608)
runs BEFORE `bed_mesh_fall_comp_*` (L20187/20304), and fall-comp runs on the built
matrix before the final mesh install. My port preserves this: `load_cell_outlier_check`
wraps `bmc.probe_finalize` (fires when the matrix is built) and `bed_mesh_fall_comp`
wraps `BedMesh.set_mesh` (fires at install, i.e. after probe_finalize) — so
outlier → fall-comp ordering is correct. **diagonal runs before axis** — my port
applies them in that order too.
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:201-207`

Two orderings are load-bearing, and the table is what proves both: **outlier (L18608) →
fall-comp (L20187/20304)** and **diagonal (L20187) → axis (L20304)**. Everything else in
the table is context. *That* is the step from "ordered list" to "orchestration spec":
naming the edges that a port must honor.

---

## 5. The diagram — where textual order and execution order diverge

The whole point of the caveat is that the left column (what you reconstructed) and the
right column (what actually runs) are *not the same picture*. Draw them side by side so
the divergence is visible, not just asserted.

```{mermaid}
flowchart TB
    subgraph TXT["TEXTUAL line order (what the line-ordered scan gives you)"]
        direction TB
        T1["L6613  self.isCalibrateFlg = True"]
        T2["L8079  bed_mesh.set_mesh (clear/init)"]
        T3["L11489 get_regional_cal_data(...)  ◇ direct FUN_000570c0 (nested closure)"]
        T4["L13010 self.high_low_temp_leveling  ● GetAttrStr dispatch"]
        T5["L18608 self.probe_outlier_check(...)  ● GetAttrStr dispatch"]
        T6["L19483/19657/19795 build_mesh / set_mesh (matrix assembled)"]
        T7["L20099 log '[BED_MESH_FALL_COMP] use comp mesh !!!'"]
        T8["L20187 self.bed_mesh_fall_comp_diagonal  ● dispatch"]
        T9["L20304 self.bed_mesh_fall_comp_axis  ● dispatch"]
        T10["L29798 self.prec_get_zeor_z(...) (final Z)"]
        T1 --> T2 --> T3 --> T4 --> T5 --> T6 --> T7 --> T8 --> T9 --> T10
    end

    subgraph EXE["EXECUTION structure (what the branches actually allow)"]
        direction TB
        X1["isCalibrateFlg = True"]
        X2["set_mesh clear/init"]
        X3{"high_low_temp_leveling?<br/>(L13010 attr read)"}
        XH["two-temp path<br/>(chamber_temp vs start_print_temp)"]
        XL["single-temp path"]
        X5["probe_outlier_check → reprobe (L18608)"]
        X6["build_mesh: assemble matrix (L19483/19657/19795)"]
        XG{"L20096  if (local_54 == 0)<br/>'use comp mesh !!!' gate (L20099)"}
        X8["fall_comp_diagonal (L20187)"]
        X9["fall_comp_axis (L20304)"]
        XSKIP["else: skip fall-comp<br/>(no comp applied)"]
        X10["prec_get_zeor_z final Z (L29798)"]
        X1 --> X2 --> X3
        X3 -->|true| XH
        X3 -->|false| XL
        XH --> X5
        XL --> X5
        X5 --> X6 --> XG
        XG -->|"gate taken"| X8 --> X9 --> X10
        XG -->|"gate NOT taken"| XSKIP --> X10
    end

    T7 -. "the adjacency L20099→L20187 is TEXTUAL only;<br/>at runtime it is GATED (the if at L20096)" .-> XG
    T4 -. "a single line in the scan;<br/>at runtime it FORKS the path" .-> X3
```

The left column is a clean chain — that is the seductive lie of a line-ordered scan. The
right column shows the two places the chain is actually a *tree*: the
`high_low_temp_leveling` read at L13010 forks the path (two-temp vs single-temp), and the
`if (local_54 == 0)` at L20096 gates the entire fall-comp tail behind "use comp mesh".
Where the dotted arrows land is *exactly* where "deep-nested-branch order may differ
slightly" cashes out: a re-implementer who treats the left column as gospel would apply
fall-comp unconditionally and fork nothing. The diagram is the picture the one-sentence
caveat is compressing.

> **UPDATE (2026-05-29):** the L13010 fork is real — this diagram's lesson (a single
> scanned line can be a runtime *tree*) holds. But the fork's two arms are **not**
> "two-temp vs single-temp" leveling, as the `X3`/`XH`/`XL` labels guessed. The branch
> is now RESOLVED as a **probe-traversal-ORDER toggle** (Y-major serpentine vs X-major,
> axes transposed, behind a `target_temp < 80` test); both arms probe the **same** (x, y)
> set, so the divergence the flag introduces is in probe *visit order*, not in the mesh
> result. Notice what this teaches that is *more* useful than the original guess: the
> divergence a fork hides may be invisible to the obvious observable (here the mesh log
> is identical for both arms — see PhD Ch. 12 §7a for why every bench A/B saw nothing).
> A line-ordered scan correctly flagged the fork *as* a fork; identifying *what* it forks
> took the line-by-line read of both arms, not the call-graph reconstruction. The arm
> labels here are a faithful snapshot of the then-current (and wrong) characterization;
> the fork itself was correctly placed.

---

## 6. The ordering, encoded in the port (and the caveat, encoded too)

A reconstructed spec earns its keep when something is built from it. The mainline port
`bed_mesh_fall_comp.py` is built from exactly this call graph, and — crucially — it
**carries the caveat forward into the code**, which is the discipline this chapter is
selling. The module header:

```python
# Two curves are supported, applied in order (algorithms verified against
# the decompiled Creality functions — see deliverables/prtouch_v3.md §10.9
# and scratch/transcriptions/workflow_findings_2026-05-28.md §8/§9):
#
#  1) `diagonal:` a comp vector. The probed matrix is rotated 90° (np.rot90),
#     ...
#  2) `axis:` a comp vector applied as a PER-COLUMN constant. ...
```

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:11-22`

"applied in order" — diagonal then axis — is the L20187→L20304 edge from §4, now a hard
constraint on the implementation:

```python
        if self.diagonal:
            new_probed = self._apply_diagonal(new_probed)
        if self.axis:
            new_probed = self._apply_axis(new_probed)
```

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:133-136`

And the **outlier → fall-comp** edge (L18608 before L20187) is encoded by *where the
hooks attach*: outlier-check wraps `probe_finalize` (matrix-built time) and fall-comp
wraps `set_mesh` (install time, strictly later). The header pins the hook point:

```python
# Hook point: `BedMesh.set_mesh(z_mesh)` (verified at bed_mesh.py:137).
# We wrap it so the corrections are applied just before the mesh is
# committed; ...
```

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:39-42`

Now the part most engineers skip and this chapter insists on: **the gate from §3.3 is
preserved as an explicit, honest divergence note in the port** — the reconstruction's
caveat, carried all the way into the shipped code:

```python
# NOTE (bench-observed 2026-05-28): on the stock firmware fall-comp is GATED on
# chamber temperature — it only applies when chamber_temp_now > start_print_temp
# (i.e. during a real enclosed, chamber-heated print), not on a standalone or
# bed-only-heated BED_MESH_CALIBRATE. This module applies the correction
# unconditionally whenever the section is configured; that's a deliberate
# simplification for the mainline port (opt-in via printer.cfg). If you want
# bug-for-bug parity, gate _apply_to() on your chamber sensor vs a start-temp.
```

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:31-37`

Trace the lineage: the `if (local_54 == 0)` at decomp L20096, guarding the
`use comp mesh !!!` log at L20099 (§3.3), became "fall-comp is GATED" in the bench
observation, became a `NOTE` that tells the next maintainer the port deliberately drops
the gate and *how to put it back*. That is what it looks like when a line-order
reconstruction is shipped **honestly**: the one thing line-order couldn't prove
(execution-order through the gate) is the one thing the code comment flags.

---

## 7. Recreate-anywhere recipe

The target (Cython/CPython, ARM PIE, Ghidra) fixes the *idioms*; the procedure is
general. To turn a landmark outline into an ordered call-graph spec on any target:

1. **Annotate first (RE 301), frame first (Ch. 1), catalog landmarks (Ch. 2).** You
   cannot order what you cannot name. Have the `DAT_ → identifier` and `FUN_ → runtime`
   maps applied to the dump before you start.
2. **Scan the *one* annotated file for the named call sites.** Mechanically (grep for the
   recovered names / strings), not by reading. Record each landmark's **source line**.
   This is the cheap, reproducible step the preamble (§2) means by "call-site grep."
3. **Classify every call site as dispatch vs direct edge** (§3, the table). On
   Cython/CPython: `GetAttrStr(self, "name")`-then-call = method dispatch, landmark on the
   *lookup*; bare `FUN_<addr>(args)` = nested closure, confirm via the callee's qualname.
   On C++: a vtable load (`call [rax+0x18]`) is dynamic dispatch; a direct `call FUN_…`
   is a non-virtual/static call. On Go: interface calls go through an itab; direct calls
   are static. *The taxonomy changes; the "indirect-named vs direct-address" split does
   not.*
4. **Sort by source line → the first-approximation order.** This is your hypothesis.
5. **Find the gates that fork it.** Walk the brace/indent structure around each landmark
   for the enclosing `if`/`switch`/loop. Each landmark inside a conditional is a place
   textual order and execution order can diverge (§3.3, §5). At minimum, identify gate
   *log strings* and *attribute reads that select a path* (here: `use comp mesh`,
   `high_low_temp_leveling`).
6. **Distill the load-bearing edges** ("Order that matters", §4): which orderings a
   re-implementer MUST honor, separated from incidental adjacency.
7. **Write the caveat and ship it with the artifact.** State the method, state the
   *better* method you didn't/couldn't use and why, and state that deep-nested-branch
   order is a hypothesis. If you build from the spec, **encode the caveat in the code**
   (§6) — a `NOTE` at the place the unproven ordering lives.

What changes off-target: a **fully-settled decompile** (Ch. 1 §7's `cmd_AUTO_APAX`) makes
the branch structure easier to read, shrinking the §5 divergence risk; a function with
**few conditionals** makes line-order nearly exact; a **switch-heavy state machine** makes
line-order nearly useless (every case is reachable in any order) and forces you to model
the dispatch table instead. Non-refcounted runtimes drop the `Py_*DECREF` lead-in/lead-out
that currently brackets each landmark — you'll key off different boilerplate.

---

## 8. Pitfalls

- **Recording the call site, not the lookup, for a method dispatch.** The `FUN_` at the
  call (`__Pyx_PyObject_CallOneArg`) is a *generic dispatcher* shared by thousands of call
  sites — it carries no name. Symptom: your table row says "calls `__Pyx_PyObject_Call2Args`"
  and you've lost which method. Fix: the landmark is the `GetAttrStr(self, DAT_xxx)` line;
  the `DAT_` annotation is the name (§3.1).

- **Mistaking a nested-closure edge for a method, or vice-versa.** A bare `FUN_000570c0(…)`
  with no `GetAttrStr` is *not* an unnamed method — it's a direct call to a lexically-nested
  function whose name is in its own qualname literal (§3.2). Symptom: you mark L11489 as
  "unknown method" and miss that it's `get_regional_cal_data`. Fix: open the callee; read
  the dotted qualname; the `.cmd_BED_MESH_CALIBRATE.` segment proves the nesting.

- **Presenting line order as execution order without the caveat.** This is *the* failure
  mode. Symptom: your spec implies fall-comp always runs because L20099 precedes L20187 —
  but L20096 gates it (§3.3). Fix: identify the enclosing conditionals (§5), and ship the
  one-sentence caveat (§2) every time.

- **Over-trusting that a multi-agent / automated extraction "covered" the function.** The
  real extraction *failed* on this function ("agents couldn't summarize 5.5k-line blind
  chunks", §2) and was replaced by the solo scan. Symptom: you cite an automated summary
  that silently dropped a branch. Fix: when the better tool fails, *say it failed* and
  state the fallback — the honesty is the deliverable.

- **Treating the gate as an implementation detail to "clean up" in the port.** The
  chamber-temperature gate is *behavior*; dropping it silently changes when compensation
  applies. Symptom: a port that compensates on a bed-only `BED_MESH_CALIBRATE` where the
  firmware wouldn't. Fix: encode the divergence as a `NOTE` with the path back to parity
  (§6, `bed_mesh_fall_comp.py:31-37`).

---

## 9. Exercise

You have the annotated dump
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`), the
orchestration table (`scratch/transcriptions/workflow_findings_2026-05-28.md:184-199`),
and the closure dump
(`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000570c0@000570c0.c`).

1. **Classify three adjacent landmarks.** Take three consecutive rows from the table — use
   `L11489` (`get_regional_cal_data`), `L13010` (`high_low_temp_leveling`), `L18608`
   (`probe_outlier_check`). For each, open the dump at that line and classify it as **(i) a
   self-method dispatch via `__Pyx_GetAttrStr`** or **(ii) a direct nested-closure call**.
   *Checkable result:* L11489 is (ii) — a bare `FUN_000570c0(local_c4, local_94)` with no
   `GetAttrStr` (decomp L11489) and a nested qualname (`FUN_000570c0@…:1463`); L13010 and
   L18608 are both (i) — `FUN_00026ad8/*=__Pyx_GetAttrStr*/(self, DAT_…)` with the name in
   the `DAT_` annotation (decomp L13010 = `high_low_temp_leveling`; L18608 =
   `probe_outlier_check`). Cite the exact line for each.

2. **Find the gate above one of them.** For the fall-comp pair (L20187/L20304), scroll up
   to the nearest enclosing `if` and quote it. *Checkable result:* `if (local_54 ==
   (undefined4 *******)0x0)` at decomp L20096, whose taken branch logs
   `DAT_0015ec4c/*=[BED_MESH_FALL_COMP] use comp mesh !!!*/` at L20099 — proving the
   fall-comp tail is conditional.

3. **Write the honest caveat.** In *one sentence*, write the disclaimer you would attach to
   your reconstructed spec so a re-implementer does not over-trust the ordering. It must
   name (a) the method (line-ordered call-site scan), and (b) the limit (deep-nested-branch
   execution order may differ from textual order — e.g. fall-comp is gated, not
   unconditional). Compare yours to the real one at
   `workflow_findings_2026-05-28.md:178-182`.

4. **Generalize.** Pick a large function in any binary on your machine (compile something
   at `-O2` with a few nested `if`s calling helper functions, or grab a stripped `.so`).
   Build a line-ordered call-graph table, classify each edge (direct `call FUN_` vs
   indirect/vtable/itab dispatch), identify one gate that forks the textual order, and
   write the one-sentence caveat. Argue why the gate makes your line-order a *hypothesis*
   and what runtime evidence (a trace, a log line) would upgrade it to *confirmed* — as the
   bench observation did for the `use comp mesh` gate here.

> **Checkpoint:** you can now take a landmark outline and produce a line-ordered call graph
> in which every step is cited, every edge is classified as method dispatch or direct
> closure call, the load-bearing orderings are named, and the artifact ships with — and the
> derived code encodes — the one honest caveat that line-order alone cannot retire. Next
> chapter: reading the *boxed-arithmetic* (`PyNumber_*`) chains at the call sites this
> call graph located — recovering the exact expression and its constants back into the
> operators the Python source wrote.
