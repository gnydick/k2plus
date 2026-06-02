---
id: 0018
topic: host_blob_replacement
title: Course propagation — RE-Masters ch.13 "Replacing the Blob" teaches the open-Python port arc
date: 2026-06-01
branch: re/course-host-blob
supersedes: 0017
status: applied
confidence: FACT (consistency action; the 0017 direction + implementation belief is UNCHANGED — replace the host blob with open Python keeping stock MCU firmware; sensor + path-A probe built, pending live validation)
evidence:
  - course/RE-Masters-verify-scale-reimplement/13_replacing-the-blob.qmd — the new chapter
  - course/_quarto.yml — chapter added to the RE-Masters part (renders in HTML/PDF/EPUB)
  - mainline_klipper/klippy/extras/prtouch_load_cell.py + prtouch_probe.py — the port the chapter teaches from
  - scratch/prtouch_mcu_protocol_inventory.md — the spec + the "Implementation status" the chapter's §7 ceiling quotes
affected_docs:
  - (none new) — 0017 covered the deliverable/spec touchpoints; this migration is course-only
affected_course:
  - course/RE-Masters-verify-scale-reimplement/13_replacing-the-blob.qmd — NEW capstone chapter (load-bearing): decompose-by-"can-this-be-Python" + the floor; read the MCU's own command dict as the protocol spec; the "signal already RE'd → consume as a standard endstop" lesson; reuse/subclass mainline interfaces; reverse the zip format then prove-or-flag; the honest compiles-vs-unit-tested-vs-validated ceiling
  - course/_quarto.yml — RE-Masters part: 13 chapters now
course_grep: 'Replacing the Blob|replace.{0,12}(closed )?blob|can this be (host )?Python|the floor'
---

## CLAIM (new HEAD this migration installs)
The 0017 belief is **unchanged** (replace the host Cython blob with open Python, keep stock MCU
firmware; the prtouch→load_cell sensor + the path-A swap-pin probe are built, compile, and are
unit-tested where possible, pending a host deploy for live validation). What this migration adds:
the host-blob-replacement arc, which 0017 explicitly **deferred to the course "once the Python
sensing module exists,"** is now **taught** as **RE-Masters Chapter 13 — "Replacing the Blob: An
Open-Python Port Against Stock Firmware."** The chapter is the capstone of the reimplementation
volume: where Chapter 7 attached *feature modules* to host hooks, Chapter 13 replaces the *closed
sensing core itself*. It teaches five transferable moves — (1) decompose a blob by *"can this be
host Python?"* and name the immovable floor; (2) read the device's **self-describing protocol**
(the MCU's own Klipper command dict) instead of guessing a wire format; (3) **inventory the RE you
already have** before designing (the swap-pin contact signal was already found → consume it as a
standard mainline endstop, collapsing a false host-vs-MCU-detection dichotomy); (4) **reuse host
interfaces** (mirror `cs1237.py`, subclass `probe.ProbeEndstopWrapper`) so original code tracks
genuine novelty; (5) reverse a binary's compression format, then **prove-or-flag** (self-consistency
test now, firmware-blob validation pending). It carries the §7 honest ceiling (compiles vs
unit-tested vs validated-on-device) faithfully.

## UP — install this understanding
- Wrote `course/RE-Masters-verify-scale-reimplement/13_replacing-the-blob.qmd` (matches the
  volume's voice: Objective → Concept → worked moves → Diagram → Recreate-anywhere → Pitfalls →
  Exercise → Checkpoint; cites the real port files + the MCU dict evidence).
- Added the chapter to `course/_quarto.yml` (RE-Masters part → 13 chapters).
- Flipped 0017 `status: applied → superseded` (frontmatter only; body immutable).

## DOWN — revert to the prior understanding
`git revert` the UP commit: removes ch.13 + its `_quarto.yml` line and restores 0017
`status: applied`. The belief is unchanged either way; only the course material is removed.

## WHY (trigger + evidence)
User: "update the course book with the host-blob-replacement work." 0017 had deferred this until
the sensing module existed; it now does (migration 0017 / the committed modules), so the deferral
is resolved by writing the chapter. No finding changed — this is the course-sync half of 0017,
mirroring how 0015 was the course-sync of the 0012 fall_comp fix.

## RESIDUALS after 0018
- The chapter teaches the port **as written, including its honest "pending live validation"
  ceiling** (§7). When a host deploy validates it (the `unzip` blob, the probe, the mode
  coordination), revisit ch.13 §6–§7 to upgrade the decoder grade and soften the ceiling — and
  record that as a new migration.
- The legacy flat-draft top-level `course/NN_*.md` (not in `_quarto.yml`) are untouched, as before.
