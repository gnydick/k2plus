---
id: 0012
topic: bed_mesh_fall_comp
title: fall_comp_diagonal rotate-back direction RESOLVED statically (CCW-forward k=1 / CW-back k=-1) — caught + fixed a reversed-vector port bug
date: 2026-05-31
branch: re/fall-comp-rot90
supersedes: none
status: superseded
confidence: rotation directions = FACT (decomp k-args at both rot90 sites + DAT_0015d11c=-1 + a 2x2 hand-verification); the prior "validated-pending-bench" on direction is now static-confirmed; bench is confirmatory only
evidence:
  - evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_000516f0@000516f0.c:248,257 — forward: GetAttrStr(np,"rot90") then PyTuple_New(1) = 1-arg call ⇒ np.rot90(z) default k=1 (CCW)
  - same file L1030,1050-1051 — back: GetAttrStr(np,"rot90"), PyDict_SetItem(kwargs, DAT_0015e318="k", DAT_0015d11c) ⇒ np.rot90(result, k=DAT_0015d11c)
  - DAT_0015d11c = PyLong(-1) (workflow_findings §5d + deliverable; same -1 step constant) ⇒ back rotation k=-1 (CW)
  - mainline_klipper/klippy/extras/bed_mesh_fall_comp.py — `_rot90` is CW, `_rot270` is CCW (== np.rot90 default); verified by formula
  - 2x2 hand-check: Creality (CCW/CW-back) adds fit[i] to row i; the old port (CW/CCW-back) added fit[N-1-i] — comp vector reversed
affected_docs:
  - mainline_klipper/klippy/extras/bed_mesh_fall_comp.py — `_apply_diagonal` fixed (forward _rot270 / back _rot90)
  - deliverables/prtouch_v3.md §10.9 (port-divergence) — rotate-back direction resolved + bug fixed
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5m + the port-divergence table row
affected_course:
  - course/RE-Masters-verify-scale-reimplement/09_documenting-divergence.qmd — note the divergence is now resolved + the reversed-vector bug caught statically
course_grep: 'validated-pending-bench|rotate-back direction.*bench|rot90-back'
---

## CLAIM (new HEAD this migration installs)
Creality's `bed_mesh_fall_comp_diagonal` (`FUN_000516f0`) rotates **forward with `np.rot90(z)` =
k=1 / CCW** (L248 `GetAttrStr rot90`, L257 `PyTuple_New(1)` = positional-only 1-arg call) and
rotates **back with `np.rot90(result, k=-1)` = CW** (L1030 `rot90`, L1050-1051
`PyDict_SetItem("k", DAT_0015d11c)`, `DAT_0015d11c = PyLong(-1)`), with a per-column constant add
in between. **This was the open "rotate-back direction validated-pending-bench" residual — now
static-confirmed (FACT), no bench needed for the direction.**

**It also caught a port bug.** `mainline_klipper/.../bed_mesh_fall_comp.py` had `_apply_diagonal`
rotating the **wrong handedness**: forward `_rot90` (CW) + back `_rot270` (CCW) — the mirror of
Creality. On a 2x2 that reverses the comp vector (Creality adds `fit[i]` to row `i`; the old port
added `fit[N-1-i]`). Since the port's `_rot270` == `np.rot90` default (CCW) and `_rot90` ==
`np.rot90(k=-1)` (CW), the fix is to **swap them**: `_apply_diagonal` now does `rotated =
_rot270(probed)` (CCW forward) and `return _rot90(rotated)` (CW back) — bit-matching Creality
(re-verified on the 2x2). The per-column add was already correct; with the corrected rotation it
reproduces Creality exactly, so the **"per-column index" half of the old residual is subsumed**.

## UP — install this understanding
- Fix `bed_mesh_fall_comp.py` `_apply_diagonal` (swap to `_rot270` forward / `_rot90` back) + comment.
- Deliverable §10.9: mark rotate-back direction RESOLVED (CCW/CW-back) + record the bug fix.
- findings: add §5m + update the port-divergence table row (FIXED → direction static-confirmed).
- Course RE-Masters/09: note the divergence resolved + the reversed-vector bug caught statically.

## DOWN — revert to the prior understanding
`git revert` the UP commit: restores `_apply_diagonal` to forward `_rot90` / back `_rot270` (the
reversed-vector version) and the "validated-pending-bench" wording. Set 0012 `status: reverted`.
(Not advisable — that reintroduces the bug — but it's the defined prior state.)

## WHY (trigger + evidence)
User chose option (a): a static pass at `FUN_000516f0` to pin the `rot90` k-direction. Both call
sites read cleanly — forward is a 1-arg `rot90` (k=1 default, CCW); back passes `k=DAT_0015d11c`
and `DAT_0015d11c` is the already-identified `PyLong(-1)` ⇒ CW. A 2x2 hand-check then showed the
port's opposite handedness reverses the comp vector, so the static read both **resolved the
residual and caught a real correctness bug** — exactly the "validated-pending-bench" risk, closed
without bench. Triangulated: decomp k-args + the -1 constant (two prior sources) + the arithmetic check.

## RESIDUALS after 0012
- **bed_mesh_fall_comp: none static.** Direction resolved, bug fixed, per-column add confirmed.
  A bench print log would *confirm* the fix end-to-end (Tier-0, `bench_validation_plan.md`), but it
  is no longer needed for static correctness.
- `_apply_axis` (per-column `z[:,j]+=fit[j]`) had no rotation and was already correct (unchanged).
