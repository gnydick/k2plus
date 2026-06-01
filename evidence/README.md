# `evidence/` — curated forensic record (NOT full tool output)

This directory is the cited forensic basis of the writeups (`deliverables/`,
`scratch/transcriptions/`, `understanding/`, `course/`) plus the maps needed to *read* the
decompiler output. **It is deliberately curated — only the cited subset is kept.** Re-running
the Ghidra scripts will produce **far more** than what is here; that is expected (see below).

## What's kept here

- **Name-recovery + protocol maps** (needed to interpret *any* decomp):
  - `2026-05-27_prtouch_v3_so_strtab.tsv` — `DAT_xxxxxxxx` → Python identifier (1335 entries).
  - `2026-05-28_plt_thunks.tsv` — PLT/Cython-helper → CPython API.
  - `2026-05-2x_{noz,mcu,main}_*_F008*klipper_dict.json` — host↔MCU command dictionaries.
  - `2026-05-27_prtouch_v3_wrapper_strings.txt` — `.so` string dump.
- **Cited decompiled functions** — the specific `FUN_xxxx@addr.c` / `RETRY_*.c` referenced by
  line in the writeups (~58 files across the dump subdirs). Kept so citations resolve.
- **Headless run logs** — `*_ghidra_*.log` (the exact invocations that produced the dumps).
- **Analysis reports** — `2026-05-31_ghidra_guard/` (dominator/guard analysis, `GuardOfBlock`),
  slotref report.
- **Cited bench captures** live in `scratch/_logs/` (`highlow_run{A,B,C,D,F}`, `klippy_tail_E`,
  `tail_capture2`). The full ~2 GB of read-only printer logs is **not** kept — re-pull per
  `deliverables/bench_validation_plan.md`.

## What's NOT kept — and why reproduction yields more

The **full per-function decompile dump is not committed.** These `.c` files are Ghidra
**output**, not input: Ghidra decompiles `binaries/*.so` (kept, ~2 MB) and the headless scripts
*write* the `.c`. Re-running the dump script regenerates the **complete** set — on the order of
**~2000+ `.c` files per `.so`**, far more than the ~58 cited ones kept here. **That extra output
is expected, not a discrepancy.**

Regenerate the full dump (then it far exceeds this directory's contents):

```bash
bash scripts/ghidra_headless.sh <projDir> <projName> \
     -import binaries/prtouch_v3_wrapper.cpython-39.so \
     -scriptPath ghidra_scripts -postScript DecompileAllToFolder.java <outDir>
# optional: annotate with scripts/annotate_decomp.py + scripts/annotate_thunks.py
```

Guard/def-use analyses regenerate via `ghidra_scripts/GuardOfBlock.java` / `SlotRefs.java`
(see `scripts/ghidra_headless.sh` usage).

> **Size note:** `du` over-reported ~40× on the original Windows workspace (cluster slack on the
> many tiny `.c`), which once made this directory look like 1.3 GB; the real kept content is a
> few MB. Measure with `tar -cf - evidence | wc -c`, not `du`.
