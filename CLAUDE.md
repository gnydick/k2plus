---
name: k2plus-firmware-re
description: Reverse engineer Creality K2 Plus firmware subsystems (prtouchv3 load cell probe, camera pipeline, IPC between daemons, Klipper MCU firmware, host-side Python extensions). Use whenever the user is analyzing K2 Plus firmware, mentions prtouch, load_cell, klipper.bin, MCU firmware, the rootfs at i:/eclipse-workspace/k2plus/rootfs, or wants to produce writeups in deliverables/. Also use for adjacent Creality devices (K1 SE, K2 base, K2 Pro) since the methodology and code share heavy ancestry. Trigger on any request to "look at", "map", "document", "decompile", or "understand" a subsystem in this workspace, even if the user doesn't explicitly say "reverse engineer".
---

# K2 Plus Firmware Reverse Engineering

This skill governs how subsystem RE work happens in the i:/eclipse-workspace/k2plus workspace. Read CLAUDE.md and the relevant TARGETS file before starting any task. This skill describes the *how*, those files describe the *what*.

## The work, in one line

Produce evidence-anchored writeups of Creality's proprietary firmware subsystems, sufficient to either replicate the behavior in mainline open source or to safely replace it.

> **Current phase (2026-05-31):** prtouch_v3 RE is **static-complete** — the mainline
> port is code-complete (`mainline_klipper/`), `bed_mesh_fall_comp.py` is corrected.
> **`CUT_CONT`** = scalar int count of extrusion/measurement passes (`range(self.run_cont)`
> → M82 loop), RESOLVED. **`high_low_temp_leveling`** — the decomp branch (L13090)
> *constructs* a Y/X-major serpentine gated on bed `target_temp < 80` (FACT), but its
> **runtime effect is UNOBSERVED**: the bench captured probe order = identical concentric
> spiral True/False (cold+hot), and the function has no reorder + `probe_points` is read
> before the branch — so the verdict was **downgraded RESOLVED → HYPOTHESIS** on
> 2026-05-31 (was wrongly called a settled order-toggle). It is NOT two-temp and NOT the
> regional gate. See `deliverables/prtouch_v3.md` §10 (items 7, 10.1),
> `scratch/transcriptions/workflow_findings_2026-05-28.md` §5d→§5e/Unknown#4, and the
> belief ledger `understanding/` (migration 0004). Remaining static residuals: the spiral
> generator feeding `probe_points`, and whether the L13010 serpentine block is reached at all.
>
> The **course book** (`course/`, 6 leveled volumes / 72 chapters, Quarto) is drafted,
> consistency-passed, and the two resolutions are propagated through all curricula. It now
> **builds all three formats** — HTML, PDF (~1940 pp), EPUB — via `quarto render course`
> (no `--to`). Chapter inputs are `.qmd` (renamed from `.md` so executable ` ```{mermaid} `
> cells rasterize for PDF). Build command + tool paths + the PDF gotchas: see
> `course/BUILD.md`.
>
> **Remaining work:** (1) **bench-validation** against the physical K2 Plus — approval-gated
> (needs a mainline flash); see `deliverables/bench_validation_plan.md` (start Tier 0:
> fall_comp log capture during a real enclosed print). (2) **Course-book polish** — the
> rendered output has some open issues the user flagged 2026-05-29 (not yet specified — ask).
>
> **Resume anchor:** this block + `understanding/STATE.md` (the belief HEAD + ledger) +
> `deliverables/prtouch_v3.md` + `course/BUILD.md` are the portable (in-git) state. **Read
> `understanding/STATE.md` first** for the current net belief per topic and the doc/course
> consistency status; `understanding/SKILL.md` is the procedure for upgrading/downgrading a
> belief and keeping the deliverable AND the course book in sync. Claude's per-machine
> `.claude/.../memory/` does NOT travel — on a new machine, these files re-establish context.

## Workspace layout

```
i:/eclipse-workspace/k2plus/
├── CLAUDE.md            # project context, read first
├── TARGETS.md           # current deliverable spec
├── rootfs/              # unsquashed K2 Plus root filesystem
├── binaries/            # MCU firmware binaries pulled out for Ghidra
├── ghidra/              # Eclipse project with Ghidra automation
├── scratch/             # in-progress notes, decomp dumps, hypotheses
├── evidence/            # tool output captured as proof for claims
├── deliverables/        # finished writeups, one per subsystem
└── scripts/             # ghidra headless wrappers, extraction helpers
```

## Standard workflow

The order matters. Skipping steps produces unreliable output.

### 1. Read context

Read CLAUDE.md and TARGETS.md in full. Note open questions and unknowns. Check `deliverables/` for prior work that may already cover parts of the target.

### 2. Map the Python host side first

Klipper extensions are Python and live in `rootfs/extracted/usr/share/klipper/klippy/extras/`. This is plain text. Read it completely before touching any binary.

The Python side gives you:
- Public gcode commands and config parameters
- The host <-> MCU command vocabulary (look for `mcu.lookup_command`, `mcu.send`, `register_command`, `register_response`)
- State machines and algorithm structure in readable form
- Names of MCU-side commands which you then grep for in the C firmware

Save findings as you go to `scratch/<subsystem>_python_notes.md`. Do not refine into deliverables yet.

### 3. Compare against mainline Klipper

For every Creality module, check `https://github.com/Klipper3d/klipper/tree/master/klippy/extras/` for the upstream equivalent (`load_cell.py`, `load_cell_probe.py`, etc.). The diff is the proprietary delta and that is usually the interesting part.

Record the comparison in `scratch/<subsystem>_diff_vs_mainline.md`:
- What Creality kept the same
- What they renamed but kept functionally identical
- What they actually changed (this is the RE target)
- What they added that has no mainline analog

### 4. Identify the MCU-side artifacts

The host Python will reference MCU commands by name. Find them:

```bash
# In WSL or git bash, from rootfs/extracted/
grep -rn '"<command_name>"' usr/share/klipper/
file usr/share/klipper/*.bin
file usr/share/klipper/out/*.elf 2>/dev/null   # sometimes Creality leaves ELFs
```

For each MCU binary that handles the subsystem, confirm architecture and load address:

```bash
file <binary>
arm-none-eabi-readelf -h <binary>  # if it's ELF
```

If only `.bin` is available, the load address must come from u-boot config, the linker script in the source dump, or by analysis (look for vector table at 0).

### 5. Drive Ghidra headlessly

Use `scripts/ghidra_headless.bat` to run analysis and extraction scripts. Do not interact with the Ghidra GUI for batch work, results are not reproducible.

Standard scripts to have ready:
- Function list dump with addresses and signatures
- xref dump for a named function
- String cross-reference dump (which functions reference which strings)
- Decompilation of a specific function by address or symbol

For each Ghidra run, save the script invocation and output to `evidence/ghidra_<timestamp>_<purpose>.log`.

### 6. Triangulate every non-trivial claim

Single-source claims are HYPOTHESIS, not facts. A claim is acceptable in a deliverable when at least two of these agree:
- Decompiled MCU code
- Strings in the binary
- Python host-side calling pattern
- Runtime trace from the printer (if accessible via SSH)
- Comparison against mainline Klipper or community RE (cryoz, hudrucan, jamincollins)

If only one source supports a claim, mark it `HYPOTHESIS:` in the deliverable and explain what would confirm or refute it.

### 7. Write the deliverable

Copy structure from `TARGETS.md`. For each section:
- State the finding
- Cite the evidence file (e.g. "see `evidence/2026-05-27_prtouch_init_decomp.txt`")
- Give exact addresses, paths, line numbers, register names
- Flag hypotheses explicitly

The `Unknowns` section is mandatory and must be non-empty unless the subsystem is genuinely fully mapped.

### 8. Self-review

Before declaring the deliverable done, write `scratch/self_review.md` and check against this list:
- Every required section present or in Unknowns with reason
- Every numerical and symbolic claim has a matching evidence file
- Every claim either has multi-source support or is marked HYPOTHESIS
- No invented addresses, no paraphrased decomp presented as exact output
- Stop conditions in TARGETS.md are met

## Anti-fabrication rules

These are non-negotiable. Violating them silently corrupts later work.

1. **No invented addresses.** If you cannot find the function, say so. Do not approximate.
2. **No paraphrased decompilation as direct output.** Either paste the exact decompiler output (in a fenced code block) or summarize it explicitly with the word "summary".
3. **No "this probably does X".** Either you have evidence (cite it), or it is a HYPOTHESIS (mark it).
4. **No mirroring upstream Klipper docs as if you derived them from the binary.** If a behavior matches mainline, say "matches mainline `load_cell.py:<line>`" and stop.
5. **If blocked, write `scratch/blockers.md` and stop.** Do not guess to fill space.

## Common Creality patterns to recognize

These recur across K1 and K2 family firmware. Recognizing them saves hours.

- **MCU command naming**: Creality often prefixes their custom commands with `prtouch_`, `creality_`, or the subsystem name. Mainline Klipper uses bare names like `load_cell_query`.
- **HX711 or successor ADCs**: Earlier prtouch used HX711. CONFIRMED (2026-05-27, prtouch_v3): the K2 Plus load cell uses the **CS1237** (Chipsea), a register-configured 24-bit 2-wire ADC, on the nozzle MCU; HX711 remains a build-time fallback (`pres_use_hx711`). Tell them apart by the config register: CS1237 has write/read register opcodes `0x65`/`0x56` and a `cfg_regs` byte (rate/gain); HX711 has no register (gain = trailing clock-pulse count). Identify by clock/data GPIOs, the 24-bit read length (CS1237 = 27 clocks), and sample timing.
- **Compiled-only modules**: Creality ships some modules compiled, in TWO distinct forms — do not confuse them. (a) Python bytecode `.pyc`: decompile with `uncompyle6` (Py2.7) / `decompyle3` (Py3). (b) **Cython native `.cpython-3x.so`** (e.g. `prtouch_v3_wrapper.cpython-39.so`, `box_wrapper`): these are stripped ARM ELF shared objects, NOT bytecode — `uncompyle6`/`decompyle3` do NOT apply; use `strings` + Ghidra, and recover gcode/config/MCU-command names from the embedded literals. The K2 Plus host interpreter is **Python 3.9**. Note the interpreter version and the file type (`file *.so`) before choosing a tool.
- **Linux userspace**: CONFIRMED (2026-05-27) via `/etc/os-release`: the K2 Plus runs **OpenWrt 21.02-SNAPSHOT** (BusyBox userspace) on an **Allwinner T113** (`arm_cortex-a7_neon`, dual Cortex-A7), board `t113_i-CR0CN240110C10` — NOT "Tina Linux" (Tina is the related Allwinner distro; this image is OpenWrt-branded). Standard tools may behave subtly differently. Check `/etc/os-release` and `/etc/openwrt_release`. The MCUs are separate **GD32F303** parts (120 MHz), not the T113.
- **Multi-MCU**: The K2 Plus has a main MCU plus a nozzle board MCU plus possibly a CFS MCU. Commands may dispatch to specific MCUs by name (`mcu.send` with an mcu parameter). Map which MCU owns which command early.

## References to consult before guessing

Listed in order of authority for prtouch and load cell work:

- `https://www.klipper3d.org/Load_Cell.html` (mainline behavior)
- `https://github.com/Klipper3d/klipper/blob/master/klippy/extras/load_cell.py`
- `https://github.com/Klipper3d/klipper/blob/master/klippy/extras/load_cell_probe.py`
- `https://github.com/cryoz/K1_Series_Klipper` (community RE of older prtouch)
- `https://github.com/hudrucan/creality-k1c-klipper-firmware`
- `https://github.com/jamincollins/k2-improvements` (K2 modding context)
- `https://github.com/CrealityOfficial/K2_Series_Klipper` (incomplete but sometimes useful)

For camera and IPC work, replace with the relevant references in the target deliverable.

## When to stop and ask

Ask the user (do not guess) when:
- The target file is encrypted or otherwise unreadable
- A required tool (Ghidra, unsquashfs) is missing or broken
- The deliverable spec in TARGETS.md is ambiguous about what counts as success
- You find evidence that contradicts CLAUDE.md and need to know whether to update it
- The work would require **writing to / executing commands on / flashing** the live
  printer. NOTE (2026-05-28): **read-only SSH is now authorized** — hostname `k2plus`,
  user `root`, the standard default credentials for this machine type (dropbear);
  reading klippy.log + configs is fine. Gcode execution and firmware flashing still
  require explicit per-step approval.

Otherwise, proceed and document.