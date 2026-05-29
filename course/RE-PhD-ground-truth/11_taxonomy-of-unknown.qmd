# RE PhD · Chapter 11 — The Taxonomy of Unknown: Naming What You Don't Know, Precisely

> **Objective.** After this chapter you can take the residual not-knowing in a subsystem
> and **classify every piece of it into a precise category** — *recovered + verified*,
> *recovered shape / numeric repro deferred*, *characterized, pending bench*, *role
> undetermined after experiments*, *located but not transcribed*, and *out of static
> reach* — and write each residual with **exactly the artifact, experiment, or
> transcription that would resolve it**. You'll learn why a mature deliverable does not
> have a vague `TODO`; it has a *taxonomy*, where the category itself carries the
> residual's epistemic status and its resolution path. Writing the unknown precisely is
> the **last anti-fabrication rule**: a precise unknown is a contribution, a confident
> fabrication is damage.

---

## 1. Concept — the `Unknowns` section is a typed structure, not a wishlist

By this point in the volume you have climbed the authority ladder (Ch. 1), isolated one
variable (Ch. 2), read a dependent variable out of a noisy log (Ch. 3), refuted your own
story (Ch. 4), bounded the truth after that refutation (Ch. 5), escalated a stimulus until
even the escalation ran out (Ch. 6), severed a correlation from a cause with a decisive
toggle (Ch. 7), let one logged field overturn a tested algorithm (Ch. 8), hit the
numeric-reproduction wall and marked it `DEFERRED` (Ch. 9), and closed an uncomputable
output's *meaning* against a second source (Ch. 10). Every one of those chapters ended
somewhere. Some ended at CONFIRMED; one at `DEFERRED`; one — `high_low_temp_leveling` —
at UNDETERMINED. The Ch. 10 closures are exactly the "recovered + verified" bucket this
chapter opens with. The question this chapter answers is: **how do you write down all of
those endpoints in a single section a reader can trust?**

The amateur answer is a "TODO" or "Future work" list: a flat bullet list of things that
are vaguely unfinished, with no indication of *why* each is unfinished or *what* would
finish it. That list is useless to the next engineer and dangerous to you, because it
flattens six structurally different kinds of not-knowing into one undifferentiated
shrug. "Numeric repro deferred" (you have the algorithm's shape and could reproduce it
with one more day of arithmetic) and "out of static reach" (no amount of reading the
file you have will ever answer this) are *both* "unknown" — but they are not the same
kind of unknown, and pretending they are misleads everyone, including future-you.

The PhD-grade answer is a **taxonomy**: a small, fixed set of categories, each defined
by a *test* (how many sources support it, of what kind) and each carrying a *resolution
path* (the specific experiment, log, or transcription that would close it). The category
a residual is filed under tells the reader its epistemic status at a glance:

- **`recovered + verified`** is a *fact* — two independent sources agree (the golden
  rule from Vol 101). It is not "unknown" at all; it is in the section only as the
  contrast class, the baseline the other categories are measured against.
- **`recovered shape, numeric repro deferred`** is *honest and bounded* — you know the
  algorithm's structure; you have not re-derived the exact numbers. You could; you
  haven't.
- **`characterized, pending bench`** needs a *flashed build* — you have read the code and
  bounded the behavior, but the confirming observation requires running your
  reconstruction on hardware.
- **`role undetermined after experiments`** is the *hardest and most honest* category —
  you ran the experiments, and the supreme authority for existence (the decompiler) and
  the supreme authority for behavior (the bench) disagree about what matters. You state
  exactly what the residual *is not*, with the evidence for each negation.
- **`located but not transcribed`** is *closeable on demand* — you know the address; you
  simply have not yet copied out the bytes. The resolution is mechanical.
- **`out of static reach`** is a *true boundary* — the information is not in the artifact
  you possess. No effort with this file closes it; a different artifact would.

The transferable principle: **the category is the documentation.** When a residual is
filed correctly, the reader needs no prose to know whether to trust it, build on it, or
go get the missing artifact. The taxonomy *is* the resolution map.

The project states the discipline at its root, as the closing anti-fabrication rule
(`course/13_deep_transcription_limits.md:203-205`):

> Writing the unknown down precisely, with what would resolve it, is the last
> anti-fabrication rule (Ch. 0): *if blocked, write the blocker — don't guess to fill
> space.* A precise unknown is a contribution; a confident fabrication is damage.

And the charter makes the section *mandatory and non-empty* — you are not allowed to
pretend a subsystem is fully mapped when it is not (`course/13_deep_transcription_limits.md:174-177`):

> ## The taxonomy of "unknown"
>
> A mature deliverable distinguishes *kinds* of not-knowing, and the `Unknowns` section
> is mandatory and non-empty unless the subsystem is genuinely fully mapped:

That "mandatory and non-empty" is not bureaucratic. It is the same rule that makes a
scientific paper's *limitations* section mandatory: a writeup that claims no unknowns is
either trivially small or lying. The taxonomy is how you discharge that obligation
without padding — every bullet earns its place by carrying a status and a resolution.

---

## 2. The six categories, verbatim from the source notes

The canonical statement of the taxonomy lives in the deep-transcription chapter. Here it
is in full — the six categories with their defining examples from *this* project — so you
can see how each line carries a *status* and a *resolution*, not just a topic.

Source: `course/13_deep_transcription_limits.md:174-205`

```text
## The taxonomy of "unknown"

A mature deliverable distinguishes *kinds* of not-knowing, and the `Unknowns` section
is mandatory and non-empty unless the subsystem is genuinely fully mapped:

- **Recovered + verified** — algorithm read, two sources agree. (most of the port;
  `PrtouchApax._handle_resault` — host decomp + MCU dict agree on the 3 streams;
  `get_regional_cal_data` — parses slicer `; MINX/…` to region-bound the mesh;
  `cmd_NOZZLE_CLEAR` — heat-bracket + randomized brush, cross-checked against the port.)
- **Recovered shape, numeric repro deferred** — `get_bst_time`. Honest, bounded.
- **Characterized, pending bench** — the `fall_comp` chamber gate; `pa_tune`,
  `outlier_check`, `g28_precise`, and `nozzle_clean` (brush pattern) divergences. Need
  a flashed build to confirm.
- **Role still undetermined after three bench tests — and that's the honest answer** —
  `high_low_temp_leveling`: the binary disproved the two-temperature story; I then
  inferred (decomp + standalone-inert) that it was the *enable gate* for the region-aware
  path. Three experiments said no: standalone cold and hot → inert; and a print with it
  set **False** → regional meshing *still happened identically* (`[5,3,6,4]`), so it
  doesn't gate regional either (`regional_prtouch_switch` does). It has **no observable
  effect on bed meshing in any condition we could create**. Its decomp branch is real but
  affects something we never made visible. The arc: looked-known (two-temp) → refuted →
  re-inferred (gate) → **refuted again** → undetermined. Sometimes the truthful endpoint
  isn't "here's what it does" — it's "here is exactly what it is *not*, and the evidence
  for each." A confident wrong answer would have been worse than this honest one.
- **Located but not yet transcribed** — *(emptied this round; the methodtable→pf
  technique above closes these on demand once you have the project loaded.)*
- **Out of static reach** — absolute flash load addresses for the MCU image; other
  K2-family profiles we don't have firmware for.
```

Read it as a *type system*. Every dash is a category; the parenthetical after each is the
*member list* — the actual residuals from this subsystem filed under that category. Two
things to notice before we walk each one:

1. **The first category is not a residual at all.** "Recovered + verified" is in the
   section as the baseline — it tells the reader "most of the subsystem is *here*, in the
   fact bucket; what follows is the genuinely open margin." A reader who skips it would
   mistake the open margin for the whole subsystem.
2. **Each later category is strictly weaker than the one above, and says so.** "Recovered
   shape, numeric repro deferred" is one rung below verified (you have structure, not
   numbers). "Characterized, pending bench" is one rung below that (you have a
   reconstruction, not a confirmation). "Undetermined after experiments" is the floor of
   *behavioral* knowledge. The last two — "located not transcribed" and "out of static
   reach" — are orthogonal: they are about *access*, not *understanding*.

The rest of this chapter walks each category through its real member, names the test that
files a residual into it, and names the resolution that would graduate it upward.

---

## 3. Category 1 — `recovered + verified`: the fact bucket (two sources agree)

**The defining test.** A residual is filed here when **two independent sources agree** —
the golden rule. This is not "unknown"; it is the contrast class. The taxonomy lists it
so the reader can see the *boundary* between fact and margin.

**The flagship member — `_handle_resault`.** The line in the taxonomy says it crisply:
"`PrtouchApax._handle_resault` — host decomp + MCU dict agree on the 3 streams." The two
sources are (a) the host-side Cython decompilation and (b) the Klipper MCU data
dictionary, and they agree on a non-trivial structural fact: the handler unpacks **three
parallel streams**. The course's own thread registry encodes those three streams as
first-class tracked objects, which is only possible *because* the claim is verified
(`course/threads.yaml:35-45`):

```yaml
  tick_stream:                # the MCU 'ticks' stream -> host print-time list
    color:  "#CC79A7"         # rose
    forms:  ["ticks", "apax_time", "apax_time[ch]"]

  data_stream:                # the MCU 'datas' load-cell samples -> apax_data
    color:  "#E69F00"         # amber
    forms:  ["datas", "apax_data", "apax_data[ch]"]

  espd_stream:                # the MCU 'espds' extruder speeds -> apax_espd
    color:  "#56B4E9"         # sky
    forms:  ["espds", "apax_espd", "apax_espd[ch]"]
```

Each stream has a recovered MCU name (`ticks`/`datas`/`espds`) *and* a host attribute it
lands in (`apax_time`/`apax_data`/`apax_espd`). Two names for one object, from two
sources — that is the signature of a verified fact.

**The other two members** carry the same two-source structure. From the deliverable's
RESOLVED entry (`deliverables/prtouch_v3.md:711-720`):

```text
6. **`get_regional_cal_data` + `cmd_NOZZLE_CLEAR` — RESOLVED (transcribed 2026-05-28).**
   - **`get_regional_cal_data`** (`FUN_000570c0`, nested local of cmd_BED_MESH_CALIBRATE):
     regional model-bounded meshing. Opens the active print's gcode file, parses the
     slicer header comments `; MINX/MINY/MAXX/MAXY =` (`startswith`+`removeprefix`→float,
     L740–1362), clamps to `bed_mesh.mesh_min/max`, recomputes the probe grid, and
     re-issues `BED_MESH_CALIBRATE` restricted to that region (L4029–4035, gated by
     `check_reise`; `PR_ERR_CODE_REGION_G29` on failure). Config:
     `regional_prtouch_switch`/`_percentage`, `need_steady_regional`. **NOW PORTED
     (2026-05-28):** `mainline_klipper/klippy/extras/regional_bed_mesh.py` —
```

The second source for `get_regional_cal_data` is the **live print log** — and notice it
did not merely *agree*, it *corrected* the port (the grid-snap discrimination is Ch. 8's
whole arc; filed here as recovered + verified). From the same entry
(`deliverables/prtouch_v3.md:722-728`):

```text
     calibrate. **PRINT-CONTEXT VALIDATED 2026-05-28 (read-only, live print):** the
     firmware logged `[MINX..MAXY]=[222.88,135.03,240.38,152.53]` →
     `[START_X,START_Y,END_X,END_Y]=[5,3,6,4]` (grid INDICES) and probed the standard grid
     points 217.5/260 × 132.5/175. This **caught + fixed a port bug**: Creality SNAPS the
     box to the enclosing cells of the configured grid (probes a subset of the standard
     points) — it does NOT build a fresh grid like mainline `ADAPTIVE=1`. The port was
     rewritten to grid-snap; a self-test reproduces `[5,3,6,4]` and the exact coords.
```

That is the gold standard of this category: the decomp gave the *shape* (parse headers,
clamp, re-issue), and the log gave the *numbers* (`[5,3,6,4]`), and the disagreement
between an initial reading and the log was *resolved in favor of the log*, then frozen by
a self-test that reproduces the exact indices. **A residual graduates into this category
the moment a second source confirms — or corrects — the first.**

**Resolution path:** none needed. This is the destination, not a residual. The taxonomy
lists it so the reader can size the open margin against the closed core.

---

## 4. Category 2 — `recovered shape, numeric repro deferred`: honest and bounded

**The defining test.** You have read the algorithm's *structure* — its inputs, its
stages, its output — from the decompilation, and you could re-derive the exact numeric
output with more arithmetic, but you have **not** done so. One source (the decomp) gives
you the shape; no second source has yet pinned the numbers. The residual is *bounded*: you
know precisely what is missing (the arithmetic) and that nothing structural is in doubt.

**The member — `get_bst_time`.** Ch. 9 told this residual's whole story (the in-place-mutation
plateau, 2/380, the cost/benefit decline); here we only *file* it. The taxonomy's entry is a
single deliberate sentence: "Recovered shape, numeric repro deferred — `get_bst_time`. Honest,
bounded." The deliverable's residual line for it shows exactly what "shape recovered, numbers
deferred" means in practice (`deliverables/prtouch_v3.md:555-567`):

```text
   Residual: line-by-line transcription of the remaining huge impls (`get_bst_time` arith,
   `cmd_AUTO_APAX` regression details, the Pres/Step `_build_config` and `_handle_resault`
   bodies) — annotated decomp is the source of truth at that scale.
5. **Step-side swap watch** — RESOLVED (see §6c): `prtouch_step_task@00011280` samples on
   `swp_pin==0` and halts; `command_config_prtouch_step@00011014` sets swap as input pull-up.
   `get_bst_zoft` math — **RESOLVED + runtime-validated 2026-05-28**: `bst_zoft =
   bst_pose − tri_pose`, the per-probe Z refinement. Confirmed on the live printer:
   the logged per-probe `z_compensation` field equals `bst_zoft` in **169/169 probes
   (100%)**, and the mesh point stores the refined `tri_pose` (= raw `bst_pose` −
   `bst_zoft`). `tri_time` is a literal `0` (204/204 probes). See
   `deliverables/bench_validation_plan.md`. (Full get_bst_time waveform pipeline —
   SRC→FTR→atan-derotate→argmin producing `best_indx` — is nontrivial and captured
   per-probe for a future end-to-end reproduction; `best_indx` is not a plain argmin.)
```

This entry is a masterclass in honest bounding. Look at what it claims and what it
withholds:

1. **The *shape* is fully named:** the pipeline is `SRC→FTR→atan-derotate→argmin
   producing `best_indx``. You know the stages.
2. **The numeric repro is explicitly *deferred*, not faked:** "Full get_bst_time waveform
   pipeline … is nontrivial and captured per-probe for a future end-to-end reproduction."
   The raw per-probe data is captured; the end-to-end numeric reproduction is future work.
3. **A specific trap is flagged so nobody fakes the numbers later:** "`best_indx` is not a
   plain argmin." This is the single most important word in the entry — it *forbids* the
   tempting shortcut. A lazy reproduction would write `best_indx = argmin(ftr)`. The author
   read enough of the decomp to know that's wrong, and recorded the negation so the
   deferral stays honest.

Notice the contrast with the *sibling* fact `get_bst_zoft`, which sits in the same
neighborhood but is in Category 1: `bst_zoft = bst_pose − tri_pose`, verified
**169/169 probes (100%)** against the live log. The author did not let the verified
sibling's confidence bleed onto the deferred one. `get_bst_zoft` is a fact;
`get_bst_time`'s arithmetic is deferred; they are one line apart in the file and two
categories apart in the taxonomy. That is the discipline.

**Resolution path:** transcribe the `get_bst_time` arithmetic line-by-line from the
annotated decomp (the source of truth at that scale), then reproduce `best_indx` from the
captured per-probe waveforms and confirm it matches the logged values. One more day of
arithmetic against an artifact already in hand — no new access required. That is why this
category is "honest and bounded" and not "out of reach": the *path is fully specified and
internal*.

---

## 5. Category 3 — `characterized, pending bench`: needs a flashed build

**The defining test.** You have read the code and *characterized* the behavior — you can
state what it should do and how it differs from mainline — but the confirming observation
requires running your reconstruction on hardware you have not yet flashed. Static sources
agree on the characterization; only the bench can confirm the *behavior*. The residual is
not in doubt structurally; it awaits the top rung of the authority ladder (Ch. 1) for a
*behavioral* sign-off.

**The members.** The taxonomy lists four: "the `fall_comp` chamber gate; `pa_tune`,
`outlier_check`, `g28_precise`, and `nozzle_clean` (brush pattern) divergences. Need a
flashed build to confirm." Each is a *divergence* — a place where the port deliberately
differs from mainline (or from a naive reading) and where only a flashed A/B settles
whether the difference matters. The bench validation plan files each one against its
**tier and oracle** — i.e. its exact resolution path (`deliverables/bench_validation_plan.md:171-181`):

```text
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

This table *is* the resolution map for Category 3. It is the difference between a TODO and
a taxonomy: every pending-bench residual is mapped to a **tier** (how invasive the test
is — `0a`/`0b` are read-only stock-log captures, `1` needs a flashed MCU, `2` is full
drop-in parity) and an **oracle** (the specific observable that settles it — "stock
klippy.log", "stock AUTO_APAX log", "flashed nozzle MCU"). A reader who wants to close
`outlier_check` knows immediately: it's a Tier-0b test, oracle = "stock mesh-cal log,"
checking the `mean±k·std, dead-band floor` criterion.

The `fall_comp` chamber gate deserves a closer look, because it shows how a residual
*moves* between categories as evidence arrives. It started in Category 3 (characterized,
pending bench), but the gate condition itself was then *proven unreachable standalone* by
the live log (`deliverables/bench_validation_plan.md:88-94`):

```text
- **fall-comp gate proven unreachable standalone.** `start_print_temp` re-captures the
  current chamber temp at every cal start — confirmed across 4 chamber states:
  26.6/26.6, 26.6/26.6, 32.83/32.83, **39.58/39.58** (chamber_temp_now / start_print_temp
  always equal). So `chamber_temp_now > start_print_temp` is structurally never true for
  a standalone `BED_MESH_CALIBRATE`. fall-comp is exclusively a print-time feature
  (start_print_temp set cold at print start, chamber rises over a long enclosed print,
  later re-mesh sees the delta). No standalone cal can trigger it regardless of heating.
```

So the *gate* graduated toward Category 1 (the equality `chamber_temp_now ==
start_print_temp` is verified 4/4 chamber states, the loudest being `39.58/39.58`), while
the *compensation tables it gates* remain Category 3 (the `fall_comp diagonal+axis fix` is
still a Tier-0a item awaiting the stock `klippy.log` oracle). One feature, two residuals,
two categories — file them separately or you mislead.

**Resolution path:** the tier+oracle column. Each member graduates to Category 1 when its
named oracle confirms its characterization on a flashed (or, for read-only items, a
stock-log) run.

---

## 6. Category 4 — `role undetermined after experiments`: the hardest, most honest bucket

**The defining test.** You ran the experiments. The decompiler — supreme for *existence* —
proves a branch is unmistakably *there*. The bench — supreme for *behavior* — shows the
branch has **no observable effect** under every condition you could create. The two
supreme authorities disagree about what matters, and that disagreement is *not* resolvable
by trying harder with either one. You file the residual here and you write **exactly what
it is NOT**, with the evidence for each negation.

**The member — `high_low_temp_leveling`.** This is the residual the entire PhD volume was
built around — Ch. 1 (ladder), Ch. 4 (refute the two-temp story), Ch. 5 (bound it), Ch. 6
(escalate cold→hot), and Ch. 7 (the decisive toggle that produced `[5,3,6,4]`) each took one
act of its arc; the job *here* is only to file the endpoint, not re-run it. The taxonomy's
entry gives the four-act history in full (`course/13_deep_transcription_limits.md:187-197`):

```text
- **Role still undetermined after three bench tests — and that's the honest answer** —
  `high_low_temp_leveling`: the binary disproved the two-temperature story; I then
  inferred (decomp + standalone-inert) that it was the *enable gate* for the region-aware
  path. Three experiments said no: standalone cold and hot → inert; and a print with it
  set **False** → regional meshing *still happened identically* (`[5,3,6,4]`), so it
  doesn't gate regional either (`regional_prtouch_switch` does). It has **no observable
  effect on bed meshing in any condition we could create**. Its decomp branch is real but
  affects something we never made visible. The arc: looked-known (two-temp) → refuted →
  re-inferred (gate) → **refuted again** → undetermined. Sometimes the truthful endpoint
  isn't "here's what it does" — it's "here is exactly what it is *not*, and the evidence
  for each." A confident wrong answer would have been worse than this honest one.
```

The defining feature of this category is that the entry is a list of **negations, each
with evidence**, not a single positive claim. Read what the deliverable actually asserts
about `high_low_temp_leveling` — it is a chain of "it is NOT X, and here is why"
(`deliverables/prtouch_v3.md:742-760`):

```text
7. **`high_low_temp_leveling` — port model REFUTED (2026-05-28).** The port
   `high_low_temp_leveling.py` implemented a two-temperature double-mesh + delta. The
   decomp does NOT support it: `high_low_temp_leveling` has one consumer,
   `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), read once as a boolean at decomp L13010 /
   py L1857; that function does **no** bed-temp-setting (no M190/M140/SET_HEATER/
   TEMPERATURE_WAIT, no `heater.set_temp`) and **no** second mesh pass — it only reads
   `heater_bed.target_temp` for the fall_comp gate. Bounded via decomp + shipped config:
   it's a boolean MODE flag (default True, set True on K2 Plus
   `config/F008_CR0CN240319C13:350`, in the fall_comp/regional cluster); the conditional
   (py source 1857→1864→1866) operates on mesh Y-bounds (`start_y`/`end_y`) and a modulo
   (`x % CONST`, probe-row/region selection) — i.e. a single-pass probe-region selector,
   NOT a two-temperature mesh. Port header flags HYPOTHESIS-grade.
   **BENCH A/B (2026-05-28, read-only): the flag is INERT in a cold standalone
   `BED_MESH_CALIBRATE`.** True vs False (config verified, `FIRMWARE_RESTART` between)
   gave an identical 81-point grid, identical center-out probe order, statistically
   identical compensation (mean 0.01863 vs 0.01817 mm = 0.46 um, per-point direction
   balanced 29:32 = run-to-run noise), and identical log structure (no `high_low`/region
   marker). So the branch gates on a condition absent in a cold standalone cal
   (print-temp bed/chamber and/or `regional_prtouch_switch`, commented out here).
```

Every clause is a falsification with a citation: it is **NOT** a two-temperature mesh
(no `M190`/`M140`/`heater.set_temp`, no second pass); it is **NOT** observable in a cold
standalone cal (mean `0.01863` vs `0.01817`, 0.46 µm, balanced 29:32 — run-to-run noise);
and the final negation — that it does **NOT** gate the regional path — was settled by the
decisive Run F (`scratch/transcriptions/workflow_findings_2026-05-28.md:455-460`):

```text
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4` (byte-identical to the True run).
Capture `scratch/_logs/highlow_runF_false_print.txt`. CONCLUSION: **`high_low_temp_leveling`
does NOT gate regional meshing** — `regional_prtouch_switch` (default True) is the driver.
Combined with the standalone-inert result, high_low has **no observable effect on bed
meshing in ANY tested condition** (standalone cold/hot, or print True/False); its real
role is **UNDETERMINED** (its decomp branch affects something not visible in the mesh).
```

This is the category's whole lesson. The honest endpoint is not "here is what it does."
It is **"here is exactly what it is *not*, and the evidence for each"** — plus the residual
positive fact that survives all the negations: *the branch is real (decomp L13010/L13048),
and it affects something not visible in the mesh.* `UNDETERMINED` is the correct terminal
state when the supreme authority for existence and the supreme authority for behavior
disagree about what matters. A confident wrong answer ("high_low gates regional") would
have been *worse* than this — it would have been a fabrication, and it would have shipped a
bug (the port did initially gate on it; the findings doc records the correction:
"`regional_bed_mesh.py` now gates on `regional_prtouch_switch` only").

**Resolution path:** unlike the other categories, this one's resolution is *not* simply
"more of the same stimulus." Ch. 6 exhausted cold, hot, and real-print stimuli. Closing it
would require either (a) finding the *other* subsystem the branch affects (it manipulates
`start_y`/`end_y` and a modulo — perhaps it touches an observable outside bed meshing,
which the bench never measured), or (b) a *modify-the-target* experiment (patch the branch
to NOP and diff every observable), which the project's read-only authorization forbids. The
honest residual names both, and stops.

> **UPDATE (2026-05-29) — this member moved out of Category 4.** A later session
> resolved `high_low_temp_leveling` (full mechanism in Ch. 12 §7a): it is a
> **probe-traversal-ORDER toggle** (Y-major vs X-major serpentine; the true arm gated on
> `heater_bed.target_temp < 80`, else it runs the identical false-arm code). Three lessons
> land on *this* chapter:
>
> 1. **The resolution path was a third option neither (a) nor (b) above.** I listed "find
>    the other observable" and "NOP-patch (forbidden)." The answer was *neither*: it was a
>    more thorough **transcription of evidence already in hand** — reading both branch arms
>    line-by-line instead of inferring from the bounding-stage skim. The resolution-path
>    list at an honest endpoint is itself fallible; "read what you already have, harder" is
>    a path worth always adding. (This member therefore migrated toward Category 5 —
>    *located but not transcribed* — once we admitted the branch had been located but never
>    fully read.)
> 2. **The honest residual above was directionally wrong but the discipline was right.** I
>    wrote that the branch "affects something not visible in the mesh" and guessed it
>    "manipulates `start_y`/`end_y` and a modulo … perhaps touches an observable outside
>    bed meshing." It *does* touch `start_y`/`end_y` and a modulo — but the modulo is `% 2`
>    (a direction-parity test, not a region selector), and the effect is probe *order*,
>    which is invisible to a point-set comparison precisely *because* it stays inside bed
>    meshing. The residual correctly refused to assert what it does; it only mis-guessed the
>    flavor of invisibility.
> 3. **Category 4 membership is provisional.** `UNDETERMINED` was the correct verdict for
>    the evidence then exhausted, and — critically — the recovered role (probe *order*)
>    matched **neither** rejected story, so any earlier confident guess would have shipped a
>    *third* wrong answer. The honest endpoint was the placeholder that kept the slot open
>    for the truth. An entry can leave this bucket; that is a feature of the taxonomy, not a
>    defeat of it.

---

## 7. Category 5 — `located but not transcribed`: closeable on demand

**The defining test.** You know the *address* of the answer — you have located the function
or the table — but you have not yet copied out and transcribed its bytes. The resolution is
purely *mechanical*: open the file at the address and read. No new access, no experiment, no
arithmetic insight — just the transcription work.

**The member.** The taxonomy's entry is short, and informative precisely *because* it is
short (`course/13_deep_transcription_limits.md:198-199`):

```text
- **Located but not yet transcribed** — *(emptied this round; the methodtable→pf
  technique above closes these on demand once you have the project loaded.)*
```

"Emptied this round" is itself a status: there are currently *no* residuals in this
category, because the method-table→`__pyx_pf` navigation technique (the subject of the
401 volume) closes them deterministically once the project is loaded in Ghidra. The
deliverable's address map is the *proof* that these are merely located-not-transcribed and
not out-of-reach — every public method has a known impl address
(`deliverables/prtouch_v3.md:548`):

```text
     giants (`cmd_AUTO_APAX` 27,874 lines, `PrtouchPres.get_bst_time` 10,144 lines,
```

A 27,874-line `cmd_AUTO_APAX` impl whose *address is known and whose anchor points are
catalogued* (`CUT_CONT at L1003-1158, sys_pavl at L3748-9002, apa_limt at L11342-17685`,
per `deliverables/prtouch_v3.md:542`) is *located*. The line-by-line transcription of its
regression details is *not done*. That is precisely this category: the work is bounded and
mechanical, and the deliverable says so rather than pretending it's finished.

> **UPDATE (2026-05-29):** doing exactly that transcription, on this same impl, is what
> resolved the once-open `CUT_CONT` semantics (the Exercise §12 item 1 below). `CUT_CONT`→
> `self.run_cont` is a scalar pass count, *consumed* at the `range(self.run_cont)` `M82`-extrude
> loop (`FUN_0011a248` L18913→L18955) — sites reached by reading further into the catalogued
> giant, not by acquiring a new artifact. The lesson cuts straight to Category 5: a value's
> *consumption* sites are an independent triangulation lane from its *definition* site, and they
> were sitting in a file already in hand — exactly the "located but not transcribed" promise that
> the bytes are *there*. Full mechanism: PhD Ch. 12 §7; deliverable §10.1.

**Resolution path:** open the annotated decomp at the catalogued address and transcribe. On
demand. The reason this category can be "emptied" is that, unlike Category 6, *nothing is
missing* — the bytes are in a file you already have.

---

## 8. Category 6 — `out of static reach`: a true boundary

**The defining test.** The information is **not in the artifact you possess**. No amount of
reading, transcribing, or arithmetic on *this* file will produce it. Closing it requires a
*different artifact* — a linked image you don't have, another printer's firmware you never
pulled. This is a *boundary*, not a deferral: it is honest to name it and stop.

**Member A — absolute MCU flash load addresses.** Everything in the MCU-side analysis is
`.o`-relative because the `.o` is a *pre-link* relocatable; absolute flash addresses only
exist *after* linking, in an artifact the project didn't analyze
(`deliverables/prtouch_v3.md:591-593`):

```text
7. **Absolute flash addresses** — all addresses here are `.o`-relative (pre-link); map to flash
   by analysing the linked `noz0` image if absolute addresses are needed. Not on the critical
   path for the mainline integration.
```

This is the textbook shape of an out-of-static-reach residual. It names *why* the
information is absent (the `.o` is pre-link, so absolute addresses are not yet assigned),
names the *artifact that would supply it* (the linked `noz0` image), and names *why it
doesn't matter for the goal* (off the critical path for the mainline port). That last
clause is what distinguishes a true boundary from a blocker: a boundary you can *cross*
later if a future goal needs it, by going to get the named artifact.

**Member B — other K2-family profiles without firmware.** The taxonomy names it directly:
"other K2-family profiles we don't have firmware for." The deliverable shows the *positive*
boundary — the exhaustive list of profiles you *do* have, which by complement defines the
ones you don't (`deliverables/prtouch_v3.md:416-419`):

```text
     printer.cfg in `rootfs/usr/share/klipper/config/` (F008, F008_CR0CN240319C13,
     F008_CR0CN240319C13_1, F012_CR0CN200400C10, F021_CR0CN200400C10, F025_CR0CN200400C10,
     F037_CR5NN251101C10, F038_CR4SNF038C01, GS_01_CR4CU220812S12, GS_03_CR0CN240319C13,
     GS_04_CR0CN200400C10, K1C_CR4CU220812S12, K1_CR4CU220812S{10,11,12}, K1_MAX_CR0CN240110C10,
```

The discipline here is that the boundary is *drawn precisely*: claims are made over the
profiles in the rootfs you unpacked (the `apa_limt`/`apax_sys_pavl` grep was exhaustive
over *these*), and any profile not in that list is explicitly out of reach. You did not
generalize past your evidence; you named the edge of it.

**Resolution path:** acquire the missing artifact. Pull and link the `noz0` image for the
flash addresses; obtain another K2-family unit's firmware for its profile. The resolution
exists — it is just *external* to the files you have. That externality is exactly what
makes it Category 6 and not Category 5.

---

## 9. The taxonomy, drawn

The tree below is the decision procedure: for each residual, the *test* (how many sources,
of what kind) routes it to a category; each category names its **example residual from this
project** and its **resolution path** (the experiment or transcription that graduates it
upward).

```{mermaid}
flowchart TB
    R["A residual:<br/>something not fully known<br/>about the subsystem"]

    R --> Q1{"Do TWO independent<br/>sources agree?"}
    Q1 -->|yes| C1
    Q1 -->|no, one source| Q2{"Is the open part<br/>STRUCTURE or NUMBERS?"}

    C1["<b>1 · RECOVERED + VERIFIED</b><br/>(the fact bucket / baseline)<br/>e.g. _handle_resault (decomp+MCU dict, 3 streams);<br/>get_regional_cal_data; cmd_NOZZLE_CLEAR;<br/>get_bst_zoft (169/169 probes)<br/><i>resolution: none — this is the destination</i>"]

    Q2 -->|"shape known,<br/>numbers not re-derived"| C2
    Q2 -->|"behavior characterized,<br/>needs hardware"| Q3{"Did we already RUN<br/>the experiments?"}

    C2["<b>2 · RECOVERED SHAPE,<br/>NUMERIC REPRO DEFERRED</b><br/>e.g. get_bst_time (SRC→FTR→atan→argmin;<br/>'best_indx is NOT a plain argmin')<br/><i>resolution: transcribe the arithmetic<br/>from the annotated decomp — internal, 1 day</i>"]

    Q3 -->|"no — bench not run yet"| C3
    Q3 -->|"yes, and supreme authorities<br/>DISAGREE on what matters"| C4

    C3["<b>3 · CHARACTERIZED,<br/>PENDING BENCH</b><br/>e.g. fall_comp tables; pa_tune (bisection);<br/>outlier (mean±k·std); g28_precise; nozzle_clean<br/><i>resolution: tier + oracle table —<br/>stock klippy.log / flashed nozzle MCU</i>"]

    C4["<b>4 · ROLE UNDETERMINED<br/>AFTER EXPERIMENTS</b><br/>e.g. high_low_temp_leveling<br/>(refute→infer→refute→undetermined;<br/>branch real, effect null [5,3,6,4])<br/><i>resolution: find the other observable,<br/>or NOP-patch (read-only forbids)</i>"]

    R --> Q4{"Is it an ACCESS gap,<br/>not an understanding gap?"}
    Q4 -->|"address known,<br/>bytes not copied"| C5
    Q4 -->|"info not in THIS artifact"| C6

    C5["<b>5 · LOCATED,<br/>NOT TRANSCRIBED</b><br/>e.g. cmd_AUTO_APAX regression details<br/>(addr+anchors catalogued, 27,874 lines)<br/><i>resolution: open at the address and read —<br/>mechanical, on demand (currently emptied)</i>"]

    C6["<b>6 · OUT OF STATIC REACH</b><br/>e.g. absolute MCU flash addresses (.o pre-link);<br/>K2-family profiles we lack firmware for<br/><i>resolution: acquire a DIFFERENT artifact —<br/>linked noz0 image / other unit's firmware</i>"]
```

The tree has two entry questions because the categories split along two independent axes:
**Categories 1–4** are about *depth of understanding* (verified → shape → characterized →
undetermined), routed by "how many sources, of what kind." **Categories 5–6** are about
*access* (you have the bytes vs. you don't), routed by "is the missing thing in this
artifact." A residual can in principle be deep-understood *and* access-limited; you file it
under whichever axis is the *binding constraint* — the thing actually stopping you.

---

## 10. Recreate-anywhere recipe — build a taxonomy of unknown for any subsystem

The members are K2-Plus-specific; the procedure is universal. To turn a `TODO` list into a
typed taxonomy for *any* RE target:

1. **Enumerate every residual.** Sweep the deliverable and your notes for every claim that
   is not flatly CONFIRMED. Include the ones you *think* are done — a verified claim still
   gets filed (Category 1) as the baseline.
2. **For each residual, ask the two routing questions in order.**
   - *Understanding axis:* How many independent sources support it, and of what kind?
     Two agree → Category 1. One source, shape only → Category 2. Characterized but the
     confirming observation needs hardware → Category 3. Experiments run and the supreme
     authorities disagree → Category 4.
   - *Access axis:* Is the missing thing in an artifact you already have? Address known,
     bytes not copied → Category 5. Not in your artifact at all → Category 6.
   - File under the **binding constraint** — the axis that's actually stopping you.
3. **Write each residual as `status + resolution`, never as a bare topic.** The category
   supplies the status; you supply the *one specific thing* that closes it — a named
   experiment, a named oracle/log, a named address to transcribe, or a named artifact to
   acquire. "Investigate X" is banned; "X closes when stock `klippy.log` shows Y" is the
   form.
4. **For Category 4, write the negations, not a positive.** State what the residual *is
   NOT*, each with its evidence citation, plus the residual positive fact that survives
   (here: "the branch is real and affects something not visible in the mesh"). Resist the
   pull to convert UNDETERMINED into a confident guess.
5. **Make the section mandatory and non-empty.** If you can fill no category but 1, your
   subsystem may be genuinely complete — or, far more likely, you have not looked hard
   enough at the margin. A no-unknowns writeup is a red flag, not a trophy.

**What changes off-target.** The *categories* are stable across targets; their *instruments*
change. Category 3's oracle is a `klippy.log` here; for a kernel driver it's a `dtrace`
probe, for malware a sandbox detonation log, for a game an instrumented replay. Category
6's "different artifact" is a linked `noz0` image here; elsewhere it's a memory dump you
can't capture, a server-side binary you can't pull, or a hardware register you can't read.
Category 4 only *exists* if you can run experiments at all — on a pure static engagement
(no live target), the floor of behavioral knowledge is INFERRED (Ch. 5), and Category 4
collapses into "characterized, no bench possible." The shape of the tree is invariant; the
leaves are yours to fill from your own evidence.

---

## 11. Pitfalls

- **The undifferentiated `TODO`.** The most common failure: a flat "Future work" bullet
  list that mixes a one-day arithmetic transcription (Cat 2) with a fundamentally
  unanswerable behavioral question (Cat 4) with a missing-artifact boundary (Cat 6).
  Symptom: every bullet starts with "investigate" or "TBD." Fix: route each through §10
  step 2 and append its resolution. If you can't name the resolution, you haven't
  understood the residual well enough to list it.
- **Letting a verified sibling's confidence bleed onto a deferred one.** `get_bst_zoft` is
  verified 169/169; `get_bst_time`'s arithmetic is deferred. They are one line apart in the
  deliverable. The pull to write "and `get_bst_time` is therefore also solid" is real and
  wrong. Fix: each residual is filed on *its own* evidence, never by adjacency.
- **Faking the deferred numbers (Cat 2 → fabrication).** The whole point of "numeric repro
  deferred" is that you have *not* re-derived the numbers. Writing `best_indx =
  argmin(ftr)` to "complete" it is a fabrication — and the deliverable pre-empts it
  explicitly: "`best_indx` is not a plain argmin." Fix: record the *negation* that forbids
  the shortcut, and leave the number deferred.
- **Converting UNDETERMINED into a confident guess (Cat 4 → damage).** This is the costliest
  pitfall, because the structural read is so clean that a positive behavioral claim *feels*
  earned. The project shipped this bug once (the port gated on `high_low_temp_leveling`)
  and had to correct it. Fix: a behavioral verb (*gates, restricts, fires*) on a Cat-4
  residual requires a runtime rung that *isolated the variable* — which, for this residual,
  every experiment refuted. UNDETERMINED is the answer.
- **Confusing "located not transcribed" (Cat 5) with "out of reach" (Cat 6).** A 27,874-line
  function whose address and anchors are catalogued is Cat 5 — closeable on demand. An
  absolute flash address that only exists after a link you didn't perform is Cat 6 — needs a
  different artifact. The test: *is the answer in a file you have?* If yes, Cat 5; if no,
  Cat 6. Filing a Cat-5 as Cat-6 makes you give up on work you could do today; filing a
  Cat-6 as Cat-5 makes you promise work you can't actually do.
- **An empty `Unknowns` section.** Mandatory and non-empty (the charter). A subsystem with
  *no* residuals is almost always a subsystem you stopped examining too early. Fix: if you
  can only fill Category 1, look again at the margin — the deferred arithmetic, the
  pending-bench divergences, the absolute addresses you never linked. They are there.

---

## 12. Exercise

You have the deliverable (`deliverables/prtouch_v3.md`), the bench validation plan
(`deliverables/bench_validation_plan.md`), the findings doc
(`scratch/transcriptions/workflow_findings_2026-05-28.md`), and the canonical taxonomy
(`course/13_deep_transcription_limits.md:174-205`).

1. **Classify a fresh residual.** Open the deliverable's Unknowns §10.1 and read the
   `CUT_CONT` entry (`deliverables/prtouch_v3.md:435-444`). It is marked "PARTIALLY
   RESOLVED." Route it through §10 step 2: which axis is the binding constraint? Which of
   the six categories does it land in? Defend your answer with the entry's own words — note
   especially the sentence "v1 prtouch.py has no apax precedent to cross-check against"
   (`deliverables/prtouch_v3.md:443-444`) and the findings-doc confirmation that the
   semantic role is "HYPOTHESIS … unchanged … Remains PARTIALLY RESOLVED"
   (`scratch/transcriptions/workflow_findings_2026-05-28.md:468-471`). What single resolution
   would graduate it upward — and which category would it graduate *to*?
   > **UPDATE (2026-05-29) — this residual was since RESOLVED; the exercise stands as the
   > snapshot at the time.** `CUT_CONT`'s semantics are now confirmed (PhD Ch. 12 §7;
   > deliverable §10.1): `CUT_CONT`→`self.run_cont` is a **scalar integer pass count**,
   > consumed as `range(self.run_cont)` driving the `M82`-extrude loop (`FUN_0011a248`
   > L18913→L18955) and reported as `run_cnt=%d` — *not* "priming cuts per PA candidate."
   > The grading lesson for *this* exercise: the answer you would have defended above keyed
   > the verdict to a **missing artifact** ("v1 prtouch.py has no apax precedent"). But "no
   > second source" was itself a claim that had not been fully tested — the residual closed
   > with **no v1 precedent at all**, from a second *lane* already in hand: the value's
   > *consumption* sites (the `range()` loop, the `run_cnt=%d` count report, the
   > `range(ceil(run_cont/k))` division) are independent triangulation against its
   > *definition* site (the `gcmd.get_int` relay), even though both live in the same binary.
   > So the real resolution was **Cat-5 transcription** of code you already possessed, and
   > the residual graduated to *recovered + verified* (Cat 1) — not a Cat-6 wait for the v1
   > artifact. (Aside: the older note that `run_cont` is a list with `down_cnt =
   > len(run_cont) - 1` was a misread; `run_cont` is the scalar pass count, and the `len-1`
   > sorting is on the separate up/down candidate-PA lists.)

2. **Find a residual that moved between categories.** The `fall_comp` chamber gate started
   as Cat 3 (characterized, pending bench) and its gate condition graduated toward Cat 1
   (verified) via the live log (`deliverables/bench_validation_plan.md:88-94`). Write the
   "before" and "after" taxonomy lines for *just the gate condition*
   `chamber_temp_now == start_print_temp`, and state the single observation
   (`39.58/39.58`) that moved it. Then explain why the *compensation tables* the gate
   guards did **not** move with it — and what category they remain in (cite the tier+oracle
   row, `deliverables/bench_validation_plan.md:175`).

3. **Write a Category-4 entry from scratch, as negations.** Suppose a future engineer
   discovers a second config flag in the same cluster as `high_low_temp_leveling` whose
   role is also undetermined after a cold/hot A/B. Using the `high_low_temp_leveling`
   deliverable entry (`deliverables/prtouch_v3.md:742-760`) as your template, draft a
   three-line Category-4 residual for it: state what it is *NOT* (two negations, each with
   a placeholder citation), the residual positive fact that survives, and the resolution
   path that read-only access forbids. Then state, in one sentence, why a confident
   positive claim here would be "damage, not contribution."

4. **Audit the section for the empty-Unknowns red flag.** Count how many of the six
   categories are *currently populated* in the canonical taxonomy
   (`course/13_deep_transcription_limits.md:179-201`). One is explicitly "emptied this
   round" — which, and why is *stating* it emptied (rather than omitting it) the correct
   move? Argue whether a subsystem that populated *only* Category 1 should be trusted.

> **Checkpoint:** you can take a subsystem's residual not-knowing, route every piece of it
> through the two-axis test into one of six categories, and write each as a *status +
> resolution* pair — including the hardest, most honest one, where the answer is a list of
> precise negations and the terminal label is `UNDETERMINED`. You have internalized the last
> anti-fabrication rule: a precise unknown is a contribution; a confident fabrication is
> damage. This is the honest endpoint the whole volume was climbing toward — the
> deliverable's `Unknowns` section is not where the work ran out, it is where the work
> earned the reader's trust. Next, the final chapter folds these six categories into the
> three frontiers — KNOWN / DEFERRED / OUT-OF-REACH — and names the channel boundary that
> separates them.
