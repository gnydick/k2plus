# Reverse-Engineering a Printer's Firmware Subsystem — Zero to Hero

> **▶ Read [`CURRICULUM.md`](CURRICULUM.md) first.** The book is being rebuilt from a
> casual flat draft into a rigorous **leveled textbook** — six volumes (RE 101 → PhD)
> with a strict depth contract (real decompiled excerpts, exact tool output, diagrams,
> and a *recreate-it-on-any-target* recipe per chapter; no hand-waving). The exemplar
> at the new bar is
> [`RE-301-compiled-protections/03_name-recovery.md`](RE-301-compiled-protections/03_name-recovery.md).
> The numbered chapters `00`–`13` below are the original draft, now serving as **source
> notes** being rewritten into the volumes.

A hands-on course built from a real project: reverse-engineering the Creality
K2 Plus's **prtouch_v3** load-cell bed-probe subsystem, and re-implementing it on
stock open-source Klipper. Every technique here was used for real; every script
is in this repo and runnable.

## Who this is for

You can code (Python, a little C, comfort with the shell). You do **not** need
prior reverse-engineering, Ghidra, ELF, Cython, or 3D-printer-firmware
experience — we build all of that up from zero.

## What you'll be able to do by the end

- Pull apart a vendor firmware image and find the subsystem you care about.
- Read a compiled-Python (Cython) `.so` you can't decompile normally.
- Drive Ghidra headlessly and script the boring parts of RE.
- Recover symbol names from a *stripped* binary by walking ELF relocations.
- Identify CPython API calls and Cython runtime helpers in raw decompiler output.
- Navigate 30,000-line decompiled functions and extract the real algorithm.
- Use multi-agent orchestration to extract + *adversarially verify* findings at scale.
- Re-implement a proprietary subsystem on an open-source host, verifying every API.
- Validate your RE against live hardware — read-only, safely — and catch real bugs.
- Know where static RE *stops* and what only runtime/transcription can answer.

## The golden rule of this project (and this book)

> **Single-source claims are HYPOTHESIS, not facts.** A claim is trustworthy only
> when two independent sources agree: decompiled code, binary strings, the host
> Python calling pattern, a runtime trace from the real printer, or upstream/
> community references. This book repeatedly shows claims being *wrong* and getting
> corrected — that's the method working, not failing.

## How the book maps to the repo

| Area | Where the real code lives |
|---|---|
| Ghidra automation | `ghidra_scripts/*.java`, `scripts/ghidra_headless.sh` |
| Name recovery / annotation | `scripts/extract_strtab_relocs.py`, `scripts/annotate_decomp.py`, `scripts/annotate_thunks.py` |
| Live-printer tooling | `scratch/ssh_ro.py`, `scratch/catfetch.py`, `scratch/tailf.py` |
| Multi-agent extraction | `scratch/apax_extract_workflow.js`, `scratch/bedmesh_extract_workflow.js`, `scratch/harvest_workflow.cjs` |
| The RE writeup (the "answers") | `deliverables/prtouch_v3.md`, `scratch/transcriptions/workflow_findings_2026-05-28.md` |
| The re-implementation | `mainline_klipper/` |
| Bench-validation plan + results | `deliverables/bench_validation_plan.md` |
| Raw evidence (decomps, dumps, logs) | `evidence/` — **curated** forensic record (`evidence/README.md`): the name-recovery/protocol maps + the **~58 cited** decomp functions + run logs + guard/slotref reports. The full per-function dump (~2000+ `.c`) is *not* kept — it's Ghidra output, regenerable from `binaries/*.so` + `ghidra_scripts/`. Cited bench captures raw in `scratch/_logs/`. |

## Chapters

0. [The mindset: what RE is and how to not fool yourself](00_mindset.md)
1. [The target and the goal](01_target_and_goal.md)
2. [Getting the artifacts: from firmware blob to readable files](02_getting_artifacts.md)
3. [Always read the host side first (Python)](03_python_host_side.md)
4. [The MCU side: the Klipper dictionary and the CS1237 protocol](04_mcu_and_cs1237.md)
5. [The wall: Cython `.so` and why you can't just decompile it](05_cython_so.md)
6. [Driving Ghidra headlessly](06_ghidra_headless.md)
7. [Recovering names from a stripped binary (`.rel.dyn`)](07_name_recovery.md)
8. [Resolving PLT thunks and Cython helpers with the CPython source](08_thunks_and_helpers.md)
9. [Reading 30,000-line functions](09_giant_functions.md)
10. [Scaling with multi-agent extraction + adversarial verification](10_multiagent.md)
11. [Re-implementing on stock Klipper](11_the_port.md)
12. [Validating against live hardware (read-only)](12_bench_validation.md)
13. [Deep transcription and the limits of static RE](13_deep_transcription_limits.md)

> **Status:** this book is written *as the project proceeds*. It is updated after
> every operation. Chapters near the end grow as new RE is done.
