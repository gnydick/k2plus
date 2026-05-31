---
id: 0003
topic: high_low_temp_leveling
title: Branch read — probe-traversal-ORDER toggle (claimed RESOLVED)
date: 2026-05-29
branch: none
supersedes: 0002
status: superseded
confidence: OVER-CLAIMED (branch read FACT; the "live order toggle" verdict was not bench-backed)
evidence:
  - evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c — both arms of if(iVar3==0)@L13090; FALSE=LAB_000e29a8 Y-major (range start_y..end_y, row%2); TRUE reads target_temp, Py_LT vs PyLong(0x50)=80, goto FALSE if ≥80, else X-major transpose
  - FUN_0001e2cc:161 — module-init constant 0x50 = 80
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 ("RESOLVED 2026-05-29")
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5d
affected_course:
  - course/RE-401-reading-at-scale/02_strings-as-table-of-contents.qmd §4.2 — "probe-traversal-ORDER toggle, picking the serpentine raster orientation"
  - course/RE-401-reading-at-scale/03_ordered-call-graph.qmd — "the fork is not two-temp; it is a probe-traversal-ORDER toggle (Y-major when false; X-major…)"
course_grep: 'probe-traversal-ORDER toggle|serpentine raster orientation|X-major.*when (false|False)'
---

## CLAIM (HEAD after UP)
`high_low_temp_leveling` is a **probe-traversal-ORDER toggle**: the branch picks the serpentine
raster orientation — Y-major when False; X-major when True and `bed target_temp < 80`, else
(≥80) the same Y-major code via `goto`. Claimed to **RESOLVE** 0002's undetermined role and to
**explain the bench** ("a serpentine and its transpose visit the same point set, so our
point/grid comparisons could never reveal the order change"). Confidence asserted as FACT.

## UP — install this understanding
- Deliverable §10 item 7 + findings §5d marked "RESOLVED 2026-05-29 — probe-order toggle".
- Course RE-401/02 §4.2 and RE-401/03 updated to teach the order-toggle reading.

## DOWN — revert to the prior understanding
Restore 0002: role UNDETERMINED. (This is the correct direction — 0004 does exactly this for
the *verdict* while keeping the branch read.)

## WHY (trigger + evidence)
A deep line-by-line read of both branch arms (a real advance — the arms genuinely construct two
serpentine orientations gated on `target_temp<80`). The error was in the *implication*: it
asserted the constructed order reaches the hardware and that this is why the bench saw nothing.
That reconciliation is self-contradicted by the bench notes (which DID capture order — see
0004) and unsupported by the dataflow. Superseded by 0004: branch read kept, verdict downgraded
from RESOLVED to HYPOTHESIS.
