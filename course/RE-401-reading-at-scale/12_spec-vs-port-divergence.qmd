# RE 401 · Chapter 12 — Indirection Meets Ground Truth: Validating the Recovered Spec Against the Port

> **Objective.** After this chapter you can take a *spec* you extracted from a giant
> decompiled function and an *independent re-implementation* of that spec, and rigorously
> decide — point by point — where they agree and where they disagree. You will learn to
> classify each comparison as **match**, **cosmetic**, **behavioral**, or **critical**
> divergence; to substantiate every divergence from *both* sources (never one); and to
> accept that divergences flow **both ways** — sometimes the port is wrong, and sometimes
> *your reading of the decomp* was wrong. This is the discipline that makes everything
> you did in 401 *checkable*, and it is the bridge into RE Masters.

---

## 1. Concept

Through this volume you learned to *read* a giant: fix its frame (Ch. 1), use strings as
a table of contents (Ch. 2), order the call graph (Ch. 3), decode the attribute/branch/
loop idioms (Ch. 5–7), and recognize in-place mutation (Ch. 8). The product of all that
work is a **spec** — a Python-equivalent statement of what the function actually does.

But a spec is a *claim*. A claim you read out of 30,000 lines of `undefined4 *******`
pointer soup, under a decompiler banner that admitted its types weren't settling, is
exactly the kind of claim that is wrong in ways you cannot feel. Reading at scale is only
worth doing if the result is **checkable**. This chapter is the check.

The transferable principle: **the way to validate a recovered spec is to compare it
line-for-behavior against an independent re-implementation, and classify every point of
contact.** Two artifacts that were produced by *different* processes — one by Creality's
Cython toolchain, one by a human porting to mainline Klipper — should agree wherever both
are right. Where they disagree, *exactly one of three things is true*:

1. **The port is wrong.** Your decomp reading was right; the re-implementation
   misunderstood the algorithm. (Our headline case: a "fall compensation" the port
   modelled as a 3×3 quantised grid that the binary proves is a **per-column** add.)
2. **The decomp reading is wrong.** The port is faithful; your spec flipped an operator,
   an argmin for an argmax, a `<` for a `>`. (The verifier in our pipeline caught six of
   these in the first pass.)
3. **Both are right, and the difference is deliberate** — a documented, intended
   divergence (mainline uses a simpler scoring function on purpose).

The skill is telling these three apart, and *grading the consequence*: a renamed variable
is cosmetic; a flipped sign is behavioral; a wrong control structure that silently
corrupts the mesh is critical. A divergence you can only show from one side is not a
finding — it is a hypothesis. You must point at **both** the decomp line *and* the port
line for every claim.

> This chapter uses a real instrument for the grading: the `PORTCHECK_SCHEMA` from
> `scratch/apax_extract_workflow.js` — the same `severity: none|cosmetic|behavioral|critical`
> rubric the multi-agent run used to compare every ported Creality algorithm against its
> mainline twin. We teach the rubric by re-deriving one of its hardest verdicts by hand.

---

## 2. The instrument — `PORTCHECK_SCHEMA`

Before comparing anything, fix the shape of the answer. Here is the exact schema, verbatim
from the extraction harness (`scratch/apax_extract_workflow.js:86-98`):

```javascript
const PORTCHECK_SCHEMA = {
  type: 'object',
  additionalProperties: false,
  properties: {
    target: { type: 'string' },
    port_file: { type: 'string' },
    divergences: { type: 'array', items: { type: 'string' }, description: 'behavioral differences between Creality algo and the port' },
    matches: { type: 'array', items: { type: 'string' } },
    severity: { type: 'string', enum: ['none', 'cosmetic', 'behavioral', 'critical'] },
    recommended_fixes: { type: 'array', items: { type: 'string' } },
  },
  required: ['target', 'port_file', 'severity'],
}
```

> Source: `scratch/apax_extract_workflow.js:86-98`

Read the design intent into it:

- **`matches[]` is not optional in spirit.** A PortCheck that lists only divergences is
  suspect — if the two artifacts agreed on *nothing* you mis-paired them. The matches are
  the evidence that you were comparing the right two things.
- **`divergences[]` are sentences, not flags.** The schema makes each a string because a
  divergence is only useful if it names the behavior on *each* side ("Creality does X at
  decomp Ln; the port does Y at port:Lm").
- **`severity` is a single enum for the whole check**, forcing a judgment call: what is
  the *worst* consequence in this comparison? `none` = byte-identical behavior; `cosmetic`
  = different names/logging/structure, same result; `behavioral` = different result under
  some inputs but not catastrophic; `critical` = wrong result that breaks the subsystem.
- **`recommended_fixes[]`** closes the loop — a divergence with no recommended action is a
  complaint, not a finding.

The harness ran this schema as the **third phase** of a three-phase pipeline. Phases one
and two (Extract, Verify) are the previous chapters' work; this chapter is phase three.
The driver wires them together (`scratch/apax_extract_workflow.js:204-224`):

```javascript
// Phase 3: for targets with an existing mainline port, compare the
// (verified) extracted Creality algorithm against the port for divergence.
phase('PortCheck')
const portTargets = clean.filter(r => r.port)
const portChecks = await parallel(portTargets.map(r => () =>
  agent(
    `You are comparing a reverse-engineered Creality algorithm against an
independent mainline-Klipper reimplementation, to find behavioral divergence.
/* … the CREALITY ALGORITHM (extracted+verified) JSON is injected here … */
MAINLINE PORT TO CHECK: ${r.port}
Read that file. Compare its actual behavior against the Creality algorithm
above. Report concrete divergences (different thresholds, different formula,
missing step, wrong order) with severity. "matches" for things that agree.
Only flag a divergence you can substantiate from both sources.`,
    { label: `portcheck:${r.target}`, phase: 'PortCheck', schema: PORTCHECK_SCHEMA }
  ).then(pc => ({ target: r.target, portcheck: pc }))
))
```

> Source: `scratch/apax_extract_workflow.js:204-224` (the CREALITY ALGORITHM JSON block
> elided — it is the `r.extraction`/`r.verdict` from phases 1–2).

The load-bearing instruction is the last line: **"Only flag a divergence you can
substantiate from both sources."** That is the anti-fabrication rule of this chapter,
encoded into the prompt. We honor it below by walking the decomp *and* the port for the
single hardest case.

---

## 3. The canonical result — the port-divergence summary table

The pipeline's PortCheck phase, distilled by hand into a single table, is the **deliverable
of this entire 401 volume**: a row per subsystem, each classified. Here it is verbatim
(`scratch/transcriptions/workflow_findings_2026-05-28.md:162-174`):

```text
## Port-divergence summary (Creality vs mainline_klipper port)

| Feature | Creality (verified) | My port | Status |
|---|---|---|---|
| apax search | bisection `(a+b)/2`, up+down candidates, persist to `[prtouch default]` | linear sweep `pa+=step`, peak-vs-steady score | divergent — documented in `load_cell_pa_tune.py` NOTE, bench-validate |
| apax score | de-rotation residual (get_bst_time pipeline) | 95th-pct vs median | divergent — documented |
| PRES amplitude | `max-min` peak-to-peak + threshold-pass count | `max-min` percentile in `_score` | minor (sign confirmed) |
| **fall_comp_axis** | per-column `z[:,j] += fit(comp_value)[j]`, comp resized to N | ~~3×3 quantised grid~~ → **per-column resize-to-N** | **FIXED 2026-05-28** (`bed_mesh_fall_comp.py`) |
| **fall_comp_diagonal** | rot90 + per-column resize-to-N on rotated, rot90 back | ~~(i+j)%n modulo band~~ → **rot90 + per-column resize** | **FIXED 2026-05-28** (rotate-back dir + index validated-pending-bench) |
| outlier criterion | global mean±(err_vari·std), dead-band FLOOR | 3×3 neighbourhood, fixed threshold | divergent — documented in `load_cell_outlier_check.py` NOTE |
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
| precise G28 | `abs(median Z) <= g28_prec`; `delta<max_chps` outlier filter | spread `<= okthr`, no max_chps filter | divergent — documented |
| STATE gate | `STATE==0 → preview` | `STATE==0 → preview` | matches |
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:162-174`

This one table is the whole chapter in miniature. Read the **Status** column as the
`severity`/`divergences`/`matches` of nine PortChecks:

- **`matches`** — the `STATE gate` row (`STATE==0 → preview` on both sides). `severity:
  none`. This is the row that proves the comparison was real.
- **`cosmetic` / "minor"** — `PRES amplitude` and `thermal now_comp`. The math agrees on
  the part that matters (`max-min` peak-to-peak; clamp lower bound 0); the differences are
  a percentile wrapper and an *inferred*, un-confirmed `0.1` upper cap.
- **`behavioral` ("divergent — documented")** — `apax search/score`, `outlier criterion`,
  `precise G28`. The port deliberately does something *different but defensible*
  (linear sweep vs bisection; 3×3 neighbourhood vs global statistics) and the divergence
  is written into the module's NOTE for the bench to settle.
- **The two bold rows are the heart of it** — `fall_comp_axis` and `fall_comp_diagonal`.
  The strikethrough (`~~3×3 quantised grid~~ → per-column`) records a divergence that was
  **critical and got fixed**: the port was *wrong*, the decomp reading was *right*, and
  the fix flowed from binary → port. That is the case we re-derive from scratch in §4–6.

Notice that two *different* failure modes are visible in this table at once. The
`fall_comp_*` rows are cases where the **port was refuted by the binary** (you'll fix the
port). But the summary also carries the memory of the inverse — the Verify phase
(Ch. 10/Masters) caught the *spec* being wrong six times: argmin read as argmax, sin/cos
swapped, dead-band min/max inverted (`workflow_findings_2026-05-28.md:7-9, 50-54, 91-93`).
A PortCheck that finds a mismatch must always ask **which side is wrong** before it
proposes a fix. We come back to that in §7.

---

## 4. The headline case — `fall_comp_axis`, decomp side

The strongest lesson in the table is the `fall_comp_axis` row, because the port was
**confidently and completely wrong** and only the binary settled it. Let us earn that
verdict, not inherit it.

### 4.1 What the port *originally* claimed

The extraction harness still records the *hypothesis the port was built on*, in the focus
prompt for this target (`scratch/apax_extract_workflow.js:143-145`):

```javascript
{ label: 'fall_comp_axis', file: `${FULL}/FUN_00054250@00054250.c`, lo: 1, hi: 964,
    name: 'PRTouchEndstopWrapper.bed_mesh_fall_comp_axis', focus: 'the 3x3 axis-grid sag-comp. Confirm: i_q=floor(i*3/M), j_q=floor(j*3/N), add axis[3*i_q+j_q]. Capture exact quantisation.',
    port: 'mainline_klipper/klippy/extras/bed_mesh_fall_comp.py' },
```

> Source: `scratch/apax_extract_workflow.js:143-145`

Read the `focus`: it *asserts* a 3×3 quantised grid (`i_q=floor(i*3/M)`, add
`axis[3*i_q+j_q]`) and asks only to "confirm" it. That is the trap a spec-vs-port check
exists to catch: the port author had a model, and the prompt baked the model in as if it
were established. The extraction agent's job was to read the decomp *without* trusting that
framing — and the verifier's job was to refute it. The result
(`workflow_findings_2026-05-28.md:142-154`):

```text
## 8. bed_mesh_fall_comp_axis (FUN_00054250, 964 lines)

**NOT a 3×3 axis grid** (CORRECTED — verifier independently grep-confirmed zero
floor/reshape/rotate/quantize). Real signature:
`def bed_mesh_fall_comp_axis(self, matrix, comp_value)` (from caller FUN_00055aa8).
- `z_matrix = np.array(matrix, dtype=np.float64)` (the SEPARATE `matrix` arg, not
  the comp vector).
- `shape` must be a 2-element list/tuple (`M, N`); errors otherwise.
- Applies a **per-column addend** derived from a fit of `comp_value`:
  `z_matrix[:, j] += fit(comp_value)[j]`. The 9 config values
  (`bed_mesh_fall_comp_axis: ...` 9 floats) are `comp_value`, fit per-column —
  NOT a 3×3 quantised grid as my port implements.
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:142-154`

The phrase **"verifier independently grep-confirmed zero floor/reshape/rotate/quantize"**
is the methodological landmark: the refutation is not "I think it's per-column" — it is
"the binary contains *none* of the operations a 3×3 grid would require." A negative search
(the quantising op is absent) plus a positive one (a per-column op is present) is far
stronger than either alone. Now let's see both in the actual decomp.

### 4.2 No quantisation, and the shape gate (`FUN_00054250`)

`bed_mesh_fall_comp_axis` decompiles as `FUN_00054250`, 964 lines. Its entry and the
`np.array(...)` setup confirm the **two-argument** signature `(matrix, comp_value)` — the
matrix becomes `local_54` via `np.array(param_1, dtype=np.float64)`, and `param_2` is the
comp vector kept as `local_58`. Here is the entry and the array build, verbatim:

```c
/* FUN_00054250 @ 00054250 */

int FUN_00054250(int param_1,int *param_2)

{
  /* … ~25 local decls … */
  local_38 = (int *)0x0;
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  /* … fetch np (DAT_0015dd0c) … */
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar2,DAT_0015e274/*=array*/);
  /* … build (param_1,) tuple + {dtype: np.float64} kwargs … */
              local_54 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar1,piVar2,piVar3);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c:1-118`
> (declaration wall and refcount boilerplate elided; the landmarks are `np`/`array`/
> `float64` and the `__Pyx_PyObject_Call` that yields `local_54 = np.array(param_1, dtype=np.float64)`).

The first behavioral gate is the **shape check** — and it is exactly the gate that
disproves a 3×3 grid, because a 3×3-grid implementation would *reshape* or index `M` and
`N` into thirds; this code instead demands the matrix already be 2-D and reads its two
dimensions directly. Lines 315–362, verbatim with their surrounding bearings:

```c
                                FUN_00026bb0/*=Py_DECREF*/(local_60);
                                piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e350/*=shape*/);
                                if (piVar4 == (int *)0x0) {
                                  uVar13 = 0x122a0;
                                  piVar2 = (int *)0x0;
                                }
                                else {
                                  iVar6 = piVar4[1];
                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyTuple_Type);
                                  if ((iVar5 != 0) ||
                                     (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyList_Type), iVar6 != 0)) {
                                    iVar6 = piVar4[2];
                                    if (iVar6 != 2) {
                                      /* shape is not a 2-element tuple/list -> raise */
                                      if (iVar6 < 3) {
                                        if (-1 < iVar6) {
                                          FUN_0002662c();
                                        }
                                      }
                                      else {
                                        FUN_000265fc(2);
                                      }
                                      uVar13 = 0x122a8;
                                      /* … bail to LAB_00054508 … */
                                      goto LAB_00054508;
                                    }
                                    piVar2 = (int *)piVar4[3];        /* shape[0] = M */
                                    if (iVar5 == 0) {
                                      local_60 = (int *)*piVar2;
                                      piVar3 = (int *)piVar2[1];      /* shape[1] = N */
                                    }
                                    else {
                                      piVar3 = (int *)piVar4[4];
                                      local_60 = piVar2;
                                    }
                                    FUN_00027a8c/*=Py_INCREF*/(local_60);
                                    FUN_00027a8c/*=Py_INCREF*/(piVar3);
                                    FUN_00026bb0/*=Py_DECREF*/(piVar4);
LAB_00054a68:
                                    local_38 = piVar3;              /* keep N */
                                    iVar5 = PyObject_Size(param_2); /* len(comp_value) */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c:315-361`

Two landmarks here:

1. **`__Pyx_GetAttrStr(local_54, "shape")`** (L315) then **`if (iVar6 != 2) … raise`**
   (L326–346) — `z_matrix.shape` must be exactly 2 elements `(M, N)`; `piVar4[2]` is the
   tuple's `ob_size`. A 3×3-grid algorithm has no reason to assert this; a per-column
   algorithm needs `N` and so reads `shape[1]` (`piVar3` at L350/353) directly. **The
   `floor`/`reshape`/quantise the port assumed is simply not here.**
2. **`local_38 = piVar3`** keeps `N`, and immediately `PyObject_Size(param_2)` takes
   `len(comp_value)` (L361). The next thing the function does is compare those two — the
   **resize-to-N** step.

### 4.3 The resize-to-N — pad the comp vector with zeros

The comparison and pad are at L380–458. The function does
`PyObject_RichCompare(len(comp), N, Py_LT?)` and, when the comp vector is shorter than
`N`, extends it by appending `[0] * (N - len)`. Verbatim core (L380–443):

```c
                                      piVar3 = (int *)PyObject_RichCompare(piVar4,local_38,0);
                                      if (piVar3 != (int *)0x0) {
                                        FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                        iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(piVar3);
                                        /* … */
                                        if (iVar5 != 0) {            /* len(comp) < N : pad */
                                          piVar3 = (int *)PySequence_List(param_2);
                                          /* … */
                                            piVar1 = (int *)PyNumber_Subtract(local_38,piVar4); /* N - len */
                                            /* … */
                                              piVar4 = (int *)PyList_New(1);
                                              uVar13 = DAT_0015cc98;                 /* the fill value (0/0.0) */
                                              /* … */
                                                FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                *(undefined4 *)piVar4[3] = uVar13;   /* [fill] */
                                                piVar2 = (int *)PyNumber_InPlaceMultiply(piVar4,piVar1); /* [fill]*(N-len) */
                                                /* … */
                                                  piVar7 = (int *)PyNumber_Add(piVar3,piVar2);  /* list(comp) + [fill]*(N-len) */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c:380-439`
> (the symmetric `len(comp) > N` truncate branch lives just below; both reduce `comp` to
> length `N`).

That is `comp = list(comp_value) + [0.0] * (N - len)` — the **pad-with-zeros resize to N
columns** the port's `_resize` helper claims to mirror. The arithmetic is unmistakable:
`PyNumber_Subtract(N, len)` (L417), build a 1-element list of the fill `DAT_0015cc98`
(L423–430), `PyNumber_InPlaceMultiply` it `(N-len)` times (L431), `PyNumber_Add` it onto
`list(comp)` (L439).

### 4.4 The per-column add — `z[:, j] += comp[j]`

Now the payoff: the loop that *applies* the comp. The function iterates an index source and
for each column `j` constructs the **2-tuple `(slice, j)`** as a NumPy fancy index, reads
`z[:, j]`, adds `comp[j]`, and writes it back. The slice constant `DAT_0015d2f0` is the
`:` (full column). Verbatim, the whole apply body (L749–788):

```c
LAB_00054ed4:
    FUN_00027104/*=Py_XDECREF*/(piVar12);
    piVar1 = (int *)PyTuple_New(2);          /* build the index tuple ( :, j ) */
    iVar5 = DAT_0015d2f0;                     /* the slice ':'  (full column)  */
    piVar12 = piVar2;                         /* piVar2 = current column index j */
    if (piVar1 == (int *)0x0) {
      /* … error … */
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d2f0);
      piVar1[3] = iVar5;                       /* tuple[0] = slice(:)  */
      FUN_00027a8c/*=Py_INCREF*/(piVar2);
      piVar1[4] = (int)piVar2;                 /* tuple[1] = j         */
      piVar3 = (int *)FUN_0002e468(local_54,piVar1);   /* z_matrix[:, j]      (subscript) */
      if (piVar3 == (int *)0x0) {
        /* … */
      }
      piVar2 = (int *)FUN_0002e468(local_58,piVar2);   /* comp[j]             (subscript) */
      if (piVar2 == (int *)0x0) {
        /* … */
      }
      piVar8 = (int *)PyNumber_InPlaceAdd(piVar3,piVar2);   /* z[:, j] + comp[j] */
      if (piVar8 == (int *)0x0) {
        /* … */
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      FUN_00026bb0/*=Py_DECREF*/(piVar2);
      iVar5 = PyObject_SetItem(local_54,piVar1,piVar8);     /* z[:, j] = z[:, j] + comp[j] */
      if (-1 < iVar5) goto code_r0x00054f70;                /* loop back for next j        */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c:749-788`
> (`FUN_0002e468` is the subscript helper the verifier identified — *not* `PyNumber_Subtract`;
> see `workflow_findings_2026-05-28.md:52-54`. The loop back-edge is `code_r0x00054f70 →
> LAB_00054e88` at L951-954, advancing the column iterator.)

This is the spec, in the binary, beyond argument: build index `(slice(None), j)`, fetch
`z_matrix[:, j]`, **`+= comp[j]`**, `SetItem` back. A per-column constant offset across all
rows. There is no `i_q`, no `j_q`, no `floor`, no `3*i_q+j_q`. The 3×3 grid the port
implemented does not exist in `FUN_00054250`.

---

## 5. The port side — what `bed_mesh_fall_comp.py` does now

The corrected port is `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py`. Read its
`_apply_axis` against §4.4 (`bed_mesh_fall_comp.py:181-195`):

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

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:181-195`

And the resize helper it calls (`bed_mesh_fall_comp.py:151-157`):

```python
    @staticmethod
    def _resize(vec, n):
        """Match Creality's comp-vector resize: pad with 0.0 if shorter than
        n, truncate if longer. Verified in FUN_00054250 (axis) L361-460 and
        FUN_000516f0 (diagonal) L652-685 — `if len(comp) < N: comp =
        list(comp) + [0]*(N-len); else: comp = comp[:N]`."""
        return (list(vec) + [0.0] * max(0, n - len(vec)))[:n]
```

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:151-157`

Now do the line-for-behavior comparison — *both sides at once*, never one:

| Behavior | Decomp (`FUN_00054250`) | Port (`bed_mesh_fall_comp.py`) | Verdict |
|---|---|---|---|
| matrix is 2-D `(M, N)` | `shape` asserted `==2` (L322-346) | `M=len(probed)`, `N=len(probed[0])` (L187-188) | **match** (shape obtained, not quantised) |
| resize comp to N | `list(comp)+[0]*(N-len)` (L417-439) | `_resize` pad-0/truncate (L157) | **match** |
| apply rule | `z[:, j] += comp[j]` (L767-787) | `probed[i][j] += fit[j]` ∀i (L192-194) | **match** (the Python double loop *is* `z[:,j]+=`) |
| ~~3×3 grid quantise~~ | **absent** (no floor/reshape) | **absent** (removed) | **match** (former divergence, now FIXED) |

Every row is `match`. So the PortCheck for `fall_comp_axis` *today* is `severity: none`.
But the *history* — the strikethrough in §3's table — is `critical`: a probed mesh
"corrected" by a 3×3-quantised grid instead of a per-column profile would have added the
wrong sag offset to most cells, silently warping every print on a large bed. That is the
difference between a behavioral and a critical grade: **critical = the wrong result breaks
the subsystem's purpose**, and a fall-compensation that compensates the wrong axis does
exactly that.

---

## 6. The harder twin — `fall_comp_diagonal`, and the limit of static confidence

The `fall_comp_diagonal` row got fixed the same way, but it teaches a *second* lesson:
you can confirm an algorithm's *shape* from the binary and still have to mark one detail
**validated-pending-bench**. Honesty about *which* part of a match you cannot close
statically is itself part of the discipline.

`bed_mesh_fall_comp_diagonal` is `FUN_000516f0` (1,564 lines). Its skeleton, read by the
string landmarks (Ch. 2) and the `np` attribute fetches (Ch. 5):

```c
                          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e314/*=rot90*/);
                          /* … build (z_matrix,) tuple … */
                                iVar5 = PyDict_SetItem(iVar3,DAT_0015e318/*=k*/,DAT_0015ccc4);  /* rot90(..., k=<DAT_0015ccc4>) */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000516f0@000516f0.c:248-274`

So the first operation is `np.rot90(z_matrix, k=<const>)` — the rotation the port's
`_rot90` mirrors. After rotating, the function runs the **same shape-gate + resize-to-N +
per-column-add** core as the axis function — including the identical `(slice, j)` index
construction and `PyObject_SetItem`:

```c
                                                      iVar4 = PyTuple_New(2);          /* index tuple ( :, j ) on the ROTATED matrix */
                                                      /* … */
                                                      *(int *)(iVar4 + 0xc) = local_7c;  /* tuple[0] = slice ':'   (local_7c) */
                                                      *(int *)(iVar4 + 0x10) = local_70; /* tuple[1] = j           (local_70) */
                                                      iVar2 = FUN_0002e468(local_74,iVar4);   /* rotated[:, j]        */
                                                      /* … */
                                                      iVar1 = FUN_0002e468(iVar7,iVar1);      /* comp[j]              */
                                                      /* … */
                                                      iVar1 = PyNumber_InPlaceAdd(iVar2,iVar9);   /* rotated[:,j] + comp[j] */
                                                      /* … */
                                                      iVar2 = PyObject_SetItem(local_74,iVar4,iVar1);  /* rotated[:,j] = … */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000516f0@000516f0.c:810-862`
> (`local_74` is the rotated `z_matrix`; the loop is the diagonal analog of axis's
> L749-788 in §4.4).

Then it rotates *back* with a **second `rot90`, but a different `k`**:

```c
                                                          iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e314/*=rot90*/);
                                                          /* … build (rotated,) tuple … */
                                                              iVar2 = PyDict_SetItem(iVar1,DAT_0015e318/*=k*/,DAT_0015d11c); /* rot90(..., k=<DAT_0015d11c>) — DIFFERENT const */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000516f0@000516f0.c:1030-1052`

The two `k` constants differ (`DAT_0015ccc4` forward at L274, `DAT_0015d11c` back at L1051)
— consistent with "rotate one way, add per-column, rotate the *inverse* way." The log
strings the function emits along the route confirm the order and are free narration:
`rotated_matrix` (DAT_0015e33c, L424), `after comp rotated_matrix` (DAT_0015e364, L972),
`after comp rotated_matrix 90` (DAT_0015e384, L1137). The whole pipeline is therefore:
**rot90 → resize comp to rotated width → `rotated[:,j] += comp[j]` → rot90-back → tolist.**

The matching port (`bed_mesh_fall_comp.py:159-179`):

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

> Source: `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:159-179`

The PortCheck verdict here is **`matches` on the shape, with one carried residual**: the
*sequence* (rot90 → per-column add → rot-back) is confirmed from both sides, but the port
NOTE explicitly flags "rotate-back direction and the exact per-column vs per-row index are
**validated-pending-bench**." The two distinct `k` constants tell you the directions
differ but not, with static certainty, that the port's `_rot90`/`_rot270` pairing matches
Creality's `DAT_0015ccc4`/`DAT_0015d11c` pairing in the same handedness. That is a
**behavioral** residual that the table's own annotation
(`workflow_findings_2026-05-28.md:170`: *"rotate-back dir + index validated-pending-bench"*)
preserves rather than papers over. Recording the residual honestly is the difference
between a PortCheck and wishful thinking.

---

## 7. Divergences flow both ways — the spec can be the wrong one

The `fall_comp_*` cases are "port wrong, decomp right." The opposite happens just as often,
and a PortCheck that only ever blames the port is itself unreliable. The same workflow file
records the spec being refuted by *re-reading the decomp* — the Verify phase's whole
purpose. The summary note (`workflow_findings_2026-05-28.md:50-54`):

```text
## 2. (verify-flagged corrections applied above)
AUTO_APAX[2/5]: monotonicity do/while loops while `a_i <= b` (exits when `a_i > b`),
NOT the inverse the first pass wrote. AUTO_APAX[5/5]: `FUN_0002e468` is a subscript
helper, NOT PyNumber_Subtract; `down_cnt` uses the list `ob_size` (len) slot.
```

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:50-54`

Read what that is: the *first-pass spec* claimed an inverted loop condition and
mis-identified `FUN_0002e468` as a subtraction. Both are **decomp-reading errors**, caught
by an adversarial second read — and the second one matters *for this very chapter*, because
`FUN_0002e468` is the exact subscript helper we relied on in §4.4 to read `z[:, j]` and
`comp[j]`. Had the spec been frozen with `FUN_0002e468 = PyNumber_Subtract`, the
`fall_comp_axis` apply rule would have read as `z[:,j] - comp[j]` — a **sign error**, the
classic behavioral-grade divergence.

The general rule for resolving a PortCheck mismatch, before you touch any code:

> **When the port and the spec disagree, do not assume the port is wrong. Re-read the
> decomp lines the spec cited, independently. The mismatch is evidence that *one* of them
> is wrong — and the cheapest thing to re-verify is your own reading.**

This is the golden rule from Volume 101 (a claim is solid when two independent sources
agree) turned into a procedure: the port *is* your second independent source. A
disagreement is the alarm; which side moves depends on which one the binary supports.

---

## 8. Diagram — the `fall_comp_axis` divergence, classified

The side-by-side comparison for the headline case, drawn as the PortCheck the schema
produces. Edges are colored by the verdict the table assigns: confirmed `match`, the
former `critical` divergence (now fixed), and the carried `behavioral` residual on the
diagonal twin.

```{mermaid}
flowchart TB
    subgraph DECOMP["DECOMP — FUN_00054250 (bed_mesh_fall_comp_axis), ground truth"]
        D1["L315  __Pyx_GetAttrStr(z, 'shape')"]
        D2["L322-346  assert shape == 2  (M, N)  — NO floor/reshape/quantise"]
        D3["L361-439  comp = list(comp_value) + [0]*(N-len)   (resize to N)"]
        D4["L749-788  build index (slice ':', j); z[:, j] = z[:, j] + comp[j]   (per-column add)"]
        D1 --> D2 --> D3 --> D4
    end

    subgraph PORT["PORT — bed_mesh_fall_comp.py::_apply_axis"]
        P1["L187-188  M=len(probed); N=len(probed[0])"]
        P2["(no quantise — removed)"]
        P3["L157  _resize(self.axis, N)  = pad-0 / truncate"]
        P4["L192-194  for i,j: probed[i][j] += fit[j]"]
        P1 --> P2 --> P3 --> P4
    end

    OLD["ORIGINAL PORT (refuted): 3x3 quantised grid<br/>i_q=floor(i*3/M), add axis[3*i_q+j_q]"]

    D2 -. "match" .-> P1
    D3 == "match" ==> P3
    D4 == "match" ==> P4
    OLD == "CRITICAL divergence: wrong axis -> warps mesh" ==> D4
    OLD -. "FIXED 2026-05-28 (port rewritten to per-column)" .-> P4

    DIAG["fall_comp_diagonal (FUN_000516f0): rot90(k=DAT_0015ccc4) -> per-col add -> rot90(k=DAT_0015d11c)<br/>shape MATCHES; rotate-back handedness = BEHAVIORAL residual (validated-pending-bench)"]
    PORT -. "twin case" .-> DIAG

    classDef match stroke:#009E73,stroke-width:2px;
    classDef crit  stroke:#D55E00,stroke-width:3px;
    class P1,P3,P4 match;
    class OLD crit;
```

> Sources for every node: decomp lines from
> `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c`
> (§4); port lines from `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py` (§5);
> the verdict edges from `workflow_findings_2026-05-28.md:162-174` (§3).

The figure's message: of four behaviors, the port now matches three outright and the
fourth (the deleted quantise) is a *removed* node — and the one bold red edge is the
critical divergence the comparison existed to catch. The diagonal twin hangs off the side
with its honest `behavioral` residual.

---

## 9. Recreate-anywhere recipe

The target (Cython/NumPy on ARM, a Klipper port in Python) sets the *specifics*; the
spec-vs-port discipline is universal.

1. **Make the spec concrete and citable.** Before comparing, your extraction must be a
   list of behaviors each anchored to decomp lines (the `key_arithmetic`/`evidence_lines`
   of `EXTRACT_SCHEMA`). A vague spec ("it compensates for sag") cannot be checked.
2. **Pair the right two artifacts.** Confirm the port file *is* the re-implementation of
   *this* function (name, config keys, hook point). The harness does this via the `port:`
   field on each target (`apax_extract_workflow.js:133/142/145/148/151/154`). Mis-pairing
   produces an all-divergences PortCheck — the smell of a wrong pairing.
3. **Walk behavior-by-behavior, never line-by-line.** Build the §5-style table: one row
   per *behavior* (gate, resize, apply rule, ordering), with the decomp cite in one column
   and the port cite in the other. Decompiled C and Python never look alike; you compare
   what they *do*.
4. **Classify each row** `match` / `cosmetic` / `behavioral` / `critical`. Cosmetic =
   different names/logging/structure, identical result. Behavioral = different result on
   some inputs. Critical = wrong result that defeats the subsystem's purpose.
5. **Substantiate every divergence from both sides.** A divergence with a cite on only one
   side is a hypothesis; mark it so. (`apax_extract_workflow.js:221`: *"Only flag a
   divergence you can substantiate from both sources."*)
6. **On a mismatch, ask which side is wrong before fixing.** Re-read the cited decomp lines
   independently (§7). The cheapest re-verification is your own reading; the binary is the
   tiebreaker.
7. **Record residuals you cannot close statically** as `behavioral`/pending, not as
   `match`. (The diagonal rotate-back handedness, §6.)
8. **Emit `recommended_fixes` and a single worst-case `severity`.** The whole PortCheck is
   graded by its worst row.

What changes off-target: a **C++ vtable port** compares your reconstructed method against
the class's source — your "decomp side" is RTTI/vtable-derived. A **protocol re-impl**
compares your spec against captured wire bytes — ground truth is the *trace*, not a port,
which is RE Masters / PhD territory. A **Go or .NET** target swaps the idioms (Ch. 5–8) but
the four-way severity classification is identical. The constant across all of them: **the
spec is a claim; an independent re-implementation is how you falsify it.**

---

## 10. Pitfalls

- **Trusting the focus prompt's framing.** The `fall_comp_axis` target *asked to "confirm"*
  a 3×3 grid (`apax_extract_workflow.js:144`). The 3×3 grid was false. Symptom: your spec
  parrots the model the prompt assumed. Fix: read the decomp to *refute* the framing, not
  confirm it — run the negative search (§4.1: "grep-confirmed zero floor/reshape/quantize").

- **Comparing one side only.** Declaring "the port is wrong" from the port alone (or "it
  matches" from the decomp alone) is the cardinal sin. Symptom: a `divergences[]` entry
  with one cite. Fix: every row of your comparison table needs *two* cites (§5).

- **Grading by appearance instead of behavior.** The port's `_apply_axis` is a Python
  double `for i: for j:` loop; the decomp is a single NumPy `z[:, j] +=`. They *look*
  nothing alike and are behaviorally identical. Symptom: you flag a "missing vectorization"
  divergence. Fix: ask what each *computes*, not how it's spelled.

- **Mistaking a subscript for arithmetic.** `FUN_0002e468` is a *subscript* helper, not
  `PyNumber_Subtract` (`workflow_findings_2026-05-28.md:52-54`). Reading it as subtraction
  turns `z[:,j]` into `z - j` and silently flips the apply rule to a sign error. Symptom:
  a phantom behavioral divergence. Fix: trust the verified helper semantics (the LEGEND,
  `apax_extract_workflow.js:25-39`) over Ghidra's guessed arg shapes.

- **Calling a behavioral residual a match.** The diagonal rotate-back handedness is *not*
  statically settled (§6); recording it as `match` would hide a real risk. Symptom: a
  PortCheck with `severity: none` and a NOTE in the code that says "pending-bench." Fix:
  the worst row sets the severity; a pending residual is at least `behavioral`.

- **Confusing a deliberate divergence with a defect.** `apax search` is a linear sweep in
  the port and a bisection in Creality — *on purpose*, documented, bench-deferred
  (`workflow_findings_2026-05-28.md:166`). Symptom: you "fix" an intentional simplification
  and reintroduce 27,000 lines of behavior the port chose to drop. Fix: a divergence the
  port's NOTE already owns is `behavioral — documented`, not a bug to silently close.

---

## 11. Exercise

You have the decomp and the port for every row of the §3 summary table. Pick **one
non-trivial row** and produce a `PortCheck` record in the schema's shape, substantiated
from *both* sources.

**Recommended target — the `outlier criterion` row** (`severity` should come out
`behavioral`, "divergent — documented"):

1. **Decomp side.** Read `workflow_findings_2026-05-28.md:86-99` (`probe_outlier_check`,
   `FUN_000c26f0`) for the spec, then confirm at least one claim against the decomp file
   `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000c26f0@000c26f0.c` — in
   particular the **global** statistics (`mean = sum/len`, `spread = var**0.5`) and the
   **dead-band-as-FLOOR** limits (`up_lim = max(mean + err_vari*spread, +err_dead)`).
2. **Port side.** Read `mainline_klipper/klippy/extras/load_cell_outlier_check.py` —
   `_extend_reflect` / `_neighbourhood_mean` and the threshold test (header L6-14). Note
   that it uses a **3×3 local neighbourhood mean** and a **fixed `threshold`**, not global
   mean ± `err_vari·std` with an `err_dead` floor.
3. **Write the record.** Fill out, with a cite on *both* sides of every `divergences[]`
   entry:

   ```json
   {
     "target": "PRTouchEndstopWrapper.probe_outlier_check",
     "port_file": "mainline_klipper/klippy/extras/load_cell_outlier_check.py",
     "matches": ["…  (e.g. (M+2)×(N+2) border-reflection extension — exten_matx vs _extend_reflect)"],
     "divergences": [
       "criterion: Creality global mean±err_vari·std (workflow §4, FUN_000c26f0) vs port 3×3 neighbourhood mean (load_cell_outlier_check.py:50-57) — substantiate BOTH",
       "dead-band: Creality err_dead is a FLOOR (max(…, +err_dead)) vs port fixed threshold (header L18) — substantiate BOTH"
     ],
     "severity": "behavioral",
     "recommended_fixes": ["… or argue it is a documented, bench-deferred divergence"]
   }
   ```

   *Checkable result:* your `severity` is `behavioral` (different flagging on some meshes,
   not a crash); your `matches[]` is **non-empty** (the border-reflection extension agrees
   — `exten_matx`/`_extend_reflect`); and **every** `divergences[]` entry cites a decomp
   line *and* a port line. If any divergence has only one cite, it is a hypothesis — demote
   it until you can find the second source.

4. **Generalize.** Take any function you reversed on your own machine and any
   re-implementation of it (yours or upstream's). Produce its PortCheck. Then deliberately
   introduce one operator flip into your *spec* (not the port) and show how the
   port-vs-spec comparison surfaces it as a divergence — proving §7's claim that the port
   is also a check on *your reading*.

> **Checkpoint:** you can now close the loop on reading at scale — turn a spec extracted
> from a giant function into a graded, two-sided, citable comparison against an independent
> port, and tell apart a wrong port, a wrong reading, and a deliberate divergence. That is
> the verification mindset RE Masters is built on: the next volume scales this from one
> hand-walked PortCheck to a fanned-out, adversarially-verified pipeline over the whole
> subsystem, and then asks the question this chapter cannot — *which* of the documented
> behavioral divergences actually matters on the physical machine.
