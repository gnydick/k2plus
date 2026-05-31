---
id: 0015
topic: bed_mesh_fall_comp
title: Course propagation of the rot90 fix completed — on-disk course_grep sweep caught the drift 0012 missed
date: 2026-05-31
branch: re/course-fall-comp-sync
supersedes: 0012
status: applied
confidence: FACT (consistency action; the 0012 fix belief is unchanged — CCW-forward k=1 / CW-back k=-1, port bug fixed)
evidence:
  - on-disk detector: `rg 'validated-pending-bench' course/` (migration 0012's course_grep) — the reproducible, context-free sweep
  - the stale chapters it surfaced: RE-Masters/08 §4 + mermaid + exercise; RE-401/12 §6 + diagram node; 3 port-divergence table rows (RE-401/12, RE-Masters/09, RE-101/13)
affected_docs: []
affected_course:
  - course/RE-Masters-verify-scale-reimplement/08_encoding-the-algorithm.qmd — §4 resolution box; mermaid forward/back nodes corrected (_rot270 fwd / _rot90 back); exercise-3 update note
  - course/RE-401-reading-at-scale/12_spec-vs-port-divergence.qmd — §6 resolution box; mermaid divergence node corrected; table row
  - course/RE-Masters-verify-scale-reimplement/09_documenting-divergence.qmd — table row (the worked example was already added in 0012)
  - course/RE-101-foundations/13_synthesis-the-first-contact-map.qmd — table row
course_grep: 'validated-pending-bench'
---

## CLAIM (new HEAD this migration installs)
The 0012 fall_comp belief is unchanged (rotate-back direction = CCW-forward `k=1` / CW-back
`k=-1`; the port's mirrored handedness was a bug, fixed). What this migration adds: **the fix is
now propagated through the whole course**, not just the one chapter 0012's effort touched. The
on-disk `course_grep` sweep (`validated-pending-bench`) found the rot90 fix was **stale in two
chapters built on the fall_comp example** plus two extra table rows:
- **RE-Masters/08 (Encoding the Algorithm)** — fall_comp is its *model case*; it showed the
  as-written `_rot90`-fwd/`_rot270`-back code (the buggy handedness) as "faithful encoding with one
  honest soft spot." Added a §4 resolution box (the soft spot was a real bug, settled by the binary
  not the bench), corrected the mermaid forward/back nodes, and noted the exercise atom is now
  CONFIRMED statically.
- **RE-401/12 (Spec-vs-Port Divergence)** — §6 "the limit of static confidence" claimed the
  handedness *couldn't* be closed statically; added a box showing it was (the k-args), the residual
  was a bug, and "pending-bench" was an effort bound not a verdict; corrected the divergence node.
- **3 port-divergence table rows** (RE-401/12, RE-Masters/09, RE-101/13) → updated to the
  resolved/fixed wording.
The `_build/*` artifacts describe the pipeline *structure* only (not the stale flag) and need no
edit. Course is now consistent on fall_comp.

## UP — install this understanding
- The course edits above (resolution boxes, corrected mermaids, table rows). Flip 0012 → superseded.

## DOWN — revert to the prior understanding
`git revert` the UP commit (restores the stale course passages + the `validated-pending-bench`
framing), set 0015 `status: reverted`, 0012 `status: applied`, regenerate STATE.md. (Re-opens the
course drift; the port code fix from 0012 is independent and stays.)

## WHY (trigger + evidence)
User: "update the course books — do you do that from on-disk memory?" Yes: ran migration 0012's
on-disk `course_grep` (`validated-pending-bench`) across `course/`. It surfaced that 0012's fix had
reached only RE-Masters/09, leaving the two chapters that *teach with* the fall_comp example still
presenting the buggy rotation + the stale "pending-bench" flag as current. Propagated, re-verified
the sweep (every remaining hit now sits beside a dated mig-0012 resolution note). This is the
ledger's documentation-consistency mechanism working exactly as designed — the reproducible on-disk
detector caught drift that the in-effort (context-driven) pass had missed.

## RESIDUALS after 0015
- **bed_mesh_fall_comp: none.** Fix applied (0012), course fully consistent (0015), bench
  confirmatory only.
