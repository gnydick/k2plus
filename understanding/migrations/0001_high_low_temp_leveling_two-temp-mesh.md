---
id: 0001
topic: high_low_temp_leveling
title: Two-temperature double-mesh model (port assumption)
date: 2026-05-27
branch: none
supersedes: none
status: superseded
confidence: REFUTED
evidence:
  - (none — single-source inference from the feature NAME + plausibility; no decomp backing)
affected_docs:
  - mainline_klipper/klippy/extras/high_low_temp_leveling.py (original two-temp implementation)
affected_course:
  - course/RE-101-foundations/01_why-re-and-the-evidence-rule.qmd — Receipt 5 (the refuted model)
course_grep: 'mesh.cold.*mesh.hot|two-temperature double-mesh|fold the delta'
---

## CLAIM (HEAD after UP)
`high_low_temp_leveling` runs `BED_MESH_CALIBRATE` at two bed temperatures (cold + hot),
captures both height matrices, and folds the delta into a temperature-compensated mesh.
Confidence: HYPOTHESIS at authoring (it was never more than a name-driven guess) → REFUTED.

## UP — install this understanding
- Implemented `high_low_temp_leveling.py` as a two-temp double-mesh module.
- Docs/port asserted the "mesh cold + mesh hot + fold delta" behavior.

## DOWN — revert to the prior understanding
Root migration; no prior belief. "Revert" = delete the two-temp module and record that the
feature is unmodeled.

## WHY (trigger + evidence)
The feature name "high/low temp leveling" suggested a two-temperature regime. This was a
**single-source** inference (the name) with **no decompiler backing** — exactly the kind of
tidy story CLAUDE.md §anti-fabrication warns against. Superseded by 0002 once the binary was
read. Retained as the headline teaching receipt in RE-101/01: "a finished-looking model
killed by the binary in 30 seconds."
