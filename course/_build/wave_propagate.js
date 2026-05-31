export const meta = {
  name: 'propagate-resolutions',
  description: 'Flow the high_low + CUT_CONT resolutions (and their two core lessons) through all curricula',
  phases: [
    { title: 'Propagate', detail: 'add additive resolution codas + fix the misread, prose-only, per chapter' },
    { title: 'Verify', detail: 'adversarial: no fabrication, fences frozen, verdict actually updated' },
  ],
}

// ── The 29 target chapters (PhD 07/11-highlow/12 already done; excluded). hl/cc = mention counts. ──
const targets = [
  { f: 'course/RE-101-foundations/01_why-re-and-the-evidence-rule.md',            hl: 11, cc: 0, note: '' },
  { f: 'course/RE-101-foundations/06_read-the-readable-layer-first.md',           hl: 1,  cc: 0, note: '' },
  { f: 'course/RE-101-foundations/07_mapping-the-public-surface.md',              hl: 6,  cc: 0, note: '' },
  { f: 'course/RE-101-foundations/10_diff-against-upstream.md',                   hl: 16, cc: 0, note: 'This chapter is where the two-temperature port MODEL originates (the diff against upstream). If it presents high_low as two-temp leveling or leaves its role open, add the coda: the two-temp reading was refuted long before (Ch references); the static read shows a probe-ORDER branch, but that order-toggle reading was itself DOWNGRADED 2026-05-31 to HYPOTHESIS (runtime effect unobserved; bench order is a flag-invariant spiral) — see understanding/migrations/0004.' },
  { f: 'course/RE-101-foundations/13_synthesis-the-first-contact-map.md',         hl: 1,  cc: 0, note: '' },
  { f: 'course/RE-201-static-analysis/11_triangulation-discipline.md',            hl: 0,  cc: 10, note: 'Uses CUT_CONT as the "HYPOTHESIS, 1 lane, no second source" device (R5 nodes are in a MERMAID block — DO NOT edit the diagram). Add a prose coda applying LESSON 2: a second independent lane existed INSIDE the decomp (the consumption sites); semantics later CONFIRMED. Keep the original 1-lane grading as the correct snapshot of what was known then.' },
  { f: 'course/RE-301-compiled-protections/03_name-recovery.md',                  hl: 1,  cc: 0, note: 'Likely incidental (gold exemplar). Edit ONLY if it asserts an open high_low verdict; else make no change.' },
  { f: 'course/RE-301-compiled-protections/08_reloc-walk-when-ghidra-fails.md',   hl: 0,  cc: 1, note: 'The CUT_CONT mention is a TSV strtab row (verbatim evidence) — almost certainly leave unchanged. Edit only if prose asserts an open verdict.' },
  { f: 'course/RE-301-compiled-protections/10_verifying-the-recovered-map.md',    hl: 14, cc: 0, note: 'Discusses the UNDETERMINED terminology. Add a coda noting high_low was later read as a probe-ORDER branch (LESSON 1: UNDETERMINED is provisional w.r.t. method) — but that order-toggle reading was DOWNGRADED 2026-05-31 to HYPOTHESIS (runtime effect unobserved); see understanding/migrations/0004.' },
  { f: 'course/RE-401-reading-at-scale/01_orienting-in-a-giant.md',               hl: 0,  cc: 1, note: 'CUT_CONT mention is likely the gcmd.get_int landmark (incidental). Edit only if it asserts an open semantic verdict.' },
  { f: 'course/RE-401-reading-at-scale/02_strings-as-table-of-contents.md',       hl: 10, cc: 0, note: '' },
  { f: 'course/RE-401-reading-at-scale/03_ordered-call-graph.md',                 hl: 11, cc: 0, note: '' },
  { f: 'course/RE-401-reading-at-scale/05_attribute-and-item-idioms.md',          hl: 0,  cc: 11, note: 'Reads the run_cont get/set idiom (L932/L1214). If it states the SEMANTICS as unknown/HYPOTHESIS, add the resolution + LESSON 2; the read/write idiom content itself stays.' },
  { f: 'course/RE-Masters-verify-scale-reimplement/01_triangulation-rule.md',     hl: 1,  cc: 28, note: 'PRIMARY CUT_CONT home. (a) Contains the MISREAD near L129 inside a quote of the findings doc ("down_cnt = len(run_cont) - 1, L27054"): apply the CORRECTION. (b) Argues CUT_CONT semantics has "only one class, ceiling HYPOTHESIS no matter what" (§5): add an additive coda with LESSON 2 — a second INDEPENDENT lane existed inside the decomp (consumption sites), so it WAS promotable; the "no v1 precedent" was real but never the only possible second source. Keep the original grading-at-the-time as an honest snapshot.' },
  { f: 'course/RE-Masters-verify-scale-reimplement/02_evidence-grades.md',        hl: 0,  cc: 4, note: 'Dissects CUT_CONT (RESOLVED) / the HYPOTHESIS semantic. Add the semantics-now-CONFIRMED coda + LESSON 2.' },
  { f: 'course/RE-Masters-verify-scale-reimplement/04_verification-pipeline.md',  hl: 0,  cc: 4, note: 'Has a cut_cont_role probe field in a schema (likely a fenced JS block — DO NOT edit the fence). Add prose only if it asserts the semantics are unknown.' },
  { f: 'course/RE-Masters-verify-scale-reimplement/05_megafunction-work-units.md',hl: 1,  cc: 14, note: 'Reads the run_cont slice (L1003-1158). If it asks "what exactly is CUT_CONT used for?" and leaves it open, add the answer (pass count) + LESSON 2 as prose; keep the worked excerpts.' },
  { f: 'course/RE-Masters-verify-scale-reimplement/06_harvest-reproduce.md',      hl: 4,  cc: 0, note: '' },
  { f: 'course/RE-Masters-verify-scale-reimplement/09_documenting-divergence.md', hl: 1,  cc: 3, note: 'Contains the MISREAD near L222-223 inside a divergence-doc comment ("CUT_CONT ... down_cnt = len(run_cont)-1"). Correct the exact string IN PLACE — this is a sanctioned factual fix even though it is inside a fenced comment; it does NOT change the count of ``` fence lines. Replace the bounding-the-continue/cut-iteration phrasing with: pass count (number of extrusion/measurement passes).' },
  { f: 'course/RE-Masters-verify-scale-reimplement/11_refute-infer-build-bench.md',hl: 58, cc: 1, note: 'THE high_low chapter in Masters (refute -> infer -> refute -> undetermined). PRIMARY home alongside PhD Ch.12 §7a. Add a prominent coda: deeper transcription found a probe-ORDER branch (mechanism), and LESSON 1 in full — the refute/infer/refute/undetermined arc was correct. But note the order-toggle reading was itself DOWNGRADED 2026-05-31 to HYPOTHESIS (the branch constructs a serpentine but its runtime effect is unobserved; bench order is a flag-invariant spiral, no reorder) — see understanding/migrations/0004; the arc stays open. Do not alter the existing arc narrative or any fenced excerpt.' },
  { f: 'course/RE-Masters-verify-scale-reimplement/12_self-review-standard.md',   hl: 1,  cc: 19, note: 'Has "Unknown #4 — CUT_CONT — status unchanged" (~L281) and "we re-examined CUT_CONT, found no new source, kept it PARTIALLY RESOLVED" (~L292). Update with a coda: a later pass DID find a new lane (consumption sites, LESSON 2) and promoted it; the re-grade discipline ("grade moves only on new independent evidence") is INTACT — the consumption sites ARE new independent evidence. Apply the CORRECTION if the misread appears.' },
  { f: 'course/RE-PhD-ground-truth/01_authority-ladder.md',                       hl: 30, cc: 0, note: 'Ranks high_low\'s arc on the authority ladder. Add a coda: returning to the supreme static source (decomp) and reading the branch exhaustively surfaced a probe-ORDER branch — LESSON 1 — but that reading was DOWNGRADED 2026-05-31 to HYPOTHESIS (runtime effect unobserved; bench order is a flag-invariant spiral), so the ladder verdict stays short of RESOLVED; see understanding/migrations/0004.' },
  { f: 'course/RE-PhD-ground-truth/02_isolating-one-variable.md',                 hl: 14, cc: 0, note: '' },
  { f: 'course/RE-PhD-ground-truth/03_reading-the-dependent-variable.md',         hl: 1,  cc: 0, note: '' },
  { f: 'course/RE-PhD-ground-truth/04_refuting-your-own-story.md',                hl: 20, cc: 0, note: 'The refutation chapter. Add a coda: refuting two-temp and the gate did NOT mean the role was unknowable; LESSON 1; deeper static reading later surfaced a probe-ORDER branch — though that order-toggle reading was itself DOWNGRADED 2026-05-31 to HYPOTHESIS (runtime effect unobserved; bench order is a flag-invariant spiral), see understanding/migrations/0004.' },
  { f: 'course/RE-PhD-ground-truth/05_bounding-after-refutation.md',              hl: 15, cc: 0, note: 'The bounding chapter. PRIMARY for LESSON 1: bounding-after-refutation produced UNDETERMINED, which a later exhaustive transcription resolved — so a bound is a floor, not a tombstone. Add the resolution coda.' },
  { f: 'course/RE-PhD-ground-truth/06_escalating-the-stimulus.md',                hl: 11, cc: 0, note: 'Bench stimulus escalation ended inert. Add a coda: escalating the bench stimulus was the right move but the FINAL resolution came from a different channel entirely (static transcription) — LESSON 1, the channel you have not exhausted may not be the one you were escalating.' },
  { f: 'course/RE-PhD-ground-truth/08_one-field-overturns-an-algorithm.md',       hl: 1,  cc: 0, note: 'Edit only if it asserts an open high_low verdict; else no change.' },
  { f: 'course/RE-PhD-ground-truth/11_taxonomy-of-unknown.md',                    hl: 17, cc: 2, note: 'high_low is ALREADY updated here (§6 Cat-4 + the UPDATE blockquote) — DO NOT touch high_low. Only the CUT_CONT mentions (the ~L491 catalogue and the ~L683 exercise that still call the CUT_CONT entry "PARTIALLY RESOLVED"): add a brief note that CUT_CONT semantics were RESOLVED (LESSON 2). Keep it minimal.' },
]

const FACTS = `
=== VERIFIED FACTS — high_low_temp_leveling (use ONLY these; do not invent more) ===
DOWNGRADED 2026-05-31 to HYPOTHESIS: the branch constructs a serpentine order but its runtime
effect is unobserved (bench order is a flag-invariant spiral; no reorder). See
understanding/migrations/0004. It does NOT gate leveling and does NOT change which points are
probed. What the static read DOES show (the branch as constructed, not its proven runtime role):
  - FALSE arm (LAB_000e29a8): Y-major serpentine. outer range(start_y, end_y+1) (L13254);
    row % 2 (L13406) picks forward range(start_x, end_x+1) (L13831) vs reversed
    range(end_x, start_x-1, -1) with step DAT_0015d11c = PyLong(-1) (L13642).
  - TRUE arm (L14975-15643): reads self.heater_bed.target_temp (DAT_0015e91c -> DAT_0015dc84,
    L14975/15018); PyObject_RichCompare(target_temp, DAT_0015dbe0, 0) where op 0 = Py_LT and
    DAT_0015dbe0 = PyLong_FromLong(0x50) = 80 (module-init FUN_0001e2cc:161) => target_temp < 80.
    If false (bed >= 80) it runs "if (iVar3 == 0) goto LAB_000e29a8;" (L15141) = the IDENTICAL
    false-arm code. Only target_temp < 80 runs the X-major serpentine (axes transposed).
  - %2 is a direction-parity test, NOT an N>1 stride.
  - Why every bench A/B saw nothing: a serpentine and its transpose visit the SAME (x,y) set,
    so the grid and the regional snap are invariant to the flag; hot legs literally run the
    false code. The constructed branch differs only in probe VISIT ORDER -- but even that order
    change is UNOBSERVED at runtime (bench-captured order is a flag-invariant spiral, no reorder).
  Decomp file: evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
  Canonical writeups: deliverable prtouch_v3.md §10 item 7; findings_2026-05-28.md §5d;
  canonical COURSE home (cross-link to it, do NOT duplicate its excerpt): PhD Ch.12 §7a.

=== VERIFIED FACTS — CUT_CONT (use ONLY these) ===
RESOLVED 2026-05-29; semantics now CONFIRMED (was PARTIALLY RESOLVED / semantics HYPOTHESIS).
CUT_CONT -> self.run_cont (gcmd.get_int('CUT_CONT', default=self.run_cont); read L932, store
L1214; cdef instance attr FUN_00019410 L320; config default key apax_run_cont, exact int not in
the shipped cfg). It is a SCALAR INTEGER = the number of extrusion/measurement passes:
consumed as range(self.run_cont) (FUN_0011a248 L18913 -> L18955) whose loop body issues
run_script_from_command + the extruder gcode M82 (DAT_0015ee50) + wait_moves + delay_s per pass
(L18955-19600); also range(ceil(self.run_cont / k)) (L14060/L14096); reported as run_cnt=%d
(L9301/L27035). Canonical writeups: deliverable §10.1 + §10 item-7 trailer; findings §1 + Unknown #4.

=== THE MISREAD TO CORRECT (factual error reproduced in some chapters) ===
WRONG (do not let it stand): run_cont is a list and "down_cnt = len(run_cont) - 1" (cited L27054).
CORRECT: run_cont is a SCALAR INT (a pass count); the len-1 / sorted operate on the SEPARATE
up/down candidate-PA lists (local_110 / local_128), not run_cont. Where a chapter states the
len(run_cont)-1 claim (prose OR a comment inside a fence), replace it with the correct reading.
Editing text inside an existing fence to fix THIS specific error is permitted and does not change
the count of \`\`\` fence lines.

=== THE TWO CORE LESSONS to weave in (consistently, in each chapter's own voice) ===
LESSON 1 (provisional endpoints): a terminal verdict (UNDETERMINED, "out of reach", a HYPOTHESIS
ceiling) is provisional WITH RESPECT TO METHOD — it states what the channels you exhausted cannot
show, not that the truth is unknowable. Revisit it when you gain a new tool, a new rule, or the
patience for a read you skipped. And marking it honestly (refusing to guess) is what keeps the
slot open for the real answer: the static read surfaced a probe-ORDER branch that matched NEITHER
rejected story (two-temp mesh; regional gate), so any confident guess would have been a third
fabrication. (And the slot stays open: that probe-ORDER reading was itself DOWNGRADED 2026-05-31
to HYPOTHESIS -- runtime effect unobserved, bench order a flag-invariant spiral; see
understanding/migrations/0004 -- the lesson recursing on itself.)
LESSON 2 (count your lanes): "no second source" is itself a claim you must keep testing. A value's
CONSUMPTION site (here: range(run_cont), the M82 loop, the run_cnt=%d report, the division) is an
INDEPENDENT triangulation lane from its DEFINITION site (the gcmd.get_int relay) — even when both
live in the same binary. Do not conflate "no external precedent (v1/v2)" with "only one lane".

=== ADDRESS / SYMBOL ALLOWLIST (you may cite these; cite NOTHING outside them + what the
chapter already cites) ===
high_low: FUN_000ddc1c, LAB_000e29a8, L13090, L13254, L13406, L13642, L13831, L14975, L15018,
L15059, L15141, L15643, DAT_0015dbe0, DAT_0015e91c, DAT_0015dc84, DAT_0015d11c, FUN_0001e2cc:161,
FUN_00026a6c, 0x50, 80, Py_LT.
CUT_CONT: FUN_0011a248, FUN_00019410, L320, L932, L1214, L18913, L18955, L14060, L14096, L9301,
L27035, DAT_0015ee50, DAT_0015d4fc, local_110, local_128, apax_run_cont, M82.
`

const RULES = `
=== HOW TO EDIT (non-negotiable) ===
1. ADDITIVE PROSE ONLY. Add short coda(s) — a "> **UPDATE (2026-05-29):** ..." blockquote, or a
   couple of sentences appended to the relevant paragraph/section. Do NOT rewrite the existing
   narrative; the journey/grading-at-the-time content stays as an honest historical snapshot.
2. NEVER add, remove, reorder, or alter any \`\`\` fenced code block or any mermaid diagram. The
   ONE exception is correcting the exact "len(run_cont)-1" misread string in place (see FACTS) —
   that does not change the number of \`\`\` lines.
3. NO new excerpts. Do NOT paste decompiled code. Cross-link to PhD Ch.12 §7a (which holds the
   verified excerpt) instead. Cite only allowlisted addresses + what the chapter already cites.
4. ANTI-FABRICATION: every fact must come from the FACTS sheet above or from text already in the
   file. Invent nothing. If unsure, omit.
5. CALIBRATE TO SIGNIFICANCE. If the chapter only mentions high_low/CUT_CONT in passing (a
   cross-ref, a landmark list) and does NOT assert an open/HYPOTHESIS/UNDETERMINED verdict, make
   NO edit and return changed:false. Reserve substantive codas for chapters that teach the verdict.
6. Cross-link, do not duplicate: point readers to PhD Ch.12 §7a (high_low full mechanism + the
   "honest endpoint reopens" lesson) and deliverable §10.1/§10 item 7 / §10.6 as appropriate.
`

const AUTH_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    file: { type: 'string' },
    changed: { type: 'boolean' },
    coda_count: { type: 'integer' },
    correction_applied: { type: 'boolean' },
    cites_used: { type: 'array', items: { type: 'string' } },
    summary: { type: 'string' },
  },
  required: ['file', 'changed'],
}
const VERIFY_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    file: { type: 'string' },
    verdict: { type: 'string', enum: ['clean', 'minor_issues', 'fabrication_or_fence_violation'] },
    fence_lines_unchanged: { type: 'boolean' },
    illegal_cites: { type: 'array', items: { type: 'string' } },
    open_verdict_remaining: { type: 'boolean' },
    notes: { type: 'string' },
  },
  required: ['file', 'verdict', 'fence_lines_unchanged'],
}

log(`propagation: ${targets.length} chapters`)
phase('Propagate')
const results = await pipeline(
  targets,
  (t) => agent(
    `You are propagating two now-RESOLVED findings (and their core lessons) into ONE chapter of a
rigorous reverse-engineering textbook, consistently with the rest of the curriculum.

TARGET FILE: ${t.f}   (mentions: high_low x${t.hl}, CUT_CONT/run_cont x${t.cc})
PER-FILE NOTE: ${t.note || '(general — apply whichever topic this chapter actually teaches)'}

${FACTS}
${RULES}

STEPS:
1. Read ${t.f} in full. Grep it for: high_low, UNDETERMINED, CUT_CONT, run_cont, HYPOTHESIS,
   PARTIALLY RESOLVED, "len(run_cont)" — to find every spot that asserts an OPEN verdict or
   reproduces the misread.
2. Also read course/RE-PhD-ground-truth/12_honest-endpoints.md §7 + §7a (the canonical home you
   will cross-link to) so your coda is consistent with it. Skim deliverables/prtouch_v3.md §10/§10.1.
3. Make the minimal additive edits per RULES: a resolution coda where a verdict is asserted, the
   relevant core lesson woven in this chapter's voice, the misread CORRECTION if present. If the
   chapter is purely incidental, change nothing.
Use the Edit/Write tools to apply changes to ${t.f}. Then report.`,
    { label: `prop:${t.f.split('/').slice(-2).join('/')}`, phase: 'Propagate', schema: AUTH_SCHEMA }
  ).then(authored => ({ t, authored })),
  ({ t, authored }) => {
    if (!authored || !authored.changed) return { t, authored, verify: { file: t.f, verdict: 'clean', fence_lines_unchanged: true, open_verdict_remaining: false, notes: 'no change (incidental or already consistent)' } }
    return agent(
      `ADVERSARIAL VERIFY of edits to ${t.f}. Be skeptical. Read the file.
${FACTS}
Check, reporting each:
  - fence_lines_unchanged: count lines beginning with \`\`\` ; confirm the edit added/removed ZERO
    of them (the only sanctioned in-fence edit is correcting the exact "len(run_cont)-1" misread,
    which does not change the count). If the count looks changed, verdict = fabrication_or_fence_violation.
  - illegal_cites: list any address/line/symbol cited in the NEW prose that is NOT in the FACTS
    allowlist and was not already in the file. Any such => not clean.
  - Any pasted decompiled excerpt added by the edit (forbidden) => not clean.
  - open_verdict_remaining: does the chapter still assert high_low UNDETERMINED or CUT_CONT
    semantics HYPOTHESIS as the CURRENT truth without a resolution coda nearby? (true = incomplete)
  - Consistency with the FACTS sheet (no contradictions; mechanism stated correctly).
Default to skepticism; a coda that invents a line number or alters a fence is a hard fail.`,
      { label: `verify:${t.f.split('/').slice(-2).join('/')}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verify => ({ t, authored, verify }))
  }
)

const done = results.filter(Boolean)
return {
  edited: done.filter(r => r.authored && r.authored.changed).length,
  unchanged: done.filter(r => r.authored && !r.authored.changed).length,
  corrections: done.filter(r => r.authored && r.authored.correction_applied).length,
  problems: done.filter(r => r.verify && r.verify.verdict === 'fabrication_or_fence_violation')
    .map(r => ({ file: r.t.f, notes: r.verify.notes, illegal: r.verify.illegal_cites })),
  incomplete: done.filter(r => r.verify && r.verify.open_verdict_remaining)
    .map(r => r.t.f),
  per_file: done.map(r => ({
    file: r.t.f, changed: r.authored && r.authored.changed,
    verdict: r.verify && r.verify.verdict,
    fences_ok: r.verify && r.verify.fence_lines_unchanged,
  })),
}
