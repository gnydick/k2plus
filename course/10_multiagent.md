> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 10 — Scaling with multi-agent extraction + adversarial verification

Five mega-functions, each 10k–32k decompiled lines, is more than one reader can do
carefully without errors creeping in. The answer is to **fan the work out**: many
agents each extract one section in parallel, then a *second, adversarial* agent
re-reads the same lines trying to *refute* the first. This chapter is the structure
that caught six real errors before they reached the deliverable.

The real script is `scratch/apax_extract_workflow.js` (a Workflow-tool script). It
has three phases: **Extract → Verify → PortCheck.**

## Why two agents per section beats one careful agent

A single agent that both extracts *and* checks its own work has a conflict of
interest — it's motivated to confirm what it just wrote. Splitting the roles removes
that: the verifier is told to **refute**, defaults to skepticism, and only confirms
what it can independently point at. This mirrors the golden rule mechanically — the
verifier *is* the second source.

## The shared legend: making the agents read decomp correctly

Every agent gets the same orientation block (`LEGEND` in the script) so they read the
annotations from Chapters 7–8 consistently. The crucial parts:

```
INLINE ANNOTATIONS (trust these — recovered ground truth):
  DAT_xxxxxxxx/*=foo*/   = the Python identifier/string constant "foo"
  FUN_xxxxxxxx/*=Bar*/   = a resolved CPython API or Cython helper "Bar"

CYTHON HELPER SEMANTICS:
  __Pyx_GetAttrStr(obj, /*=attr*/)    = obj.attr
  __Pyx_GetItemInt(seq, i, ...)       = seq[i]
  __Pyx_PyObject_CallOneArg(f, a)     = f(a)
  __Pyx_PyObject_IsTrue(x)            = bool(x)   (truthiness, NOT len)
  Py_IS_TYPE(obj, &PyXxx_Type)        = type(obj) is Xxx (EXACT type)
  PyNumber_Add/Subtract/Multiply/... = + - * / % ** -x
CONVENTIONS:
  param_1 is almost always 'self'.
  Ghidra may mis-recover helper arg counts — trust the SEMANTICS over the arg list.
YOUR JOB: recover the real algorithm, not the boilerplate. EXACT arithmetic,
cite line numbers, distinguish CONFIRMED from INFERRED, never invent.
```

That last line is the anti-fabrication rule, embedded into the worker's contract.

## Structured output beats free text

Each agent returns a **schema-validated** object, not prose — so results are
machine-mergeable and every field is forced. The extract schema demands
`key_arithmetic` (exact formulas with line cites), `evidence_lines`
(`"L1234: <snippet>"` anchors), and an explicit `unknowns` list. The verify schema
forces a `verdict ∈ {confirmed, minor_errors, major_errors}`, a `fabrications` list,
and `corrections` with line cites.

## Splitting a 27,874-line function into reviewable sections

You don't hand an agent 28k lines. `cmd_AUTO_APAX` is cut into **five** line-ranged
sections, each with a *specific* focus question:

```js
{ label: 'AUTO_APAX[2/5] per-iter PA update', lo: 5600, hi: 11200,
  focus: 'sys_pavl rewrites (L5921,7162,...) — the per-candidate PA value update.
          How is each PA candidate generated?' }
```

Pointed focus questions ("what is the objective function?", "capture the exact 5-row
reprobe policy matrix") keep each agent on a tractable slice and make their outputs
composable into the whole algorithm.

## The pipeline, not a barrier

The extract→verify chain runs as a `pipeline()`: each section is verified the moment
its extraction finishes, rather than waiting for all extractions. Section 2 can be
under adversarial review while section 4 is still being extracted — no wasted wall
clock. (Use a barrier only when a stage genuinely needs *all* prior results; here it
doesn't.)

## Phase 3: PortCheck — comparing RE against our own re-implementation

For every function that already had a mainline port, a third agent compares the
*verified* Creality algorithm against our port file and reports `divergences` with a
`severity ∈ {none, cosmetic, behavioral, critical}`. This is how the port stays
honest: the RE and the re-implementation are checked against each other by a third
party that wrote neither.

## What it caught: six real errors

The adversarial verify pass found **six** concrete mistakes in the first extraction
round — inverted comparison operators (`<` vs `>`), and **swapped sin/cos** in the
waveform math (the seed of the Chapter 13 correction). Every one was a
plausible-looking line that a single reader would have shipped. The PortCheck phase
is also what surfaced that **`fall_comp` was wrong in the port** — the focus questions
in the script still contain the *old* (wrong) hypotheses on purpose:

```js
focus: 'Confirm: rotate matrix 90, add diagonal[(i+j) mod N]...'   // diagonal — WRONG guess
focus: 'Confirm: i_q=floor(i*3/M)... add axis[3*i_q+j_q]...'        // axis — WRONG 3x3 guess
```

The verified extraction *refuted* both guesses (it's a per-column resize, not a
modulo band or a 3×3 grid), and we fixed `bed_mesh_fall_comp.py` accordingly — the
subject of the next chapter.

> There's a sibling script `scratch/bedmesh_extract_workflow.js` for the mesh path,
> and `scratch/harvest_workflow.cjs` to recover the structured outputs from agent
> transcripts after a run. The verified findings land in
> `scratch/transcriptions/workflow_findings_2026-05-28.md`.

Next: [Chapter 11 — Re-implementing on stock Klipper](11_the_port.md)
