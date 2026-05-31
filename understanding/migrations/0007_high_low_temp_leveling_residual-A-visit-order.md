---
id: 0007
topic: high_low_temp_leveling
title: Residual A resolved — the center-out spiral is the wrapper's probe-grid VISIT order, not a list reorder
date: 2026-05-31
branch: re/highlow-residual-A
supersedes: 0006
status: superseded
confidence: location + mechanism-class = FACT (wiring strings + call-site map + readable probe.py + empirical order, all triangulated by elimination); the exact center-out index formula = OPEN sub-residual (not transcribed)
evidence:
  - rootfs/usr/share/klipper/klippy/extras/probe.py:128-155 — "probe at %.3f,%.3f is z=..." is emitted inside the per-point _probe/run_probe (NOT ProbePointsHelper), once per probe call, with the actual epos XY + axis_twist z_compensation (Creality-modified: Chinese comment 原始 Z 起点)
  - scratch/_logs/highlow_runA_true.txt — standalone order starts at bed center (175,175) and spirals OUTWARD = center-out spiral (re-verified; not the corner-start serpentine)
  - evidence/2026-05-31_ghidra_guard/slotrefs.txt — probe_points slot 0x0015e478 is READ 5x, WRITTEN 0x in the .so (no SetAttrStr); points slot 0x0015d85c only in the cdef-decl helper
  - raw `strings` on the .so — has run_probe, lookup_object, bed_mesh, bmc, probe_helper, get_mesh/set_mesh, bed_mesh_probe_finalize; has NO start_probe / _move_next / update_probe_points / ProbePointsHelper / spiral / sort (only PyList_Sort imported)
  - PyList_Sort call sites (grep over decomp) = cmd_AUTO_APAX (PA candidates), probe_outlier_check (outlier cells), get_bst_time=FUN_0010d360 (waveform trimmed-mean) — NONE is the probe grid
  - run_probe callers (grep over decomp) include FUN_0005e430 = probe_abnormal_retry, a nested local of cmd_BED_MESH_CALIBRATE (deliverable §5b); cal_bst_probe_z (slot 0x0015d234) is the per-point probe-Z nested local
  - rootfs/.../bed_mesh.py:380-422 — _generate_points is a Y-major serpentine; self.points only set there + restore (L657); no sort/center anywhere in bed_mesh.py or any klippy extra
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 — residual A marked RESOLVED (visit-order, sub-residual A' left open)
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5h
affected_course:
  - course/RE-PhD-ground-truth/12_honest-endpoints.qmd §7b — residual A resolved line (verdict unchanged → no load-bearing rewrites)
course_grep: 'probe-traversal-ORDER toggle|serpentine raster orientation|X-major.*when (false|False)|two-temp(erature)? (path|branch|logic)'
---

## CLAIM (HEAD after UP)
**Residual A is resolved — and "spiral reorder" was the wrong frame.** There is no list
reorder. The observed center-out spiral is the wrapper's **own probe-grid VISIT order**:
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) reads the grid points via `bmc.probe_helper`
(`probe_points`, decomp L6030 — the Y-major serpentine list `bed_mesh._generate_points`
built) and visits them in a **center-out sequence** (inline index arithmetic in its probe
loop), driving the per-point `run_probe` (probe.py `_probe` — the `"probe at"` emitter +
axis_twist comp) through its nested locals `cal_bst_probe_z` / `probe_abnormal_retry`
(`FUN_0005e430`). It does **not** use `ProbePointsHelper.start_probe`/`_move_next`, and it
does **not** reorder any list. Triangulated by elimination + wiring:
- empirical: standalone Run A starts at center (175,175) and spirals out;
- the `.so` never writes `probe_points`/`points` (no `SetAttrStr`), so nothing rewrites the list;
- the `.so` has `run_probe`/`bmc`/`probe_helper`/`bed_mesh` but **no** `start_probe`/
  `update_probe_points`/`ProbePointsHelper` — so the helper's iterator is bypassed and the
  wrapper drives probing itself (order = its loop, not the list);
- the only sort primitive (`PyList_Sort`) is used solely for apax PA candidates, outlier
  cells, and the get_bst_time trimmed-mean — never the grid;
- `bed_mesh._generate_points` is a serpentine and `probe.py`'s helper preserves order — so
  neither readable layer produces center-out.
This also closes the loop with high_low: the high_low serpentine construction is a *separate*
computation from this center-out probe loop, fully consistent with its order never mattering
(0004/0005/0006).

**Sub-residual A' (open, minor):** the exact center-out index arithmetic (the precise ring/
visit sequence) is inline in `FUN_000ddc1c` and not yet transcribed — a focused decomp read,
not on any critical path.

## UP — install this understanding
- Deliverable §10 item 7: mark residual A RESOLVED (visit-order framing); note sub-residual A'.
- findings: add §5h (the wiring + elimination chain + probe.py:_probe confirmation).
- PhD Ch.12 §7b: one line — residual A resolved (own visit-order, not a reorder).
- Commit `ghidra_scripts/SlotRefs.java` + slotrefs.txt as evidence. Flip 0006 → superseded.

## DOWN — revert to the prior understanding
Restore 0006 as head (residual A "open, narrowed"): `git revert` the UP commit (or remove the
§10 RESOLVED note, §5h, the §7b line), set 0007 `status: reverted`, 0006 `status: applied`,
regenerate STATE.md. The 0004/0005/0006 verdict is unchanged, so the revert only re-opens A.

## WHY (trigger + evidence)
User asked to chase residual A with the Ghidra approach. The probe_points ref-classifier
(SlotRefs.java) showed the `.so` never *writes* probe_points; raw `strings` showed the only
sort primitive (`PyList_Sort`) and no helper-iterator wiring; mapping every `PyList_Sort` site
proved none touches the grid; and probe.py revealed `"probe at"` is the per-point `_probe`
(line 150, before `ProbePointsHelper`), driven by `run_probe`, which the `.so` calls from a
`cmd_BED_MESH_CALIBRATE` nested local. Re-verifying the dependent variable (the §5d rule)
confirmed the order is center-out. Together these reframe A from "where is the reorder?" to
"there is none — it's a visit order," and locate it. **Not guessed:** the exact index formula
(A'), graded open rather than fabricated.

## RESIDUALS after 0007
- **A': open (minor)** — the precise center-out index arithmetic inside `FUN_000ddc1c`'s probe
  loop. Would need a focused decomp transcription; not on a critical path.
- The high_low verdict (0004-0006) stands unchanged: evaluated every calibrate, runtime-inert.
