# RE Masters · Chapter 8 — Encoding the Verified Algorithm Faithfully

> **Objective.** After this chapter you can take a *verified* decompiled algorithm and
> translate it into clean-host code that reproduces its **exact arithmetic** — the same
> index formulas, the same resize/clamp rules, the same operation ordering — rather than
> a plausible-looking approximation. You will annotate each block of the port with the
> decompiled line it implements, so a reviewer can check the port *against the binary*
> line-for-line. The model case is the K2 Plus `bed_mesh_fall_comp` port: a `rot90 →
> per-column resize-to-N → add → rot90-back` pipeline, where you will see the **refuted
> guess** (a `(i+j) % n` modulo band) sitting next to the **verified encoding**, so the
> payoff of getting the algorithm *right* is visible at scale.

---

## 1. Concept

By now you can grade a claim (Ch.1), and by the end of Vol 401 you can read a 30k-line
function to a spec. This chapter is the bridge from *spec* to *running code*: how to
write the re-implementation so that it is **the binary's algorithm, not your idea of
it**.

The temptation, once you "understand" a function, is to write the version that *feels*
natural in the host language — the clean NumPy one-liner, the obvious nested loop, the
formula you'd have written from scratch. That is exactly the trap. The decompiled
function is a specific sequence of arithmetic the device actually executes; your port is
faithful only if it computes **the same numbers in the same order**. "Plausible" is not
"identical." A port that is plausible-but-wrong is *worse* than no port, because it looks
right in review and only fails on the bench, weeks later, on a specific input.

Faithful encoding rests on three disciplines, all transferable to any target:

1. **Encode the index formula the binary uses, not the one you'd pick.** If the decomp
   adds a constant *per column*, your port adds per column — even if "per cell from a
   grid" would have been a tidier design. The arithmetic structure is data you recovered,
   not a design choice you get to make.
2. **Encode the boundary rules — resize, clamp, truncate, pad — exactly, with the
   constant cited.** These are where approximations hide. "Resize the vector to N" has
   many implementations (interpolate? tile? error?); the binary picks *one* (here: pad
   with `0.0` / truncate), and you must pick the same one and cite the line that proves
   it.
3. **Annotate each code block with the decomp line it implements.** This is the
   verification surface. A port whose comments say `# FUN_00054250 L361-460: resize` lets
   a reviewer open the decomp at L361 and confirm the encoding — turning the port into a
   *checkable artifact* rather than a black box. This is the same auditability the
   triangulation rule (Ch.1) demands of a claim, applied to code.

The transferable principle: **a faithful port is a citation graph.** Every nontrivial
line of the port points at the decompiled line(s) it encodes, and a reviewer walks the
two in lock-step. When you cannot cite a line for some piece of port arithmetic, that
piece is a guess — and a guess in a port is a latent bench failure.

---

## 2. The before/after that makes the stakes concrete

The `fall_comp` port is the textbook case because the repo preserves *both* the wrong
first encoding and the corrected one, with the correction line-cited. The module header
states it outright — `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:1-25`,
verbatim (the whole header so you can see how the algorithm summary ties each curve to a
`FUN_` address and records what each *supersedes*):

```python
# Bed-mesh "fall" (sag) compensation for load-cell probes.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# After BED_MESH_CALIBRATE finishes building its probed_matrix this extra
# adds empirically measured sag corrections to the matrix and rebuilds the
# interpolated mesh — useful on large-format beds where the probed mesh
# under-reports actual height in predictable patterns under heat load.
#
# Two curves are supported, applied in order (algorithms verified against
# the decompiled Creality functions — see deliverables/prtouch_v3.md §10.9
# and scratch/transcriptions/workflow_findings_2026-05-28.md §8/§9):
#
#  1) `diagonal:` a comp vector. The probed matrix is rotated 90° (np.rot90),
#     the vector is resized to the rotated width (pad with 0.0 / truncate),
#     added as a per-column constant on the rotated matrix, then rotated
#     back — so the correction follows the bed's diagonal sag axis.
#     (FUN_000516f0; supersedes the earlier (i+j) mod N modulo-band guess.)
#
#  2) `axis:` a comp vector applied as a PER-COLUMN constant. The vector is
#     resized to N columns (pad with 0.0 / truncate) and `z[:, j] += fit[j]`.
#     The K2 Plus default 9-value axis maps 1:1 onto a 9-column mesh as an
#     X-axis sag profile. (FUN_00054250; supersedes the earlier 3×3-grid
#     interpretation, which a decompile of the function refuted.)
```

Read the two `supersedes` clauses as the whole lesson in miniature:

- **`supersedes the earlier (i+j) mod N modulo-band guess`** (diagonal). The first
  attempt at `_apply_diagonal` wrapped a short comp vector around the matrix's
  anti-diagonals using `(i+j) % n`. It was *plausible* — "diagonal" sounds like
  anti-diagonals, a modulo wraps a short vector, the output looks like a corrected mesh.
  It was also *wrong*: the decomp does a `rot90`, not a modulo.
- **`supersedes the earlier 3×3-grid interpretation, which a decompile of the function
  refuted`** (axis). The first `_apply_axis` quantised the bed into a 3×3 grid and added
  a per-cell constant. Also plausible; also refuted by reading `FUN_00054250`.

Two plausible encodings, both wrong, both caught only by going back to the decomp. The
header doesn't just say "fixed" — it names the function (`FUN_000516f0`, `FUN_00054250`)
and the document section (`§10.9`, `§8/§9`) where the verification lives. **The port
header *is* the citation graph's root node.** Everything below it points back here.

---

## 3. The verified arithmetic, read off the decomp

Before encoding, you must have the arithmetic *as the binary does it* — that is the
Vol-401 reading, already done in this repo. Two atoms matter for faithful encoding: the
**resize rule** and the **per-column add**. Read them in the decomp so the port's
comments are checkable.

### 3a. The resize rule (pad-0 / truncate), in `FUN_00054250`

The axis function takes the comp vector (`param_2`) and must conform it to the matrix's
column count `N` before adding. Here is the resize, verbatim from
`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c:360-443`
(the span the port cites as "L361-460"; lead-in from the size fetch so you can orient):

```c
                                    local_38 = piVar3;
                                    iVar5 = PyObject_Size(param_2);          /* len(comp) */
                                    if (iVar5 == -1) {
                                      uVar13 = 0x122dc;
                                      /* … error bail … */
                                      goto LAB_00054508;
                                    }
                                    piVar4 = (int *)PyLong_FromSsize_t();
                                    if (piVar4 == (int *)0x0) {
                                      uVar13 = 0x122dd;
                                      piVar2 = (int *)0x0;
                                    }
                                    else {
                                      piVar3 = (int *)PyObject_RichCompare(piVar4,local_38,0);  /* len < N ? */
                                      if (piVar3 != (int *)0x0) {
                                        FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                        iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(piVar3);
                                        /* … */
                                        if (iVar5 != 0) {                    /* TRUE: comp is SHORTER than N → PAD */
                                          piVar3 = (int *)PySequence_List(param_2);          /* list(comp) */
                                          /* … */
                                            piVar1 = (int *)PyNumber_Subtract(local_38,piVar4);   /* N - len */
                                            /* … */
                                              piVar4 = (int *)PyList_New(1);
                                              uVar13 = DAT_0015cc98;                          /* the float 0.0 */
                                              /* … */
                                                FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                *(undefined4 *)piVar4[3] = uVar13;            /* [0.0] */
                                                piVar2 = (int *)PyNumber_InPlaceMultiply
                                                                          (piVar4,piVar1);    /* [0.0] * (N-len) */
                                                /* … */
                                                  piVar7 = (int *)PyNumber_Add(piVar3,piVar2); /* list(comp) + [0.0]*(N-len) */
```

Walk the operations in order — this is the resize landmark, and every op is a named
CPython C-API call so the reading is not a guess:

1. **`PyObject_Size(param_2)`** → `len(comp)`.
2. **`PyObject_RichCompare(piVar4, local_38, 0)`** with op `0` (`Py_LT`) → the test
   `len(comp) < N`.
3. **On the "shorter" branch** (`iVar5 != 0`): `PySequence_List(param_2)` =
   `list(comp)`; `PyNumber_Subtract(N, len)` = the deficit; `PyList_New(1)` filled with
   `DAT_0015cc98` (the interned float `0.0`); `PyNumber_InPlaceMultiply([0.0], N-len)` =
   `[0.0] * (N - len)`; `PyNumber_Add(list(comp), [0.0]*(N-len))` = the padded vector.

So when the comp vector is **shorter** than the matrix dimension, the binary pads it with
`0.0`. The *other* branch (`iVar5 == 0`, comp not shorter) takes a slice — the truncate
path — via `FUN_0002a7b4(param_2, 0, 0, 0, &local_38, ...)` at
`FUN_00054250@00054250.c:460` (a slice with stop = `local_38` = `N`). Pad-when-short,
truncate-when-long: that is the *exact* rule the port must encode, and now you have the
line numbers to cite for it.

### 3b. The per-column add, in `FUN_00054250`

After resizing, the add is applied **per column**, not per cell-from-a-grid. The decomp
proves it at `FUN_00054250@00054250.c:749-794` (the `LAB_00054ed4` body, reached once per
fit element; lead-in from the iterator step so you see it's a loop over the fit vector):

```c
  piVar2 = (int *)(*local_4c)(piVar4);          /* next fit element */
  if (piVar2 != (int *)0x0) {
LAB_00054ed4:
    FUN_00027104/*=Py_XDECREF*/(piVar12);
    piVar1 = (int *)PyTuple_New(2);             /* build a 2-element index … */
    iVar5 = DAT_0015d2f0;                        /* … DAT_0015d2f0 = the `slice(None)` (i.e. `:`) */
    piVar12 = piVar2;
    if (piVar1 == (int *)0x0) {
      /* … */
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d2f0);
      piVar1[3] = iVar5;                          /* index[0] = :          (all rows) */
      FUN_00027a8c/*=Py_INCREF*/(piVar2);
      piVar1[4] = (int)piVar2;                    /* index[1] = j          (this column) */
      piVar3 = (int *)FUN_0002e468(local_54,piVar1);          /* z[:, j] */
      /* … */
      piVar2 = (int *)FUN_0002e468(local_58,piVar2);          /* fit[j] */
      /* … */
      piVar8 = (int *)PyNumber_InPlaceAdd(piVar3,piVar2);     /* z[:, j] + fit[j] */
      /* … */
      iVar5 = PyObject_SetItem(local_54,piVar1,piVar8);       /* z[:, j] = z[:, j] + fit[j] */
      if (-1 < iVar5) goto code_r0x00054f70;
```

The landmark is the **2-tuple index `(slice(None), j)`** — `piVar1[3]` is
`DAT_0015d2f0` (the `:` slice, "all rows") and `piVar1[4]` is the loop variable (the
column `j`). `FUN_0002e468(local_54, piVar1)` is `z[:, j]`, `PyNumber_InPlaceAdd` adds
`fit[j]`, and `PyObject_SetItem(local_54, piVar1, …)` writes it back. **This is
`z[:, j] += fit[j]` and nothing else** — there is no second index loop, no reshape, no
floor/quantise. That single `(slice(None), j)` index is the entire refutation of the 3×3
grid: a grid would index `[i_band, j_band]`, two quantised indices; this indexes *every
row, one column*. The findings doc records exactly this — that the verifier
"grep-confirmed zero floor/reshape/rotate/quantize"
(`scratch/transcriptions/workflow_findings_2026-05-28.md:144-145`).

The diagonal (`FUN_000516f0`) reuses the *same* two atoms: the same pad-0/truncate resize
(`FUN_000516f0@000516f0.c:652-685` — `PyObject_Size`, `PyLong_FromSsize_t`,
`PyObject_RichCompare(...,0)`, the `len<N` pad/slice fork), and the same
fetch–add–setitem per-column add — but on the **rotated** matrix. Verbatim, the diagonal's
add at `FUN_000516f0@000516f0.c:826-861`:

```c
                                                      iVar2 = FUN_0002e468(local_74,iVar4);   /* rotated[index] */
                                                      /* … */
                                                      iVar1 = FUN_0002e468(iVar7,iVar1);       /* fit[col] */
                                                      /* … */
                                                      iVar1 = PyNumber_InPlaceAdd(iVar2,iVar9);/* rotated[index] + fit[col] */
                                                      /* … */
                                                      iVar2 = PyObject_SetItem(local_74,iVar4,iVar1); /* write back */
```

Same `fetch → InPlaceAdd → SetItem` shape as the axis, on `local_74` (the rotated
matrix). That structural identity is why the findings doc grades the diagonal CONFIRMED
with "only a logging-message-count nit"
(`scratch/transcriptions/workflow_findings_2026-05-28.md:157-158`): it is the axis add
wrapped in a `rot90`.

---

## 4. The faithful encoding, block by block, each cited

Now the payoff: the port that encodes §3 *exactly*, with every block annotated with the
decomp line it implements. Read it as a citation graph — each comment is an edge back to
the binary.

### 4a. The resize helper — one place, the rule cited line-for-line

The single most important design choice in this port is that the pad-0/truncate rule
lives in **one helper**, `_resize`, carrying its verification cite. Both curves call it,
so the rule is encoded once and checked once. Verbatim,
`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:151-157`:

```python
    @staticmethod
    def _resize(vec, n):
        """Match Creality's comp-vector resize: pad with 0.0 if shorter than
        n, truncate if longer. Verified in FUN_00054250 (axis) L361-460 and
        FUN_000516f0 (diagonal) L652-685 — `if len(comp) < N: comp =
        list(comp) + [0]*(N-len); else: comp = comp[:N]`."""
        return (list(vec) + [0.0] * max(0, n - len(vec)))[:n]
```

Map the one-liner back to §3a operation-for-operation — this is what "faithful" means
concretely:

| Port term | Decomp op (§3a) | Decomp line |
|---|---|---|
| `len(vec)` | `PyObject_Size(param_2)` | `FUN_00054250:361` |
| `max(0, n - len(vec))` | `PyNumber_Subtract(N, len)`, guarded by `len < N` (`RichCompare(…,0)`) | `FUN_00054250:380,417` |
| `[0.0] * …` | `PyList_New(1)` ← `0.0` (`DAT_0015cc98`), `PyNumber_InPlaceMultiply` | `FUN_00054250:423-432` |
| `list(vec) + …` | `PySequence_List` then `PyNumber_Add` | `FUN_00054250:398,439` |
| `[…][:n]` (truncate) | slice path `FUN_0002a7b4(param_2,0,0,0,&N,…)` | `FUN_00054250:460` |

The docstring quotes the rule as pseudo-code (`if len(comp) < N: … else: comp = comp[:N]`)
*and* names both functions and both line ranges. A reviewer doesn't have to trust the
port — they open `FUN_00054250` at 361 and `FUN_000516f0` at 652 and confirm the same
fork in both. **One helper, two cites, both curves share it** — exactly because the
decomp showed the *same* resize in both functions (§3b).

### 4b. `_apply_axis` — the per-column add, with the supersede note

Verbatim, `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:181-195`:

```python
    def _apply_axis(self, probed):
        # Creality bed_mesh_fall_comp_axis (FUN_00054250): per-column constant
        # offset, NOT a 3x3 quantised grid. z = np.array(matrix); the comp
        # vector is resized to N columns (pad-0 / truncate, L361-460) then
        # `z[:, j] += fit[j]` for each column j. The K2 Plus default 9-value
        # axis maps 1:1 onto a 9-column mesh as an X-axis sag profile.
        M = len(probed)
        N = len(probed[0]) if M else 0
        if M == 0 or N == 0:
            return probed
        fit = self._resize(self.axis, N)
        for i in range(M):
            for j in range(N):
                probed[i][j] = probed[i][j] + fit[j]
        return probed
```

The double loop `probed[i][j] += fit[j]` is the plain-Python spelling of the decomp's
`z[:, j] += fit[j]` (§3b): the inner index uses `fit[j]` — **the column index only** — so
every row in column `j` gets the *same* addend. That is the per-column rule. Note what is
*not* here: no `band = (i*3)//M`, no quantisation, no reshape. The comment carries the
function (`FUN_00054250`), the resize cite (`L361-460`), the arithmetic (`z[:, j] +=
fit[j]`), **and** the explicit refutation (`NOT a 3x3 quantised grid`). Contrast the
*band* helper a few lines down, which *does* quantise — `_apply_band` at
`bed_mesh_fall_comp.py:197-205` computes `band = min(2, (i * 3) // M)` — proving the
author knows how to write a grid and deliberately did *not* use one for the axis. The
3×3-band code didn't vanish; it moved to where the decomp actually warranted it
(`add_comp`, off by default), and the axis got the per-column encoding the binary
demands.

### 4c. `_apply_diagonal` — rot90 → resize → per-column add → rot270

Verbatim, `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:159-179`:

```python
    def _apply_diagonal(self, probed):
        # Creality bed_mesh_fall_comp_diagonal (FUN_000516f0): rotate the
        # probed matrix 90deg (np.rot90, default k=1/CCW — L248/L257 builds a
        # 1-arg call), add the comp vector as a per-column constant on the
        # rotated matrix (resized to the rotated width; nested-loop
        # `rotated[i,j] += fit[col]` + SetItem at L826-860), then rotate back.
        # This replaces the earlier (i+j)%n modulo-band guess (which was
        # wrong: it wrapped a short vector around the anti-diagonals).
        # NOTE: rotate-back direction and the exact per-column vs per-row
        # index are validated-pending-bench; see
        # scratch/transcriptions/workflow_findings_2026-05-28.md and
        # deliverables/prtouch_v3.md S10.9.
        rotated = _rot90(probed)
        if not rotated or not rotated[0]:
            return probed
        width = len(rotated[0])
        fit = self._resize(self.diagonal, width)
        for row in rotated:
            for j in range(len(row)):
                row[j] = row[j] + fit[j]
        return _rot270(rotated)
```

This block stacks all three disciplines from §1. Walk it as the pipeline:

1. **`rotated = _rot90(probed)`** — cited to `np.rot90` whose 1-arg call is built at
   `FUN_000516f0` L248/L257 (the `GetAttrStr(…, rot90)` + `PyTuple_New(1)` you saw in
   `FUN_000516f0@000516f0.c:248-258`). The rotation is the *whole* difference from the
   axis curve; encode it, don't skip it.
2. **`fit = self._resize(self.diagonal, width)`** — the *same* `_resize` helper (§4a),
   now resized to the **rotated width**, matching the diagonal's own resize at
   `FUN_000516f0` L652-685.
3. **`row[j] += fit[j]`** — the per-column add on the rotated matrix, cited to the
   `fetch → InPlaceAdd → SetItem` at L826-860 (§3b's diagonal excerpt).
4. **`return _rot270(rotated)`** — rotate back, so the correction lands on the bed's
   diagonal axis in the original orientation.

And critically, the **honest residual uncertainty is carried in the code**: the `NOTE:
rotate-back direction and the exact per-column vs per-row index are
validated-pending-bench`. The author encoded the *structure* faithfully (CONFIRMED) but
flags the two atoms that the decomp pinned only at the structure level — exactly the
INFERRED-vs-CONFIRMED discipline from Ch.1, propagated into the port as a comment. A
future bench capture settles the direction; until then the reader knows precisely which
line to distrust. This is the difference between the refuted `(i+j) % n` guess (no cite,
no flag, silently wrong) and a faithful encoding (cited, with its one soft spot named).

### 4d. The ordering constraint — diagonal *before* axis

Faithful encoding includes the *order* of operations, not just each operation. The
orchestrator's call graph runs the diagonal correction before the axis correction, and
the port preserves it. Verbatim, the apply dispatcher at
`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:133-138`:

```python
        new_probed = [list(row) for row in probed]
        if self.diagonal:
            new_probed = self._apply_diagonal(new_probed)
        if self.axis:
            new_probed = self._apply_axis(new_probed)
        if self.add_comp:
            new_probed = self._apply_band(new_probed)
```

`diagonal` then `axis` then `add_comp`, in that source order. Because each pass *mutates
the matrix the next pass reads*, the order is load-bearing — `diagonal` adds to the raw
probed values, and `axis` adds on top of the diagonally-corrected ones. The deliverable
confirms this matches Creality's sequence at `deliverables/prtouch_v3.md:703-708`:

```text
   - **Orchestration order CONFIRMED to match**: Creality's cmd_BED_MESH_CALIBRATE runs
     probe-grid → `probe_outlier_check` → `bed_mesh_fall_comp_diagonal` → `_axis` →
     final mesh install; my integration's hook chain (`load_cell_outlier_check` on
     `bmc.probe_finalize`, then `bed_mesh_fall_comp` on `BedMesh.set_mesh`) preserves
     outlier→fall-comp and diagonal→axis ordering.
```

"`bed_mesh_fall_comp_diagonal → _axis`" in the orchestrator's call sequence is exactly
the `if self.diagonal: … if self.axis: …` order in the port. The ordering is a recovered
fact (CONFIRMED), so it is encoded as a fact — the `if`-blocks are not in alphabetical or
arbitrary order; they are in *call-graph* order.

---

## 5. Diagram — the diagonal pipeline as verified data flow

The figure traces a probed `M×N` matrix through `_apply_diagonal`, annotating each
transform with the `FUN_000516f0` (and shared `FUN_00054250`) line range it was verified
at. Read it as the data-flow the port encodes, with the citation on every edge.

```{mermaid}
flowchart LR
  IN["probed_matrix<br/>M × N"]
  ROT90["_rot90(probed)<br/>np.rot90, k=1<br/><b>FUN_000516f0 L248/L257</b><br/>(GetAttrStr rot90 + PyTuple_New 1)"]
  RESIZE["_resize(diagonal, width)<br/>pad 0.0 / truncate to rotated width<br/><b>FUN_000516f0 L652-685</b><br/>(Size, RichCompare&lt;, list+[0.0]*(N-len) / slice)"]
  ADD["per-column add<br/>rotated[i][j] += fit[j]<br/><b>FUN_000516f0 L826-860</b><br/>(GetItem → InPlaceAdd → SetItem)"]
  ROT270["_rot270(rotated)<br/>rotate back<br/>(direction validated-pending-bench)"]
  OUT["corrected probed_matrix<br/>M × N"]

  IN --> ROT90 --> RESIZE --> ADD --> ROT270 --> OUT

  subgraph SHARED["shared resize rule — same helper, both curves"]
    RESIZE
  end
  AXISNOTE["axis curve (FUN_00054250)<br/>reuses _resize (L361-460)<br/>+ per-column add z[:,j]+=fit[j] (L749-794)<br/>NO rot90 — applied to the un-rotated matrix"]
  RESIZE -. "same pad-0/truncate fork" .-> AXISNOTE

  style RESIZE fill:#117733,color:#fff
  style ADD fill:#117733,color:#fff
  style ROT270 fill:#E69F00,color:#000
  style AXISNOTE fill:#332288,color:#fff
```

The diagram is the port's structure made visible: the diagonal is *the axis pipeline
plus two rotations*. The green nodes (resize, add) are the arithmetic shared with the
axis curve and verified to the line; the amber node (`_rot270`) is the one step whose
*direction* is structure-CONFIRMED but bench-pending; the purple side-note shows the
axis curve branching off the **same** `_resize` rule but skipping the rotations. If you
ever doubt whether the port matches the binary, you open the cited line on each edge.

---

## 6. Recreate-anywhere recipe

The target changes; the encoding discipline does not. To faithfully encode a verified
algorithm on any clean host:

1. **Bring the verified arithmetic, atom by atom.** From the Vol-401 reading you should
   have each operation as the binary does it: the index formula, every boundary rule
   (resize / clamp / saturate / wrap), the dtype, and the *order*. If any atom is still a
   guess, you are not ready to encode it — encode the rest and leave that atom stubbed
   and flagged.
2. **Encode boundary rules in one named helper, with the cite in the docstring.** Resize,
   clamp, and round are where approximations sneak in; isolating them (like `_resize`)
   means the rule is written once, cited once, and reused by every caller. Quote the
   rule as pseudo-code *and* name the function + line range that proves it.
3. **Encode the index formula the binary uses.** If the decomp indexes
   `(slice(None), j)`, your loop varies only `j` in the addend; if it indexes
   `[i_band, j_band]`, it quantises. Let the recovered index — not your design taste —
   pick the loop shape. The single `(slice(None), j)` tuple is what distinguishes
   per-column from per-cell; find the equivalent discriminator in your target.
4. **Preserve operation order from the call graph.** When passes mutate shared state,
   order is arithmetic. Encode the orchestrator's sequence (here: diagonal → axis →
   band), and cite where the sequence was confirmed.
5. **Annotate every nontrivial block with the decomp line it implements.** A comment
   `# FUN_xxxx Lnnn-mmm: <op>` turns the port into a checkable artifact: a reviewer walks
   port-line ↔ decomp-line. No cite ⇒ it's a guess ⇒ flag it.
6. **Carry residual uncertainty into the code, not just the writeup.** If the structure
   is CONFIRMED but a direction/constant is only INFERRED, say so *in the port* (the
   `validated-pending-bench` NOTE), so the next reader inherits the exact soft spot.

**What changes off-target.** A C or Rust re-implementation makes the index formula
explicit (no NumPy broadcasting to hide behind), so the per-column loop is *more*
visible, not less — encode the same `(all rows, this column)` shape. A fixed-point or
integer target replaces the float `0.0` pad with the integer zero and may need the exact
rounding mode (another boundary rule to cite). A SIMD/vectorised host must still produce
the same scalar result the decomp computes — verify against the scalar reference. And if
the source algorithm clamps or saturates (cf. the thermal `now_comp` cap from Ch.1,
`min(0.1, x)` with the constant only INFERRED), encode the clamp structure and mark the
unpinned constant — never hardcode an INFERRED value as if it were ground truth.

---

## 7. Pitfalls

- **Encoding the plausible algorithm instead of the verified one.** "Diagonal" *sounds*
  like anti-diagonals (`(i+j) % n`); "axis" *sounds* like a grid. Both readings produce
  output that looks like a corrected mesh. *Symptom:* a clean encoding with no decomp
  line cite for its core index formula. *Fix:* go back to the decomp and read the actual
  index — the `(slice(None), j)` tuple in `FUN_00054250@00054250.c:752-787` is what
  refuted the grid; the `rot90` call at `FUN_000516f0` L248/L257 is what refuted the
  modulo band.
- **Re-deriving the resize rule instead of reading it.** "Resize a vector to N" has many
  reasonable implementations (interpolate, tile, error-on-mismatch, pad). The binary
  picks one. *Symptom:* a port that interpolates or errors when the binary pads with
  `0.0`. *Fix:* read the resize branch — `PyList_New(1)`←`0.0`, `InPlaceMultiply` by
  `N-len`, `Add` (`FUN_00054250:423-439`) — and pad with `0.0`, truncate by slice,
  nothing else.
- **Losing the operation order.** Writing `axis` before `diagonal` (or applying both to
  the *original* matrix instead of chaining) changes the result whenever both are
  configured, because each pass reads the previous pass's output. *Symptom:* port matches
  the bench when only one curve is set, diverges when both are. *Fix:* encode the
  call-graph order (`deliverables/prtouch_v3.md:703-708`) and chain the matrices.
- **Annotating with the function name but not the line range.** "`# FUN_00054250`" tells
  a reviewer *which* function but not *which lines* to check — and a 964-line function is
  not a citation. *Symptom:* comments that name functions but force the reviewer to
  re-read the whole thing. *Fix:* cite the span (`L361-460`), as `_resize` does.
- **Silently promoting an INFERRED atom to a hardcoded fact.** The diagonal's rotate-back
  *direction* and per-column-vs-per-row index are structure-CONFIRMED but
  bench-unverified. *Symptom:* the soft spot is in the writeup but not the code, so the
  next porter never sees it. *Fix:* the `NOTE: … validated-pending-bench` lives *in the
  function*, where it will be read by whoever edits it.

---

## 8. Exercise

The findings doc records that `_apply_axis` was first ported as a **3×3 quantised grid**
and corrected to **per-column** after a decompile of `FUN_00054250` refuted the grid. Use
only files in this repo and cite lines as you go.

1. **Write the conceptual diff between the two encodings.** State, in arithmetic, what
   the *refuted* 3×3-grid `_apply_axis` computed versus what the *verified* per-column
   `_apply_axis` computes. (Sketch: the grid version quantised the row index into a band
   — `band = min(2, (i*3)//M)`, the pattern you can see still living in `_apply_band` at
   `bed_mesh_fall_comp.py:197-205` — and added a per-*cell-band* constant; the verified
   version adds `fit[j]` keyed on the **column only**, identically across all rows, so the
   inner addend depends on `j` and never on `i`.)

2. **Identify the single decomp observation that proves it is per-column, not 3×3.**
   Open `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c`
   and cite the line range where the 2-element index is built. (Answer: `L749-794` — the
   `LAB_00054ed4` body builds `PyTuple_New(2)` whose `[0]` is `DAT_0015d2f0` = the `:`
   slice (all rows) and `[1]` is the loop variable `j`, then does
   `GetItem → InPlaceAdd(fit[j]) → SetItem`. A 3×3 grid would have built **two quantised
   indices**; this builds *one slice + one column index*, which is precisely
   `z[:, j] += fit[j]`.) Then cross-check the prose confirmation at
   `scratch/transcriptions/workflow_findings_2026-05-28.md:142-153` and the divergence
   table row `**fall_comp_axis**` at line 169.

3. **Grade the correction.** Using Ch.1's rule, state which evidence classes support the
   per-column reading (decomp `[GH]` + the verifier's independent grep that found "zero
   floor/reshape/rotate/quantize") and why that earns it the **CORRECTED/CONFIRMED** tag
   in the findings doc rather than HYPOTHESIS. Then name the one atom in `_apply_diagonal`
   that is *not* yet CONFIRMED and the experiment that would promote it (hint: the
   `validated-pending-bench` NOTE, and the Tier 0 capture in
   `deliverables/prtouch_v3.md:9-12`).

> **Checkpoint:** you can now translate a verified decompiled algorithm into clean-host
> code that reproduces its exact arithmetic — encoding the index formula, the
> pad-0/truncate resize, and the call-graph order the binary uses — and you can annotate
> each block with the decomp line it implements so a reviewer checks the port against the
> binary, not against your prose. You have also seen the cost of *not* doing this: two
> plausible encodings (`(i+j)%n`, the 3×3 grid) that survived review and were caught only
> by going back to `FUN_000516f0` / `FUN_00054250`. Next: validating the faithful port
> against the live device, where the bench finally settles the `validated-pending-bench`
> atoms this chapter was careful to flag.
