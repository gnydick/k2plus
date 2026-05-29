# RE PhD · Chapter 12 — Honest Endpoints and the Limits of the Safe Channel

> **Objective.** After this chapter you can declare a research result *complete at an
> honest endpoint* — a precise statement of what is **known** (evidenced, multi-source),
> what is **deferred** (understood but not yet bit-reproduced or bench-confirmed), and
> what is **out of reach** (needs a capability you don't have or aren't authorized for).
> And you can articulate exactly which claims your available channel — here, a read-only
> SSH link to a live printer — can and *cannot* prove, so that the **boundary of the work
> is itself a documented finding**. This is the terminal skill of the series: knowing
> when to stop, and how to stop honestly.

---

## 1. Concept — three frontiers, and a named channel boundary

Every other chapter in this volume taught you to *get* a result: rank the evidence
(Ch. 1), isolate one variable (Ch. 2), read the dependent variable (Ch. 3), refute your
own story (Ch. 4), bound after refutation (Ch. 5), escalate the stimulus (Ch. 6), sever a
correlation with a decisive toggle (Ch. 7), let one logged field overturn a tested algorithm
(Ch. 8), hit the numeric-reproduction wall and mark it `DEFERRED` (Ch. 9), close an
uncomputable output's meaning against a second source (Ch. 10), and file every residual into
a taxonomy of unknown (Ch. 11). This final chapter builds directly on Ch. 11's six
categories: it folds them into the three frontiers a finished result actually has, and teaches
the one move none of those chapters cover: *declaring done*. Not "we figured
everything out" — that ending is almost always a lie — but a defensible map of the
result's own edges.

A research result has **three frontiers**, and a mature deliverable states all three
explicitly rather than blurring them into a single confident paragraph:

1. **KNOWN** — claims that two independent, *competent* sources agree on (the golden
   rule from Vol 101, sharpened by the Ch. 1 authority ladder: the sources must each be
   competent for the *claim-class*, not merely consistent with it).
2. **DEFERRED** — claims you *understand structurally* but have not yet **bit-reproduced**
   (the numeric output matched to the last digit) or **bench-confirmed** (run on real
   hardware). You know the shape; you have not closed the loop. This is honest and
   bounded — not a gap, a *deferral with a named resolution path*.
3. **OUT OF REACH** — claims that need a **capability you do not have or are not
   authorized for**. Not "we ran out of time" — a *structural* wall: the bytes aren't in
   the file, the channel can't carry the proof, or the action requires an approval you
   don't hold.

The skill that makes those three frontiers trustworthy is naming the **channel
boundary** that separates them. A *channel* is whatever observational access you have:
a JTAG probe, an `strace`, a sandbox detonation log, a packet capture — or, in this
project, a **read-only SSH session** to the running K2 Plus. Every channel validates one
class of claim and is *structurally mute* on another. The read-only channel is the
worked example: it can prove **observational** claims (register values, recorded
compensations, gating behavior, which MCU owns a command) and it **cannot** prove the
**re-implementation runs correctly** — because *the live printer runs Creality's
firmware, not your port.* That last sentence is the caveat that bites, and naming it is
half the chapter.

The closing thesis of the volume — and the series — lives here: **the method is the
product, and its highest form is a defensible map of its own edges.** A confident wrong
answer is worse than a precise honest one. A precise unknown is a contribution.

---

## 2. The caveat that bites — "your port is not what the printer runs"

Start with the trap, because it is the single most seductive error at this level and it
disguises itself as success. You have a read-only oracle (the live printer) and a
re-implementation (the mainline-Klipper port in `mainline_klipper/`). You run a
calibration on the printer, the log matches your port's predicted math to six decimals,
and you are *one keystroke* from writing "port validated." Do not. The printer was
running **Creality's** firmware. The bench just told you your *understanding of the
reference behavior* is correct. It told you **nothing** about whether your port — never
loaded, never executed — reproduces that behavior.

The bench-validation source note (`course/12_bench_validation.md` — a pre-restructure source
note, not this PhD Ch. 12) states the boundary flat-out. Read it with the previous
chapters' discipline in mind:

Source: `course/12_bench_validation.md:117-139`

```text
- A caveat that bit here: **your port is not what the printer runs.** The live K2 Plus
  runs Creality's firmware, so the bench validates the *reference behavior* your port
  targets, not the port itself. Validating the port directly needs a mainline flash
  (a separate, approval-gated tier).

## Working with a slow, single-threaded operator (the printer)
[ … the slow-operator loop, elided — covered in Ch. 6 … ]

## Why read-only is enough (and where it stops)

Read-only logs + config validated the *observational* claims: register values,
recorded compensations, gating behavior, which MCU. What read-only **cannot** do is
prove the *re-implementation* runs correctly — that needs flashing the mainline build
and running it, which is a separate, explicitly-approved bench phase
(`deliverables/bench_validation_plan.md` lays out the tiers). Knowing that boundary —
what the safe channel can and can't prove — is itself part of being honest about the
work.
```

Two sentences carry the whole boundary. *"The bench validates the reference behavior
your port targets, not the port itself."* And: *"Read-only … validated the
observational claims … What read-only cannot do is prove the re-implementation runs
correctly."* Everything else in this chapter is the consequence of taking those two
sentences seriously.

There are, then, **two different artifacts** the word "validate" can attach to, and
conflating them is the failure mode:

- **The reference** — Creality's shipped behavior. This is what the read-only channel
  observes. The bench can validate your *model* of it.
- **The port** — your `mainline_klipper/` re-implementation. The read-only channel never
  sees this run. It can only be validated by **executing it** — which needs a flash.

A green bench run vouches for the first and is *silent* on the second. The Ch. 1
pitfall named this exactly ("Validating the wrong artifact … Confusing the two lets a
green bench run vouch for code the printer never executed"). Here we make it the
organizing principle of the endpoint.

---

## 3. The channel, codified — what authorization actually grants

The read-only channel is not an accident of access; it is a **codified boundary** in the
project's own charter, and the chapter's honesty depends on quoting it exactly rather
than paraphrasing what you "think" you're allowed to do. The rule that defines the
channel:

Source: `CLAUDE.md:161-172` ("When to stop and ask")

```text
## When to stop and ask

Ask the user (do not guess) when:
- The target file is encrypted or otherwise unreadable
[ … two list items elided … ]
- The work would require **writing to / executing commands on / flashing** the live
  printer. NOTE (2026-05-28): **read-only SSH is now authorized** — hostname `k2plus`,
  user `root`, the standard default credentials for this machine type (dropbear);
  reading klippy.log + configs is fine. Gcode execution and firmware flashing still
  require explicit per-step approval.
```

Parse this as a capability statement, because that is what an endpoint declaration needs:

- **Granted, no approval:** read `klippy.log`, read configs. This is the channel that
  validates *observational* claims.
- **Requires per-step approval (a different, narrower channel):** gcode execution. (In
  this project the *user* ran the calibrations; we read the resulting logs — see Ch. 1
  §5, "Know which rung your authorization actually reaches.")
- **Out of reach without explicit approval (the deepest channel):** **flashing.** This
  is the only channel that can carry port-correctness proof — and it is, by charter,
  gated.

So the boundary between DEFERRED and OUT OF REACH is not a judgment call you make in
prose. It is *written down*: anything that needs a flash sits behind an approval gate
the channel does not currently hold. The deliverable's "out of reach" frontier is, in
part, **a direct transcription of the authorization boundary.** That is what makes it
defensible rather than an excuse.

---

## 4. The tiers — a channel ladder for an entire subsystem

Chapter 1 gave you the *authority ladder* for a single claim. The endpoint needs the
same idea applied to the *whole subsystem at once*: a ladder of **channels**, each
proving more than the last, each costing more in risk and approval. The bench-validation
plan lays it out as three tiers, and reading them in order *is* the map from KNOWN
through DEFERRED to OUT-OF-REACH.

**Tier 0 — the read-only oracle. Zero flashing; validates the RE and the one port fix.**

Source: `deliverables/bench_validation_plan.md:104-145`

```text
## Tier 0 — zero flashing, validates the RE + the fall-comp fix (do first)

The stock Creality firmware is the ground-truth oracle. It runs with
`prth_msg_show: True` and emits `logging.info` for the fall-comp transform, so the
inputs and outputs are already in klippy.log — no flashing, no risk.

### 0a. fall_comp closed-loop (validates the one port fix made this round)
[ … the 9×9 mesh + diagonal/axis values, elided … ]
3. (Claude) feed the logged `z_matrix` + `comp_value` through the fixed
   `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py` `_apply_diagonal` /
   `_apply_axis` and confirm the output equals the logged comp'd matrix.
[ … ]
### 0b. Confirm the documented divergences (still no flashing)

- `AUTO_APAX RUN_TYPE=1` → capture `run_cnt=… up_cnt=… up_pas=… down_pas=…` + the
  final `SET_PRESSURE_ADVANCE` line. Confirms the **bisection** (vs my port's
  linear sweep) and the persist-to-`[prtouch default]` behavior.
[ … outlier-reprobe and precise-home items, elided … ]
```

Read what Tier 0 *is*, precisely. The stock firmware is the **oracle** — Creality's own
`logging.info` emits the transform's inputs and outputs into `klippy.log`. The read-only
channel pulls that log. Crucially, note what step 0a.3 validates and what it does **not**:
it feeds the *logged* inputs through *your port's* `_apply_diagonal`/`_apply_axis` and
checks the *output math* matches. That confirms your **transcription of the algorithm** is
faithful. It runs your code on a *workstation*, against logged numbers — it does **not**
run your code *on the printer*. Tier 0 validates the reference and your model of it. It is
mute on port-on-hardware behavior. That muteness is the whole point of needing Tier 1.

**Tier 1 — port bring-up. Flashing, reversible, needs explicit approval.**

Source: `deliverables/bench_validation_plan.md:147-164`

```text
## Tier 1 — port bring-up (flashing, reversible; needs explicit approval)

Validates the part that cannot be checked from stock: the **CS1237 MCU driver**
and the port loading.

Pre-reqs:
- **Full backup of the stock firmware images** (so a reflash-back is always possible).
- Confirm toolhead board link: **USB or CAN** → fills `[mcu nozzle_mcu]` serial path.
- Confirm load-cell pins (template assumes `sclk=nozzle_mcu:PB13, sdo=PB14` from
  `pres_cs0_pin`).

Steps (per `mainline_klipper/INSTALL.md`):
1. Apply `cs1237_load_cell.patch`, build, flash **nozzle MCU only** (main untouched).
2. `LOAD_CELL_DIAGNOSTIC` — samples flow, no overflow warnings.
[ … LOAD_CELL_CALIBRATE / TEST_TAP / G28×20 / BED_MESH_CALIBRATE, elided … ]
```

Tier 1 is where the channel *changes*. The first word that matters is **flashing** — the
exact verb the CLAUDE.md boundary gates. Everything in Tier 1 "validates the part that
**cannot be checked from stock**": the CS1237 MCU driver and the port actually loading.
This is the channel that proves port-correctness — and it is the channel the read-only
session does not hold. (Note "reversible": the `Full backup` pre-req is what makes a
flash an *approved, bounded* action rather than an irreversible one — the difference
between DEFERRED-pending-approval and truly OUT-OF-REACH.)

**Tier 2 — differential acceptance. The real "drop-in" proof.**

Source: `deliverables/bench_validation_plan.md:166-181`

```text
## Tier 2 — differential acceptance

Run identical operations under stock vs the port; diff meshes / probe-Z / PA.
This is the real acceptance test for "drop-in on stock Klipper."

## Open items this validates

| Item | Tier | Oracle |
|---|---|---|
| fall_comp diagonal+axis fix (+ rotate-back dir, resize) | 0a | stock klippy.log |
| apax bisection / persist | 0b | stock AUTO_APAX log |
| outlier criterion (mean±k·std, dead-band floor) | 0b | stock mesh-cal log |
| precise-G28 convergence + max_chps | 0b | stock G28 log |
| CS1237 driver (sensor_cs1237.c) | 1 | flashed nozzle MCU |
| full port drop-in parity | 2 | stock vs port diff |
```

The "Open items this validates" table is the endpoint map in miniature (it is the same
tier+oracle table Ch. 11 §5 uses as its Category-3 resolution map; there it answers "what
graduates this residual," here it answers "which frontier is this claim in"): read the
**Tier** column and you have the frontier classification for every open claim. Items at
Tier 0 are *closable now* through the read-only channel (they become KNOWN once the
oracle log is captured). Items at **Tier 1/2** require a flash — they are **DEFERRED
behind the approval gate**, and until that gate opens, port-correctness is **OUT OF
REACH**. The last row, "full port drop-in parity → Tier 2 → stock vs port diff," *is*
the proof of port correctness, and it sits at the highest, most-gated tier. That
placement is not incidental. It is the structural statement that "the port works" can
only be earned at the channel the read-only session cannot reach.

---

## 5. The KNOWN frontier — what the read-only channel actually proved

Now the payoff: with the channel boundary named, we can list — with confidence and
citations — what the read-only oracle *did* close. These are not hopes; they are claims
where the runtime rung (Ch. 1, Rung 3/4) settled an observational question to 100%.

**The single most valuable bench finding: the CS1237 config bytes.** The whole load-cell
RE rests on getting one register right — the CS1237's `cfg_regs` (rate/gain/channel).
Chapter 4 (Vol 201) read it from the binary; the read-only channel *confirmed the
shipped value on the live device*:

Source: `deliverables/bench_validation_plan.md:29-33`

```text
- **prtouch_v3 config confirmed** exactly matches the deliverable/template:
  `pres_cfg_regs=60`, `pres_cs0_pin=nozzle_mcu:PB13,PB14`,
  `pres_swap_pin=nozzle_mcu:PA15` ↔ `step_swap_pin=!PC7`,
  `pres_tri_hold=4000,10000,500`, `prth_max_chps=8`, `z_offset=.2`,
  fall_comp diagonal (5 vals) + axis (9 vals), `high_low_temp_leveling=True`.
```

`pres_cfg_regs=60` (decimal) is `0x3C`, and the deliverable's §10.3 decodes it
multi-source — the register read from the binary, the datasheet bit-fields, and now the
live config agree:

Source: `deliverables/prtouch_v3.md:452-453`

```text
3. **`cfg_regs=60` bit fields** — RESOLVED (see §4 + `mainline_klipper/docs/cs1237_protocol.md`):
   `0x3C` = REFO=0, SPEED=11 (1280 SPS), PGA=11 (gain 128), CH=00, bit 0=0.
```

That is a textbook KNOWN: three competent sources (binary register decode, datasheet,
live config) agree on one byte. The read-only channel did not *discover* it — the binary
did — but it **removed the last doubt** that the shipped device uses that value. This is
the channel doing exactly the work it is competent for: confirming an *observed value*.

**`z_compensation = bst_zoft = bst_pose − tri_pose` — 169/169 probes (100%).** This was
the project's sharpest runtime confirmation — established in full in Ch. 10 (second-source
closure) and used by Ch. 1 as the canonical "value the binary could never self-confirm." Filed
here as a KNOWN endpoint:

Source: `deliverables/bench_validation_plan.md:83-87`

```text
- **`z_compensation = bst_zoft = bst_pose − tri_pose` — 169/169 probes (100%).** The
  per-probe `z_compensation` field IS `bst_zoft`; the mesh point uses the refined
  `tri_pose` (= raw `bst_pose` − `bst_zoft`). Fully validates the get_bst_time →
  mesh-point refinement chain (and resolves the `get_bst_zoft` math: it's the
  bst_pose−tri_pose delta).
```

**Gating behavior — fall-comp's chamber gate.** The read-only channel proved a *gating*
claim that static reading could only hypothesize: the fall-comp branch is gated on
`chamber_temp_now > start_print_temp`, and that condition is **structurally
unreachable** for a standalone calibration (the 39.58/39.58 chamber sweep that proves it is
Ch. 6 §6's baseline-tracks-the-signal case):

Source: `deliverables/bench_validation_plan.md:88-94`

```text
- **fall-comp gate proven unreachable standalone.** `start_print_temp` re-captures the
  current chamber temp at every cal start — confirmed across 4 chamber states:
  26.6/26.6, 26.6/26.6, 32.83/32.83, **39.58/39.58** (chamber_temp_now / start_print_temp
  always equal). So `chamber_temp_now > start_print_temp` is structurally never true for
  a standalone `BED_MESH_CALIBRATE`. fall-comp is exclusively a print-time feature
  [ … ]
```

**Which MCU owns the load cell.** A clean observational claim the read-only channel
settled — the toolhead link and the MCU each command lands on:

Source: `deliverables/bench_validation_plan.md:24-28`

```text
- **MCU wiring (corrects the config template):** the toolhead board is on an
  **on-board UART**, not USB/CAN. Stock config: `[mcu]` main → `/dev/ttyS2`,
  `[mcu nozzle_mcu]` → **`/dev/ttyS3`**, `[mcu rpi]` → `/tmp/klipper_host_mcu`.
  Both config templates updated to `serial: /dev/ttyS3`.
  MCU fw: nozzle `1.1.0.48-...20241220`, main `K2_1.1.3.2-22-...20260113`.
```

The CS1237 sits on `nozzle_mcu` (confirmed by `pres_cs0_pin=nozzle_mcu:PB13,PB14` above)
— and the read-only channel even **corrected the port template** (USB/CAN → on-board
UART `/dev/ttyS3`). That is the channel earning its keep: an observational fact that
*changed the port*, derived purely from reading config.

**Probe sigma — the repeatability baseline.** The acceptance target for the port's G28
comes from observing the *stock* probe's noise floor:

Source: `deliverables/bench_validation_plan.md:34-37`

```text
- **Stock load-cell probe repeatability baseline:** 90 `probe at 175,175 is z=`
  results across the logs; per consecutive 6-sample burst **σ ≈ 0.008–0.011 mm**
  (span ~0.02–0.045 mm). This is the metric the port's `G28 σ < 0.01 mm` target
  must match — the stock probe sits right at it.
```

Note the boundary even *inside* the KNOWN frontier: this σ characterizes the **stock
probe**. The port's σ target (`< 0.01 mm`, Tier 1 step 5) is set *against* it — but
measuring the **port's** σ needs a flash. The read-only channel gave you the bar, not
the score.

---

## 6. The DEFERRED frontier — understood, not yet bit-reproduced or bench-confirmed

DEFERRED is the frontier that separates a PhD-grade writeup from a 401-grade one. It is
the honest admission "I know the *shape*, I have not closed the *last loop*," with the
loop named precisely. The deliverable's taxonomy (the deep-transcription source note
`course/13_deep_transcription_limits.md`; the in-volume taxonomy is Ch. 11) draws the
sub-kinds:

Source: `course/13_deep_transcription_limits.md:183-186`

```text
- **Recovered shape, numeric repro deferred** — `get_bst_time`. Honest, bounded.
- **Characterized, pending bench** — the `fall_comp` chamber gate; `pa_tune`,
  `outlier_check`, `g28_precise`, and `nozzle_clean` (brush pattern) divergences. Need
  a flashed build to confirm.
```

Two distinct deferrals, two distinct resolution paths:

- **Numeric-repro deferred — `get_bst_time`.** The read-only channel proved the function
  does *nontrivial* processing (not a plain argmin) and even logged the full per-probe
  pipeline — but it did **not** reproduce the number digit-for-digit. From the bench
  plan: "*for one probe `best_indx=53` while the filtered-waveform argmin was 65 … The
  full pipeline (SRC→FTR→best_indx) is logged per-probe … for a future full
  reproduction*" (`deliverables/bench_validation_plan.md:70-74`). The *shape* is KNOWN;
  the *exact numeric transcription* is DEFERRED, with the resolution path explicit (the
  logged SRC/FTR waveforms are sitting in the capture, waiting for the math to be
  reproduced offline). That is honest and bounded — not a gap.

- **Pending-bench (flash) — `fall_comp` firing, `pa_tune`, `outlier_check`,
  `g28_precise`, `nozzle_clean`.** These are *characterized* (the algorithm is read, the
  divergence from the port is documented) but cannot be **confirmed firing** without
  either a print-time capture (fall_comp's chamber gate is print-only — §5) or a flashed
  build (the port's own behavior). The bench plan's own note flags it:
  "*Still NOT runtime-validated: the fall-comp diagonal/axis MATRIX transform firing —
  print-only … The fix itself remains decomp-verified*"
  (`deliverables/bench_validation_plan.md:100-102`). The resolution path is **Tier 0a**
  (capture a print-time fall_comp block) for the reference, then **Tier 1/2** for the
  port. Named, gated, deferred.

The discipline: a DEFERRED item must always carry *what would resolve it*. "Numeric repro
deferred" without "the SRC/FTR waveforms are logged, reproduce offline" is just a TODO.
With it, it is a bounded research statement.

---

## 7. The OUT-OF-REACH frontier — capability and authorization walls

OUT OF REACH is not "we didn't get to it." It is a **structural** wall: the proof needs a
capability the channel cannot carry, or an action the authorization does not permit. There
are two flavors, and both appear in the consolidated Unknowns.

**Static-reach walls (the bytes aren't in the file / not in our possession).** The deep-
transcription chapter names them:

Source: `course/13_deep_transcription_limits.md:200-201`

```text
- **Out of static reach** — absolute flash load addresses for the MCU image; other
  K2-family profiles we don't have firmware for.
```

The MCU image's absolute load addresses cannot be derived from the `.so` or the logs —
they need the linker script or the u-boot config (CLAUDE.md §4 names this; the workflow
recovers a load address "from u-boot config, the linker script in the source dump, or by
analysis"). We have neither, so it is OUT OF REACH *for this channel set*. Likewise, RE on
"other K2-family profiles we don't have firmware for" is walled by **not possessing the
artifact**. Both are honest, both name the missing capability.

**The authorization wall — port correctness needs a flash.** This is the headline
out-of-reach for the whole project, and it is precisely the channel boundary from §3: the
read-only session **cannot** prove the port runs correctly, because proving that requires
*flashing*, which is gated. The consolidated Unknowns even records port-relevant residuals
that the static channel left undetermined:

Source: `deliverables/prtouch_v3.md:435-444`

```text
   - **`CUT_CONT` arg** — PARTIALLY RESOLVED. Format string
     `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` `[STR]` confirms it's an integer gcode arg
     to `AUTO_APAX`. Decomp anchor points
     [ … the result-buffer offset evidence, elided … ]
     `(cut_cont, pas, i)` triples are the per-iteration record). HYPOTHESIS:
     `CUT_CONT` = number of extrusion "cuts" (priming passes) to perform per PA
     candidate; default 0 → single pass. v1 prtouch.py has no apax precedent to
     cross-check against.
```

Note the framing the repo preserves and you must too: `PARTIALLY RESOLVED` with an
explicit `HYPOTHESIS:` tag. The integer-arg fact is KNOWN (the format string proves it);
the *semantics* ("priming passes per PA candidate") is a HYPOTHESIS with the refutation
path stated ("v1 prtouch.py has no apax precedent to cross-check"). That is the
anti-fabrication rule (CLAUDE.md §3, "No 'this probably does X'") executed at the endpoint:
the unknown is *labelled*, not smoothed over.

> **UPDATE (2026-05-29):** `CUT_CONT`'s semantics were later **RESOLVED** — and the
> resolution carries the same lesson as §7a below. `CUT_CONT`→`self.run_cont` is a scalar
> integer = the **number of extrusion/measurement passes**, consumed as `range(self.run_cont)`
> driving an `M82`-extrude loop (`FUN_0011a248` L18913→L18955), also `range(ceil(run_cont/k))`
> (L14096) and reported as `run_cnt=%d`. Critically, the promotion did **not** require the
> missing v1 precedent. It came from a **second independent lane *inside the same source
> class*** — the value's **consumption sites** (the `range()` loop, the `%d` count report,
> the division) — which the bounding-stage read had simply not yet visited; it had read only
> the `gcmd.get_int` *relay*. The lesson for this chapter: **"no second source" is itself a
> claim you must keep testing.** A value's *consumption* site is an independent lane from its
> *definition* site, even when both live in the same binary. The `HYPOTHESIS:` tag above was
> the correct *historical* snapshot of the endpoint at the time — and, as in §7a, it kept the
> slot honest until the real answer (a pass count, not a "priming cut per candidate") could
> land. (Full transcription: deliverable §10.1; the earlier `down_cnt = len(run_cont)-1`
> note was a misread — that `len-1` is on the candidate-PA lists, not `run_cont`.)

And the most instructive out-of-reach of all — the one that is OUT OF REACH *even with all
three channels run* — is `high_low_temp_leveling`'s **true role**. Ch. 1 ranked its arc and
Ch. 7 ran the decisive toggle that settled it (refute → infer → refute → undetermined); here
it is filed at its endpoint, classified honestly:

Source: `course/13_deep_transcription_limits.md:187-197`

```text
- **Role still undetermined after three bench tests — and that's the honest answer** —
  `high_low_temp_leveling`: the binary disproved the two-temperature story; I then
  inferred (decomp + standalone-inert) that it was the *enable gate* for the region-aware
  path. Three experiments said no: standalone cold and hot → inert; and a print with it
  set **False** → regional meshing *still happened identically* (`[5,3,6,4]`), so it
  doesn't gate regional either (`regional_prtouch_switch` does). It has **no observable
  effect on bed meshing in any condition we could create**. [ … ] A confident wrong
  answer would have been worse than this honest one.
```

This is the deepest kind of out-of-reach: not blocked by *access* but by the *channel's
expressive limit*. The mesh log is the only observable the read-only channel exposes for
this flag, and the flag's branch affects "something we never made visible" — something
*outside* what `klippy.log` reports for bed meshing. `UNDETERMINED` is the correct
terminal state, and "*a confident wrong answer would have been worse than this honest
one*" is the chapter's thesis in one line.

---

## 7a. Postscript (2026-05-29): when an honest endpoint reopens

Months of this book ended `high_low_temp_leveling` at `UNDETERMINED`. Then a standing rule
— *"if you have a legitimate chance to figure something out with transcription, always do
it"* — sent us back to the one channel we had not exhausted: a **line-by-line read of both
arms of the branch**, not the mesh log. The role fell out. **`high_low_temp_leveling` is a
probe-traversal-ORDER toggle.** It does not gate leveling and does not change which points
are probed; it picks the serpentine raster *orientation*:

- **Flag false** → Y-major serpentine: outer `range(start_y, end_y+1)`, each row's X
  direction alternating by `row % 2`.
- **Flag true** → reads `self.heater_bed.target_temp` and tests `target_temp < 80`; only
  when that holds does it run the **X-major** serpentine (axes transposed). On a hot bed
  (`≥ 80`) it jumps straight back into the false-arm code.

The decisive two lines (verbatim, `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`):

```c
                                  PyObject_RichCompare(/*target_temp*/, DAT_0015dbe0,0);   // op 0 = Py_LT  → target_temp < 80
  /* … */ iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(pppppppuVar2);
                                  if (iVar3 == 0) goto LAB_000e29a8;                        // bed ≥ 80 → run the IDENTICAL false-arm code
```

and the constant, from module-init `FUN_0001e2cc:161`: `DAT_0015dbe0 = PyLong_FromLong(0x50);` (= **80**).

**This does not falsify §7's thesis — it sharpens it three ways:**

1. **`UNDETERMINED` is scoped to the methods you have exhausted, not a claim of
   unknowability.** We had run three bench tests and a *partial* static read. The honest
   label was correct *at that endpoint*. It was never "the truth is unknowable" — it was
   "the channels I exhausted cannot expose it." A different channel (exhaustive
   transcription) could, and did. **An honest endpoint is provisional with respect to
   method.** Revisit your `UNDETERMINED`s when you acquire a new tool, a new rule, or the
   patience for a read you skipped.

2. **The resolution *vindicated* the refusal to guess.** The real role — probe *order* —
   matched **neither** rejected story: not the two-temperature double-mesh (refuted in
   Ch. 4), not the regional enable-gate (re-inferred then refuted in Ch. 7). Every guess on
   the table was wrong. Had we "smoothed `UNDETERMINED` into a confident answer" — the
   exact failure §6 warns against — we would have shipped a third wrong story. The honest
   `UNDETERMINED` was the *placeholder that kept the slot empty* until the right answer
   could land in it. That is the payoff of Cat-4 discipline, not a refutation of it.

3. **It also explains *why* the channel was blind.** §7 said the branch "affects something
   we never made visible." Now we know exactly what: probe *visit order*. A serpentine and
   its transpose enumerate the **same** set of (x, y) points, so the 81-point grid and the
   regional snap — everything `klippy.log` reports — are invariant to the flag. And on any
   hot-bed leg the true arm *is* the false code. The bench saw nothing because there was
   nothing in *its* observable to see; the only thing the flag can change is the *order*
   probes are taken, which a point-set comparison can never reveal.

The endpoint is now `RESOLVED` (mechanism), with one residual `DEFERRED` bit: a read-only
confirmation would capture `heater_bed.target_temp` at calibrate time to verify which arm
ran. Full transcription: deliverable `prtouch_v3.md` §10 item 7; findings doc §5d. The
taxonomy entry (Ch. 11 §6) is updated to record that this member **moved categories** —
out of "role undetermined after experiments" and into "recovered by a method not yet
applied." Category 4 membership, like every honest endpoint, is itself provisional.

---

## 8. The three frontiers, drawn

```{mermaid}
flowchart TB
    subgraph CH["THE READ-ONLY CHANNEL — what it can / cannot prove"]
        direction LR
        CANPROVE["CAN PROVE (observational claims):<br/>register values · recorded compensations<br/>gating behavior · which MCU · probe σ"]
        CANNOT["CANNOT PROVE (structurally):<br/>that the RE-IMPLEMENTATION runs correctly<br/>— the printer runs Creality's firmware, not the port"]
        CANPROVE -. "channel boundary (CLAUDE.md: read-only OK; flash needs approval)" .- CANNOT
    end

    subgraph KNOWN["KNOWN — multi-source confirmed (the bench closed these)"]
        K1["CS1237 cfg_regs=60=0x3C — binary + datasheet + live config<br/>(the single most valuable bench finding)"]
        K2["z_compensation = bst_zoft = bst_pose − tri_pose — 169/169 (100%)"]
        K3["regional grid-snap [START_X..END_Y]=[5,3,6,4], RE_CNT=4 — byte-identical across runs"]
        K4["MCU mapping: CS1237 on nozzle_mcu (/dev/ttyS3)"]
        K5["probe σ ≈ 0.008–0.011 mm (the STOCK probe — sets the port's bar)"]
    end

    subgraph DEFERRED["DEFERRED — understood, last loop not closed"]
        D1["get_bst_time numeric repro — shape KNOWN, digits deferred<br/>(SRC/FTR waveforms logged → reproduce offline)"]
        D2["fall_comp firing · apax · outlier · g28_precise · nozzle_clean<br/>characterized; pending Tier 0a print-capture / Tier 1 flash"]
    end

    subgraph OOR["OUT OF REACH — needs a capability/authorization we lack"]
        O1["PORT CORRECTNESS — needs a FLASH (Tier 1/2), approval-gated"]
        O2["absolute MCU flash load addresses — not in the .so/logs"]
        O3["high_low_temp_leveling true role — UNDETERMINED<br/>(branch real; effect outside any observable the channel exposes)"]
    end

    CANPROVE ==> KNOWN
    CANPROVE -.->|"observed but loop open"| DEFERRED
    CANNOT ==>|"port-on-hardware lives here"| OOR
    DEFERRED -->|"flash gate opens"| OOR
```

The two heavy edges are the load-bearing claims. `CAN PROVE ⇒ KNOWN`: the read-only
channel's observational competence *is* the KNOWN frontier. `CANNOT ⇒ OUT OF REACH`: the
channel's structural muteness on the running port *is* the headline out-of-reach. The
dotted boundary between `CAN PROVE` and `CANNOT` is the line you must be able to draw on
demand — it is the difference between "the bench validated the reference" and the
forbidden sentence "the bench validated the port."

---

## 9. Recreate-anywhere recipe — declare an honest endpoint

The frontiers are universal; only the channel's instrument changes. For any RE result on
any target:

1. **Name your channel and its competence class.** Read-only SSH here; off-target it might
   be a JTAG trace, an `strace`/`eBPF` capture, a sandbox detonation, a packet capture, or
   printf-instrumentation in a rebuild. Write one sentence: *"this channel can prove
   {observational class}; it is structurally mute on {class}."* If you can't write it, you
   don't yet know your endpoint.
2. **Identify the artifact each claim is about.** The *reference* (what you observed) or
   the *re-implementation* (your port). A channel that observes the reference cannot
   validate the port. Tag every "validate" with which artifact.
3. **Sort every open claim into the three frontiers, with a label and a citation.**
   - **KNOWN** — two *competent* sources agree (Ch. 1: competent, not merely consistent).
     Cite both.
   - **DEFERRED** — understood, loop open. State the *exact* resolution path (which
     capture, which tier, which offline computation). A deferral without a resolution path
     is a TODO, not a frontier.
   - **OUT OF REACH** — name the missing capability or the authorization gate. If it's an
     authorization wall, quote the authorization rule (as §3 quotes CLAUDE.md).
4. **Build the channel ladder for the subsystem** (the tiers): which claims close on the
   cheapest channel, which need the gated one. The tier a claim sits at *is* its frontier:
   cheapest-channel ⇒ closable now; gated-channel ⇒ deferred-behind-approval.
5. **Refuse the seductive conflation.** Before you write any sentence containing "validated,"
   re-check step 2. If the channel never executed the artifact the sentence is about, the
   sentence is false. ("Your port is not what the printer runs.")
6. **Make the boundary a finding.** The last line of an honest endpoint is not the result —
   it is the *map of the result's edges*: what this channel proved, what it deferred and how
   to close it, and what it structurally cannot reach. That map is the contribution.

**What changes off-target.** A target you *own* (you can modify it) unlocks a stronger
channel than read-only: you can flash, patch-to-NOP, or instrument — collapsing many
DEFERRED items into KNOWN. A target you can only *observe* (a remote service, a sealed
device, a sample you may not detonate outside a sandbox) has a *lower ceiling*, and more
of your map is OUT OF REACH — which is fine, *as long as you name the ceiling.* The
frontiers' shape is invariant; the height of the channel boundary is what moves.

---

## 10. Pitfalls

- **"The bench is green, the port works."** The terminal trap. The bench ran *Creality's*
  firmware; your port never executed. The bench validated the *reference behavior your
  port targets*, not the port. Symptom: a validation sentence whose subject is your
  re-implementation and whose evidence is a stock-firmware log. Fix: every "validate" gets
  the artifact tag from §9.2; port-correctness lives at Tier 1/2 behind the flash gate, and
  nowhere else.
- **Treating DEFERRED as KNOWN because the shape is clear.** `get_bst_time`'s *shape* is
  read and the bench even logged its pipeline — but the *number* was never reproduced
  digit-for-digit (one probe: `best_indx=53` vs argmin `65`). "We understand it" is not "we
  reproduced it." Fix: numeric-repro is its own frontier; keep it DEFERRED with the offline
  resolution path named until the digits match.
- **OUT OF REACH used as a synonym for "ran out of time."** Out-of-reach is *structural* —
  a missing capability or a gated authorization — not a scheduling excuse. Symptom: "out of
  reach: didn't finish." Fix: if more time would close it, it's DEFERRED; reserve
  OUT-OF-REACH for walls you cannot cross from this channel (flash gate, absent firmware,
  observable that doesn't exist).
- **Smoothing an UNDETERMINED into a confident answer.** `high_low_temp_leveling` *begged*
  for a tidy "it's the enable gate" — and that inference was wrong twice. The honest
  endpoint is "branch real, effect null in every observable we could create, role
  UNDETERMINED." Fix: when the supreme rungs disagree (Ch. 1) or the channel can't expose
  the effect, *write UNDETERMINED* and the evidence for each refutation. A confident wrong
  answer is worse than a precise honest one.
- **Forgetting to quote the authorization boundary.** If "out of reach" is partly an
  approval gate, paraphrasing it ("flashing seemed risky") makes the boundary a feeling
  instead of a rule. Fix: quote the charter (CLAUDE.md §"When to stop and ask") so the
  DEFERRED/OUT-OF-REACH line is a transcription, not a judgment.
- **A frontier with no citation.** Every KNOWN needs its two sources; every DEFERRED its
  resolution path; every OUT-OF-REACH its missing capability — all *cited to a file you
  read*. An uncited frontier is exactly the "confident fabrication" the series exists to
  prevent.

---

## 11. The closing thesis — the method is the product

The series ends where it must: not with a triumphant "fully reverse-engineered," but with
a defensible map of the work's own edges. The source notes state it, and there is no
better way to say it:

Source: `course/13_deep_transcription_limits.md:203-213`

```text
Writing the unknown down precisely, with what would resolve it, is the last
anti-fabrication rule (Ch. 0): *if blocked, write the blocker — don't guess to fill
space.* A precise unknown is a contribution; a confident fabrication is damage.

---

That's the arc, end to end: artifacts → host code → MCU/ADC → the Cython wall →
Ghidra automation → name recovery → helper resolution → giant functions →
multi-agent verification → re-implementation → live validation → and an honest map of
what's left. The method is the product. Disprove your own readings, cite everything,
and the result is firmware understanding you can actually trust.
```

Read the two sentences that close it. *"A precise unknown is a contribution; a confident
fabrication is damage."* And: *"The method is the product."* The whole nine-year arc — from
unsquashing a firmware image to designing a one-variable bench A/B — converges on this:
the deliverable's value is not the list of things you proved. It is the **trustworthiness**
of the boundary between what you proved, what you deferred, and what you could not reach.
An RE result you can *defend at its edges* is worth more than a longer one you cannot. That
is the terminal skill, and the series closes on it.

---

## 12. Exercise

You have the cited artifacts: `deliverables/bench_validation_plan.md`,
`deliverables/prtouch_v3.md` (the Unknowns section, §10), `CLAUDE.md` (the "When to stop
and ask" boundary), and `course/12_bench_validation.md` / `course/13_deep_transcription_limits.md`.

1. **Draw the channel boundary in one sentence.** Without re-reading §3, write: *"the
   read-only channel can prove ___; it is structurally mute on ___."* Then check it against
   `course/12_bench_validation.md:131-139`. If your "mute on" half doesn't mention the
   re-implementation, you missed the caveat that bites.
2. **Classify a fresh open item.** Take the `outlier_check` divergence (mean±k·std,
   dead-band floor). Find its row in the Tier table (`deliverables/bench_validation_plan.md`
   "Open items this validates"). Which frontier is it in *right now* (read-only channel
   only)? What single capture or action moves it to KNOWN? State the resolution path the way
   §6 does.
3. **Catch the conflation.** Write the *wrong* one-sentence endpoint for the fall_comp fix
   ("the bench validated my port's `_apply_diagonal`…") and then the *right* one. Cite the
   exact Tier 0a step (`deliverables/bench_validation_plan.md:122-124`) that distinguishes
   "validated my transcription of the reference math" from "validated my port running on the
   printer." Name which channel the right sentence's claim needs.
4. **Defend an UNDETERMINED.** For `high_low_temp_leveling`, write the three-line endpoint:
   what is KNOWN (the branch exists — cite Ch. 1 §3), what was refuted (two-temp model;
   enable-gate — cite the `[5,3,6,4]` Run F result), and why the role is OUT OF REACH for
   this channel (the effect is outside any observable `klippy.log` exposes). Argue in two
   sentences why this is a *contribution*, not a failure.
5. **Generalize the boundary.** Pick a target you can only *observe* (a remote API, a sealed
   IoT device). Name its channel, write its "can prove / cannot prove" sentence, and predict
   which class of your claims is forced OUT OF REACH by the channel's ceiling. Then name the
   stronger channel (and its authorization cost) that would move them to DEFERRED.

> **Checkpoint.** You can take a finished RE result, sort every claim into KNOWN /
> DEFERRED / OUT-OF-REACH with a citation and a resolution path for each, name the exact
> boundary your observational channel can and cannot prove across, and refuse the
> conflation that lets a green bench vouch for code that never ran. You can declare *done*
> at an honest endpoint — and you understand why that map of the work's edges is the
> work's highest contribution. *The method is the product.* End of volume; end of series.
