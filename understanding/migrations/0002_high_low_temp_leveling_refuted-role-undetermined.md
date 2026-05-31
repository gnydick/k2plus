---
id: 0002
topic: high_low_temp_leveling
title: Two-temp REFUTED; role undetermined; not the regional gate
date: 2026-05-28
branch: none
supersedes: 0001
status: superseded
confidence: FACT (the refutation) / UNDETERMINED (the positive role)
evidence:
  - evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c — single consumer, read once at L13010; no M190/M140/SET_HEATER/heater.set_temp; no 2nd mesh pass
  - scratch/_logs/highlow_run{A_true,B_false}.txt — cold A/B: identical 81-pt grid, identical order, comp within noise
  - scratch/_logs/highlow_run{C_false,D_true}_hot.txt — hot A/B (≤110 °C): identical grid + order; only a uniform thermal shift
  - scratch/_logs/highlow_runF_false_print.txt — print with flag False STILL regional-restricted identically → NOT the regional gate
affected_docs:
  - mainline_klipper/klippy/extras/high_low_temp_leveling.py — rewritten to a documented no-op shim
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5a/§5c
affected_course:
  - course/RE-101-foundations/01_why-re-and-the-evidence-rule.qmd — refutation receipt (verbatim quote)
  - course/RE-PhD-ground-truth/* — refute→bound→oracle arc (isolating-one-variable, bounding-after-refutation, correlation-is-not-a-gate, honest-endpoints)
  - course/CURRICULUM.qmd — "refute→infer→refute→undetermined arc" one-liner
course_grep: 'single-pass probe-region/leveling MODE|enable gate for the region-aware|role left UNDETERMINED'
---

## CLAIM (HEAD after UP)
`high_low_temp_leveling` is **NOT** a two-temperature double-mesh: the decompiled
`cmd_BED_MESH_CALIBRATE` does no bed-temp-setting and no second mesh; it only *reads*
`heater_bed.target_temp` for the fall_comp gate. Bench A/B (cold and hot) and a print with the
flag False show **no observable effect** on the mesh, and the flag is **NOT** the regional gate
(`regional_prtouch_switch` drives regional meshing). Its positive role is **UNDETERMINED**.
Confidence: the refutation + "not the regional gate" are FACT (bench-disproven); the role is UNDETERMINED.

## UP — install this understanding
- Refuted 0001; rewrote `high_low_temp_leveling.py` from the two-temp routine to a no-op shim.
- Built the real region-aware feature as `regional_bed_mesh.py` gated on `regional_prtouch_switch`.
- Recorded the bench A/B/C/D + print-F matrix in findings §5a/§5c.

## DOWN — revert to the prior understanding
Restore 0001: reinstate the two-temp double-mesh module and the "mesh cold + mesh hot" claim.
(Not advisable — 0001 is REFUTED — but this is the defined prior state.)

## WHY (trigger + evidence)
Reading the binary refuted the name-driven 0001 model immediately (no heater calls, no 2nd
mesh). Read-only bench A/Bs then bounded the positive role: toggling the flag changed nothing
observable, and a False-flag print still restricted regionally → the flag is not the regional
gate either. Honest endpoint at this stage: role UNDETERMINED. Superseded by 0003, which read
both branch arms and proposed a positive role (later downgraded by 0004).
