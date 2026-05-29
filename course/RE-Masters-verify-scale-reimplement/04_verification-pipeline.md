# RE Masters · Chapter 4 — A Verification Pipeline: extract → verify → portcheck

> **Objective.** After this chapter you can build a multi-stage automated RE pipeline:
> decompose a target into work units, run a fixed staged pipeline (**Extract → Verify →
> PortCheck**) over each unit, and **constrain every stage's output to a JSON schema** so
> independent agents' results aggregate without prose-wrangling. You'll see the *actual*
> harness that produced the K2 Plus `prtouch_v3` findings — its phase declaration, its
> shared LEGEND, its schemas, and the two-stage `extract.then(verify)` chaining with a
> PortCheck stage gated on whether a target even has a port — and you'll know how to
> rebuild the pattern on any target.

---

## 1. Concept

Chapter 1 taught you to *grade* a single claim by demanding two independent evidence
classes. Chapter 3 (the adversarial-self-review chapter ch.1's checkpoint forward-points
to) made the "second reader" an *adversarial* one. Both chapters operated on **one claim
at a time, by hand**. This chapter is about what happens when "by hand" stops scaling.

`prtouch_v3` is not one function. It is `cmd_AUTO_APAX` at **27,874 lines**,
`cmd_BED_MESH_CALIBRATE` at **32,592**, `probe_outlier_check` at **19,828**,
`get_bst_time` at **10,144** — decompiled Cython, each a wall of `FUN_`/`DAT_`/`puVarN`.
No single heroic read covers that; and even if it did, a single reader is *one evidence
class that can be wrong consistently* (ch.1 §9, "one source read twice ≠ two sources").
The Masters-level move is to make the *process* itself produce triangulated, auditable
output at scale.

The transferable principle, in one sentence:

> **Scale demands structure: decompose the target into work units, run a fixed staged
> pipeline over each unit, and constrain every stage's output to a schema so results
> merge mechanically instead of by hand.**

Three structural commitments make that work, and the rest of the chapter is each one on
the real harness:

1. **Fixed phases.** Every work unit goes through the *same* named stages in the *same*
   order — here **Extract → Verify → PortCheck**. A reader (or a script) knows exactly
   what each artifact is and what produced it.
2. **A shared orientation (the LEGEND).** Independent agents only produce *comparable*
   output if they read the target the *same way*. The single biggest lever in the whole
   harness is a block of text — the reading guide for the Cython decomp — **injected
   verbatim into every agent's prompt**. It is the reusable "how to read this binary"
   that makes N independent reads commensurable.
3. **Schema-constrained outputs.** Each stage returns JSON matching a fixed schema with
   *required* fields. That is what turns "596 raw agent payloads" into "17 extractions +
   15 verifications" that aggregate into one findings table — no prose to reconcile.

The harness lives in `scratch/apax_extract_workflow.js`. It is the literal program that
generated `scratch/transcriptions/workflow_findings_2026-05-28.md` (the file ch.1 quoted
throughout) under run `wf_21d6d647-19d`. We read it end to end.

---

## 2. The phase declaration — naming the stages once, at the top

A pipeline whose stages are implicit is unauditable: you can't tell, looking at an
output, which stage produced it or what that stage was *for*. So the very first thing
the harness does is **declare its phases as data**. Verbatim,
`scratch/apax_extract_workflow.js:1-9`:

```js
export const meta = {
  name: 'prtouch-v3-algo-extract',
  description: 'Extract + adversarially verify prtouch_v3 algorithms from the ground-truth-annotated Ghidra decomp',
  phases: [
    { title: 'Extract', detail: 'one agent per function/section → Python-equivalent algorithm' },
    { title: 'Verify', detail: 'adversarial re-read of the same decomp region per extraction' },
    { title: 'PortCheck', detail: 'compare extracted Creality algo vs existing mainline_klipper port' },
  ],
}
```

This nine-line block is the contract for the whole run. Read the three `detail` strings as
the *job description* of each stage, because they map one-to-one onto the three pillars of
this book's methodology:

- **`Extract` — "one agent per function/section → Python-equivalent algorithm."** This is
  the *decomposition* commitment. The unit of work is "a function (or a line-range
  *section* of a function too big to read whole)", and the deliverable per unit is
  Python-equivalent pseudocode. One agent, one unit — so the agents are *independent*
  (each reads only its slice, none sees the others' answers).
- **`Verify` — "adversarial re-read of the *same* decomp region per extraction."** This
  is the *triangulation* commitment from ch.1, mechanized. Note the word **same**: the
  verifier re-reads the identical line range. That looks like it violates ch.1's "one
  source read twice" warning — but it doesn't, because the verifier is given a different
  *job* (refute, not extract) and a different schema (find fabrications, not produce
  algorithm). Two readings of the same bytes with *opposed objectives* fail differently;
  that is what makes "the verifier caught 6 major errors" possible.
- **`PortCheck` — "compare extracted Creality algo vs existing mainline_klipper port."**
  This is the *re-implementation discipline* commitment (the volume's third theme): where
  a mainline port already exists, a third stage diffs the verified Creality algorithm
  against the port to surface behavioral divergence.

The landmark to internalize: **the phases are declared as a data structure, not buried in
control flow.** When you later read `phase('Extract')` and `phase('PortCheck')` calls in
the body (§5), they refer back to *these* names. Anyone auditing the run can read this one
block and know the entire shape of what happened — three stages, in this order, with these
jobs. That is the difference between "I ran some agents" (banned by the curriculum's
"show the script" rule) and a reproducible pipeline.

---

## 3. The shared LEGEND — the reusable reading guide injected into every prompt

Here is the keystone. Independent agents reading the same binary will only produce
*mergeable* output if they share a *reading model* of that binary — what the annotations
mean, what's boilerplate, what the calling convention is. In a one-person read that model
lives in your head. To fan the work across N agents you must **externalize it into text
and inject it into every prompt**. That externalized model is the `LEGEND`. Verbatim,
`scratch/apax_extract_workflow.js:17-53`:

```js
const LEGEND = `
This file is Ghidra decompiler output of a Cython-compiled Python module
(prtouch_v3_wrapper.cpython-39.so, ARM, Python 3.9.12). Reading guide:

INLINE ANNOTATIONS (trust these — they are recovered ground truth):
  DAT_xxxxxxxx/*=foo*/   = the Python identifier/string constant "foo"
  FUN_xxxxxxxx/*=Bar*/   = a resolved CPython API or Cython helper "Bar"

CYTHON HELPER SEMANTICS (verified by decompiling each helper body):
  Py_DECREF / Py_INCREF / Py_XDECREF  = refcounting — IGNORE as boilerplate
  __Pyx_GetAttrStr(obj, /*=attr*/)    = obj.attr        (attribute read)
  __Pyx_SetAttrStr(obj, /*=attr*/, v) = obj.attr = v    (attribute write)
  __Pyx_GetModuleGlobalName(/*=g*/)   = load global/builtin g  (NameError if absent)
  __Pyx_GetItemInt(seq, i, ...)       = seq[i]          (int index)
  __Pyx_PyObject_CallOneArg(f, a)     = f(a)
  __Pyx_PyObject_Call2Args(f, a, b)   = f(a, b)
  __Pyx_PyObject_Call(f, args, kw)    = f(*args, **kw)
  __Pyx_PyObject_IsTrue(x)            = bool(x)          (truthiness, NOT len)
  Py_IS_TYPE(obj->type, &PyXxx_Type)  = type(obj) is Xxx (EXACT type, not isinstance)
  PyErr_GivenExceptionMatches(e, t)   = isinstance-style exception match
  PyFloat_FromDouble / PyLong_From*   = number boxing — note the VALUE, ignore the box
  PyNumber_Add/Subtract/Multiply/TrueDivide/Remainder/Power/Negative = + - * / % ** -x

CONVENTIONS:
  param_1 is almost always 'self' (the PRTouchEndstopWrapper / PrtouchPres / PrtouchApax instance).
  Self-attribute reads/writes via __Pyx_GetAttrStr/__Pyx_SetAttrStr name the field in /*=...*/.
  Local PyObject* temporaries (local_xx, puVarN, iVarN) are intermediate values.
  Ghidra may mis-recover arg counts on the helpers (e.g. show 6 args to a 2-arg Py_IS_TYPE) —
  trust the helper SEMANTICS above over Ghidra's arg list.

YOUR JOB: recover the real algorithm, not the boilerplate. Produce Python-equivalent
pseudocode that a Klipper developer could reimplement from. Capture EXACT arithmetic
(every *, +, comparison, threshold) on the named domain variables. Cite decomp line
numbers for each non-trivial step. If a step is genuinely unrecoverable, say so in
'unknowns' — do NOT invent. Distinguish CONFIRMED (you can point at the lines) from
INFERRED (plausible from context).
`
```

This is everything Volumes 301 and 401 taught, compressed into a prompt fragment. Walk the
four blocks, because each one *prevents a specific class of cross-agent disagreement*:

1. **The header pins the artifact.** `Ghidra decompiler output of a Cython-compiled Python
   module (prtouch_v3_wrapper.cpython-39.so, ARM, Python 3.9.12).` Every agent now knows
   the bitness, the language runtime, and the toolchain — so none of them mistakes a
   32-bit pointer arithmetic idiom for domain math. (Compare ch.1 §6's legend: "record
   each class's address space / version / units so cross-checks don't false-disagree."
   Same defense, applied to *agents* instead of evidence classes.)
2. **INLINE ANNOTATIONS — "trust these — they are recovered ground truth."** This tells
   every agent that the `/*=foo*/` comments (the `DAT_→name` recovery from RE-301 ch.3,
   and the `FUN_→name` call-side recovery from RE-301 ch.4) are *not* the agent's to second-guess. Without
   this line, one agent treats `DAT_0015dd0c/*=np*/` as "the numpy module" and another
   treats it as "an unknown global", and their extractions can't be merged. The LEGEND
   *forecloses that fork.*
3. **CYTHON HELPER SEMANTICS — the `FUN_` decode table, with a critical instruction.**
   Each line maps a Cython runtime helper to its Python meaning, and several carry an
   explicit *negation* to kill a common misread: `__Pyx_PyObject_IsTrue(x) = bool(x)
   (truthiness, NOT len)`, and `Py_IS_TYPE(...) = type(obj) is Xxx (EXACT type, not
   isinstance)`. These were not guessed — the comment on line 25 says they are *"verified
   by decompiling each helper body."* That is the PLT-thunk / call-side resolution work of
   RE-301 ch.4 (the `evidence/2026-05-28_plt_thunks.tsv` table — see the Exercise),
   promoted from a lookup table into the agents' shared vocabulary.
4. **CONVENTIONS — and the single most important line in the file.** `Ghidra may
   mis-recover arg counts on the helpers (e.g. show 6 args to a 2-arg Py_IS_TYPE) — trust
   the helper SEMANTICS above over Ghidra's arg list.` This instruction tells every agent
   to **distrust one specific failure mode of the decompiler and override it with the
   LEGEND's ground truth.** It is load-bearing: get it wrong and every type-check in
   27,874 lines gets misread (the Exercise makes you find the row that justifies it).
5. **YOUR JOB — the output discipline, baked into the prompt.** The closing paragraph is
   ch.1's grading rule restated as an instruction: *"Distinguish CONFIRMED (you can point
   at the lines) from INFERRED (plausible from context)"* and *"If a step is genuinely
   unrecoverable, say so in 'unknowns' — do NOT invent."* The anti-fabrication rule isn't
   enforced *after* the fact; it's written into the agent's job description *before* it
   reads a line.

**Why one shared LEGEND and not per-agent instructions?** Because *comparability* is the
whole point. The Verify stage (§5) re-reads the same region; the only way its verdict is
meaningful is if the verifier read the decomp under the *identical* conventions as the
extractor. The LEGEND is injected into the extractor prompt *and* the verifier prompt
verbatim (you'll see `${LEGEND}` at the top of both in §5). Same reading model → a
disagreement is a *real* disagreement about the algorithm, not an artifact of two agents
interpreting `Py_IS_TYPE` differently. **The LEGEND is the control variable that makes the
adversarial check valid.**

The annotations the LEGEND tells agents to trust are real and present in the decomp. Here
is the head of one of the actual files the agents read — `fall_comp_diagonal`,
`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000516f0@000516f0.c:32-47`
(lead-in from the locals block so you can see where you are):

```c
  local_38 = 0;
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e2cc && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e2c8
     ) {
    if (DAT_0015e2d0 == 0) {
      iVar2 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar2 = DAT_0015e2d0;
    }
  }
  else {
    iVar2 = FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e2c8);
  }
```

Read this *through the LEGEND* and it de-fogs instantly: `FUN_00027a8c/*=Py_INCREF*/` is
"refcounting — IGNORE as boilerplate", so the first and the `else`-branch `Py_INCREF` lines
are noise; `FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/)` is "load
global `np`" — i.e. `import numpy as np` being fetched. So the real content of this block
is *"get the numpy module (cached in `DAT_0015e2d0` or freshly loaded)."* An agent without
the LEGEND would burn effort explaining the `Py_INCREF` calls; an agent *with* it strips
them and reports `z = np.array(matrix, ...)`. That stripping, done identically by every
agent, is what makes the 17 extractions mergeable.

---

## 4. The EXTRACT_SCHEMA — making outputs machine-mergeable

The LEGEND standardizes the *input* reading. The schema standardizes the *output shape*.
Without it, agent A returns three paragraphs of prose and agent B returns a bullet list,
and aggregating 17 of them is a manual slog (and the curriculum's banned "I ran a script"
hand-wave). With it, every Extract result is the *same JSON object*, mergeable by field.
Verbatim, `scratch/apax_extract_workflow.js:55-70`:

```js
const EXTRACT_SCHEMA = {
  type: 'object',
  additionalProperties: false,
  properties: {
    target: { type: 'string' },
    one_line_purpose: { type: 'string' },
    python_equivalent: { type: 'string', description: 'Python-equivalent pseudocode of the real algorithm (boilerplate stripped)' },
    key_arithmetic: { type: 'array', items: { type: 'string' }, description: 'exact formulas/thresholds with line cites' },
    control_flow: { type: 'string', description: 'high-level control-flow summary' },
    domain_findings: { type: 'array', items: { type: 'string' }, description: 'apax: PA candidate gen / scoring / convergence; mesh: matrix math; etc.' },
    cut_cont_role: { type: 'string', description: 'if CUT_CONT appears in this region, what it controls; else empty' },
    unknowns: { type: 'array', items: { type: 'string' } },
    evidence_lines: { type: 'array', items: { type: 'string' }, description: '"L1234: <decomp snippet>" anchors' },
  },
  required: ['target', 'one_line_purpose', 'python_equivalent', 'control_flow', 'evidence_lines'],
}
```

Every design choice here encodes a lesson from the earlier volumes. Walk the fields:

- **`additionalProperties: false`** — the schema is *closed*. An agent cannot smuggle in a
  field the aggregator doesn't expect. The merge logic in §5 can rely on the exact shape.
- **`python_equivalent` (required)** — the deliverable of the Extract job, described as
  *"Python-equivalent pseudocode of the real algorithm (boilerplate stripped)."* This is
  the LEGEND's "recover the real algorithm, not the boilerplate" turned into a *slot the
  agent must fill*. The boilerplate-stripping isn't optional advice; there's literally
  nowhere in the schema to put the `Py_INCREF` noise.
- **`key_arithmetic` — "exact formulas/thresholds *with line cites*."** This is ch.1's
  auditability requirement as a field. Every `*`, `+`, `<`, threshold goes here *with the
  `L1234` anchor*. When the verifier (§5) re-reads, this array is its checklist: each
  entry is a claim to refute or confirm against the cited line.
- **`evidence_lines` (required) — "L1234: <decomp snippet>" anchors.** This is the
  not-negotiable part. A result with `python_equivalent` but no `evidence_lines` would be
  an *ungrounded* extraction — exactly what the anti-fabrication rules forbid. By making
  it **`required`**, the schema makes a citation-free answer *structurally invalid*: the
  agent's response is rejected if it omits the anchors. The grading discipline of ch.1 is
  enforced by the *type system*, not by hoping the agent complies.
- **`cut_cont_role`** — a target-specific probe field. The harness knew going in that
  `CUT_CONT`'s semantics were the standing HYPOTHESIS (ch.1 §5), so it added a dedicated
  slot for any agent whose region touched it. Note the description's escape hatch: *"if
  CUT_CONT appears in this region, what it controls; **else empty**."* The schema lets an
  agent honestly say "not in my slice" instead of fabricating relevance.

  > **UPDATE (2026-05-29):** `CUT_CONT`'s semantics are now **RESOLVED** (the "standing
  > HYPOTHESIS" framing above is the honest snapshot of where things stood *when this run was
  > designed* — leave it). `CUT_CONT` → `self.run_cont` is a **scalar integer = the number of
  > extrusion/measurement passes**, consumed as `range(self.run_cont)` driving an `M82`-extrude
  > loop (`FUN_0011a248` L18913→L18955) and reported as `run_cnt=%d`. (Full mechanism: PhD
  > Ch. 12 §7; deliverable `prtouch_v3.md` §10.1.) The instructive part for *this* chapter is
  > **how** it resolved — and it is a lesson about the very `cut_cont_role` slot above. The
  > promotion did **not** wait on an external v1/v2 precedent (the channel the endpoint had
  > flagged as missing). It came from a *second lane inside the same binary*: the value's
  > **consumption sites** — the `range()` loop, the `%d` count report, the division
  > `range(ceil(run_cont/k))` — which are an **independent triangulation lane** from its
  > **definition site** (the `gcmd.get_int('CUT_CONT', ...)` relay). That is precisely the
  > distinction this schema's two fields draw: an agent's `cut_cont_role` is filled from where
  > the value is *used*, while a bare relay read only sees where it is *defined*. The lesson:
  > **"no second source" is itself a claim you must keep testing** — do not conflate "no
  > external precedent" with "only one lane." A definition site and a consumption site are two
  > lanes even when both live in one decomp, and a pipeline that reads the consumption regions
  > (this one does) can close a HYPOTHESIS the bounding read left open.
- **`unknowns`** — the mandatory honesty channel. The LEGEND said "say so in 'unknowns' —
  do NOT invent"; this is where it goes. An empty `unknowns` from an agent reading a
  5,600-line blind chunk is itself a yellow flag.

The two sibling schemas downstream follow the same philosophy. The verifier returns
`VERIFY_SCHEMA` (`scratch/apax_extract_workflow.js:72-84`) whose required core is a
`verdict` enum `['confirmed', 'minor_errors', 'major_errors']` plus a `confidence` enum —
a *graded* output, exactly the ch.1 vocabulary. The PortCheck returns `PORTCHECK_SCHEMA`
(`:86-98`) with a `severity` enum `['none', 'cosmetic', 'behavioral', 'critical']`. Three
stages, three closed schemas, three controlled vocabularies — that is what lets the final
aggregation be a `.map()` over typed objects rather than a human reading 596 payloads.

---

## 5. The pipeline body — `extract.then(verify)`, then a *gated* PortCheck

Now the stages are wired together. The harness has two execution constructs: `pipeline(...)`
chains the per-target stages, and `parallel(...)` fans the final PortCheck. Read the
extract→verify chaining first, `scratch/apax_extract_workflow.js:157-199`:

```js
phase('Extract')
const results = await pipeline(
  TARGETS,
  // Stage 1: extract
  (t) => agent(
    `${LEGEND}

TARGET: ${t.name}  (decomp section: ${t.label})
FILE: ${t.file}
LINE RANGE: L${t.lo}–${t.hi}  (Read this range; use multiple Read calls with offset/limit — the file is large)
FOCUS: ${t.focus}

Read the decomp in the given line range and extract the real algorithm as
Python-equivalent pseudocode, per the LEGEND rules. Cite line numbers. Mark
unknowns honestly. Do not invent arithmetic you cannot point at.`,
    { label: `extract:${t.label}`, phase: 'Extract', schema: EXTRACT_SCHEMA }
  ).then(extraction => ({ t, extraction })),

  // Stage 2: adversarial verify (re-read the SAME region, hunt for fabrication)
  ({ t, extraction }) => {
    if (!extraction) return null
    return agent(
      `${LEGEND}

You are an ADVERSARIAL VERIFIER. Another agent extracted an algorithm from
${t.name} (${t.label}), decomp FILE ${t.file}, lines L${t.lo}–${t.hi}.

Their extraction:
\`\`\`json
${JSON.stringify(extraction, null, 2)}
\`\`\`

Re-read the SAME decomp region independently. Your job is to REFUTE: find any
claim in their python_equivalent / key_arithmetic that the decomp does NOT
support. Check every cited line actually says what they claim. Flag invented
thresholds, wrong operators (+ vs *, < vs >), wrong control flow, and
hallucinated steps. List what you could independently CONFIRM. Default to
skepticism: if you cannot verify a specific arithmetic claim from the lines,
put it in fabrications. Be specific with line cites.`,
      { label: `verify:${t.label}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verdict => ({ target: t.label, name: t.name, port: t.port || null, extraction, verdict }))
  }
)
```

The landmarks here are the *plumbing of independence*:

1. **`phase('Extract')`** — the first line announces, to the run log, that the Extract
   phase has begun. This is the `meta.phases` declaration from §2 *firing*. The names
   match; that's the audit trail.
2. **Stage 1 prompt opens with `${LEGEND}`.** The shared reading guide is the literal
   first thing the extractor sees, *before* the target-specific `TARGET/FILE/LINE
   RANGE/FOCUS`. Every agent reads under the same model (§3).
3. **`.then(extraction => ({ t, extraction }))`** — Stage 1's output is carried forward
   bundled with its target `t`. This is the `pipeline` chaining: the *result* of extract
   becomes the *input* of verify. The unit of work flows down the stages.
4. **Stage 2 also opens with `${LEGEND}`, then `You are an ADVERSARIAL VERIFIER`.** Same
   reading model, *opposite job*. The verifier is handed the extractor's JSON
   (`${JSON.stringify(extraction, null, 2)}`) and told to **REFUTE** it: *"Re-read the
   SAME decomp region independently… find any claim… the decomp does NOT support. Check
   every cited line actually says what they claim."* This is the operationalized
   adversary. The instruction *"Default to skepticism: if you cannot verify a specific
   arithmetic claim from the lines, put it in fabrications"* sets the verifier's prior to
   distrust — which is precisely why it caught **6 major errors** instead of rubber-
   stamping (ch.1 §2: "an echo chamber catches zero errors; a genuinely independent check
   catches some").
5. **`if (!extraction) return null`** — the failure guard. If Stage 1 produced nothing
   (an agent crashed, a chunk was unreadable), Stage 2 is skipped and the unit drops out
   cleanly. This is why the run's `cmd_BED_MESH_CALIBRATE` agents — which *"couldn't
   summarize 5.5k-line blind chunks"* (findings file, `cmd_BED_MESH_CALIBRATE
   orchestration` section) — fell through to a solo line-ordered recovery instead of
   poisoning the aggregate with a hallucinated summary.
6. **`port: t.port || null`** — the verify stage's output records *whether this target has
   a port*. That single field is the hinge the entire PortCheck phase swings on (next).

The Verify result is *the same bytes, read with an opposed objective and a skeptical
prior* — which, per §2, is what makes "re-read the same region" a legitimate triangulation
rather than the banned "one source read twice."

Now the gated third stage. Verbatim, `scratch/apax_extract_workflow.js:201-234`:

```js
const clean = results.filter(Boolean)

// Phase 3: for targets with an existing mainline port, compare the
// (verified) extracted Creality algorithm against the port for divergence.
phase('PortCheck')
const portTargets = clean.filter(r => r.port)
const portChecks = await parallel(portTargets.map(r => () =>
  agent(
    `You are comparing a reverse-engineered Creality algorithm against an
independent mainline-Klipper reimplementation, to find behavioral divergence.

CREALITY ALGORITHM (extracted + adversarially verified from decomp):
\`\`\`json
${JSON.stringify({ extraction: r.extraction, verdict: r.verdict }, null, 2)}
\`\`\`

MAINLINE PORT TO CHECK: ${r.port}
Read that file. Compare its actual behavior against the Creality algorithm
above. Report concrete divergences (different thresholds, different formula,
missing step, wrong order) with severity. "matches" for things that agree.
Only flag a divergence you can substantiate from both sources.`,
    { label: `portcheck:${r.target}`, phase: 'PortCheck', schema: PORTCHECK_SCHEMA }
  ).then(pc => ({ target: r.target, portcheck: pc }))
))

return {
  extractions: clean.map(r => ({
    target: r.target, name: r.name,
    verdict: r.verdict?.verdict, confidence: r.verdict?.confidence,
    extraction: r.extraction, verification: r.verdict,
  })),
  portChecks: portChecks.filter(Boolean),
}
```

The landmarks of the gate and the aggregation:

1. **`const clean = results.filter(Boolean)`** — drop the null units (the skipped/failed
   ones from the `if (!extraction) return null` guard). Everything downstream operates on
   `clean`, so failed units never reach PortCheck or the final report. *Failure is
   filtered, not faked.*
2. **`const portTargets = clean.filter(r => r.port)`** — **the gate.** PortCheck runs only
   for targets whose `port` field is non-null. Look back at the `TARGETS` list
   (`scratch/apax_extract_workflow.js:105-155`): only some entries carry a `port:`, e.g.
   `port: 'mainline_klipper/klippy/extras/bed_mesh_fall_comp.py'` on `fall_comp_diagonal`
   (`:142`) and `port:'mainline_klipper/klippy/extras/load_cell_outlier_check.py'` on
   `outlier_check[4/4]` (`:133`). The five `cmd_AUTO_APAX` sections have **no** `port` —
   there was no mainline reimplementation to diff against — so they are *correctly skipped*
   by PortCheck. **The pipeline does not invent a comparison that has no second artifact.**
   That is the triangulation rule again: PortCheck needs *two* sources (decomp algo + port
   file); a target with only the decomp has nothing to compare, so it is gated out rather
   than compared against thin air.
3. **The PortCheck prompt feeds `{ extraction: r.extraction, verdict: r.verdict }`** — the
   *verified* algorithm, carrying its verdict, not the raw first-pass extraction. So the
   diff is against the algorithm *after* adversarial scrubbing. And note this prompt
   *omits* the `${LEGEND}` — deliberately: the PortCheck agent reads a clean Python port
   file, not Cython decomp, so the Cython reading guide is irrelevant. **The orientation
   you inject is matched to what the stage actually reads.**
4. **`await parallel(...)`** — PortCheck units are independent of each other (each compares
   one algo to one port), so they fan out concurrently, unlike the *sequential*
   extract→verify chain within a unit. Stage ordering *within* a unit is a dependency
   (verify needs extract's output); stage *across* units is embarrassingly parallel.
5. **The final `return` is the aggregation** — and it is a plain `.map()` over typed
   objects, *because* the schemas made every result the same shape. It pulls
   `r.verdict?.verdict` and `r.verdict?.confidence` (the graded fields) up to the top
   level so the merged report is sorted by grade, and attaches `portChecks` for the gated
   subset. **This `.map()` is only possible because §4's schemas guaranteed the shape.**
   Prose outputs could not be aggregated this way; that is the entire payoff of
   schema-constraining every stage.

This `return` value is what got transcribed into
`scratch/transcriptions/workflow_findings_2026-05-28.md` — the file ch.1 quoted from end
to end. The `Port-divergence summary` table in that file
(`workflow_findings_2026-05-28.md:164-174`) *is* the `portChecks` array, rendered: each row
(`fall_comp_axis`, `outlier criterion`, `thermal now_comp`, `precise G28`, …) is one
PortCheck result, its `Status` column the `severity` enum from `PORTCHECK_SCHEMA`. The
pipeline's three stages produced, respectively: the extractions (the per-section findings
§§1–9), the verifier's corrections (the file's line 7 *"verifier caught 6 major errors"*
and the per-section `(CORRECTED …)` tags), and the divergence table.

---

## 6. Diagram — three stages fanned across N targets

```{mermaid}
flowchart TB
  subgraph DECL["meta.phases (declared once, scratch/apax_extract_workflow.js:4-8)"]
    P1["Extract"] --> P2["Verify"] --> P3["PortCheck"]
  end

  LEG["shared LEGEND (L17-53)<br/>Cython annotation + helper semantics<br/>+ 'trust SEMANTICS over Ghidra arg list'<br/>+ CONFIRMED/INFERRED discipline"]

  subgraph TGTS["TARGETS[] — N work units (L105-155)"]
    T1["AUTO_APAX[1/5]<br/>port: null"]
    T2["fall_comp_diagonal<br/>port: bed_mesh_fall_comp.py"]
    Tn["outlier_check[4/4]<br/>port: load_cell_outlier_check.py"]
  end

  %% per-unit sequential chain
  T1 --> X1["EXTRACT agent<br/>schema EXTRACT_SCHEMA<br/>(required: python_equivalent,<br/>evidence_lines, control_flow)"]
  T2 --> X2["EXTRACT agent"]
  Tn --> Xn["EXTRACT agent"]

  X1 -->|".then(extraction)"| V1["VERIFY agent (adversarial)<br/>re-reads SAME region<br/>schema VERIFY_SCHEMA<br/>verdict: confirmed|minor|major"]
  X2 -->|".then"| V2["VERIFY agent"]
  Xn -->|".then"| Vn["VERIFY agent"]

  LEG -. injected verbatim .-> X1
  LEG -. injected verbatim .-> X2
  LEG -. injected verbatim .-> Xn
  LEG -. injected verbatim .-> V1
  LEG -. injected verbatim .-> V2
  LEG -. injected verbatim .-> Vn

  V1 --> GATE{"clean.filter(r => r.port)<br/>has a port?"}
  V2 --> GATE
  Vn --> GATE

  GATE -->|"no port (AUTO_APAX)"| SKIP["skipped — no second<br/>artifact to diff"]
  GATE -->|"has port"| PC["PORTCHECK agent (parallel)<br/>verified algo vs port file<br/>schema PORTCHECK_SCHEMA<br/>severity: none|cosmetic|behavioral|critical"]

  SKIP --> AGG["return { extractions, portChecks }<br/>.map() over typed objects<br/>→ workflow_findings_2026-05-28.md"]
  PC --> AGG

  style LEG fill:#332288,color:#fff
  style GATE fill:#E69F00,color:#000
  style AGG fill:#117733,color:#fff
```

Read it as the harness executes: `meta.phases` declares the three stages once (top);
`TARGETS[]` is fanned into N units; each unit runs **Extract → Verify sequentially** (the
`.then` chain — verify *needs* extract's JSON); the shared **LEGEND is injected verbatim
into every Extract and Verify prompt** (the dotted edges — that's what makes the N reads
commensurable); the **gate** `clean.filter(r => r.port)` routes only ported targets into
the parallel PortCheck; and the typed results `.map()` into one merged findings file.

---

## 7. Recreate-anywhere recipe

The target, the LEGEND's contents, and the schemas change per project; the *pipeline
shape* does not.

1. **Decompose into work units.** Pick the granularity at which one agent can do a
   faithful read: a function, or — for a 27,874-line monster — a line-range *section*
   (the harness's `lo`/`hi`). Each unit must be independently readable. (Banned: handing
   one agent the whole 32k-line function — see the `cmd_BED_MESH_CALIBRATE` failure in §5.)
2. **Declare your phases as data.** A `phases: [...]` list with a `title` and a one-line
   `detail` per stage (§2). Three is a good default: **produce → adversarially check →
   diff-against-prior-art**. Name them; refer to the names in the body.
3. **Write the shared orientation (LEGEND) once.** Externalize everything a reader needs to
   interpret *this* artifact: the toolchain/arch/version header; which annotations are
   ground truth; the runtime-helper decode table *with explicit negations* of common
   misreads; the calling conventions; and the *known decompiler failure modes to override*
   (§3 pt 4). Close it with the output discipline (cite lines; mark unknowns;
   CONFIRMED-vs-INFERRED). Inject it verbatim into every agent whose stage reads that
   artifact — and *omit* it from stages that read something else (the PortCheck reads a
   clean port, so no Cython LEGEND).
4. **Define a closed schema per stage.** `additionalProperties: false`; make the
   *deliverable* and its *evidence anchors* `required` so an unciteable answer is
   structurally invalid (§4). Use enums for graded fields (`verdict`, `confidence`,
   `severity`) so aggregation is a sort, not a read.
5. **Chain stages per unit; gate the comparison stage.** `extract.then(verify)` within a
   unit (sequential — verify needs extract). Filter failures (`filter(Boolean)`). Run the
   third stage *only* for units that have a second artifact to compare against
   (`filter(r => r.port)`) — never fabricate a diff with nothing on the other side.
6. **Aggregate with a `.map()`.** Because every stage is schema-typed, the merge is
   mechanical: pull the graded fields to the top, attach the gated subset, emit one report.

**What changes off-target.** A Go binary's LEGEND documents `.gopclntab` name recovery and
Go calling conventions instead of Cython helpers; the "known decompiler failure to
override" might be Go's interface-method indirection instead of arg-count miscounts. A
C++/RTTI target's LEGEND names the vtable/`type_info` idioms. For a *protocol* target the
third "PortCheck" stage becomes "compare against the RFC / a reference implementation"; for
*malware* it becomes "compare static read against a sandbox trace." The fixed skeleton —
**decompose → (extract → adversarial-verify) → gated-diff, every stage schema-typed, one
shared orientation injected** — is invariant.

---

## 8. Pitfalls

- **No shared orientation ⇒ incomparable output.** If each agent invents its own reading
  of `Py_INCREF`/`DAT_`/`Py_IS_TYPE`, two extractions of adjacent sections can't be
  merged and the verifier's "disagreement" might just be two interpretation styles.
  *Symptom:* agents return structurally similar answers that contradict on boilerplate, not
  algorithm. *Fix:* one LEGEND, injected verbatim into every reading stage (§3).
- **Verifier that isn't actually adversarial.** A "check this" prompt with no skeptical
  prior rubber-stamps the extraction. *Symptom:* every verdict `confirmed`, zero
  corrections (ch.1 §9's echo chamber). *Fix:* the §5 prompt — *"Your job is to REFUTE…
  Default to skepticism: if you cannot verify a specific arithmetic claim, put it in
  fabrications."* The run's 6 caught errors are the signature of a real adversary.
- **Open schemas / optional evidence.** If `evidence_lines` is optional, agents will skip
  it under load and you get ungrounded claims that pass schema validation. *Symptom:*
  confident `python_equivalent`, empty/absent citations. *Fix:* `required: [...,
  'evidence_lines']` and `additionalProperties: false` (§4) — make uncited output
  *invalid*.
- **Running the diff stage ungated.** Forcing a PortCheck on a target with no port makes
  an agent compare the algorithm against *nothing*, and it will hallucinate a "port" to
  fill the slot. *Symptom:* PortCheck results for targets you never ported (the
  `cmd_AUTO_APAX` sections). *Fix:* `filter(r => r.port)` — gate on the second artifact's
  existence (§5).
- **Chunks too big to read faithfully.** An agent handed a 5.5k-line blind chunk
  summarizes instead of transcribing, and the summary is plausible-but-wrong. *Symptom:*
  an extraction with smooth prose and no line cites for the hard parts. *Fix:* smaller
  sections, *and* the `if (!extraction) return null` guard so a failed unit drops out
  rather than poisoning the aggregate (this is exactly why `cmd_BED_MESH_CALIBRATE` was
  recovered solo by call-site grep, per the findings file).
- **Address-space / version drift between LEGEND and decomp.** If the LEGEND says
  "Python 3.9.12, ARM, 32-bit" but you feed a 64-bit dump, every offset idiom in the
  reading guide is wrong. *Symptom:* agents confidently misread struct offsets. *Fix:*
  pin the artifact identity in the LEGEND header and *verify the dump matches it* before
  the run (the ch.1 §6 / RE-301 ch.3 "always know which space a number is in" hazard,
  applied to the whole pipeline).

---

## 9. Exercise

The LEGEND's single most consequential line (§3, pt 4) is:

> `Ghidra may mis-recover arg counts on the helpers (e.g. show 6 args to a 2-arg
> Py_IS_TYPE) — trust the helper SEMANTICS above over Ghidra's arg list.`

1. **Find the row that justifies it.** Open `evidence/2026-05-28_plt_thunks.tsv` and locate
   the `Py_IS_TYPE` row. Quote it verbatim, including its `confidence` and `body_evidence`
   columns. *(Answer: line 24 —*
   `00027688	Py_IS_TYPE	CONFIRMED	RETRY_FUN_00027688	return (a==b). Exact-type pointer equality, called as Py_IS_TYPE(obj->ob_type, &PyXxx_Type). NOT PyObject_IsInstance (no subclass walk). 135 calls.`*)*
   Note the three things that row supplies the LEGEND: the *resolved name*
   (`Py_IS_TYPE`), the *verified body* (`return (a==b)` — a two-operand pointer
   comparison, decompiled in `RETRY_FUN_00027688`, **not** inferred from call pattern), and
   the *true arity* (2 args: an object's type and a `&PyXxx_Type`). The LEGEND's "2-arg" is
   read straight off this verified body.

2. **Confirm the failure mode is real, in the actual decomp.** Grep
   `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c` for
   `Py_IS_TYPE` and read a few call sites (e.g. L978:
   `FUN_00027688/*=Py_IS_TYPE*/(puVar8[1],&PyMethod_Type)`). Confirm Ghidra renders the
   *call* with its real two operands here — and reason about why a *helper-body* decompile
   could nonetheless mis-recover the prototype's arg count (hint: the thunk's own signature
   recovery is separate from how each call site is rendered). The LEGEND warns about the
   *prototype* mis-recovery so an agent never "explains" 4 phantom trailing args.

3. **Explain the blast radius.** `Py_IS_TYPE` has **135 calls** (per the row) and the
   LEGEND maps it to `type(obj) is Xxx (EXACT type, not isinstance)`. Suppose the LEGEND
   were wrong in two ways and argue, concretely, what each corrupts:
   - **Wrong arity** (agents trust Ghidra's "6 args"): every extraction that reads a type
     check would invent semantics for the 4 phantom arguments — fabricated steps in
     `python_equivalent`, fabricated `key_arithmetic`, across up to 135 sites. Because the
     LEGEND is *shared*, the same fabrication appears in *every* agent's output, so the
     adversarial verifier (also fed the bad LEGEND) can't catch it — a shared-orientation
     error is invisible to the very check meant to catch errors. (This is the deeper reason
     the LEGEND must be *verified ground truth*, not a guess: it is the one input the
     adversary cannot challenge.)
   - **Wrong semantics** (`isinstance` instead of `type(obj) is`): every type-dispatch in
     the algorithm would be read as accepting *subclasses* when the real code accepts only
     the *exact* type. For a load-cell/probe algorithm that branches on, say, "is this a
     `PyMethod` vs `PyFunction` vs `PyCFunction`" (the very `&PyMethod_Type` /
     `&PyFunction_Type` / `&PyCFunction_Type` checks at L978/995/997), reading exact-type
     as isinstance changes which branch the reconstructed Python would take. The port built
     from that extraction would dispatch differently from the firmware.

4. **Generalize.** Pick any one other helper row in `evidence/2026-05-28_plt_thunks.tsv`
   (e.g. `__Pyx_PyObject_IsTrue` at line 30, with its `NOT PyObject_Length` note) and write
   the one LEGEND line you'd inject — including the explicit *negation* of the most likely
   misread — and name the field in `EXTRACT_SCHEMA` that a wrong reading would corrupt.

> **Checkpoint:** you can declare a pipeline's phases as data, externalize a target's
> reading model into a shared LEGEND injected into every agent, constrain each stage's
> output with a closed schema whose evidence anchors are *required*, chain
> extract→adversarial-verify per unit, gate the port-comparison on whether a second
> artifact exists, and aggregate typed results with a `.map()`. You also understand *why
> the LEGEND must be verified ground truth*: it is the one input the adversarial check
> cannot itself catch being wrong. Next chapter: turning the verified extractions into a
> faithful re-implementation on a clean mainline host — the discipline of mirroring
> upstream, verifying every API, and documenting every divergence the PortCheck surfaced.
