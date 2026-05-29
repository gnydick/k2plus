export const meta = {
  name: 're-textbook-wave',
  description: 'Author + fabrication-verify a batch of chapters (specs baked in)',
  phases: [
    { title: 'Author', detail: 'write each chapter to full depth from real excerpts' },
    { title: 'Verify', detail: 'adversarial fabrication check against the repo' },
  ],
}

const chapters = [
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "02_evidence-grades.md",
  "num": 2,
  "title": "Reading Against the Grade — CONFIRMED vs INFERRED vs HYPOTHESIS in the Wild",
  "objective": "After this chapter you can read a finished RE writeup and instantly separate what is byte-proven from what is structurally-inferred from what is a labeled guess — and you can write claims that carry their own grade so a downstream consumer (a porter) never over-trusts you.",
  "concept": "Evidence grading is not decoration; it is the contract between the RE author and whoever acts on the findings. A porter who can't tell CONFIRMED arithmetic from an INFERRED constant will ship a bug. This chapter studies how the findings doc and deliverable encode grade *inline* next to each formula, and how a downstream port carries that grade forward into a code comment.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:31-44 (bisection midpoint: CONFIRMED ops with Add L8851 / TrueDivide L8863 / Add oft_rest L8887 / RichCompare L8922)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:86-100 (outlier criterion: CONFIRMED global mean+std, INFERRED 0.5 exponent, CORRECTED min/max inversion)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:115-124 (now_comp clamp: lower 0 CONFIRMED, upper 0.1 INFERRED)",
   "mainline_klipper/klippy/extras/load_cell_thermal_comp.py:1-37 (port carries the linear/non-linear curve choice + clamp forward)",
   "deliverables/prtouch_v3.md:454-482 (host .so RESOLVED structurally, named-call coverage 90%, what is and isn't transcribed)"
  ],
  "landmarks": [
   "an inline 'CONFIRMED ops' arithmetic claim with operator-level line cites (bisection midpoint Add/TrueDivide/Add/RichCompare)",
   "the 'CORRECTED' tag where the first pass was wrong and the grade flipped",
   "an INFERRED exponent (std-dev **0.5) flagged in the outlier criterion",
   "the port comment that carries an INFERRED grade into code (thermal 0.1 cap)",
   "the deliverable's RESOLVED-but-not-transcribed honesty note (host .so navigable, not byte-transcribed)"
  ],
  "diagram": "A flow from decomp evidence → graded claim → port code, showing how a CONFIRMED formula becomes a hard implementation while an INFERRED constant becomes a config-tunable + a NOTE, and a HYPOTHESIS becomes a deferred/bench-flagged item.",
  "exercise": "Pick the outlier-criterion claim and rewrite the corresponding port comment in `load_cell_outlier_check.py` so that every constant carries its grade (CONFIRMED/INFERRED) inline. Identify which constant a future maintainer is most likely to get wrong if the grade were dropped."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "03_adversarial-verification.md",
  "num": 3,
  "title": "Adversarial Self-Review — The Verifier Who Tries to Refute You",
  "objective": "After this chapter you can design a second, skeptical pass over your own extraction whose explicit job is to FALSIFY each arithmetic/control-flow claim against the same source region — and you can read a verifier verdict (confirmed / minor_errors / major_errors) and apply its corrections.",
  "concept": "An extraction by the same eyes that produced it is one source. The cheapest second source is an adversary: re-read the identical region with the mandate to find invented thresholds, swapped operators (+ vs *, < vs >), wrong control flow, and hallucinated steps. Default to skepticism — if a formula can't be re-derived from the cited lines, it goes in `fabrications`. This is triangulation collapsed onto a single artifact.",
  "real_artifacts": [
   "scratch/apax_extract_workflow.js:72-84 (VERIFY_SCHEMA: verdict/fabrications/corrections/confirmed_points/confidence)",
   "scratch/apax_extract_workflow.js:176-198 (the adversarial verifier prompt — REFUTE mandate, default-to-skepticism)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:1-12 (verifier caught 6 major errors; corrected algorithms reflect verifier)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:55-84 (get_bst_time first-pass vs corrected: argmin not argmax, no round, normalized-index mean, K=1.2)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:211-235 (get_bst_time CLOSED-at-spec: the three corrected errors enumerated)"
  ],
  "landmarks": [
   "the VERIFY_SCHEMA fields (verdict enum, fabrications, corrections, confirmed_points, confidence)",
   "the adversarial prompt's 'Your job is to REFUTE' / 'default to skepticism' mandate",
   "the run-level result: verifier caught 6 major errors in first-pass extractions",
   "a concrete operator correction the verifier forced (argmax→argmin; sin/cos swap; min/max inversion)",
   "the 'no round()' correction where a helper was misread as round but is subtract-0/identity"
  ],
  "diagram": "Two-pass sequence: Extract agent emits a schema'd claim set with line cites → Verify agent re-reads the SAME decomp lines blind to the extractor's reasoning → emits verdict + fabrications + corrections → corrections fold back into the findings.",
  "exercise": "Take the §3 get_bst_time first-pass extraction (kept in the findings doc for history) and the corrected version. For each of the three corrections, write the one-sentence refutation a verifier would have produced, citing the line the correction hinges on (e.g. the helper at FUN_0002a26c being subtract-0)."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "04_verification-pipeline.md",
  "num": 4,
  "title": "A Verification Pipeline — extract → verify → portcheck",
  "objective": "After this chapter you can build a multi-stage automated RE pipeline where each artifact is produced by one agent, re-checked by an adversarial second, and (if a port exists) compared against the port by a third — all schema-constrained so outputs are machine-mergeable.",
  "concept": "Scale demands structure. Instead of one heroic read, you decompose the target into work units, run a fixed staged pipeline (Extract → Verify → PortCheck) over each, and constrain every stage's output to a JSON schema so results aggregate without prose-wrangling. The shared 'LEGEND' orientation injected into every agent is the reusable reading guide that makes independent agents produce comparable output.",
  "real_artifacts": [
   "scratch/apax_extract_workflow.js:1-9 (meta.phases: Extract/Verify/PortCheck)",
   "scratch/apax_extract_workflow.js:17-53 (the shared LEGEND injected into every agent prompt)",
   "scratch/apax_extract_workflow.js:55-70 (EXTRACT_SCHEMA)",
   "scratch/apax_extract_workflow.js:157-199 (pipeline: extract stage then adversarial-verify stage)",
   "scratch/apax_extract_workflow.js:201-234 (PortCheck phase gated on r.port; final aggregation)"
  ],
  "landmarks": [
   "the meta.phases declaration (Extract/Verify/PortCheck)",
   "the shared LEGEND: the Cython-helper semantics + conventions injected into every prompt",
   "the EXTRACT_SCHEMA (python_equivalent, key_arithmetic, evidence_lines required)",
   "the pipeline() two-stage chaining of extract.then(verify)",
   "the PortCheck phase gated by `clean.filter(r => r.port)`"
  ],
  "diagram": "Three-stage pipeline (Extract→Verify→PortCheck) fanned across N targets, each stage schema-constrained, with the shared LEGEND injected into every prompt and PortCheck gated on whether a target has a port.",
  "exercise": "The LEGEND tells agents to 'trust the helper SEMANTICS over Ghidra's arg list' (e.g. a 2-arg Py_IS_TYPE shown with 6 args). Find the thunk-table row that justifies this instruction for Py_IS_TYPE, and explain why feeding a wrong arg-count guide would corrupt every extraction that touches a type check."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "05_megafunction-work-units.md",
  "num": 5,
  "title": "Carving Mega-Functions into Work Units",
  "objective": "After this chapter you can take a 28k–33k-line decompiled function that no single read can hold, slice it into overlapping line-range work units with a focused question per slice, and recombine the slice findings into one coherent algorithm — knowing when slicing FAILS and you must fall back to a call-site grep.",
  "concept": "Beyond a few thousand lines, an agent (or human) can't summarize a blind chunk meaningfully. The fix is to partition by line range with a *specific focus* per partition (what to look for, with prior-known landmark line numbers), overlap boundaries, and reassemble. But this has a failure mode: a deeply-branched orchestrator resists chunk-summary entirely, and you must switch to a line-ordered call-site grep instead. Knowing which technique a function needs is the skill.",
  "real_artifacts": [
   "scratch/apax_extract_workflow.js:105-155 (TARGETS array: AUTO_APAX[1/5]..[5/5], get_bst_time[1/2][2/2], outlier_check[1/4]..[4/4] with lo/hi line ranges + focus)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:176-207 (bed_mesh_calibrate: multi-agent extraction FAILED, solo line-ordered call-graph table L6613..L29798)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c (the 27,874-line cmd_AUTO_APAX decomp being sliced)",
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c (the 32,592-line orchestrator that defeated chunk-summary)"
  ],
  "landmarks": [
   "the 5-way AUTO_APAX split with per-section line ranges and focus questions",
   "the per-section 'name' + 'focus' carrying known landmark line numbers into the slice",
   "the get_bst_time 2-way split and outlier_check 4-way split",
   "the documented FAILURE: bed_mesh_calibrate multi-agent extraction failed → solo grep call-graph",
   "the recovered call-graph table with line → step ordering"
  ],
  "diagram": "cmd_AUTO_APAX (27,874 lines) split into 5 focused line-range sections feeding the pipeline, beside cmd_BED_MESH_CALIBRATE (32,592 lines) which FAILED chunk-summary and was instead reduced to a line-ordered call-graph table by grep.",
  "exercise": "Pick the AUTO_APAX[4/5] 'scoring' section (L16800-22400) and the call-graph table for cmd_BED_MESH_CALIBRATE. For each, state which technique (focused-slice vs call-site-grep) the function demanded and why — what structural property made one work and the other fail."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "06_harvest-reproduce.md",
  "num": 6,
  "title": "Harvest, Dedupe, Reproduce — Trusting Output at Scale",
  "objective": "After this chapter you can take hundreds of raw agent payloads, dedupe them down to the unique findings, and apply the volume's strongest verification primitive: byte-for-byte reproduction by an INDEPENDENT re-implementation — the standard that closed the strtab extractor in 301 and that you now apply to a whole subsystem.",
  "concept": "Two completely independent implementations that agree to the byte are the gold standard of correctness — far stronger than self-consistency. At pipeline scale you also face the inverse problem: a flood of redundant payloads that must collapse to a deduped findings set. This chapter pairs the harvest/dedupe mechanics (596 payloads → 17 extractions + 15 verifications) with the reproduction test (independent re-implementation, byte-identical TSV).",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:1-12 (run wf_21d6d647-19d, 596 payloads → 17 extractions + 15 verifications, deduped)",
   "scripts/extract_strtab_relocs.py (the reference extractor)",
   "scripts/extract_strtab_relocs.ps1 (the independent re-implementation)",
   "course/RE-301-compiled-protections/03_name-recovery.md:353-363 (the §8 reproduction standard: byte-for-byte identical TSV from a second language)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:228-235 (get_bst_time: spec complete, byte-exact numeric reproduction DEFERRED — why ~2/380)"
  ],
  "landmarks": [
   "the run provenance: wf_21d6d647-19d, 596 payloads → 17+15 deduped",
   "the two independent extractor implementations (Python and PowerShell)",
   "the byte-for-byte reproduction claim (1,335 rows identical) as the golden rule",
   "the script that emits BOTH address spaces so the diff is meaningful",
   "the deferred-numeric-repro honesty (get_bst_time: spec closed, byte-repro DEFERRED)"
  ],
  "diagram": "Left: 596 raw payloads → dedupe → 17 extractions + 15 verifications → findings doc. Right: the reproduction test — extractor v1 (Python) and extractor v2 (PowerShell) both emit a 1,335-row TSV; a byte-diff of zero certifies the ELF arithmetic.",
  "exercise": "Run both `scripts/extract_strtab_relocs.py` and `scripts/extract_strtab_relocs.ps1` on the host .so and diff the two TSVs. Confirm zero differences across all 1,335 rows. Then argue: why is this a stronger correctness claim than the self-consistency (strlen==n) test alone?"
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "07_mirror-upstream.md",
  "num": 7,
  "title": "Mirror Upstream — Re-implementation as Hook Discovery",
  "objective": "After this chapter you can re-implement a proprietary subsystem as a clean-host extension by finding the right UPSTREAM hook points — and verifying every API/line you depend on by reading the upstream source, not by assuming it.",
  "concept": "A faithful port doesn't fork upstream; it attaches to it. The discipline is: for every upstream symbol you call or wrap, cite the exact upstream file:line you verified it at. The K2 Plus ports do this literally — `set_mesh` at bed_mesh.py:137, `probe_finalize` at bed_mesh.py:654, `probe:update_results` at probe.py:366, the collector at load_cell.py:512. Each cite is a verification receipt that survives an upstream version bump check.",
  "real_artifacts": [
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:39-42 (hook point set_mesh verified at bed_mesh.py:137)",
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:100-124 (the wrap: orig_set_mesh saved, wrapped_set_mesh with try/except isolation, _installed guard)",
   "mainline_klipper/klippy/extras/load_cell_outlier_check.py:20-24 (wraps probe_finalize verified at bed_mesh.py:654)",
   "mainline_klipper/klippy/extras/load_cell_thermal_comp.py:30-37 (subscribes probe:update_results verified at probe.py:366)",
   "mainline_klipper/klippy/extras/load_cell_pa_tune.py:128-178 (reuses load_cell.get_collector() verified at load_cell.py:512)"
  ],
  "landmarks": [
   "bed_mesh_fall_comp wrapping set_mesh with the verified bed_mesh.py:137 cite",
   "the monkeypatch-wrap pattern (orig_set_mesh saved, wrapped_set_mesh installed) with failure isolation",
   "outlier_check wrapping probe_finalize at the verified bed_mesh.py:654",
   "thermal_comp subscribing to probe:update_results at probe.py:366 (same hook axis_twist_compensation uses)",
   "pa_tune reusing load_cell.get_collector() verified at load_cell.py:512 — no MCU driver added"
  ],
  "diagram": "A port-to-upstream wiring map: each extra (fall_comp, outlier_check, thermal_comp, pa_tune) drawn as a wrapper around a named upstream hook, every arrow annotated with the verified upstream file:line the hook was confirmed at.",
  "exercise": "For one upstream hook cite in a port (e.g. bed_mesh.py:137), open the corresponding upstream Klipper source and confirm the line still defines `set_mesh`. Then describe the smallest upstream change that would silently break the wrap, and how the `hasattr`/`_installed` guards in the port defend against it."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "08_encoding-the-algorithm.md",
  "num": 8,
  "title": "Encoding the Verified Algorithm Faithfully",
  "objective": "After this chapter you can translate a verified decompiled algorithm into clean-host code that reproduces its exact arithmetic — preserving the index formulas, resize/clamp rules, and ordering — and you can annotate each code block with the decomp line it implements.",
  "concept": "Faithful encoding means the port's arithmetic is the binary's arithmetic, not a plausible-looking approximation. The fall_comp port is the model case: a verified rot90 → per-column resize-to-N → add → rot90-back pipeline, with the resize rule (pad-0 / truncate) cited line-for-line from the decomp. The chapter shows the before (refuted (i+j)%n guess) and after (verified per-column) so the payoff of getting the algorithm RIGHT is visible.",
  "real_artifacts": [
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:1-42 (module header: both curves tied to FUN_000516f0 / FUN_00054250, supersede notes)",
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:151-179 (_resize with verified line cites; _apply_diagonal rot90→resize→add→rot270)",
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:181-205 (_apply_axis per-column add; _apply_band)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000516f0@000516f0.c (the diagonal decomp the port encodes)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c (the axis decomp the port encodes)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:142-159 (fall_comp_axis CORRECTED: per-column, not 3×3; fall_comp_diagonal CONFIRMED)"
  ],
  "landmarks": [
   "the _resize helper carrying the verified pad-0/truncate cite (FUN_00054250 L361-460, FUN_000516f0 L652-685)",
   "_apply_diagonal: rot90 → resize → per-column add → rot270, with the supersede note vs the (i+j)%n guess",
   "_apply_axis: the per-column z[:,j]+=fit[j], with the supersede note vs the 3×3-grid guess",
   "the module-header algorithm summary tying each curve to its FUN_ address",
   "the ordering constraint (diagonal before axis) preserved from the orchestrator call-graph"
  ],
  "diagram": "The fall_comp diagonal pipeline as data flow: probed M×N matrix → _rot90 → resize comp vector to rotated width (pad0/truncate) → per-column add → _rot270 back → corrected matrix, annotated with the FUN_000516f0 line ranges each step was verified at.",
  "exercise": "The findings doc records that fall_comp_axis was first ported as a 3×3 quantised grid and corrected to per-column after a decompile refuted the grid. Write the diff (conceptually) between the two implementations and identify the single decomp observation (cite the FUN_00054250 line range) that proves it is per-column, not 3×3."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "09_documenting-divergence.md",
  "num": 9,
  "title": "Divergence as a First-Class Artifact",
  "objective": "After this chapter you can document every place your port intentionally or unavoidably differs from the original — with severity, the verified Creality behavior, the port behavior, and a bench-validation flag — so a divergence is a tracked decision, never a silent bug.",
  "concept": "No re-implementation is bit-identical, and pretending otherwise is dishonest. The professional move is to make each divergence a labeled record: what the binary does (verified), what the port does, the severity (cosmetic/behavioral/critical), and what bench test would settle it. The volume's ports carry these as in-code `NOTE (RE divergence ...)` blocks and a master divergence table — the port becomes self-documenting about its own fidelity.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:162-174 (the master port-divergence table: 8 features graded matches/divergent/FIXED)",
   "mainline_klipper/klippy/extras/load_cell_pa_tune.py:53-70 (NOTE: bisection vs linear sweep, get_bst_time score vs peak-vs-steady, bench-validate)",
   "mainline_klipper/klippy/extras/load_cell_g28_precise.py:42-54 (NOTE: max_chps filter + abs(median)<=g28_prec divergence)",
   "mainline_klipper/klippy/extras/load_cell_nozzle_clean.py:35-48 (NOTE: random.uniform vs serpentine, macro vs inline, accel — behavioral not correctness)",
   "scratch/apax_extract_workflow.js:86-98 (PORTCHECK_SCHEMA: divergences/matches/severity enum/recommended_fixes)"
  ],
  "landmarks": [
   "the master port-divergence summary table (apax / fall_comp / outlier / thermal / G28)",
   "the pa_tune NOTE: Creality bisection vs port linear sweep, with bench-validate flag",
   "the g28_precise NOTE: max_chps outlier filter + abs(median)<=g28_prec vs port spread<=okthr",
   "the nozzle_clean NOTE: random.uniform jitter vs serpentine, macro vs inline, accel boost — all marked behavioral-not-correctness",
   "the PortCheck severity enum (none/cosmetic/behavioral/critical) that grades each"
  ],
  "diagram": "The port-divergence table rendered as a matrix: feature × {Creality verified, port behavior, severity, status} with color by severity, and arrows from each row to the in-code NOTE block that documents it.",
  "exercise": "Pick the pa_tune divergence (bisection vs linear sweep). Using only the verified findings (§1) and the port NOTE, write a PORTCHECK_SCHEMA-shaped record (divergences/matches/severity/recommended_fixes) for it. Justify the severity you assign."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "10_orchestrator-order.md",
  "num": 10,
  "title": "Reading the Orchestrator — Preserving Order Across the Port",
  "objective": "After this chapter you can recover the control-flow ORDER of a giant orchestrator by line-ordered call-site grep, and prove your independently-wrapped extras fire in the same relative order as the monolith's inline sequence.",
  "concept": "When you decompose a monolithic routine into independent opt-in extras, you inherit a hidden contract: the original's *ordering*. probe_outlier_check must run before fall_comp; diagonal before axis. The orchestrator decomp gives you the ground-truth order via a line-ordered call-graph; your port preserves it implicitly through *which upstream hook each extra wraps* (probe_finalize fires before set_mesh). This chapter ties the 32k-line orchestrator to the port's hook choices.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:184-207 (orchestrator call-graph table + the order-that-matters analysis: outlier before fall-comp, diagonal before axis, port preserves it)",
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c (the 32,592-line orchestrator decomp — the grep source)",
   "mainline_klipper/klippy/extras/load_cell_outlier_check.py:20-24 (wraps probe_finalize — fires when matrix built)",
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:39-42 (wraps set_mesh — fires at install, after probe_finalize)",
   "deliverables/prtouch_v3.md:514-529 (FUN_000ddc1c identified as cmd_BED_MESH_CALIBRATE orchestrator; sequences G28→tare→grid→outlier→fall_comp→regional)"
  ],
  "landmarks": [
   "the orchestrator call-graph table (L6613 begin → L29798 prec_get_zeor_z) recovered by grep",
   "the ordering invariant: outlier_check (L18608) before fall_comp (L20187/20304)",
   "the diagonal-before-axis ordering (L20187 then L20304) and the port matching it",
   "the cross-check: port hooks (probe_finalize then set_mesh) reproduce the inline order",
   "the [BED_MESH_FALL_COMP] log strings used as ground-truth ordering anchors"
  ],
  "diagram": "Two parallel timelines: the Creality orchestrator's inline call sequence (L6613 begin … L18608 outlier … L20187 diagonal … L20304 axis … L29798 precise-Z) beside the port's hook-firing order (probe_finalize → set_mesh → probe Z), with arrows showing the order is preserved.",
  "exercise": "Using the call-graph table, list the firing order of the four mesh-stage extras (outlier, diagonal, axis, regional). Then, for each, name the upstream hook the port wraps and argue whether that hook choice guarantees the correct relative order — or whether two extras wrapping the SAME hook would need an explicit priority."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "11_refute-infer-build-bench.md",
  "num": 11,
  "title": "When the Binary Refutes You — The high_low / regional Arc",
  "objective": "After this chapter you can run the full integrity arc: a model you yourself wrote is REFUTED by the binary; you re-bound the real feature from binary + shipped config; you BUILD a faithful re-implementation of a verified-different feature; and you let read-only bench A/Bs DISPROVE your inferred gate — ending at an honestly-labeled UNDETERMINED.",
  "concept": "The hardest verification is killing your own prior work. high_low_temp_leveling was first ported as a two-temperature double-mesh; the decomp proved that fiction (no M190/M140, no second pass). The real feature turned out to be region-aware meshing (regional_prtouch), which mainline already implements natively — so the port became a thin grid-snap shim. Then a chain of bench A/Bs (cold/hot/print, True/False) DISPROVED the inferred high_low→regional gate, leaving the flag's role honestly UNDETERMINED. This is the volume's thesis in one feature: refute → infer → build → bench → disprove → label.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:322-368 (high_low port model REFUTED by decomp; rebound to single-pass mode flag)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:370-462 (bench A/B/C/D inert; BUILT regional_bed_mesh; print-context validated + caught port bug; Run F gate DISPROVEN → UNDETERMINED)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:279-296 (get_regional_cal_data RESOLVED: ; MINX/MAXX header scan → clamp → re-issue restricted calibrate)",
   "mainline_klipper/klippy/extras/regional_bed_mesh.py:1-72 (port header: faithful, gate corrected to regional_prtouch_switch, grid-snap not fresh-grid)",
   "mainline_klipper/klippy/extras/regional_bed_mesh.py:196-249 (the grid-snap algorithm reproducing [5,3,6,4] + the documented PROBE_COUNT>=3 divergence)",
   "mainline_klipper/klippy/extras/high_low_temp_leveling.py:1-65 (the no-op shim: SUPERSEDED, role UNDETERMINED, the refuted two-temp routine removed)",
   "scratch/_logs/highlow_runF_false_print.txt"
  ],
  "landmarks": [
   "the REFUTATION: decomp has zero M190/M140/heater.set_temp and no second mesh pass",
   "the rebound: high_low is a single-pass mode flag (start_y/end_y + modulo, py 1857), region cluster config",
   "the BUILD: regional_bed_mesh.py grid-snaps the model box to enclosing grid indices (the caught port bug: not a fresh grid)",
   "the bench A/B/C/D result: flag inert standalone, cold AND hot",
   "Run F gate-test: high_low:False still regional-restricted identically → gate DISPROVEN → role UNDETERMINED, port corrected to gate on regional_prtouch_switch only"
  ],
  "diagram": "A state machine of the arc: REFUTED (two-temp fiction killed by decomp) → INFERRED (single-pass region/leveling mode) → BUILT (regional_bed_mesh grid-snap shim) → BENCH A/B/C/D (standalone inert) → PRINT-CONTEXT (region confirmed) → GATE-TEST Run F (gate DISPROVEN) → UNDETERMINED, each transition labeled with its evidence.",
  "exercise": "Reconstruct the decisive Run F test from the findings + the bench log: state the hypothesis being tested (high_low gates regional), the exact config change made, the prediction under each outcome, and what the byte-identical [MINX..MAXY]=[222.88,...] result proves. Then explain why the honest endpoint is UNDETERMINED rather than 'high_low does nothing'."
 },
 {
  "code": "Masters",
  "dir": "RE-Masters-verify-scale-reimplement",
  "filename": "12_self-review-standard.md",
  "num": 12,
  "title": "The Masters Standard — Self-Review Before You Ship",
  "objective": "After this chapter you can run a final self-review gate over an entire verified-and-ported subsystem: every claim graded, every divergence tracked, every API cite checked, every unknown either resolved or honestly deferred — and you can decide whether the work is shippable or blocked.",
  "concept": "The capstone discipline of the volume is the checklist that makes the whole thing trustworthy: does every numeric claim have an evidence file; is every single-source claim marked HYPOTHESIS; is the Unknowns section non-empty and honest; are stop-conditions met. This chapter pulls the anti-fabrication rules and self-review list from CLAUDE.md and walks them across the actual prtouch_v3 deliverable's Unknowns section as a worked audit.",
  "real_artifacts": [
   "CLAUDE.md (Anti-fabrication rules; §8 Self-review checklist; When to stop and ask)",
   "deliverables/prtouch_v3.md:410-446 (Unknowns §10: apax RESOLVED, apa_limt/sys_pavl RESOLVED, CUT_CONT PARTIALLY RESOLVED/HYPOTHESIS)",
   "deliverables/prtouch_v3.md:1-12 (validation-status banner: RE complete, port code-complete, bench-validation remaining)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:464-471 (CUT_CONT remains PARTIALLY RESOLVED — an honest non-empty unknown)"
  ],
  "landmarks": [
   "the anti-fabrication rules (no invented addresses, no paraphrased decomp, no 'probably', mark HYPOTHESIS)",
   "the self-review checklist (every section present or in Unknowns with reason; multi-source or HYPOTHESIS)",
   "the deliverable's Unknowns section as an audited example (apax RESOLVED, CUT_CONT PARTIALLY RESOLVED)",
   "the validation-status banner that states honestly what is done vs bench-pending",
   "the blockers.md stop-condition (when to halt rather than guess)"
  ],
  "diagram": "A shipping gate flowchart: subsystem work → [every numeric claim has evidence?] → [every single-source = HYPOTHESIS?] → [Unknowns non-empty + honest?] → [stop-conditions met?] → SHIP or write blockers.md.",
  "exercise": "Audit one subsystem port (e.g. load_cell_g28_precise.py) against the CLAUDE.md self-review checklist. For each checklist item, cite the evidence that satisfies it or name the gap. Decide: is this module shippable as-is, shippable-with-divergence-NOTE, or blocked pending bench? Justify with the checklist."
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "02_isolating-one-variable.md",
  "num": 2,
  "title": "Designing an Experiment That Isolates One Variable",
  "objective": "After this chapter you can take a vague behavioral question about a closed device and turn it into a controlled A/B: one independent variable, everything else pinned, a pre-registered prediction, and a capture plan that records the dependent variable verbatim.",
  "concept": "An experiment that changes two things at once cannot attribute its result to either. On a closed embedded target the constraints are brutal — you usually cannot instrument the binary, you have one slow serialized operator (the printer), and most state (chamber temp, bed temp, which config is live) is itself a confound. The method: name the independent variable; enumerate every plausible confound; choose a stimulus that holds confounds fixed; *write down the prediction for each outcome before running*; and define exactly which log lines are the dependent variable so the read-out is mechanical, not interpretive. The chapter builds this on the first high_low A/B: flag True vs False, FIRMWARE_RESTART between, config verified read-only, identical cold standalone calibrate, diff the probed point set/order/compensation.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:370-389 (the cold A/B protocol: True 18:31-18:35, flip line 351 -> False, FIRMWARE_RESTART, Run B 18:50-18:54)",
   "scratch/_logs/highlow_runA_true.txt:1-9 ('probe at 175.000,175.000 is z=.. z_compensation=..' center-out order)",
   "scratch/_logs/highlow_runB_false.txt (84 probe/order/abnormal markers — the False-run dependent variable)",
   "deliverables/bench_validation_plan.md:9-17 (the read-only safety constraint that shapes the experiment)",
   "deliverables/prtouch_v3.md:754-760 (the cold A/B result statement to be reconstructed from the logs)"
  ],
  "landmarks": [
   "Stating the independent variable and the full confound list before touching the printer",
   "The FIRMWARE_RESTART + read-only re-verify of the flipped config line as the control that the change took effect",
   "Choosing the dependent variable as machine-readable log lines ('probe at X,Y is z=.. z_compensation=..')",
   "The pre-registered prediction: if the flag gates region selection, the probe set or order must change",
   "Run A vs Run B captured to separate files for a clean diff"
  ],
  "diagram": "An experiment-design template (Mermaid) instantiated for the cold high_low A/B: independent variable (the flag), pinned confounds (bed temp, chamber, profile, command), the FIRMWARE_RESTART control step, the capture target (probe coords + order + z_compensation), and the two pre-registered prediction branches.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "03_reading-the-dependent-variable.md",
  "num": 3,
  "title": "Reading the Dependent Variable Out of a Noisy Log",
  "objective": "After this chapter you can extract a clean, comparable dependent-variable series from a multi-GB, interleaved, multi-subsystem device log — and tell signal (the probed grid + compensation) from the surrounding firehose (RFID/485/heater chatter).",
  "concept": "Real device logs are not experiment output; they are a continuous firehose in which your experiment's signal is a thin thread. The skill is mechanical extraction: identify the exact marker lines that constitute the dependent variable, pull just those into an ordered series per run, and normalize them so two runs are diffable. Crucially, you separate the *pure-grid* probes from confounding extras (nudged abnormal-retry re-probes shift list indices and create phantom 'order differs' artifacts). This chapter shows the actual interleaving in the K2 Plus log — STEP_DATA waveforms, PROBE_STEP_INFO, 485/RFID box chatter — and the discipline of pulling only `probe at .. z=.. z_compensation=..` and `[GCODE_FILE][MINX..]` lines into a per-run series.",
  "real_artifacts": [
   "scratch/_logs/klippy_tail_E.txt:4-10,16-57 (PROBE_PRES_INFO/PROBE_STEP_INFO with tri_pose/bst_pose/bst_zoft, interleaved with Serial_485/GET_BOX_STATE/RFID JSON)",
   "scratch/_logs/highlow_runA_true.txt:1-9 (clean per-probe z_compensation series)",
   "deliverables/bench_validation_plan.md:95-98 (169 probe events over 88 positions; 81 double-tapped + 7 nudged — the confound to exclude)",
   "course/12_bench_validation.md:55-65 (pull-then-grep: never grep the firehose server-side on the A7)",
   "scratch/catfetch.py (the cat-over-exec puller that produced these local captures)"
  ],
  "landmarks": [
   "The interleaving reality: PROBE_STEP_INFO and z_compensation lines buried among Serial_485/GET_BOX_STATE/RFID JSON",
   "The two dependent-variable marker families: per-probe 'probe at X,Y is z= z_compensation=' and the regional summary '[GCODE_FILE][MINX..][START_X..]'",
   "PROBE_STEP_INFO carrying tri_pose/bst_pose/bst_zoft together on one line — the raw material for the bst_zoft check",
   "The nudged-reprobe confound: extra probes at offset coords (217.25 vs 217.5) that shift indices and fake an order difference",
   "Normalizing to (x,y)->z_compensation maps so True and False runs diff elementwise"
  ],
  "diagram": "A funnel (Mermaid) from the raw interleaved log (485/RFID/STEP_DATA/PROBE_* lines) down through marker selection to a normalized per-run probe series, with a side-branch flagging nudged-reprobe lines as confounds to exclude.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "04_refuting-your-own-story.md",
  "num": 4,
  "title": "Refuting Your Own Story: The Binary Says No",
  "objective": "After this chapter you can audit a plausible, already-shipped reconstruction against the binary with a cheap targeted query, and refute it with positive evidence of absence rather than mere doubt.",
  "concept": "The most dangerous artifact in RE is a tidy story with one source: your own head. A reconstruction can be internally coherent, tested, and shipped, and still be fiction. Refutation is not 'I'm unsure' — it is a constructive proof of absence: enumerate the observable fingerprints the story REQUIRES, then show the binary lacks every one. The chapter reconstructs the moment the port's two-temperature `high_low_temp_leveling` model was refuted: the story needs bed-temp-setting and a second mesh pass, so grep the 32k-line `cmd_BED_MESH_CALIBRATE` for M190/M140/SET_HEATER/TEMPERATURE_WAIT/heater.set_temp and for a second build_mesh — find zero of each — and show the flag has exactly one consumer, read once as a boolean. Thirty seconds of targeted query refutes a finished-looking module.",
  "real_artifacts": [
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13010,13048 (the lone high_low read + __Pyx_PyObject_IsTrue)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:322-341 (port model REFUTED: one consumer, no bed-temp-setting, no second pass)",
   "course/13_deep_transcription_limits.md:116-135 (the 'port built on a model the binary refutes' narrative)",
   "deliverables/prtouch_v3.md:742-753 (the refutation as written up: required vs absent)",
   "mainline_klipper/klippy/extras/high_low_temp_leveling.py:21-26 (the 'WHAT IT IS NOT' refutation, codified in the shim header)"
  ],
  "landmarks": [
   "The required-fingerprints enumeration: what a two-temperature double-mesh MUST contain",
   "The absence proof: zero M190/M140/SET_HEATER/TEMPERATURE_WAIT and zero heater.set_temp in the whole function",
   "The single-consumer fact: high_low read exactly once, at L13010, immediately followed by IsTrue at L13048",
   "heater_bed.target_temp is only READ (for the fall-comp gate), never SET — the near-miss that seduced the original story",
   "The honest fix: relabel MODEL UNVERIFIED / drop to HYPOTHESIS, don't silently delete"
  ],
  "diagram": "A refutation matrix (Mermaid) listing the two-temperature story's required fingerprints (set bed temp; wait; second mesh pass; per-cell delta) against the decomp evidence column (all ABSENT), with the single surviving fact (one boolean read at L13010) at the bottom.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "05_bounding-after-refutation.md",
  "num": 5,
  "title": "Bounding the Truth After Refutation: Config + Source-Line Triangulation",
  "objective": "After this chapter you can, having refuted a wrong model, constructively bound the right one from two cheap sources — the shipped config's neighborhood and the decompiler's embedded source-line numbers — even when the exact branch logic is buried under hundreds of lines of refcount cleanup.",
  "concept": "Refuting a story leaves a vacuum; fill it with bounds, not a new guess. Two sources do most of the work cheaply. (1) The shipped config places the flag semantically: a default-True boolean sitting in the thermal/region-leveling cluster, beside bed_mesh_fall_comp_* and regional_prtouch_*, is a *leveling mode*, not a heating routine. (2) The error/abort calls in the decomp embed the original `.py` line numbers, so even through ~700 lines of Cython cleanup noise you can see the conditional is a ~10-line block (py 1857->1864->1866) that touches mesh Y-bounds (start_y/end_y) and a modulo (x % CONST) — i.e. probe-row/region selection. That bounds what it IS (a single-pass region-mode flag) and what it ISN'T (two-temperature), and names the one experiment that closes the residual. Bound, don't guess.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:343-368 ('Deeper transcription — what it actually is': config cluster + py 1857->1864->1866 + modulo)",
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13095,13133 (FUN_00026758(\"start_y\"), (\"end_y\"))",
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13405 (FUN_0002d5b4 modulo helper near the branch)",
   "deliverables/prtouch_v3.md:748-753 (bounded via decomp + shipped config: a mode flag, not a two-temperature mesh)",
   "course/13_deep_transcription_limits.md:137-150 ('refute, then bound, then name the experiment')"
  ],
  "landmarks": [
   "The config cluster: high_low_temp_leveling default True, set True on the K2 Plus, adjacent to fall_comp/regional keys — semantic placement as evidence",
   "The py-source-line anchors recovered from abort calls: 1857 (read) -> 1864 (start_y/end_y) -> 1866 (modulo)",
   "start_y / end_y attribute fetches at decomp L13095/13133 — the mesh Y-bound operations the branch performs",
   "FUN_0002d5b4(.., DAT_0015d0b4) — the PyNumber_Remainder/modulo with an unresolved PyLong CONST",
   "The bounded verdict: region-mode flag, NOT two-temperature; residual = exact True-vs-False difference"
  ],
  "diagram": "A bounding diagram (Mermaid): config-neighborhood evidence (left) and decomp source-line evidence (right) converging on the bounded claim 'single-pass probe-region mode flag', with the unresolved CONST and the True/False branch difference marked as the residual the bench A/B must close.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "06_escalating-the-stimulus.md",
  "num": 6,
  "title": "Escalating the Stimulus: Cold, Hot, and the Confound That Bites",
  "objective": "After this chapter you can recognize that a null result only disproves the stimulus you used, escalate the stimulus systematically (cold -> hot -> real workload), and distinguish a real effect from a confound by testing whether the difference CLUSTERS spatially or is UNIFORM.",
  "concept": "When a flag looks inert, you have not shown it does nothing — you have shown your stimulus was wrong. The discipline is a stimulus ladder: if a cold standalone calibrate shows no effect, the gating condition may need heat, or a real workload; escalate before concluding. But escalation introduces confounds, and the second discipline is the tell that separates signal from confound: a real region/feature effect CLUSTERS spatially; a confound like a 10 C bed-temp delta produces a UNIFORM shift with no spatial pattern. The chapter walks the heated A/B (Run C ~100 C/False vs Run D 110 C/True): identical grid, identical order, and the only compensation difference (+1.7 um) is uniform, balanced, unclustered — i.e. the bed delta, not the flag. The honest read: still inert, hot or cold.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:391-409 (HEATED A/B: Run C/D, identical grid+order, +1.7um uniform shift, no clustering)",
   "scratch/_logs/highlow_runC_false_hot.txt (Run C dependent-variable capture, ~100 C / False)",
   "scratch/_logs/highlow_runD_true_hot.txt (Run D capture, 110 C / True)",
   "deliverables/bench_validation_plan.md:50-65,81-94 (chamber-temp gate; start_print_temp re-capture across 4 chamber states 26.6/32.83/39.58)",
   "course/12_bench_validation.md:94-116 (validating a behavior needs the right stimulus; mind the confound)"
  ],
  "landmarks": [
   "The escalation rationale: cold-inert does not mean inert; the branch may need print-temp bed/chamber or the regional switch",
   "Run C vs Run D: identical 81-point grid AND identical probe order at high bed temp",
   "The +1.7 um compensation difference and its DISQUALIFICATION as a flag effect: uniform, no spatial clustering, 39 up / 27 down = thermal + noise",
   "The fall-comp confound resolved earlier the same way: start_print_temp re-captures chamber at cal start (26.6/26.6, 32.83/32.83, 39.58/39.58) so chamber>start_print_temp is structurally never true standalone",
   "The lone untested gate after escalation: regional_prtouch_switch (commented out here)"
  ],
  "diagram": "A stimulus-escalation ladder (Mermaid): cold standalone -> hot standalone -> real print, each rung annotated with what new gating condition it could expose; plus a decision node 'difference clusters spatially? -> real effect : confound (temperature)'.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "07_correlation-is-not-a-gate.md",
  "num": 7,
  "title": "Correlation Is Not a Gate: The Toggle Is the Experiment",
  "objective": "After this chapter you can resist the temptation to declare a causal gate from a co-occurrence, design the decisive single-variable toggle that holds all other candidate drivers fixed, and accept that the experiment can overturn an inference that survived both the decomp and a careful reading.",
  "concept": "Observing feature X happen while flag F is on is correlation; flipping F with everything else fixed is the experiment. This is the sharpest trap in the whole arc: a real print restricted the mesh to the model region with high_low=True AND regional_prtouch_switch (default True) — two candidate drivers on at once. The decomp even supported an inference (False -> calls a start_y/end_y mesh routine; True -> skips), so 'high_low is the regional enable gate' looked solid. The decisive test isolates high_low: set it False, leave regional_prtouch_switch at default True, print the same model. The result reversed the conclusion — the mesh STILL regional-restricted byte-identically ([5,3,6,4] again). high_low does NOT gate regional; regional_prtouch_switch does. An inference that passed the binary and a re-read fell to one toggle.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:411-462 (BUILT THE REAL FEATURE inference L13085-13260; then GATE TEST DONE — DISPROVEN, Run F)",
   "scratch/_logs/highlow_runF_false_print.txt:16-17 ([GCODE_FILE][MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53],[START_X,START_Y,END_X,END_Y]=[5,3,6,4],RE_CNT=4,PB_CNT=3 with high_low=False)",
   "course/12_bench_validation.md:104-116 ('Toggle the variable, or you don't know' — the conclusion reversal)",
   "deliverables/prtouch_v3.md:769-776 (Bench-DISPROVEN Run F; regional_prtouch_switch is the driver; role UNDETERMINED)",
   "mainline_klipper/klippy/extras/regional_bed_mesh.py:11-15,113-119 (the port correction: gate on regional_prtouch_switch only, high_low read for status)"
  ],
  "landmarks": [
   "The confounded print: high_low True AND regional_prtouch_switch default True, both could drive the observed region restriction",
   "The seductive decomp inference (L13085-13260): False -> builds args with start_y/end_y at indices 3/4 and calls a mesh routine; True -> skips — read as an enable gate",
   "The decisive toggle: high_low_temp_leveling:False at config line 351, switch left default True, FIRMWARE_RESTART, same model",
   "Run F result: identical regional restriction [MINX..MAXY]=[222.88..152.53] -> [5,3,6,4], byte-identical to the True run",
   "The conclusion reversal: high_low does NOT gate regional; the inference is DISPROVEN, not refined"
  ],
  "diagram": "A causal-isolation diagram (Mermaid): the confounded observation (high_low=True AND regional_switch=True, region happened) with two candidate edges to the effect; then the toggle experiment (high_low=False, switch held True) that cuts the high_low edge and shows the effect persists -> the surviving edge is regional_switch.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "08_one-field-overturns-an-algorithm.md",
  "num": 8,
  "title": "One Logged Field Overturns a Tested Algorithm: The Grid-Snap Bench",
  "objective": "After this chapter you can use a single high-information runtime observation to discriminate between two algorithm hypotheses that produce indistinguishable outputs in most cases, and you can turn that observation into a corrected, self-tested re-implementation.",
  "concept": "The richest bench result is often one field. Two algorithms — 'build a fresh grid over the model box' (mainline ADAPTIVE / the port's first version) versus 'snap the box to the enclosing cells of the existing grid and probe that subset' (Creality) — agree on the coarse outcome (a smaller mesh near the model). They DISAGREE on exactly one observable: whether the reported region is COORDINATES (fresh grid) or GRID INDICES (snap). The firmware logged `[START_X,START_Y,END_X,END_Y]=[5,3,6,4]` — a quadruple of small integers, i.e. indices — next to the float box. That one field overturned a reasonable, tested algorithm choice and exposed a port bug. The chapter decodes the snap math (SX=floor((MINX-mesh_min)/spacing), EX=ceil(...), clamp [0,N-1]), shows the rewritten `regional_bed_mesh.py`, and the self-test that reproduces [5,3,6,4] and the exact probed coords 217.5/260 x 132.5/175.",
  "real_artifacts": [
   "scratch/_logs/highlow_runF_false_print.txt:16-17 (the discriminating field [START_X,START_Y,END_X,END_Y]=[5,3,6,4])",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:430-449 (PRINT-CONTEXT VALIDATED: decoded grid-snap, CAUGHT A PORT BUG, self-test reproduces [5,3,6,4])",
   "mainline_klipper/klippy/extras/regional_bed_mesh.py:196-249 (the corrected grid-snap _snap/_ensure_min math + re-dispatch)",
   "deliverables/prtouch_v3.md:722-733 (PRINT-CONTEXT VALIDATED; grid-snap vs fresh-grid; PROBE_COUNT>=3 divergence)",
   "course/12_bench_validation.md:81-92 ('a single observed log field — the index quadruple — overturned an algorithm choice')"
  ],
  "landmarks": [
   "The two indistinguishable-in-bulk hypotheses: fresh grid (ADAPTIVE) vs snap-to-existing-cells (Creality)",
   "The single discriminating field: [START_X,START_Y,END_X,END_Y]=[5,3,6,4] are indices, not the float box [222.88..152.53]",
   "The decoded snap formula: SX=floor((MINX-mesh_min)/spacing), EX=ceil(...), clamp [0,count-1], grid coord = mesh_min + i*spacing",
   "The port-bug catch: the first port (and mainline ADAPTIVE=1) built a fresh grid — wrong; rewritten to grid-snap",
   "The forced divergence honestly recorded: mainline needs PROBE_COUNT>=3, so Creality's 2x2 snap expands to 3x3"
  ],
  "diagram": "A discriminating-observation diagram (Mermaid): two hypotheses (fresh-grid vs grid-snap) fanning into their shared coarse output, then diverging on the single field type (coords vs indices); the logged [5,3,6,4] selects grid-snap; arrow to the corrected snap formula and the passing self-test.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "09_numeric-reproduction-limit.md",
  "num": 9,
  "title": "The Numeric-Reproduction Limit: Recovered Shape, Deferred Bits",
  "objective": "After this chapter you can distinguish 'I understand what this algorithm does' (recoverable and citable) from 'I can reproduce its output to the LSB' (sometimes structurally not achievable from available data), diagnose WHY a numeric reproduction plateaus, and mark the gap honestly as deferred rather than fabricate closure.",
  "concept": "There is a hard boundary inside an otherwise-readable algorithm: when a function does multi-stage IN-PLACE mutation of a buffer across thousands of lines, a faithful numeric reproduction requires replaying every stage in exact order against exact intermediate state — and if the device only logs the FIRST and LAST states (SRC and FTR waveforms), the intermediate state the later stages actually read was never captured. `get_bst_time` is the canonical case: its algorithm SHAPE is fully recovered and line-cited (min-max scale -> atan de-rotation theta=atan(dy/DEN)*K with K=1.2 pinned -> rot[i]=(i/N)*sin(-theta)+p*cos(-theta) -> sliding-window min-filter -> trimmed-mean baseline -> argmin), and its OUTPUT meaning is runtime-validated (bst_zoft=bst_pose-tri_pose, 169/169). But feeding the logged SRC/FTR through the formula reproduces only ~2/380 probes, because the rotation reads an unlogged intermediate of an in-place pipeline. The honest call: shape recovered + cited, bit-exact repro DEFERRED, and the cost of closing it (transcribe all 10,144 lines) weighed and declined because the port doesn't use this path.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:211-235 (Unknown #1 CLOSED at spec level: exact formula, K=1.2, argmin; numeric repro DEFERRED 2/380, reason)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5506,5588,5633,5672,5751,6208,6253 (atan/divide/*K/sin/cos/index argmin landmarks in the 10,144-line decomp)",
   "deliverables/bench_validation_plan.md:70-74 (get_bst_time does nontrivial processing: best_indx=53 while filtered argmin was 65; full pipeline logged for future repro)",
   "course/13_deep_transcription_limits.md:28-42 (when you can read the algorithm but can't reproduce the numbers — the honest deferred call)",
   "deliverables/prtouch_v3.md:652-660 (get_bst_time NOT a linear interp; the corrected pipeline shape)"
  ],
  "landmarks": [
   "The recovered shape with line cites: atan at L5506, divide helper FUN_000abbb0 at L5588, *K at L5633, sin at L5672, cos at L5751, index/argmin at L6208/6253",
   "K=1.2 pinned (file-scan {-0.6, 1.2}; +1.2 fits, -0.6 ruled out) — a constant resolved by elimination, marked as such",
   "The output-meaning validation that DOES close: bst_zoft=bst_pose-tri_pose 169/169, tri_time literal 0 (204/204)",
   "The reproduction plateau: ~51% then 2/380, diagnosed as multi-stage in-place mutation reading unlogged intermediate state",
   "The cost/benefit call: full closure needs all 10,144 lines transcribed; declined because the mainline port triggers on the MCU (trigger_analog), not get_bst_time"
  ],
  "diagram": "A pipeline diagram (Mermaid) of get_bst_time's stages (SRC -> min-max scale -> de-rotate -> min-filter -> trimmed-mean -> argmin -> FTR), with the only two LOGGED states (SRC, FTR) marked, the unlogged intermediate the rotation reads marked in red, and the resulting 2/380 reproduction gap annotated as DEFERRED.",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "10_second-source-closure.md",
  "num": 10,
  "title": "Second-Source Closure: When the Device Records the Output You Can't Compute",
  "objective": "After this chapter you can close a numeric gap you cannot compute internally by validating the algorithm's OUTPUT against a runtime trace the device emits for free — and you can articulate which kinds of gaps this closes and which it leaves open.",
  "concept": "The flip side of Chapter 9's limit: when you cannot reproduce the internal numeric path, check whether the device logs the OUTPUT, then validate the output's MEANING even though the internal computation stays a black box. You couldn't reproduce get_bst_time's trigger index, but the printer logs z_compensation for every probe; comparing logged z_compensation against bst_pose-tri_pose matched 100% (169/169), so the meaning of the output ('per-probe Z refinement = bst_pose-tri_pose') is CONFIRMED even though the path that produced it isn't reproduced. Different sources close different gaps; this chapter teaches matching the gap to the source that can settle it, and being explicit that output-meaning validation does NOT validate the internal numeric path — it brackets it. Also covers the per-probe field cross-checks (step_bst_indx=52 -> STEP_TIME[52]=-0.0040 = reported step_bst_time) as cheap internal consistency wins.",
  "real_artifacts": [
   "scratch/_logs/klippy_tail_E.txt:6-9 (PROBE_STEP_INFO step_bst_indx=52 step_bst_time=-0.004 tri_pose=0.258 bst_pose=0.278 bst_zoft=0.020; 'probe at .. z_compensation=0.020000')",
   "deliverables/bench_validation_plan.md:66-79,83-87 (bst_zoft=bst_pose-tri_pose 169/169; tri_time=0 204/204; step_bst_indx->STEP_TIME cross-check)",
   "course/13_deep_transcription_limits.md:44-51 ('A second-source win: closing bst_zoft' — different sources close different gaps)",
   "deliverables/prtouch_v3.md:558-567 (get_bst_zoft RESOLVED + runtime-validated; full pipeline residual stated)",
   "scratch/_logs/highlow_runA_true.txt:2-9 (z_compensation values per probe — the output series used for the match)"
  ],
  "landmarks": [
   "The output the device logs for free: per-probe z_compensation alongside tri_pose/bst_pose/bst_zoft on PROBE_STEP_INFO",
   "The 100% match (169/169): logged z_compensation == bst_pose - tri_pose, closing the bst_zoft meaning",
   "The mesh-point storage check: the point stores refined tri_pose (= bst_pose - bst_zoft)",
   "The index cross-check: step_bst_indx=52 -> STEP_TIME[52]=-0.0040 == reported step_bst_time (internal self-consistency)",
   "The explicit boundary: output-meaning confirmed, internal numeric path STILL not reproduced — bracketed, not closed"
  ],
  "diagram": "A two-channel diagram (Mermaid): the un-reproducible internal path (black box, get_bst_time) on one channel; the device-logged output (z_compensation, bst_pose, tri_pose, step_bst_indx -> STEP_TIME) on the other; arrows showing what the output channel CLOSES (output meaning) and what it leaves OPEN (the internal numeric path).",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "11_taxonomy-of-unknown.md",
  "num": 11,
  "title": "The Taxonomy of Unknown: Naming What You Don't Know, Precisely",
  "objective": "After this chapter you can classify every residual in a subsystem into a precise category of not-knowing — recovered+verified, recovered-shape/numeric-deferred, characterized-pending-bench, role-undetermined-after-experiments, located-not-transcribed, out-of-static-reach — and write each with exactly what would resolve it.",
  "concept": "A mature deliverable does not have a vague 'TODO' section; it has a TAXONOMY of unknown, where each residual is filed under a category that tells the reader its epistemic status and its resolution path. The categories are distinct and load-bearing: 'recovered+verified' (two sources agree) is a fact; 'recovered shape, numeric repro deferred' (get_bst_time) is honest and bounded; 'characterized, pending bench' (fall_comp chamber gate; pa_tune/outlier/g28 divergences) needs a flashed build; 'role undetermined after three experiments' (high_low — the refute->infer->refute arc's terminal state) is the hardest and most honest category, where you state exactly what it is NOT plus the evidence for each; 'located but not transcribed' is closeable on demand; 'out of static reach' (absolute MCU flash load addresses; other K2-family profiles without firmware) is a true boundary. Writing the unknown precisely, with its resolution, is the last anti-fabrication rule: a precise unknown is a contribution; a confident fabrication is damage.",
  "real_artifacts": [
   "course/13_deep_transcription_limits.md:174-205 (the taxonomy of unknown — the six categories verbatim)",
   "deliverables/prtouch_v3.md:410-445 (the Unknowns section opening and the mandatory non-empty rule)",
   "deliverables/prtouch_v3.md:591-593 (Absolute flash addresses — out of static reach, .o-relative pre-link)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:464-471 (Unknown #4 CUT_CONT — PARTIALLY RESOLVED, semantics still HYPOTHESIS)",
   "deliverables/bench_validation_plan.md:171-181 (Open items this validates — each residual mapped to its tier/oracle resolution)"
  ],
  "landmarks": [
   "recovered+verified: PrtouchApax._handle_resault (host decomp + MCU dict agree on 3 streams); get_regional_cal_data; cmd_NOZZLE_CLEAR",
   "recovered shape / numeric repro deferred: get_bst_time — honest and bounded",
   "characterized, pending bench: fall_comp chamber gate; pa_tune (bisection), outlier (mean+/-k*std), g28_precise divergences — need a flash",
   "role undetermined after three bench tests: high_low_temp_leveling — looked-known -> refuted -> re-inferred -> refuted-again -> undetermined; state what it is NOT",
   "out of static reach: absolute MCU flash load addresses (all .o-relative pre-link); other K2-family profiles we lack firmware for"
  ],
  "diagram": "A taxonomy tree (Mermaid) of the six unknown-categories, each with its defining test (how many sources / what kind), an example residual from this project, and its resolution path (which experiment or transcription would close it).",
  "exercise": ""
 },
 {
  "code": "PhD",
  "dir": "RE-PhD-ground-truth",
  "filename": "12_honest-endpoints.md",
  "num": 12,
  "title": "Honest Endpoints and the Limits of the Safe Channel",
  "objective": "After this chapter you can declare a research result complete at an HONEST endpoint — stating precisely what is known, deferred, and out of reach — and you can articulate exactly which claims the available (read-only) channel can and cannot prove, so the boundary of the work is itself a documented finding.",
  "concept": "The terminal skill of the series is knowing when to stop and how to stop honestly. An honest endpoint is not 'we figured everything out'; it is a precise statement of the three frontiers — known (evidenced, multi-source), deferred (understood but not bit-reproduced or not yet bench-confirmed), out of reach (needs a capability you don't have or aren't authorized for). The read-only channel is a worked example of a capability boundary: it validates OBSERVATIONAL claims (register values, recorded compensations, gating behavior, which MCU) but structurally CANNOT prove the RE-IMPLEMENTATION runs correctly — that needs flashing a mainline build, a separate approval-gated tier. The caveat that bites: the live printer runs Creality's firmware, so the bench validates the REFERENCE behavior the port targets, not the port itself. Naming that boundary — what the safe channel can and can't prove — is part of being honest about the work. A confident wrong answer is worse than a precise honest one; the volume (and series) closes here: the method is the product, and its highest form is a defensible map of its own edges.",
  "real_artifacts": [
   "course/12_bench_validation.md:117-139 ('your port is not what the printer runs'; why read-only is enough and where it stops)",
   "course/13_deep_transcription_limits.md:207-213 (the closing thesis: the method is the product)",
   "deliverables/bench_validation_plan.md:104-181 (Tier 0 read-only oracle vs Tier 1 flash bring-up vs Tier 2 differential acceptance)",
   "deliverables/prtouch_v3.md:410-445 (the consolidated Unknowns frontier statement)",
   "CLAUDE.md ('When to stop and ask' — read-only authorized; gcode/flash need per-step approval — the codified channel boundary)"
  ],
  "landmarks": [
   "The three frontiers stated explicitly for the whole subsystem, not hand-waved",
   "The read-only channel's proven claims: CS1237 config bytes (the single most valuable bench finding), z_compensation, gating behavior, MCU mapping, probe sigma",
   "The read-only channel's hard boundary: it validates reference behavior, NOT port correctness — that needs a flash (Tier 1/2)",
   "'Your port is not what the printer runs' — the caveat that the bench validates the target, not the re-implementation",
   "The closing thesis: a precise unknown is a contribution; the method is the product"
  ],
  "diagram": "A three-frontier map (Mermaid): KNOWN (multi-source confirmed: CS1237 bytes, z_compensation=bst_zoft, regional grid-snap, MCU mapping) | DEFERRED (get_bst_time numeric; fall_comp/apax/outlier/g28 pending flash) | OUT OF REACH (port-correctness needs a flash; absolute MCU addresses; high_low's true role), with the read-only-channel boundary drawn between what it can and cannot prove.",
  "exercise": ""
 }
];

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
