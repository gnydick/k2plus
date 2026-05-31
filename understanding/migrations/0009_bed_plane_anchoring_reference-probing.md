---
id: 0009
topic: bed_plane_anchoring
title: Print-leveling anchoring = sparse reference-plane probing (v3 evolution of v1 probe_ready/rdy_pos)
date: 2026-05-31
branch: re/print-anchoring
supersedes: none
status: superseded
confidence: phase structure + geometry = FACT (oracle, reproducible); mechanism/purpose = FACT-by-ancestry (readable v1 probe_ready/get_best_rdy_z) + v3 strings; exact v3 edge-coordinate driver = partially located (HYPOTHESIS for the back strip's identity)
evidence:
  - scratch/_logs/highlow_runF_false_print.txt — full ordered print-leveling probe sequence (22 probes), with per-point Z mapping the bed tilt
  - rootfs/usr/share/klipper/klippy/extras/prtouch.py:314-323 (get_best_rdy_z = bilinear-Z from 4 corner refs) + :493-510 (probe_ready: clear mesh, probe 4 corners ×3 into rdy_pos)
  - .so strtab/strings — prec_get_zeor_z, get_mesh, set_mesh, bed_mesh_probe_finalize, PRTOUCH_PLATFORM_DET, platform_board_state_get
  - migration 0008 — the ring-0 center start (175,175) of the standalone order is the same center datum seen here
affected_docs:
  - deliverables/prtouch_v3.md §10.6 (the "bed-plane anchoring HYPOTHESIS, not transcribed" note → characterized)
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5j
affected_course:
  - course/RE-Masters-verify-scale-reimplement/10_orchestrator-order.qmd — companion note: print-context anchoring phases + a static-order-vs-runtime-order caution (prec_get_zeor_z early vs last)
course_grep: 'bed-plane anchoring|HYPOTHESIS = bed-plane anchoring|front-left corner.*sweep'
---

## CLAIM (new HEAD this migration installs)
The K2 Plus **print-context** bed leveling does **sparse reference-plane "anchoring"** around the
dense model-footprint patch. From the oracle (Run F, regional print, in order):
1. **Back strip** — 3 pts at the back edge (≈140-146, **355**), +0.075 X offset, Z rising L→R.
   Likely a back reference / platform-adjacent check — **HYPOTHESIS** (could be `PRTOUCH_PLATFORM_DET`
   or a back datum; not isolated).
2. **Center Z-datum** — (175,175) **×6**, Z drifting ~0→-0.019: an early center Z reference (6-probe
   retry pattern). **Likely `prec_get_zeor_z`** (its retry-loop median/convergence shape matches) but
   graded **HYPOTHESIS** — a `prec_get_zeor_z` call also appears *last* in the static orchestration
   (RE-Masters Ch.10 table, L29798), so this early one may instead be the G28-Z-home invocation.
   Same point as migration 0008's ring-0 start.
3. **Regional patch** — the model footprint (217.5/260 × 132.5/175) + 2 jittered reprobes =
   `get_regional_cal_data` (already RE'd).
4. **Front-left L sweep** — front edge (Y=5: X 132.5→5) + left edge (X=5: Y 5→132.5), Z mapping the
   global tilt (front-left low ≈ -0.15, rising to +0.10 at back-left). The reference-plane probes.

**Mechanism (FACT-by-ancestry):** this is the v3 evolution of v1's readable `probe_ready` —
v1 *clears the mesh* (`set_mesh(None)`), probes the **4 bed corners ×3** into `rdy_pos`, and
`get_best_rdy_z` **bilinearly interpolates a base Z-plane** from those corner refs onto which the
mesh sits. v3 keeps the pattern (`set_mesh`/`get_mesh`/`bed_mesh_probe_finalize` in the `.so`) but
samples **center + edges/corners** as the reference set and places the **regional** patch on the
fitted plane. **Purpose:** establish the global bed plane/tilt from sparse references, then refine
locally with the dense footprint patch — so a small regional mesh is tilted onto the true bed
plane instead of floating.

## UP — install this understanding
- Deliverable §10.6: replace the "bed-plane anchoring (HYPOTHESIS, not transcribed)" note with
  this characterization (phases + v1 ancestry + purpose), keeping the open bits flagged.
- findings: add §5j (the Run F phase breakdown + v1 ancestor mapping).
- Course RE-Masters/10 (orchestrator-order): companion note — the print-context anchoring phases,
  plus a static-order-vs-runtime caution (`prec_get_zeor_z` static-last vs observed-early).

## DOWN — revert to the prior understanding
Restore the "bed-plane anchoring HYPOTHESIS, not transcribed" wording in §10.6, remove §5j and the
course note, set this migration `status: reverted`, regenerate STATE.md. (No prior migration for
this topic — `supersedes: none` — so DOWN returns the topic to "unmodeled / HYPOTHESIS in §10.6".)

## WHY (trigger + evidence)
User: "chase the anchoring sweeps." The print log has no gcode-command echoes, so I pinned the
structure from the ORACLE (the ordered probe sequence + per-point Z = the bed tilt) and mapped it
to KNOWN routines (center×6 = `prec_get_zeor_z`; patch = `get_regional_cal_data`) and to the
**readable v1 ancestor** `probe_ready`/`get_best_rdy_z` (corner-reference → bilinear base plane).
Two-source where possible (oracle + v1 source; v3 strings corroborate). **Not guessed:** the back
strip's exact identity is graded HYPOTHESIS, and the precise v3 edge-coordinate generator is not
transcribed.

## RESIDUALS after 0009
- **Center×6 identity** — likely `prec_get_zeor_z` (retry-loop shape) but possibly the early G28-Z
  home; a `prec_get_zeor_z` call also appears last in the static orchestration (L29798). HYPOTHESIS.
- **Back strip identity** (back datum vs `PRTOUCH_PLATFORM_DET` vs nozzle-station Z-check) — HYPOTHESIS.
- **Exact v3 code driver** for the edge-L + reference-set coordinates (which routine/loop emits
  them, and the v3 plane-fit math vs v1's bilinear `get_best_rdy_z`) — located to the
  cmd_BED_MESH_CALIBRATE orchestration + prec_get_zeor_z, not transcribed line-by-line.
- A clean isolation would be a standalone (non-print) capture of the anchoring vs a print one, or
  reading the v3 plane-fit decomp — neither on a critical path.
