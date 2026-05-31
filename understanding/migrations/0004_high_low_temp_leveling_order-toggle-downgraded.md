---
id: 0004
topic: high_low_temp_leveling
title: Verdict downgraded → UNOBSERVED/HYPOTHESIS (branch read stands)
date: 2026-05-31
branch: re/highlow-order-reconcile
supersedes: 0003
status: superseded
confidence: branch-construction = FACT; runtime effect = HYPOTHESIS (UNOBSERVED)
evidence:
  - evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c — full 32,592 lines; grep sort|reverse|spiral|hypot|sqrt|distance|argmin|nearest|PyList_Sort → ZERO matches; self.probe_points read at L9267 (before the branch at L13010)
  - scratch/_logs/highlow_run{A_true,B_false}.txt + {C_false,D_true}_hot.txt — probe ORDER identical (concentric spiral) True-vs-False at cold AND hot (findings §5b/§5c, L380/L400-402)
  - scratch/_logs/klippy_tail_E.txt — flag True: 87-point concentric SPIRAL (90,132.5↑col → top row → right col↓ → bottom row → far-left col↑), not a corner-start serpentine
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5b/§5c — the bench order observations that §5d contradicted
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 — headline "BRANCH READ … then VERDICT DOWNGRADED" + downgrade paragraph
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5d (superseded banner) + new §5e (the downgrade)
  - mainline_klipper/klippy/extras/high_low_temp_leveling.py — header UPDATE 2026-05-29 → DOWNGRADED 2026-05-31 block
affected_course:
  - course/RE-401-reading-at-scale/02_strings-as-table-of-contents.qmd §4.2 — LOAD-BEARING: stated order-toggle as resolved → updated to "constructs a serpentine; runtime effect unobserved (HYPOTHESIS)"
  - course/RE-401-reading-at-scale/03_ordered-call-graph.qmd — LOAD-BEARING: same treatment
  - course/RE-101-foundations/01_why-re-and-the-evidence-rule.qmd — RECEIPT: forward-pointer added (arc continued past the refutation)
  - course/CURRICULUM.qmd — NARRATIVE one-liner: arc extended to "…→order-read→downgrade-to-unobserved"
  - course/RE-PhD-ground-truth/12_honest-endpoints.qmd — NARRATIVE: this downgrade is the canonical "even a clean static resolution can be over-claimed" beat
course_grep: 'probe-traversal-ORDER toggle|serpentine raster orientation|X-major.*when (false|False)|two-temp(erature)? (path|branch|logic)'
---

## CLAIM (HEAD after UP)
The decompiled branch at `if (iVar3==0)` (L13090) **constructs** a serpentine raster (Y-major
when False; X-major when True and `target_temp<80`, else Y-major via `goto`) — that read
(0003) is **FACT**. But the flag's **runtime effect is UNOBSERVED**: the bench captured probe
*order* and it is an identical concentric **spiral** True-vs-False at cold AND hot — never a
serpentine; and the function contains **no reorder** that could turn the branch's boustrophedon
into the observed spiral, with `self.probe_points` read *before* the branch. So the serpentine
the branch builds is not the order actually probed; point set, z-values, and physical order are
all flag-invariant in every capture. **Role = HYPOTHESIS / UNOBSERVED**, not RESOLVED.

## UP — install this understanding (applied in commit 930a3f6, course in the follow-up commit)
- Deliverable §10 item 7: headline → "BRANCH READ … then VERDICT DOWNGRADED 2026-05-31"; added
  the two-fact downgrade paragraph (bench-order + no-reorder).
- findings: §5d gets a "SUPERSEDED HEADLINE" banner; new §5e records the downgrade in full.
- `high_low_temp_leveling.py`: header gains the "DOWNGRADED 2026-05-31" block.
- Course (consistency step, this migration): run `course_grep` over `course/`; update the two
  LOAD-BEARING chapters (RE-401/02 §4.2, RE-401/03) to the CLAIM; add dated forward-pointers to
  the RECEIPT/NARRATIVE chapters (RE-101/01, CURRICULUM, RE-PhD/12).

## DOWN — revert to the prior understanding
Restore 0003 (the "RESOLVED probe-order toggle" verdict): `git revert` the UP commit(s)
(930a3f6 + the course commit), set this migration `status: reverted`, set 0003 `status: applied`,
and re-run 0003's `course_grep` to re-sync the course to the order-toggle wording. (Not advisable
— 0003 is over-claimed — but this is the defined prior state.)

## WHY (trigger + evidence)
The user pointed out we had **already** captured probe order across two+ runs and it was "the
same" — which §5d had waved off as unobservable. Re-pulling the logs confirmed: order was
captured (an identical concentric spiral) True/False at cold and hot, so §5d's central premise
("we could never see order") is false, and its cold-bed prediction (X-major vs Y-major) is
falsified. A static grep then showed `FUN_000ddc1c` has **no** sort/reorder primitive, ruling
out "the spiral is a re-sorted serpentine," and `probe_points` is read before the branch — so
the branch's serpentine is not the probed order. Two independent sources (bench order +
static dataflow) ⇒ the runtime effect is genuinely UNOBSERVED. The branch read survives as the
FACT; only the verdict is downgraded. Open residuals (static, not bench): the spiral
generator's identity, and whether the L13010 block is reached at all.
