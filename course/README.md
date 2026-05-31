# Reverse-Engineering a Printer's Firmware Subsystem — Zero to Hero

> **▶ Read [`CURRICULUM.qmd`](CURRICULUM.qmd) first.** The book is a rigorous **leveled
> textbook** — six volumes (RE 101 → PhD) with a strict depth contract (real decompiled
> excerpts, exact tool output, diagrams, and a *recreate-it-on-any-target* recipe per
> chapter; no hand-waving). The original casual flat draft (numbered chapters `00`–`13`)
> has been **fully superseded by the volumes and removed** — recover it from git history
> if ever needed.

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
| Raw evidence (decomps, dumps) | `evidence/` (large dumps are gitignored but regeneratable) |

## Structure — six leveled volumes

The book is organized as six progressive volumes (full chapter list, plus the
prerequisite/skill *threads*, in [`CURRICULUM.qmd`](CURRICULUM.qmd)):

- **RE 101 — Foundations & First Contact** → `RE-101-foundations/`
- **RE 201 — Static Analysis & Interfaces** → `RE-201-static-analysis/`
- **RE 301 — Defeating Compiled Protections** → `RE-301-compiled-protections/`
- **RE 401 — Reading Real Code at Scale** → `RE-401-reading-at-scale/`
- **RE Masters — Verify, Scale, Re-implement** → `RE-Masters-verify-scale-reimplement/`
- **RE PhD — Ground Truth & the Limits** → `RE-PhD-ground-truth/`

Build the book (HTML / PDF / EPUB) with `quarto render course` — see [`BUILD.md`](BUILD.md).

> **Status:** this book is written *as the project proceeds*. It is updated after
> every operation. Chapters near the end grow as new RE is done.
