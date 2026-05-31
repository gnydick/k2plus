---
id: 0010
topic: bed_plane_anchoring
title: Back strip reclassified — it's the nozzle-clean probe (prth_clr_probe_pos:150,355), NOT anchoring
date: 2026-05-31
branch: re/anchoring-backstrip
supersedes: 0009
status: superseded
confidence: back-strip identity = FACT (config key + observed coords + clean-station strings, triangulated); anchoring-proper (center datum + edge sweep) unchanged from 0009; center×6 identity still HYPOTHESIS
evidence:
  - rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:332 — `prth_clr_probe_pos:150,355`
  - scratch/_logs/highlow_runF_false_print.txt — the "back strip" probes at (140.075/143.075/146.075, 355) cluster on (150,355)
  - .so strings — `prth_clr_brush_pos`, `clr_brush_pos`, `BOX_NOZZLE_CLEAN`, `prth_clr_probe_pos` (the nozzle-clean station wiring)
  - deliverables/prtouch_v3.md §10.6 — cmd_NOZZLE_CLEAR (FUN_00065888) already RE'd (heat bracket, brush passes, integrated probe)
affected_docs:
  - deliverables/prtouch_v3.md §10.6 — back strip moved out of anchoring → nozzle-clean probe
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5k
affected_course:
  - course/RE-Masters-verify-scale-reimplement/10_orchestrator-order.qmd — companion note corrected (drop back strip from anchoring)
course_grep: 'back.?edge strip|back strip.*355|140-146,?355'
---

## CLAIM (new HEAD this migration installs)
**`bed_plane_anchoring` = the center Z-datum + the front-left L reference sweep**, establishing
the global bed plane onto which the regional patch is placed (the v3 evolution of v1
`probe_ready`/`get_best_rdy_z`). **The "back strip" is NOT part of it** — it is the
**nozzle-clean probe** at the configured clean station `prth_clr_probe_pos: 150,355`
(`printer.cfg:332`). The observed back-strip probes — (140.075 / 143.075 / 146.075, **355**),
a small 3-point scan clustering on (150,355) — are `cmd_NOZZLE_CLEAR`'s clean-then-probe Z-check,
corroborated by the `.so` strings `prth_clr_brush_pos` / `clr_brush_pos` / `BOX_NOZZLE_CLEAN`
and the already-RE'd `cmd_NOZZLE_CLEAR` (FUN_00065888, §10.6). It merely happens *first* in the
print-leveling sequence (clean the nozzle before probing).

So the print-leveling sequence is: **[nozzle clean @150,355] → center Z-datum (×6) → regional
patch → front-left L reference sweep**, of which only the middle/last are bed-plane anchoring.

## UP — install this understanding
- Deliverable §10.6: move the back strip out of the anchoring note → identify it as the
  nozzle-clean probe at `prth_clr_probe_pos:150,355` (cmd_NOZZLE_CLEAR).
- findings: add §5k (the config-key + coords + strings triangulation).
- Course RE-Masters/10: correct the companion note (drop the back strip from the anchoring list).
- Flip 0009 → superseded.

## DOWN — revert to the prior understanding
Restore 0009 (back strip listed as a HYPOTHESIS anchoring/back-datum phase): `git revert` the UP
commit (or re-add the back strip to the §10.6/§5j/course anchoring lists), set 0010
`status: reverted`, 0009 `status: applied`, regenerate STATE.md.

## WHY (trigger + evidence)
"Hunt everything down." Chasing the back-strip residual: a grep of the active `printer.cfg`
surfaced `prth_clr_probe_pos:150,355`, an exact match to the back-strip location (Y=355; X≈143
clustering on 150), and the `.so` carries `prth_clr_brush_pos`/`clr_brush_pos`/`BOX_NOZZLE_CLEAN`.
Triangulated (config key + observed coords + clean-station strings + the RE'd cmd_NOZZLE_CLEAR) ⇒
**FACT**: the back strip is the nozzle-clean probe, not a bed-plane reference. This also tightens
the anchoring definition. (Caught within one migration of mis-bucketing a clean-step as anchoring
— the ledger made the correction a one-file supersede.)

## RESIDUALS after 0010
- **Center×6 identity** — still HYPOTHESIS (likely `prec_get_zeor_z`; the early-vs-static-last
  timing leaves G28-Z-home open). Would need a standalone G28-Z capture or the print-start
  call-path decomp to isolate — approval-gated bench or deep decomp; not on a critical path.
- Anchoring proper (center datum + edge sweep + plane fit) is characterized; the exact v3
  plane-fit math vs v1's bilinear `get_best_rdy_z` is not transcribed (located, not on a path).
