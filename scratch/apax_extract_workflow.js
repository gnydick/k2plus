export const meta = {
  name: 'prtouch-v3-algo-extract',
  description: 'Extract + adversarially verify prtouch_v3 algorithms from the ground-truth-annotated Ghidra decomp',
  phases: [
    { title: 'Extract', detail: 'one agent per function/section → Python-equivalent algorithm' },
    { title: 'Verify', detail: 'adversarial re-read of the same decomp region per extraction' },
    { title: 'PortCheck', detail: 'compare extracted Creality algo vs existing mainline_klipper port' },
  ],
}

// ---------------------------------------------------------------------------
// Shared orientation injected into every agent prompt. The decomp is
// Cython-compiled Python C; identifiers were recovered two ways:
//   - DAT_xxxxxxxx/*=name*/  : a Python string/identifier constant
//   - FUN_xxxxxxxx/*=name*/  : a CPython API / Cython runtime helper, names
//     VERIFIED by decompiling each helper body (2026-05-28).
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

const VERIFY_SCHEMA = {
  type: 'object',
  additionalProperties: false,
  properties: {
    target: { type: 'string' },
    verdict: { type: 'string', enum: ['confirmed', 'minor_errors', 'major_errors'] },
    fabrications: { type: 'array', items: { type: 'string' }, description: 'claims in the extraction NOT supported by the decomp' },
    corrections: { type: 'array', items: { type: 'string' }, description: 'specific fixes with line cites' },
    confirmed_points: { type: 'array', items: { type: 'string' } },
    confidence: { type: 'string', enum: ['high', 'medium', 'low'] },
  },
  required: ['target', 'verdict', 'confidence'],
}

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

const THUNKS = 'evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated'
const FULL = 'evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated'

// Extraction targets. Mega-functions are split into line-range sections;
// `port` names the mainline_klipper file to cross-check in Phase 3.
const TARGETS = [
  // ---- cmd_AUTO_APAX (27874 lines) — the PA-search crown jewel, 5 sections
  { label: 'AUTO_APAX[1/5] arg-parse+init', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 1, hi: 5600,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'gcmd arg parsing (RUN_TYPE, CUT_CONT refs at L1003-1158), initial sys_pavl capture (L3748). What does RUN_TYPE 0/1/2/3 dispatch to? What exactly is CUT_CONT used for?' },
  { label: 'AUTO_APAX[2/5] per-iter PA update', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 5600, hi: 11200,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'sys_pavl rewrites (L5921,7162,7234,8898-9002) — the per-candidate PA value update + extruder move execution. How is each PA candidate generated?' },
  { label: 'AUTO_APAX[3/5] apa_limt guards', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 11200, hi: 16800,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'apa_limt upper-bound guards (start L11342). The candidate-generation / search loop body and its termination conditions.' },
  { label: 'AUTO_APAX[4/5] scoring', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 16800, hi: 22400,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'apa_limt tail (to L17685) + how captured pressure/velocity samples are SCORED to compare PA candidates. The objective function.' },
  { label: 'AUTO_APAX[5/5] converge+apply', file: `${THUNKS}/FUN_0011a248@0011a248.c`, lo: 22400, hi: 27874,
    name: 'PRTouchEndstopWrapper.cmd_AUTO_APAX', focus: 'AUTO_APAX_UPAS finalize state (L26956-26990), final sys_pavl write (L27315). Convergence criterion + final PA application (SET_PRESSURE_ADVANCE).' },

  // ---- get_bst_time (10144) — tick->Z interpolation, 2 sections
  { label: 'get_bst_time[1/2]', file: `${FULL}/FUN_0010d360@0010d360.c`, lo: 1, hi: 5100,
    name: 'PrtouchPres.get_bst_time', focus: 'the host-side tick->Z interpolation (calc_z analog). Is it built on a 2-point linear-interp primitive (like v1 _get_linear2: a=(z2-z1)/(t2-t1); z=a*t+b)? Capture the exact interpolation arithmetic.' },
  { label: 'get_bst_time[2/2]', file: `${FULL}/FUN_0010d360@0010d360.c`, lo: 5100, hi: 10144,
    name: 'PrtouchPres.get_bst_time', focus: 'continuation: edge handling, multi-sample aggregation, any clamping/thresholds applied to the interpolated Z.' },

  // ---- probe_outlier_check (19828) — outlier matrix, 4 sections
  { label: 'outlier_check[1/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 1, hi: 5000,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'matrix setup + neighbourhood mean computation. How is each cell compared to neighbours? What is the outlier threshold?' },
  { label: 'outlier_check[2/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 5000, hi: 10000,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'outlier detection criterion + which cells get flagged for reprobe.' },
  { label: 'outlier_check[3/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 10000, hi: 15000,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'the reprobe policy matrix (Creality uses a 5-row direction/speed/retare matrix). Capture the EXACT 5 rows and which retry uses which policy.' },
  { label: 'outlier_check[4/4]', file: `${THUNKS}/FUN_000c26f0@000c26f0.c`, lo: 15000, hi: 19828,
    name: 'PRTouchEndstopWrapper.probe_outlier_check', focus: 'reprobe loop termination + failure handling (how many retries, what happens on exhaustion).',
    port: 'mainline_klipper/klippy/extras/load_cell_outlier_check.py' },

  // ---- apax result backend
  { label: '_handle_resault (apax backend)', file: `${FULL}/FUN_00045720@00045720.c`, lo: 1, hi: 2176,
    name: 'PrtouchPres._handle_resault', focus: 'the MCU-response handler that receives apax (tick,pres,espd) streams. How are the parallel streams unpacked and fed to the PA regression?' },

  // ---- functions with existing ports — extract to verify the port
  { label: 'fall_comp_diagonal', file: `${FULL}/FUN_000516f0@000516f0.c`, lo: 1, hi: 1564,
    name: 'PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal', focus: 'the diagonal sag-comp matrix math. Confirm: rotate matrix 90, add diagonal[(i+j) mod N] to each cell, rotate back? Capture the EXACT index formula + rotation direction.',
    port: 'mainline_klipper/klippy/extras/bed_mesh_fall_comp.py' },
  { label: 'fall_comp_axis', file: `${FULL}/FUN_00054250@00054250.c`, lo: 1, hi: 964,
    name: 'PRTouchEndstopWrapper.bed_mesh_fall_comp_axis', focus: 'the 3x3 axis-grid sag-comp. Confirm: i_q=floor(i*3/M), j_q=floor(j*3/N), add axis[3*i_q+j_q]. Capture exact quantisation.',
    port: 'mainline_klipper/klippy/extras/bed_mesh_fall_comp.py' },
  { label: 'exten_matx', file: `${FULL}/FUN_00037858@00037858.c`, lo: 1, hi: 1036,
    name: 'probe_outlier_check.exten_matx', focus: 'the (M+2)x(N+2) border-reflection matrix extension. Confirm border cells mirror nearest interior cell; capture exact corner handling.',
    port: 'mainline_klipper/klippy/extras/load_cell_outlier_check.py' },
  { label: 'cmd_SET_TEMP_NOT_LINEAR', file: `${FULL}/FUN_0002e788@0002e788.c`, lo: 1, hi: 995,
    name: 'PRTouchEndstopWrapper.cmd_SET_TEMP_NOT_LINEAR', focus: 'the thermal-comp polynomial. Confirm offset(T)=a*T*T+b*T+c and the STATE=0/1 preview/apply gate. Capture exact coefficient handling.',
    port: 'mainline_klipper/klippy/extras/load_cell_thermal_comp.py' },
  { label: 'prec_get_zeor_z', file: `${FULL}/FUN_000854f8@000854f8.c`, lo: 1, hi: 4235,
    name: 'PRTouchEndstopWrapper.prec_get_zeor_z', focus: 'precise G28 Z: multi-sample median + retry. Capture exact sample count, the convergence threshold (g28_retry_okthr analog), and retry count.',
    port: 'mainline_klipper/klippy/extras/load_cell_g28_precise.py' },
]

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
