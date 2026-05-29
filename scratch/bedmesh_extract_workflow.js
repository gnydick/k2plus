export const meta = {
  name: 'bedmesh-orchestrator-extract',
  description: 'Extract cmd_BED_MESH_CALIBRATE orchestration sequence + nail fall_comp_axis fit, adversarially verified',
  phases: [
    { title: 'Extract', detail: 'orchestrator sections (call-graph + control flow) + fall_comp_axis fit' },
    { title: 'Verify', detail: 'adversarial re-read per extraction' },
  ],
}

const LEGEND = `
This is Ghidra decompiler output of a Cython-compiled Python module
(prtouch_v3_wrapper.cpython-39.so, ARM, Python 3.9.12). Inline annotations are
recovered ground truth:
  DAT_xxxxxxxx/*=foo*/  = Python identifier/string constant "foo"
  FUN_xxxxxxxx/*=Bar*/  = resolved CPython API / Cython helper "Bar"

CYTHON HELPER SEMANTICS (verified by decompiling each body):
  Py_DECREF/Py_INCREF/Py_XDECREF = refcounting — IGNORE as boilerplate
  __Pyx_GetAttrStr(o,/*=a*/)=o.a   __Pyx_SetAttrStr(o,/*=a*/,v)=o.a=v
  __Pyx_GetModuleGlobalName(/*=g*/)=load global g
  __Pyx_GetItemInt(s,i)=s[i]   __Pyx_PyObject_CallOneArg(f,a)=f(a)
  __Pyx_PyObject_Call2Args(f,a,b)=f(a,b)   __Pyx_PyObject_Call(f,args,kw)=f(*args,**kw)
  __Pyx_PyObject_IsTrue(x)=bool(x)   Py_IS_TYPE(o->type,&PyXxx_Type)=type(o) is Xxx
  PyNumber_Add/Subtract/Multiply/TrueDivide/Remainder/Power/Negative = + - * / % ** -x
  param_1 is almost always 'self' (PRTouchEndstopWrapper).

SUB-FUNCTION LEGEND (the orchestrator calls these — name them when you see the address):
  FUN_000854f8 = self.prec_get_zeor_z   (precise G28 Z: median + retry)
  FUN_000beeb8 = self.probe_prepare     (tare + arm trigger)
  FUN_0008f660 = self.probe_finish
  FUN_000c26f0 = self.probe_outlier_check  (mesh outlier detect + reprobe)
  FUN_00037858 = probe_outlier_check.exten_matx
  FUN_0005e430 = cmd_BED_MESH_CALIBRATE.probe_abnormal_retry
  FUN_000570c0 = cmd_BED_MESH_CALIBRATE.get_regional_cal_data
  FUN_000516f0 = self.bed_mesh_fall_comp_diagonal(matrix)
  FUN_00054250 = self.bed_mesh_fall_comp_axis(matrix, comp_value)
  FUN_00032fa4 = self.get_z_now_comp     (thermal Z offset)
  FUN_0010d360 = PrtouchPres.get_bst_time (waveform trigger extractor)
  FUN_00065888 = self.cmd_NOZZLE_CLEAR
  FUN_0004aec4 = self.cmd_BED_MESH_CAL_LOOP
`

const EXTRACT_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    target: { type: 'string' },
    one_line_purpose: { type: 'string' },
    orchestration_steps: { type: 'array', items: { type: 'string' },
      description: 'ordered list of high-level steps in THIS region: "Lxxxx: <step / sub-function call> [condition]"' },
    subfunction_calls: { type: 'array', items: { type: 'string' },
      description: 'each named sub-function call with its guard condition and line' },
    config_keys_read: { type: 'array', items: { type: 'string' },
      description: 'self.<attr> / gcmd args read in this region' },
    python_equivalent: { type: 'string', description: 'control-flow pseudocode (orchestration, not boilerplate)' },
    key_arithmetic: { type: 'array', items: { type: 'string' } },
    unknowns: { type: 'array', items: { type: 'string' } },
    evidence_lines: { type: 'array', items: { type: 'string' } },
  },
  required: ['target', 'one_line_purpose', 'orchestration_steps', 'python_equivalent', 'evidence_lines'],
}

const VERIFY_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    target: { type: 'string' },
    verdict: { type: 'string', enum: ['confirmed', 'minor_errors', 'major_errors'] },
    fabrications: { type: 'array', items: { type: 'string' } },
    corrections: { type: 'array', items: { type: 'string' } },
    confirmed_points: { type: 'array', items: { type: 'string' } },
    confidence: { type: 'string', enum: ['high', 'medium', 'low'] },
  },
  required: ['target', 'verdict', 'confidence'],
}

const ORCH = 'evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c'
const FULL = 'evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated'

const TARGETS = [
  { label: 'BMC[1/6] entry+structure', file: ORCH, lo: 1, hi: 5500,
    focus: 'Method entry: gcmd args parsed, self.* config read, and the TOP-LEVEL control-flow skeleton. What are the major phases? Identify the first sub-function calls and any early-return guards.' },
  { label: 'BMC[2/6] home+tare', file: ORCH, lo: 5500, hi: 11000,
    focus: 'G28 / homing / tare / probe_prepare. Does it call prec_get_zeor_z (FUN_000854f8) and probe_prepare (FUN_000beeb8)? In what order, under what conditions?' },
  { label: 'BMC[3/6] probe grid', file: ORCH, lo: 11000, hi: 16500,
    focus: 'The probe-grid loop: how mesh points are generated/iterated and probed. get_bst_time (FUN_0010d360) usage. How is each point Z captured?' },
  { label: 'BMC[4/6] outlier+retry', file: ORCH, lo: 16500, hi: 22000,
    focus: 'probe_outlier_check (FUN_000c26f0) and probe_abnormal_retry (FUN_0005e430) invocation: when called, what is passed, what happens on outlier-detected.' },
  { label: 'BMC[5/6] fall-comp+regional', file: ORCH, lo: 22000, hi: 27500,
    focus: 'bed_mesh_fall_comp_diagonal (FUN_000516f0) + bed_mesh_fall_comp_axis (FUN_00054250) + get_regional_cal_data (FUN_000570c0). ORDER of diagonal vs axis vs regional, and what matrix/comp_value each receives.' },
  { label: 'BMC[6/6] highlow+finalize', file: ORCH, lo: 27500, hi: 32592,
    focus: 'high_low_temp_leveling, get_z_now_comp (FUN_00032fa4) thermal application, and how the final mesh is installed (bed_mesh.set_mesh / build_mesh) + saved. The finalize sequence.' },

  // Focused re-extraction: nail the fall_comp_axis "fit(comp_value)" exactly so the port can be fixed.
  { label: 'fall_comp_axis FIT (focused)', file: `${FULL}/FUN_00054250@00054250.c`, lo: 1, hi: 964,
    focus: 'def bed_mesh_fall_comp_axis(self, matrix, comp_value). z=np.array(matrix). The per-column addend: z[:,j] += fit(comp_value)[j]. EXACTLY what is "fit"? Is comp_value used directly (z[:,j]+=comp_value[j]), interpolated/resampled to N columns, or polyfit-evaluated? Capture the precise transform from the len-9 comp_value list to the per-column addend for an M×N matrix. Cite lines.' },
]

phase('Extract')
const results = await pipeline(
  TARGETS,
  (t) => agent(
    `${LEGEND}

TARGET: cmd_BED_MESH_CALIBRATE orchestrator — section ${t.label}
FILE: ${t.file}
LINE RANGE: L${t.lo}–${t.hi} (Read this range; multiple Read calls as needed — file is large)
FOCUS: ${t.focus}

Extract the ORCHESTRATION (call graph + control flow + guard conditions), naming
sub-functions via the SUB-FUNCTION LEGEND. The arithmetic inside sub-functions is
already known — your job is the SEQUENCE and CONDITIONS at this level. Cite lines.
Mark unknowns honestly; do not invent call order you cannot see.`,
    { label: `extract:${t.label}`, phase: 'Extract', schema: EXTRACT_SCHEMA }
  ).then(extraction => ({ t, extraction })),

  ({ t, extraction }) => {
    if (!extraction) return null
    return agent(
      `${LEGEND}

ADVERSARIAL VERIFIER. Another agent extracted the orchestration of
cmd_BED_MESH_CALIBRATE section ${t.label}, FILE ${t.file}, L${t.lo}–${t.hi}.

Their extraction:
\`\`\`json
${JSON.stringify(extraction, null, 2)}
\`\`\`

Re-read the SAME region. REFUTE any claimed sub-function call, order, or guard
condition the decomp does not support. Verify each cited line. Flag invented call
ordering, wrong guard operators, and hallucinated steps. Confirm what you can
independently verify. Be specific with line cites.`,
      { label: `verify:${t.label}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verdict => ({ target: t.label, extraction, verdict }))
  }
)

return { results: results.filter(Boolean) }
