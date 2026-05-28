# Self-review — deliverables/prtouch_v3.md (CLAUDE.md Step 8)

## Checklist
- **All required sections present?** Yes — TARGETS.md §1–10 all present.
- **Every numerical/symbolic claim cited?** Yes. Addresses → `[GH]` (my Ghidra run);
  commands/constants → `[NOZ]/[MCU]` dicts + `[SRC]`; config → `[CFG]`; opcodes → `[GH]`+`[DS]`.
- **Multi-source or HYPOTHESIS?** Yes.
  - CS1237: 6 sources (first-party decomp opcodes, symbol names, datasheet, config, error
    string, prior decomp) — well above the 2-source bar.
  - Trigger algorithm, ADC read, swap-pin trigger: first-party `[GH]` + corroborating `[PRIOR]`.
  - Single-source/uncertain items explicitly tagged HYPOTHESIS and listed in §10 Unknowns.
- **No invented addresses?** Yes — every address is from my own Ghidra decomp and labelled as
  `.o`-relative (pre-link), NOT presented as absolute flash addresses.
- **No paraphrased decomp as exact output?** The deliverable *summarises* behavior and cites
  the `evidence/.../<fn>@<addr>.c` files; it does not present prose as verbatim decompiler text.

## Stop conditions (TARGETS.md) — status
| condition | status |
|---|---|
| Active profile confirmed | PARTIAL — `[prtouch_v3]` loads on F008 confirmed; F008==K2Plus is HYP (§10.2) |
| Every gcode + config key documented | PARTIAL — gcode + active keys done; some host-only keys/defaults need `.so` decomp (§10.4) |
| Full host↔MCU table, command→MCU, string-in-binary | DONE — dict confirms strings in binary; ownership assigned (apax MCU = HYP) |
| ADC ≥2 sources; cfg_regs decoded | DONE (ADC, 6 src); cfg_regs bit-fields PARTIAL/HYP (§10.3) |
| Trigger described + vs v1 + matched to decomp | DONE (first-party) |
| prtouch_pres ADC read located w/ real address | DONE — `pres_get_datas@0x1066c` |
| Each v3-only feature described | PARTIAL — named + roles given; compensation *math* in Unknowns (§10.4) |
| Diff vs mainline + v1 | DONE (`scratch/prtouch_diff_vs_mainline.md`) |
| Unknowns non-empty | DONE — 7 items |
| self_review.md | DONE (this file) |

## Honest gaps
- Deliverable is complete and rigorous on the **pres / ADC / trigger / swap-pin** core
  (the stated target). **apax** is now characterized (§6b): purpose CONFIRMED (load-cell
  dynamic Pressure Advance) via runtime help text + `.so` literals + first-party MCU decomp;
  only the host PA-search math (stripped `.so`) remains open. **step** is now characterized
  (§6c) first-party: hardware-synchronized Z-position FIFO with swap-pin input watch and
  latch-on-low halt — the swap-pin loop is closed end-to-end (nozzle→main). The remaining
  interface-level-only piece is the **host-side temp/bed-mesh compensation math**, all in the
  stripped `.so` — listed in Unknowns with exact `[GH]`/`[STR]` next-steps.
- No live-printer trace was used (not authorized / not needed for these claims).

## Contradictions with CLAUDE.md found (flagged, not yet edited — needs user OK)
1. OS is **OpenWrt** on Allwinner **T113**, not "Tina Linux" (CLAUDE.md patterns §).
2. v3 host module is a **Cython `.so`**, not `.pyc` — `uncompyle6`/`decompyle3` do not apply.
3. "HX711 successor" hypothesis resolves to **CS1237** specifically.
These would improve CLAUDE.md's "Common Creality patterns" section.
