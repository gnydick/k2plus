---
id: 0014
topic: bed_plane_anchoring
title: Cosmetic plane-fit transcription formally CLOSED-accepted (no port stake; behavior = v1 get_best_rdy_z analog)
date: 2026-05-31
branch: re/cosmetic-closure
supersedes: 0011
status: applied
confidence: FACT (the decision); behavior characterized via the readable v1 ancestor (0009/0011)
evidence:
  - migrations 0009/0011 — anchoring sequence fully named (nozzle clean / precise G28-Z home / regional patch / front-left L edge sweep); mechanism = v3 evolution of v1 probe_ready/get_best_rdy_z (bilinear base plane from sparse refs)
  - rootfs/usr/share/klipper/klippy/extras/prtouch.py:314 — get_best_rdy_z (the readable bilinear plane-fit) is the v1 analog of the v3 plane fit
  - mainline_klipper/klippy/extras/regional_bed_mesh.py — the port re-dispatches mainline's tested BED_MESH_CALIBRATE (no custom plane-fit), so nothing in the port depends on the exact v3 plane-fit numerics
affected_docs:
  - deliverables/prtouch_v3.md §10.6 — cosmetic plane-fit marked CLOSED-accepted
affected_course: []
course_grep: 'exact v3 plane-fit math .* not transcribed|only the cosmetic plane-fit'
---

## CLAIM (new HEAD this migration installs)
Bed-plane anchoring is **behaviorally closed** (0009-0011: named sequence + the v1
`probe_ready`/`get_best_rdy_z` bilinear-plane mechanism). The only remaining item — the **exact v3
plane-fit math** (the `get_best_rdy_z` analog) inside the orchestrator — is now **formally
CLOSED-accepted, not transcribed**, on a decided basis:
- the algorithm is already characterized via the **readable v1 ancestor** (`get_best_rdy_z`,
  prtouch.py:314 — bilinear Z-plane from sparse references), so the v3 numerics add no
  behavioral understanding;
- **no port-correctness stake**: the port (`regional_bed_mesh.py`) re-dispatches mainline's tested
  `BED_MESH_CALIBRATE` and implements no custom plane fit, so (unlike fall_comp, 0012) there is no
  port that could be wrong;
- transcribing the inline v3 numerics from the orchestrator decomp has no behavioral or correctness
  payoff — declined per §5d.
**bed_plane_anchoring has zero open items, cosmetic included.**

## UP — install this understanding
- Deliverable §10.6: change the "only cosmetic plane-fit remains" wording to "CLOSED-accepted (no
  port stake; behavior = v1 get_best_rdy_z analog)". Flip 0011 → superseded.

## DOWN — revert to the prior understanding
Restore 0011 (cosmetic plane-fit phrased as an un-pursued floor). `git revert` the UP commit; set
0014 `status: reverted`, 0011 `status: applied`; regenerate STATE.md. (No behavioral change.)

## WHY (trigger + evidence)
User: "take care of anything cosmetic." Same reasoning as 0013: behavior known (here via the
readable v1 ancestor), no port-correctness stake (port reuses mainline calibrate), so accept-and-
close with rationale rather than transcribe inline numerics for no payoff. The contrast with
fall_comp (0012, which DID have a stake and a bug) is the discriminator for "is this cosmetic safe
to leave."

## RESIDUALS after 0014
- **bed_plane_anchoring: NONE** (behavioral and cosmetic both closed).
