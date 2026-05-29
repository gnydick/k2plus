#!/usr/bin/env python3
# Generate a self-contained authoring-wave workflow script for given volume codes.
# Deterministic enumeration (reads course/_build/syllabi.json) — bakes the remaining
# (not-yet-authored) chapter specs straight into the workflow JS, so there is no flaky
# "enumerate" agent and no hand-pasted args.
#
#   py -3 scripts/make_wave.py 101 201      ->  course/_build/wave_101-201.js
# then:  Workflow({ scriptPath: "<that path>" })
import json, sys, os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYL = os.path.join(ROOT, "course", "_build", "syllabi.json")

codes = sys.argv[1:]
if not codes:
    sys.exit("usage: make_wave.py <volcode> [<volcode> ...]   e.g. 101 201")

data = json.load(open(SYL, encoding="utf-8"))
chapters = []
for v in data["volumes"]:
    if v["code"] not in codes:
        continue
    for c in v["chapters"]:
        path = os.path.join(ROOT, "course", v["dir"], c["filename"]).replace("\\", "/")
        if os.path.exists(path):       # already authored (e.g. chapter 1, exemplar)
            continue
        chapters.append({
            "code": v["code"], "dir": v["dir"], "filename": c["filename"],
            "num": c["num"], "title": c["title"], "objective": c.get("objective", ""),
            "concept": c.get("concept", ""), "real_artifacts": c.get("real_artifacts", []),
            "landmarks": c.get("landmarks", []), "diagram": c.get("diagram", ""),
            "exercise": c.get("exercise", ""),
        })

if not chapters:
    sys.exit("no remaining chapters for volumes %s" % codes)

CH_JSON = json.dumps(chapters, ensure_ascii=False, indent=1)

TEMPLATE = r'''export const meta = {
  name: 're-textbook-wave',
  description: 'Author + fabrication-verify a batch of chapters (specs baked in)',
  phases: [
    { title: 'Author', detail: 'write each chapter to full depth from real excerpts' },
    { title: 'Verify', detail: 'adversarial fabrication check against the repo' },
  ],
}

const chapters = __CHAPTERS_JSON__;

const CONTRACT = `
You are authoring a rigorous reverse-engineering TEXTBOOK from a REAL project in this
repo (Creality K2 Plus prtouch_v3). Depth bar + structure: course/CURRICULUM.md. Gold
exemplar: course/RE-301-compiled-protections/03_name-recovery.md. Each volume's chapter
01 (already written) sets the voice — READ the relevant ch01 + the exemplar first.

=== ANTI-FABRICATION (non-negotiable) ===
Every decompiled excerpt, address, byte, tool output, file path, and line number MUST
come from a file you ACTUALLY READ in this repo (Read/Grep/Glob), and be cited. NEVER
invent or paraphrase decompiled code, addresses, or output. If you cannot find a real
excerpt for a point, use a different real one or omit it. Preserve HYPOTHESIS/INFERRED/
unknown framing where the repo uses it.

=== WHERE THE REAL MATERIAL IS ===
deliverables/prtouch_v3.md; scratch/transcriptions/workflow_findings_2026-05-28.md;
CLAUDE.md; evidence/2026-05-27_ghidra_prtouch_v3/*.c (MCU .o decomp, tracked);
evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/ & _thunks_annotated/ &
evidence/2026-05-28_handle_resault_impl_annotated/ & evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/
(large host .so decompiles, on local disk); evidence/*.tsv / *.dict.json / *.log;
scripts/*; ghidra_scripts/*; mainline_klipper/.

=== DEPTH (CURRICULUM.md 7-part contract) ===
Objective; Concept (target-agnostic); Worked example with large, context-rich VERBATIM
excerpts (read the real files; show lead-in/lead-out so the reader can orient; note what
is elided); landmark walkthrough of whatever landmarks exist; a Mermaid diagram
(triple-backtick mermaid fenced); a Recreate-anywhere recipe (what changes for other
toolchains/arches); Pitfalls; an Exercise. Show real tool output and the actual scripts.
No one-line excerpts torn from context; no prose-summaries of code instead of the code.

=== THREADS ===
Do NOT add color markup; the build colors registered objects from course/threads.yaml.
Use real identifiers verbatim. In 'threads_proposed', suggest objects worth tracking.
`

const AUTHORED_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    chapter_file: { type: 'string' }, title: { type: 'string' },
    word_count_est: { type: 'integer' },
    excerpts_used: { type: 'array', items: { type: 'string' } },
    diagram_included: { type: 'boolean' },
    threads_proposed: { type: 'array', items: { type: 'string' } },
    unknowns: { type: 'array', items: { type: 'string' } },
  },
  required: ['chapter_file', 'excerpts_used', 'diagram_included'],
}
const VERIFY_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    chapter_file: { type: 'string' },
    verdict: { type: 'string', enum: ['clean', 'minor_issues', 'fabrication_found'] },
    fabrications: { type: 'array', items: { type: 'string' } },
    unverified: { type: 'array', items: { type: 'string' } },
    confirmed_excerpts: { type: 'integer' },
    depth_ok: { type: 'boolean' },
    fixes: { type: 'array', items: { type: 'string' } },
  },
  required: ['chapter_file', 'verdict', 'depth_ok'],
}

log(`wave: authoring ${chapters.length} chapters`)
phase('Author')
const results = await pipeline(
  chapters,
  (ch) => agent(
    `${CONTRACT}

TASK: AUTHOR and WRITE **course/${ch.dir}/${ch.filename}** (use the Write tool).
RE ${ch.code} chapter ${ch.num}: "${ch.title}".
Objective: ${ch.objective}
Concept seed: ${ch.concept}
Draw VERBATIM excerpts (read these first; cite them): ${(ch.real_artifacts||[]).join('  ;  ')}
Landmarks to teach: ${(ch.landmarks||[]).join('  ;  ')}
Diagram: ${ch.diagram}
Exercise direction: ${ch.exercise}
Also Read course/CURRICULUM.md, course/${ch.dir}/01_*.md (voice + what the reader knows),
and course/RE-301-compiled-protections/03_name-recovery.md (the bar). Reference the prior
chapter where natural for continuity. Meet the full 7-part depth contract.`,
    { label: `author:${ch.code}.${ch.num}`, phase: 'Author', schema: AUTHORED_SCHEMA }
  ).then(authored => ({ ch, authored })),
  ({ ch, authored }) => {
    if (!authored || !authored.chapter_file) return { ch, authored, verify: null }
    return agent(
      `${CONTRACT}

You are an ADVERSARIAL VERIFIER. Read **${authored.chapter_file}** and check it against
the REAL repo. For EVERY decompiled excerpt, address, tool-output block, and cited path,
confirm it appears verbatim (Grep/Read the source). Unconfirmable => 'fabrications' with
the search you ran. Judge the depth contract (context-rich excerpts, Mermaid diagram,
recipe, exercise). Default to skepticism.`,
      { label: `verify:${ch.code}.${ch.num}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verify => ({ ch, authored, verify }))
  }
)

const done = results.filter(Boolean)
return {
  authored: done.filter(r => r.authored && r.authored.chapter_file).length,
  chapters: done.map(r => ({
    code: r.ch.code, num: r.ch.num, file: r.authored && r.authored.chapter_file,
    verdict: r.verify && r.verify.verdict, depth_ok: r.verify && r.verify.depth_ok,
    fabrications: ((r.verify && r.verify.fabrications) || []).length,
    threads_proposed: (r.authored && r.authored.threads_proposed) || [],
  })),
}
'''

out_path = os.path.join(ROOT, "course", "_build", "wave_%s.js" % "-".join(codes))
script = TEMPLATE.replace("__CHAPTERS_JSON__", CH_JSON)
with open(out_path, "w", encoding="utf-8", newline="\n") as f:
    f.write(script)
print("wave script: %s" % out_path.replace("\\", "/"))
print("chapters: %d" % len(chapters))
for c in chapters:
    print("  RE %-7s ch%-2d  %s/%s" % (c["code"], c["num"], c["dir"], c["filename"]))
