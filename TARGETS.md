# TARGET: prtouch_v3 load-cell probe subsystem (K2 Plus)

Scaffolded 2026-05-27. This is the deliverable spec (the *what*); CLAUDE.md is the *how*.
Deliverable file: `deliverables/prtouch_v3.md`.

## Goal

Produce an evidence-anchored writeup of the K2 Plus `prtouch_v3` load-cell bed
probing subsystem, sufficient to (a) replicate its behavior on mainline Klipper
or (b) safely replace it with mainline `load_cell` + `load_cell_probe`.

Scope spans both sides of the protocol:
- Host: `prtouch_v3.py` shim + `prtouch_v3_wrapper.cpython-39.so` (Cython, stripped ARM).
- MCU: the `*_prtouch_*` command handlers in the relevant board firmware (`noz0`/`mcu0`).
- The CS1237/HX711 load-cell ADC interface and the trigger-detection algorithm.

## Required deliverable sections

1. **Overview & role** — what prtouch_v3 is, how it registers (`probe`,
   `axis_twist_compensation`), which config profile loads it, version constant.
2. **Public interface** — every gcode command + every `[prtouch_v3]` config key,
   with type/default/meaning. Mark which are inert/debug.
3. **Host↔MCU protocol** — full command/response table (config/start/stop/read/
   resault/ack for pres/step/apax), field-by-field, with which MCU owns each.
4. **Load-cell ADC** — part (CS1237 vs HX711), pins, `cfg_regs` decode (SPS+gain),
   bit-bang/read timing, sample rate, channel count.
5. **Trigger algorithm** — baseline, filtering (TFT/HFT/LFT), the contact-detection
   rule, exact-Z interpolation. State whether v3 still uses v1's slope-rotation rule.
6. **v3-only features** — thermal/chamber compensation, bed-mesh fall comp, platform
   detection, outlier check, homing hooks — each described with its math/inputs.
7. **MCU-side implementation** — for each owning binary: arch, load address basis,
   the prtouch command dispatch, ADC driver function, with exact addresses.
8. **Diff vs mainline & vs v1** — kept/renamed/changed/added vs mainline
   `load_cell.py`+`load_cell_probe.py` and vs readable v1 `prtouch.py`.
9. **Replacement/replication guidance** — what a mainline port must reproduce.
10. **Unknowns** — MANDATORY, non-empty unless fully mapped.

Each non-trivial claim: cite an `evidence/` file or readable source path+line,
exact addresses/pins/registers, and flag single-source claims as `HYPOTHESIS:`.

## Stop conditions (deliverable is "done" when all hold)

- [ ] Active profile confirmed (is F008 the K2 Plus?) with evidence.
- [ ] Every gcode command and every `[prtouch_v3]` config key documented.
- [ ] Full host↔MCU command/response table, each command assigned to a specific
      MCU binary, confirmed by the string appearing in that binary.
- [ ] ADC part identified with ≥2 sources; `cfg_regs=60` decoded to SPS+gain.
- [ ] Trigger algorithm described and explicitly compared to v1; either matched to
      decomp or marked HYPOTHESIS with the decomp gap named.
- [ ] At least the `prtouch_pres` ADC-read path located in the MCU binary with a
      real address (Ghidra), or a written blocker explaining why not.
- [ ] Each v3-only feature (temp comp, fall comp, platform det, outlier) described.
- [ ] Diff vs mainline `load_cell`/`load_cell_probe` and vs v1 completed.
- [ ] `Unknowns` section present and non-empty.
- [ ] `scratch/self_review.md` completed against CLAUDE.md step 8 checklist.

## Out of scope (this deliverable)

- CFS/box, camera/IPC, motor/RS485 subsystems (separate targets).
- Full decompilation of the entire .so/binary — only the prtouch paths needed to
  satisfy the stop conditions.

## Known starting facts (see scratch/prtouch_python_notes.md)

- Active module: `[prtouch_v3]` on F008; logic in stripped Cython `.so`.
- ADC: CS1237 on nozzle MCU (`pres_cs0_pin: nozzle_mcu:PB13,PB14`), HX711 fallback.
- v1 (`prtouch.py`) readable; v3 protocol recovered from strings.
- MCU binaries are `.bin` only (no ELF) → load address must be recovered.
