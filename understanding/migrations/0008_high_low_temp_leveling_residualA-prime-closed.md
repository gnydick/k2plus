---
id: 0008
topic: high_low_temp_leveling
title: Sub-residual A′ closed — probe order is center-out concentric square rings (oracle-exact); high_low thread fully closed
date: 2026-05-31
branch: re/highlow-residual-A-prime
supersedes: 0007
status: superseded
confidence: algorithm = FACT (oracle-exact, reproducible from the probe log); decomp loop = LOCATED (FACT); literal Cython ring-index expression = deliberately NOT transcribed (goto-soup, zero behavioral marginal value over the oracle)
evidence:
  - scratch/_logs/highlow_runA_true.txt — full 81-point standalone probe sequence (+2 jittered reprobes), extracted in order
  - "Chebyshev-ring classification of the sequence: ring0=center(175,175); ring1=8 pts; ring2=16; ring3=24; ring4=32 (bed edge 5/345). Each ring walked clockwise (top→right→bottom→left), rings entered outward (+Y)."
  - evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c — probe section located: bmc.probe_helper access L6031, probe_points read L9268, list-builds L8394/8973/9341 (this annotation dir does not annotate range()/abs, so the literal ring math is not cleanly readable here)
  - migration 0007 — A resolved: the order is the wrapper's own run_probe visit sequence, not a list reorder
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 — A′ closed; high_low thread declared fully closed
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5i
affected_course:
  - course/RE-PhD-ground-truth/12_honest-endpoints.qmd §7b — A′ closed line (verdict unchanged)
course_grep: 'probe-traversal-ORDER toggle|serpentine raster orientation|X-major.*when (false|False)|two-temp(erature)? (path|branch|logic)'
---

## CLAIM (HEAD after UP)
**The probe-grid visit order (sub-residual A′) is now exactly specified from the oracle, and the
high_low thread is fully closed.** `cmd_BED_MESH_CALIBRATE` visits the grid points in **center-out
concentric square (Chebyshev) rings**:
- ring 0 = bed center (175,175) — this is also the "center Z-reference" the print-leveling note
  flagged;
- ring k (k=1..4) = the 8k points at Chebyshev distance k from center, each ring walked
  **clockwise** (top edge L→R → down right edge → bottom edge R→L → up left edge), rings entered
  outward; ring 4 reaches the bed edge (5 / 345).
This is **oracle-exact and reproducible** (the 81-point sequence in `highlow_runA_true.txt`).
The two trailing points (`4.75,5.25`, `5.25,5.25`) are `probe_abnormal_retry`'s jittered
reprobes of the (5,5) corner. The decomp loop is **located** (probe section of `FUN_000ddc1c`,
after the `bmc.probe_helper` access at L6031); the **literal Cython ring-index arithmetic is
NOT transcribed** — it is irreducible goto-soup in the available annotated decomp and carries
zero behavioral marginal value over the reproducible oracle (the §5d discipline: don't force a
decomp read the oracle already answers). That is the genuine floor.

**high_low thread status: FULLY CLOSED.** 0001→0008: two-temp(refuted) → undetermined →
order-toggle(over-claimed) → downgraded(unobserved) → probe-order==list-order → residual B
closed(unconditional, not gated) → residual A resolved(visit-order) → A′ specified(center-out
rings). Verdict: high_low's branch constructs a serpentine evaluated every calibrate but
runtime-inert; the real probe order is this center-out ring walk, independent of the flag.

## UP — install this understanding
- Deliverable §10 item 7: state the center-out ring algorithm; mark A′ closed + thread fully closed.
- findings: add §5i (oracle extraction + ring classification + decomp location).
- PhD Ch.12 §7b: one line — A′ closed (center-out rings, oracle-exact), thread complete.
- Flip 0007 → superseded.

## DOWN — revert to the prior understanding
Restore 0007 (A′ "open"): `git revert` the UP commit (or remove the §10/§5i/§7b additions), set
0008 `status: reverted`, 0007 `status: applied`, regenerate STATE.md. The 0004-0007 verdict is
unchanged; the revert only re-opens A′.

## WHY (trigger + evidence)
User: "hunt everything down to the very end." The §5d-safe path was to pin the order from the
ORACLE (extract the full 81-point sequence and Chebyshev-classify it → exact center-out
concentric-ring algorithm, reproducible) rather than force-read goto-soup. The decomp loop was
located but its annotation dir lacks range()/abs annotations, so the literal arithmetic isn't
cleanly readable — and since the oracle is ground truth, transcribing it would add no behavior,
only risk. Bonus: the ring-0 center start (175,175) explains the print-leveling "center
Z-reference" anchoring observation. **Not guessed:** I did not invent a literal index formula;
the algorithm is read directly off the device output.

## RESIDUALS after 0008
- **high_low: NONE.** Thread fully closed (behavioral floor reached).
- **Out-of-thread (separate, for the record):** (1) `bed_mesh_fall_comp` rotate-back direction +
  per-column index — **bench-gated**, validated-pending-bench (not a static unknown). (2)
  print-context "bed-plane anchoring" (the far-corner/back-strip sweeps beyond the 81-grid) —
  a separate untranscribed feature; the center-Z-ref part of it is now explained (ring-0 start).
  Neither is part of high_low.
- Cosmetic-only: the literal Cython ring-index expression in `FUN_000ddc1c` (would need a fresh
  fully-annotated decompile; pure corroboration, no behavioral value).
