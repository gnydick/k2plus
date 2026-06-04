---
id: 0022
topic: cfs_rs485
title: Dedicated CFS course track started — separate sibling book course-cfs/ (compact 3-volume arc); Vol I ch.1 authored, scaffold builds
date: 2026-06-02
branch: re/cfs-rs485-protocol
supersedes: 0021
confidence: FACT (a course-structure decision + first increment; the 0019–0021 decode/build belief is UNCHANGED). The track is a separate Quarto book; Vol I ch.1 authored to the 7-part contract; whole-book HTML render RC=0
status: superseded
evidence:
  - course-cfs/_quarto.yml + index.qmd + CURRICULUM.qmd + BUILD.md — NEW sibling book scaffold (own build, mirrors the main book's format/PDF header)
  - course-cfs/CFS-101-foundations-and-bus/01_first-contact-second-target.qmd — NEW Vol I ch.1 (renders; verbatim ls/file/strings/box.cfg/error-vocab worked example)
  - .gitignore — course-cfs/_book + .quarto ignored (build artifacts)
  - deliverables/cfs_rs485.md + understanding/migrations/0019-0021 — the RE this track teaches from
affected_docs:
  - (none new) — decode/build deliverables unchanged
affected_course:
  - course-cfs/ — NEW separate sibling book "Reverse Engineering a Filament Bus" (compact 3-volume arc, ~17 ch planned in CURRICULUM.qmd; built one fully-realized chapter at a time). Vol I ch.1 authored.
  - course/ (main book) — UNCHANGED; the CFS now has its own track instead of being woven into the prtouch chapters (the user's call, this migration)
course_grep: 'course-cfs|Filament Bus|second-target|first-contact map|five layers|glue.{0,6}blob.{0,6}transport'
---

## CLAIM (new HEAD this migration installs)

The 0019–0021 CFS decode/build belief is **unchanged**. What this migration records is a
**course-structure decision and its first increment**: instead of weaving the CFS RE into the
prtouch-centric chapters of the main book, the CFS gets its **own dedicated track** —
a **separate sibling Quarto book**, `course-cfs/` ("Reverse Engineering a Filament Bus"), framed as
a *second-target* course that re-applies the whole craft to a structurally different subsystem
(multi-drop RS485 bus + host-composed control) to prove the skills transfer.

Shape (user's call, 2026-06-02): **compact 3-volume arc** (~17 chapters), built **one
fully-realized chapter at a time** to the main book's 7-part depth contract:
- **CFS I — Foundations & the Bus Protocol** (scope, the readable oracle, public surface, the
  bus+slave map, frame+CRC, addressing/discovery, capstone spec)
- **CFS II — The Compiled Box & Reading at Scale** (blob triage, the module-exec catalog, the
  comm_* impls + motor goto-soup, the control-model-from-payload-widths decision, capstone)
- **CFS III — Reimplementing + the Limits** (keep-the-floor strategy, building cfs.py, the feed
  loop + safety gate, prove-or-flag test, the live-capture-gated residual + discovery experiment)

**Authored so far: Vol I Chapter 1** ("First Contact with a Second Target") — teaches scoping a
bus-attached subsystem into a five-layer first-contact map (glue / blob / transport / bus / slave)
+ public surface + mechanism-from-the-error-vocabulary, entirely from the readable surface, with
verbatim `ls`/`file`/`strings`/`box.cfg`/error-string output. The full plan + per-chapter status
lives in `course-cfs/CURRICULUM.qmd`; subsequent chapters are tracked there (◻ planned / ▣
authored), NOT via one migration each (would be migration spam).

## UP — install this understanding
- Add the `course-cfs/` book (scaffold + Vol I ch.1), gitignore its build artifacts. Verified the
  whole book renders to HTML (RC=0). Mark 0021 superseded (belief carried forward unchanged).

## DOWN — revert to the prior understanding
`git revert` the UP commit removes the `course-cfs/` book and restores 0021 as HEAD (decode + build
done; CFS course coverage = only the main book's Masters ch.14). The decode/build belief is
untouched.

## WHY (trigger + evidence)
The user asked whether the CFS RE was being reflected across the course levels (it was only at
Masters ch.14), then chose to give it a **dedicated set of volumes** rather than weave it into the
prtouch chapters — which keeps each main-book chapter's single running example clean and gives the
CFS room to be taught end-to-end. A separate sibling book (their placement choice) keeps the two
courses independent while sharing the toolchain and the 7-part standard.

## RESIDUALS after 0022
- **~16 chapters unwritten** — Vol I ch.2–7, all of Vol II and Vol III. Tracked in
  `course-cfs/CURRICULUM.qmd`; authored incrementally. `‡`-style status lives in that file.
- **Main-book Masters ch.14 now overlaps** the new track's Vol III — decide whether ch.14 stays in
  the main book, moves, or cross-links when Vol III is authored (note it then).
- **Thread-highlighter not wired** into the sibling book (prtouch-specific). Add a CFS
  `threads.yaml` + the `_filters/threads.lua` later for visual parity.
- **Only HTML render verified** — the 3-format (PDF/EPUB) build of `course-cfs` not yet run.
- **No new RE** — this is pedagogy over the existing 0019–0021 findings; the live-box validation +
  the three numeric constants remain the open RE items.
</content>
