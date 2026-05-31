---
id: 0005
topic: high_low_temp_leveling
title: Probe order == helper list order; the spiral is an in-.so reorder (residual A narrowed)
date: 2026-05-31
branch: re/highlow-residuals
supersedes: 0004
status: superseded
confidence: new structural facts = FACT (readable rootfs Python); high_low runtime role = HYPOTHESIS / UNOBSERVED (unchanged from 0004)
evidence:
  - rootfs/usr/share/klipper/klippy/extras/probe.py:439-456 — ProbePointsHelper._move_next probes self.probe_points[len(self.results)] sequentially → probe order == list order, no reorder in the helper
  - rootfs/usr/share/klipper/klippy/extras/probe.py:150-153 — the helper is what emits the "probe at %.3f,%.3f is z=..." log lines, so the observed order IS the helper's list order
  - rootfs/usr/share/klipper/klippy/extras/bed_mesh.py:404-421 — _generate_points builds a Y-major SERPENTINE (for i in y_cnt / for j in x_cnt; row reversed on i%2)
  - rootfs/usr/share/klipper/klippy/extras/bed_mesh.py:423-439 — the only other reorder is faulty-region handling, gated on self.faulty_regions (skipped in the normal cal) — still serpentine, never a spiral
  - evidence/2026-05-27_prtouch_v3_so_strtab.tsv — exactly one `probe_points` string (0x0015e478); NO spiral/ring/generate/serpent identifier anywhere
  - scratch/_logs/klippy_tail_E.txt — observed order is an 87-point concentric SPIRAL (matches neither serpentine)
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 — REFINED 2026-05-31 (0005) note
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5f
affected_course:
  - course/RE-PhD-ground-truth/12_honest-endpoints.qmd §7b — added one corroborating evidence line (verdict unchanged, so no load-bearing rewrites elsewhere)
course_grep: 'probe-traversal-ORDER toggle|serpentine raster orientation|X-major.*when (false|False)|two-temp(erature)? (path|branch|logic)'
---

## CLAIM (HEAD after UP)
The 0004 verdict stands unchanged: `high_low_temp_leveling`'s branch *constructs* a serpentine
but its **runtime effect is UNOBSERVED (HYPOTHESIS)**. 0005 adds three corroborating FACTs from
the readable shipped Python (no decomp guessing): (1) **probe order == list order** — Klipper's
`ProbePointsHelper._move_next` probes `probe_points[len(results)]` strictly in sequence and is
itself the emitter of the `"probe at …"` log lines, so the observed concentric **spiral is
exactly the order `cmd_BED_MESH_CALIBRATE` hands the helper** (this closes 0004's open question
"is the order normalized downstream?" — no, the probed order *is* the passed list). (2) The
shipped `bed_mesh._generate_points` is a **Y-major serpentine**, and the high_low FALSE arm
builds the **same serpentine shape** — yet the probed order is a **spiral matching neither**.
(3) Therefore the spiral ordering is imposed **inside the `.so`** (in `cmd_BED_MESH_CALIBRATE`
or a helper it calls) as **inline, un-strtab-named arithmetic** — it is NOT in the shipped
Python (`bed_mesh.py`/`probe.py` do no spiral reorder) and NOT a named function. This is a third
independent line (after bench order-invariance and the no-reorder grep) that high_low's
orientation never reaches the probe order. **Residual A is narrowed; the high_low verdict is
unchanged.**

## UP — install this understanding
- Deliverable §10 item 7: append a "REFINED 2026-05-31 (0005)" paragraph with the three facts.
- findings: add §5f recording the probe.py/bed_mesh.py evidence and the narrowing.
- PhD Ch.12 §7b: add one sentence — "probe order == list order (probe.py:439), and shipped
  Python is a serpentine, so the spiral is an in-.so reorder" — as a corroborating beat.
- Flip migration 0004 `status: applied → superseded`.

## DOWN — revert to the prior understanding
Restore 0004 as the head: `git revert` this UP commit (or remove the §10 REFINED note, §5f, and
the §7b sentence), set 0005 `status: reverted`, set 0004 `status: applied`, regenerate STATE.md.
0004's CLAIM is unchanged by this migration, so the revert only drops the corroborating detail.

## WHY (trigger + evidence)
User said "migrate" → investigated the two open residuals from 0004. The readable rootfs Python
settled the mechanism question cleanly (two independent files: probe.py shows order==list order +
is the log emitter; bed_mesh.py shows the generator is a serpentine, no spiral). That triangulates
to "the spiral is imposed in the `.so`," strengthening 0004 with a third evidence line and turning
0004's "is the order normalized downstream?" caveat into a FACT (it is not — list order is probed
verbatim). Deliberately NOT guessed (the §5d over-claim lesson): the exact inline spiral site in
the `.so`, and Residual B (the guard gating the L13010 serpentine block). Both stay OPEN —
resolving them needs a structured re-decompile of `FUN_000ddc1c`'s loop/goto region, not the
readable Python, and are not on any critical path.

## RESIDUALS still open after 0005
- **A (narrowed, not closed):** the exact site/mechanism of the in-`.so` spiral reorder that
  builds the probe list. Bounded to: inside `cmd_BED_MESH_CALIBRATE`/a helper, inline, unnamed.
- **B (open):** the outer guard that decides whether the L13010 high_low serpentine block is
  entered at all (goto/loop-nested; needs structured decompilation). Not guessed.
