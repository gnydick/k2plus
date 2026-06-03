---
id: 0020
topic: cfs_rs485
title: Course propagation — RE-Masters ch.14 "A Bus and a Readable Oracle" teaches the CFS RS485 port arc
date: 2026-06-02
branch: re/cfs-rs485-protocol
supersedes: 0019
confidence: FACT (consistency action; the 0019 decode belief is UNCHANGED — frame/CRC/addressing/catalog/payload + control-model B are FACT, the act/speed/counts numeric residual is live-capture-gated HYPOTHESIS)
status: superseded
evidence:
  - course/RE-Masters-verify-scale-reimplement/14_a-bus-and-a-readable-oracle.qmd — NEW chapter; renders to HTML clean (quarto 1.9.38, RC=0, chapter [63])
  - deliverables/cfs_rs485.md — the source of record the chapter teaches from
  - course/_quarto.yml — RE-Masters part: 14 chapters now
affected_docs:
  - (none new) — 0019 covered the deliverable/scratch/ledger touchpoints; this migration is course-only
affected_course:
  - course/RE-Masters-verify-scale-reimplement/14_a-bus-and-a-readable-oracle.qmd — NEW capstone-sibling to ch.13: (1) read the wire format from a READABLE SIBLING (auto_addr_wrapper.py) not the blob; (2) recover the catalog from the Cython module-exec (chr(code) dict in FUN_00028698); (3) own the multi-drop bus discovery/addressing layer; (4) decide control-model A-vs-B from PAYLOAD SEMANTICS (1-byte arg width rules out box-side feed-by-distance ⇒ Model B host-side loop); (5) grade a residual by KIND — live-capture-gated vs compiles-but-unvalidated — and name the bus-capture / cfs0-slave-firmware experiment that closes it (‡ refresh-when carried)
  - course/_quarto.yml — RE-Masters chapter list (13 → 14)
course_grep: 'readable oracle|readable sibling|Box_cmd|control-model|Model B|live-capture-gated|measuring.?wheel|auto_addr_wrapper'
---

## CLAIM (new HEAD this migration installs)

The 0019 CFS RS485 belief is **unchanged** (frame `HEAD 0xF7 | addr | len | status | fn | data |
crc8`, CRC-8 poly 0x07 over `[len,status,fn,*data]`; addressing layer; `Box_cmd` catalog
`0x01–0x15`+`0x55`; 1-byte payloads; **control-model B**, host-side closed loop; numeric act/speed/
counts residual live-capture-gated). What this migration adds: the CFS decode, which 0019 left as a
**pending** course touchpoint, is now **taught** as **RE-Masters Chapter 14 — "A Second Blob, a Bus,
and a Readable Oracle."**

It is the deliberate sibling to ch.13 ("Replacing the Blob"): ch.13 replaced a single-MCU sensing
blob by reading the device's own command dict; ch.14 replaces a **bus-attached** blob and teaches
the four moves that case adds — (1) when a **readable sibling module** speaks the same transport,
read the wire format from *it* (`auto_addr_wrapper.py`), not the blob; (2) recover the command
**catalog from the module-exec** (`chr(code)` dict, `FUN_00028698`); (3) **own the bus discovery/
addressing layer** a single-MCU port never needed; (4) decide the **control model from payload
semantics** — a 1-byte argument width by itself rules out a distance-carrying "feed N mm" command,
forcing **Model B** (host runs motor + polls encoder + stops); and (5) grade the residual by
**kind** — *live-capture-gated* (static RE verified unable to yield the constant) vs ch.13's
*compiles-but-unvalidated* — and name the experiment (bus capture or `cfs0_*.bin` decode) that
closes it. The chapter carries the §6 honesty ceiling and a `‡ refresh-when` on the numeric residual.

## UP — install this understanding
- Add `course/RE-Masters-verify-scale-reimplement/14_a-bus-and-a-readable-oracle.qmd` + wire it into
  `course/_quarto.yml` (RE-Masters: 13 → 14 chapters). Verified it renders to HTML (RC=0).
- Mark 0019 superseded (belief carried forward unchanged; HEAD is now 0020).

## DOWN — revert to the prior understanding
`git revert` the UP commit removes ch.14 + the `_quarto.yml` line and restores 0019 as HEAD
(decode recorded, course coverage pending). The decode belief itself is untouched either way.

## WHY (trigger + evidence)
The project's course-book rule requires every decode milestone to be taught (the zero-to-hero RE
book is maintained after every operation). 0019 graduated the CFS decode to a deliverable + ledger
entry but explicitly deferred the course chapter; this migration closes that loop, following the
same decode-then-course-propagation pattern as 0012→0015 and 0017→0018.

## RESIDUALS after 0020
- The **numeric residual is unchanged** (act/speed byte values + encoder counts→mm,
  live-capture-gated) — the chapter teaches it *as* a residual, carrying the `‡ refresh-when`.
- **Full-book rebuild not run** — only the single chapter was render-checked (HTML, RC=0). The
  3-format build (HTML/PDF/EPUB, ~1940 pp) is heavy; run `quarto render course` (no `--to`) when
  next rebuilding the book. The CURRICULUM "8–15 chapters/volume" bound still holds (14 ≤ 15).
- **Open host `cfs.py` still UNBUILT** (0019 residual) — the chapter teaches the port *direction*;
  the implementation is future work, as is decoding `EXTRUDE_PROCESS 0x10` (the Model-A reference)
  and the `serial_485` transport blob.
</content>
