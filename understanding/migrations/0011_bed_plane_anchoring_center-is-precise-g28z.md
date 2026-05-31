---
id: 0011
topic: bed_plane_anchoring
title: Center×6 resolved — it's the precise load-cell G28-Z home (prec_get_zeor_z / NEXT_HOMEZ_NACCU); anchoring behaviorally closed
date: 2026-05-31
branch: re/anchoring-center-id
supersedes: 0010
status: superseded
confidence: center×6 identity = FACT (G28 homing strings + the documented prec_get_zeor_z routine + the observed 6-probe accumulate/retry pattern, triangulated); only the cosmetic plane-fit transcription remains
evidence:
  - .so strtab — `prec_get_zeor_z`, `NEXT_HOMEZ_NACCU`/`NEXT_HOMEZ_UNACCU`, `_handle_homing_move_begin`/`_handle_homing_move_end`, `G28 Z`, `G28_RE_CHECK`, `G28_RETRY_TIMEOUT`, `ACCURACY G28 retry out of:{} times still error!!`, `PR_ERR_CODE_G28_ACCU_FAILE`
  - strtab homing-handler string `_handle_homing_move_end try reprobe:{} prozs:{} avg:{:.3f} g28_retry_zthr:{:.3f} bst_cnt:{}` — the retry+average+threshold loop
  - deliverables/prtouch_v3.md — prec_get_zeor_z documented as the precise G28-Z (ported load_cell_g28_precise): outlier filter + median/mean central value + convergence
  - scratch/_logs/highlow_runF_false_print.txt — center (175,175) ×6, Z 0.0025→-0.019 (the accumulate/retry samples)
affected_docs:
  - deliverables/prtouch_v3.md §10.6 — center×6 resolved
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5l
affected_course:
  - course/RE-Masters-verify-scale-reimplement/10_orchestrator-order.qmd — center-datum note updated (it's the precise G28-Z home)
course_grep: 'center.?6 identity|center×6 identity|prec_get_zeor_z.*HYPOTHESIS|G28-Z home, HYPOTHESIS'
---

## CLAIM (new HEAD this migration installs)
The early **center (175,175) ×6** is the **precise load-cell G28-Z home** — `prec_get_zeor_z` with
the `NEXT_HOMEZ_NACCU` multi-sample accumulate and the G28 accuracy-retry loop (`_handle_homing_move_end`:
`reprobe` + `avg` + `g28_retry_zthr` + `bst_cnt`; `G28_RE_CHECK`; `ACCURACY G28 retry out of:{} times`).
The 6 center probes (Z 0.0025→-0.019) are its accumulate/retry samples converging the Z=0 datum. The
earlier "`prec_get_zeor_z` vs G28-Z home" framing was a **false dichotomy** — `prec_get_zeor_z` *is*
the precise G28-Z home (the printer's load-cell Z-homing routine). This center datum **doubles as
the anchoring center reference**.

So the print-leveling sequence is fully named: **[nozzle clean @150,355 (`cmd_NOZZLE_CLEAR`)] →
precise G28-Z home / center datum ×6 (`prec_get_zeor_z`/`NACCU`) → regional patch
(`get_regional_cal_data`) → front-left L edge-reference sweep**. The **anchoring** feature = using
the center datum + the front-left L edge references to fit the bed plane the regional patch sits
on (v3 evolution of v1 `probe_ready`/`get_best_rdy_z`). **`bed_plane_anchoring` is now behaviorally
closed**; the only thing left is cosmetic (the exact v3 plane-fit math, located in the orchestrator,
not transcribed — same "no behavioral value over the oracle" floor as high_low's literal ring math).

## UP — install this understanding
- Deliverable §10.6: replace the center×6 HYPOTHESIS with "precise G28-Z home (`prec_get_zeor_z`/
  `NEXT_HOMEZ_NACCU`), doubling as the anchoring center datum."
- findings: add §5l (the G28-homing-string triangulation + false-dichotomy correction).
- Course RE-Masters/10: note the center datum is the precise G28-Z home.
- Flip 0010 → superseded.

## DOWN — revert to the prior understanding
Restore 0010 (center×6 = HYPOTHESIS): `git revert` the UP commit (or re-add the HYPOTHESIS wording),
set 0011 `status: reverted`, 0010 `status: applied`, regenerate STATE.md.

## WHY (trigger + evidence)
"Hunt everything down to the very end." Chasing the last anchoring residual: the strtab carries the
whole G28-Z homing subsystem (`prec_get_zeor_z` + `NEXT_HOMEZ_NACCU` + `_handle_homing_move_end`
retry/avg + `G28_RE_CHECK` + the "ACCURACY G28 retry" error), and `prec_get_zeor_z` is the documented
precise G28-Z routine — so the 6-probe center accumulate is that home, and the prior "vs G28-Z home"
split collapses (it's the same thing). Triangulated (homing strings + documented routine + observed
6-sample pattern) ⇒ FACT.

## RESIDUALS after 0011
- **bed_plane_anchoring: none behavioral.** Topic closed.
- **Cosmetic only:** the exact v3 plane-fit math (the get_best_rdy_z analog) + the edge-coordinate
  generator in the orchestrator — located, not transcribed; no behavioral value over the oracle.
- Out-of-thread, project-level: `bed_mesh_fall_comp` rotate-back direction is the only remaining
  open item, and it is **bench-gated** (validated-pending-bench), not statically closable.
