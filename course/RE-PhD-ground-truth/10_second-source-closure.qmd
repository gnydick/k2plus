# RE PhD · Chapter 10 — Second-Source Closure: When the Device Records the Output You Can't Compute

> **Objective.** After this chapter you can (a) close a numeric gap you *cannot* compute
> internally by validating the algorithm's **output** against a runtime trace the device
> emits for free; (b) state, with precision, *which* class of gap this closes — the
> **meaning** of an output — and which it leaves untouched — the **internal numeric path**
> that produced it; and (c) pick the cheap internal-consistency cross-checks (an index that
> indexes a known table back to a reported scalar) that buy you confidence for free. You'll
> watch one gap the binary alone could not settle — `get_bst_zoft` — get **CONFIRMED to
> 100% (169/169)** without ever reproducing the computation, and you'll learn to say so
> honestly: *bracketed, not closed*.

---

## 1. Concept — the flip side of Chapter 9's wall

Chapter 9 ended at an honest wall. `PrtouchPres.get_bst_time` — the 10,144-line
force-waveform trigger extractor — does *nontrivial* processing to pick the contact index:
min-max feature scaling → atan de-rotation → sliding-window min-filter → trimmed-mean
baseline → argmin. We recovered the *shape* of that pipeline and cited every stage, but we
could **not** reproduce its `best_indx` to the sample. The deliverable says so flatly: the
full pipeline "is nontrivial and captured per-probe for a future end-to-end reproduction;
`best_indx` is not a plain argmin" (`deliverables/prtouch_v3.md:566-567`). That residual is
real and it does not go away by re-reading the `.so`.

This chapter is the flip side. When you cannot reproduce the internal numeric path, **ask a
different question**: does the device *log the output* of that path? If it does, you can
validate the output's **meaning** — what the produced number *is*, semantically, in terms
of other logged quantities — even while the computation that produced it stays a black box.
You don't need to reproduce `get_bst_time` to confirm what its *result* means downstream.

The transferable principle: **a value you cannot compute, you may still be able to
define.** Computing `f(x)` means running the algorithm. *Defining* the output of `f`
means proving an equation that relates the output to other observables —
`output == bst_pose − tri_pose`, say — to the last digit, across every sample the device
emits. The second is strictly weaker than the first, and that weakness is the whole point:
it is *achievable when the first is not*, and it is *enough* for a large class of questions
("what does this field mean," "where does it flow," "what does the mesh point store").

And it has a hard boundary you must state every time: **output-meaning validation does NOT
validate the internal numeric path.** It brackets the black box — pins what goes in
(observable) and what comes out (observable, and now *meaningful*) — without opening it.
Chapter 1's ladder told you which rung settles a claim-*class*; this chapter is about
matching a *specific numeric gap* to the source that can settle *it*, and being ruthless
about what "settle" means here.

> **Where this sits relative to the ladder (Ch. 1).** The runtime log was Rung 3: supreme
> for "what value does a field hold." This chapter is Rung 3 used for a sharper purpose —
> not "what value," but "what *relationship* holds between values, to the last digit,
> over the whole population." Same rung, finer instrument.

---

## 2. The gap, stated precisely

Two adjacent numeric facts came out of the giant-function read, and they sat at very
different confidence levels.

**Fact A (the wall, Ch. 9).** `get_bst_time` produces `best_indx`/`best_time` by the
de-rotation pipeline. **Not reproduced numerically.** From the field notes, the pipeline is
demonstrably *not* a plain argmin: for one probe `best_indx=53` while the filtered-waveform
argmin was `65`, and `FTR_TIME[best_indx] ≠ best_time`
(`deliverables/bench_validation_plan.md:70-74`). So you cannot shortcut it.

**Fact B (the gap this chapter closes).** Downstream of `get_bst_time`, the host computes a
per-probe Z refinement called `bst_zoft`. The static read *claimed* an equation:

Source: `deliverables/prtouch_v3.md:560-564`

```text
   `get_bst_zoft` math — **RESOLVED + runtime-validated 2026-05-28**: `bst_zoft =
   bst_pose − tri_pose`, the per-probe Z refinement. Confirmed on the live printer:
   the logged per-probe `z_compensation` field equals `bst_zoft` in **169/169 probes
   (100%)**, and the mesh point stores the refined `tri_pose` (= raw `bst_pose` −
   `bst_zoft`). `tri_time` is a literal `0` (204/204 probes). See
```

Note the structure of Fact B: it is an **equation between three logged quantities**
(`bst_zoft`, `bst_pose`, `tri_pose`) *plus* a fourth that the device emits independently
under a *different name* in a *different log line* (`z_compensation`). That redundancy —
the same number reported twice, once as a probe-step field and once as a human-facing
compensation — is the lever. If the equation and the cross-name identity both hold over the
whole population, the *meaning* is nailed: `z_compensation` (the thing the mesh actually
uses) **is** `bst_pose − tri_pose` (the thing `get_bst_time`'s output feeds). And we got
there without computing `bst_pose` ourselves.

We could not compute the trigger index. We *could* define what the number derived from it
means. That asymmetry is the chapter.

---

## 3. The output the device logs for free

Run a `BED_MESH_CALIBRATE` and the K2 Plus firmware narrates each probe twice. Here is the
verbatim trace for one probe — the first probe of capture `klippy_tail_E.txt`. I show four
consecutive lines so you can see *both* report channels and orient yourself: the
`PROBE_STEP_INFO` pair (internal fields) and the `probe at …` pair (the human-facing
result the mesh consumes).

Source: `scratch/_logs/klippy_tail_E.txt:6-9`

```text
[INFO] 2026-05-28 19:14:06,384 [root] [probe:_handle_homing_move_end:84] [PROBE_STEP_INFO] step_bst_indx=52 step_bst_time=-0.004 tri_pose=0.258 bst_pose=0.278 bst_zoft=0.020 POS=[90.00,132.50,0.2575]
[INFO] 2026-05-28 19:14:06,386 [root] [gcode:respond_info:453] [PROBE_STEP_INFO]step_bst_indx=52 step_bst_time=-0.004 tri_pose=0.258 bst_pose=0.278 bst_zoft=0.020 POS=[90.00,132.50,0.2575]
[INFO] 2026-05-28 19:14:06,388 [root] [gcode:respond_info:453] probe at 90.000,132.500 is z=0.257500 z_compensation=0.020000
[INFO] 2026-05-28 19:14:06,391 [root] [gcode:respond_info:453] probe at 90.000,132.500 is z=0.277500
```

Read the four lines as one event and the gift is obvious:

- **Lines 6–7 (`PROBE_STEP_INFO`).** The *internal* fields, logged twice (once from
  `probe:_handle_homing_move_end:84`, once echoed to the gcode console). They expose the
  exact intermediate quantities the giant function produced for this probe:
  `step_bst_indx=52`, `step_bst_time=-0.004`, `tri_pose=0.258`, `bst_pose=0.278`,
  `bst_zoft=0.020`, and the final `POS=[90.00,132.50,0.2575]`. The device is handing you
  the *inputs and outputs of the very equation* you couldn't compute.
- **Line 8 (`probe at … z_compensation=`).** The *human-facing* result. The mesh point at
  `(90.000, 132.500)` is `z=0.257500` with `z_compensation=0.020000`. This is the number
  the **mesh actually stores and uses** — emitted under a different name, by a different
  code path, than the `PROBE_STEP_INFO` line.
- **Line 9 (the raw `bst_pose`, for free).** `probe at 90.000,132.500 is z=0.277500` — the
  *un-refined* Z, i.e. raw `bst_pose=0.278` rounded into the reported reading. The device
  even logs the before-and-after: `0.277500` (raw) then `0.257500` (refined), the
  difference being exactly `0.020`.

Lay the numbers side by side for this single probe:

| logged field | value | role |
|---|---|---|
| `bst_pose` | `0.278` | raw contact Z (≈ line 9's `0.277500`) |
| `tri_pose` | `0.258` | refined Z (≈ line 8's `z=0.257500`) |
| `bst_zoft` | `0.020` | the refinement: `bst_pose − tri_pose = 0.278 − 0.258` |
| `z_compensation` | `0.020000` | the mesh's compensation — *equals* `bst_zoft` |

`0.278 − 0.258 = 0.020`, and `z_compensation = 0.020000`. The equation **and** the
cross-name identity both hold for this probe. But one probe is an anecdote; a coincidence at
two decimal places is not impossible. The claim is a *population* claim, so we test the
population.

---

## 4. The 100% match — closing the `bst_zoft` meaning

Across four calibrations (cold, bed-hot, chamber 32.8 °C, chamber 39.6 °C) the equation was
checked on every probe the device logged. The result is the closure:

Source: `deliverables/bench_validation_plan.md:83-87`

```text
- **`z_compensation = bst_zoft = bst_pose − tri_pose` — 169/169 probes (100%).** The
  per-probe `z_compensation` field IS `bst_zoft`; the mesh point uses the refined
  `tri_pose` (= raw `bst_pose` − `bst_zoft`). Fully validates the get_bst_time →
  mesh-point refinement chain (and resolves the `get_bst_time` math: it's the
  bst_pose−tri_pose delta).
```

Two distinct facts are settled here, and it's worth separating them the way the deliverable
does:

1. **`z_compensation == bst_zoft`** (the cross-name identity). The mesh's compensation field
   and the `PROBE_STEP_INFO` `bst_zoft` field are the **same number** — confirmed 169/169.
   So when the mesh stores a compensation, it is storing `bst_zoft`. This is a *flow* claim:
   `bst_zoft → z_compensation → mesh`. The log settles it because the two names appear in
   two independent log lines and agree on every probe.
2. **`bst_zoft == bst_pose − tri_pose`** (the equation). The static read's claimed
   definition of `get_bst_zoft` holds to the last logged digit, 169/169. This is the
   *meaning* claim. The number `get_bst_zoft` produces **is** the raw-minus-refined delta.

The same earlier capture had already nailed it on a smaller set, with worked arithmetic you
can check by eye:

Source: `deliverables/bench_validation_plan.md:68-69`

```text
- **`bst_zoft = bst_pose − tri_pose` confirmed** (0.920−0.900=0.020; 0.880−0.875=0.005)
  — resolves the open `get_bst_zoft` math residual (§10.5).
```

`0.920 − 0.900 = 0.020` and `0.880 − 0.875 = 0.005` — both exact. So the field notes'
"RESOLVED + runtime-validated" tag on `get_bst_zoft` (`deliverables/prtouch_v3.md:560`) is
earned: not by reproducing the computation, but by **defining its output** against a trace
the device emits for free.

**The mesh-point storage check — the third leg.** The closure isn't only about the *delta*;
it's about *what the point keeps*. The deliverable states it: "the mesh point uses the
refined `tri_pose` (= raw `bst_pose` − `bst_zoft`)" (`bench_validation_plan.md:84-85`). The
log shows exactly this: line 9 reports raw `0.277500`, line 8 reports the stored
`z=0.257500`, and `0.277500 − 0.020 ≈ 0.257500`. So the point that lands in the mesh is the
**refined** Z, with `bst_zoft` already subtracted. The whole downstream chain —
`get_bst_time` → `bst_pose` → subtract `bst_zoft` → `tri_pose` stored as the mesh point,
with `bst_zoft` surfaced as `z_compensation` — is validated *as a data-flow*, end to end,
without the internal trigger math being reproduced.

The prior chapter notes named this win for what it is:

Source: `course/13_deep_transcription_limits.md:44-51`

```text
## A second-source win: closing `bst_zoft`

The flip side: where the live printer *can* close a gap, use it. We couldn't
reproduce `get_bst_time` numerically, but the printer's logs record the *output*
(`z_compensation`) for every probe. Comparing logged `z_compensation` against
`bst_pose − tri_pose` matched **100%** — so the *meaning* of the output was confirmed
even though the internal numeric path wasn't reproduced. Different sources close
different gaps; reach for the one that fits.
```

That last sentence is the chapter's thesis. **Different sources close different gaps.** The
gap "what does `get_bst_time` compute, step by step" is closed only by reproducing the math
(Ch. 9 — deferred). The gap "what does its *output* mean, and where does it flow" is closed
by the log — and *was*, to 100%.

---

## 5. The series the match actually ran against

The 169/169 figure is a population statistic; here is the raw population it ran against, so
the closure isn't an abstraction. This is the head of one capture's `z_compensation`
series — the human-facing output channel, one line per probe:

Source: `scratch/_logs/highlow_runA_true.txt:2-9`

```text
[INFO] 2026-05-28 18:31:21,480 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=0.172000 z_compensation=0.020000
[INFO] 2026-05-28 18:31:24,437 [root] [gcode:respond_info:453] probe at 175.000,217.500 is z=0.169500 z_compensation=0.020000
[INFO] 2026-05-28 18:31:27,413 [root] [gcode:respond_info:453] probe at 217.500,217.500 is z=0.132000 z_compensation=0.015000
[INFO] 2026-05-28 18:31:30,353 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=0.149500 z_compensation=0.020000
[INFO] 2026-05-28 18:31:33,360 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=0.102000 z_compensation=0.018000
[INFO] 2026-05-28 18:31:36,336 [root] [gcode:respond_info:453] probe at 175.000,132.500 is z=0.162000 z_compensation=0.015000
[INFO] 2026-05-28 18:31:39,219 [root] [gcode:respond_info:453] probe at 132.500,132.500 is z=0.162000 z_compensation=0.018000
[INFO] 2026-05-28 18:31:42,136 [root] [gcode:respond_info:453] probe at 132.500,175.000 is z=0.184500 z_compensation=0.020000
```

Each of these is one probe's *refined* `z` plus the `z_compensation` (= `bst_zoft`) that was
subtracted to get there. Cross-referenced against the matching `PROBE_STEP_INFO` lines (the
`tri_pose`/`bst_pose` pair for the same position), every one satisfied
`z_compensation == bst_pose − tri_pose`. The match isn't a curve fit or a tolerance band —
it is a string-exact, last-digit identity over 169 such rows. That is what "100%" buys you:
not "approximately the delta," but **is the delta**, on every probe the device chose to log.

> **Why string-exact matters more than "close."** A second-source closure is only as strong
> as its discriminating power. If you accept `z_compensation ≈ bst_pose − tri_pose` within
> ±0.005, almost any monotone refinement would pass and you'd have learned little. Demanding
> *exact* equality (to the logged precision) across a heterogeneous population — different
> bed positions, four thermal states, values ranging `0.015`–`0.033` — is what makes the
> match a *proof of meaning* rather than a coincidence. The discriminating power lives in the
> spread of the population, not the number of rows alone.

---

## 6. The cheap internal-consistency wins: an index that indexes back

The output-meaning closure is the headline. But the same `PROBE_STEP_INFO` line carries two
*internal* self-consistency checks that cost nothing and harden the read further. These do
not validate the trigger *math* either — but they confirm the *plumbing* between the fields
is what the static read said it was.

**Check 1 — the index round-trip (`step_bst_indx → STEP_TIME[idx] → step_bst_time`).** The
field note states it as a one-liner:

Source: `deliverables/bench_validation_plan.md:78-79`

```text
- **probe/step indexing confirmed**: `step_bst_indx=52` → `STEP_TIME[52]=-0.0040` =
  reported `step_bst_time`.
```

Walk it against line 6 of the trace (§3): the probe logged `step_bst_indx=52` and
`step_bst_time=-0.004`. The claim is that `step_bst_indx` is an index into the step-MCU's
`STEP_TIME` array, and that `STEP_TIME[52] = -0.0040` — which is *exactly* the reported
`step_bst_time`. The number reported as the scalar `step_bst_time` is literally the
`step_bst_indx`-th entry of the logged `STEP_TIME` series. That is an **index that indexes a
known table back to a reported scalar** — the cheapest, most self-evidently correct kind of
cross-check there is. It confirms the field *is* an array index (not, say, a time in
different units), with no math reproduced.

**Check 2 — the literal-zero `tri_time` (204/204).** The static read claimed
`get_bst_time` emits a *literal* `0` for `tri_time` (`deliverables/prtouch_v3.md:564,658`,
"`tri_time` is a literal `0` (not `pres_time[-1]`)"). The runtime confirms it across every
probe of a larger capture:

Source: `deliverables/bench_validation_plan.md:66-67`

```text
- **`tri_time = 0.000` confirmed in all 204 probe events** — validates the decomp
  finding that `get_bst_time` emits a literal-0 tri_time.
```

204/204 events with `tri_time = 0.000` confirms a structural claim about the *output* of the
giant function — that one of its emitted fields is hard-wired to zero — again without
reproducing the path that produces the *other* fields. A constant is the easiest output to
validate: if the static read says "this field is always 0" and 204 probes agree, the claim
is closed.

Both checks share the chapter's discipline: they validate **outputs and plumbing**, not the
internal numeric trigger path. They are cheap because the device already logged the table
(`STEP_TIME[]`) and the constant (`tri_time`); you only had to *index* and *compare*.

---

## 7. The boundary, drawn — what closes, what stays open

Now the honest part, stated as sharply as Chapter 1 stated `UNDETERMINED`. Two channels run
in parallel: the **un-reproducible internal path** (the black box) and the
**device-logged output** (the trace). Output-meaning validation operates *only* on the
second channel. It confirms what comes out and what it means; it does **not** open the box.

```{mermaid}
flowchart TB
    subgraph BOX["CHANNEL 1 · Internal numeric path — STILL NOT REPRODUCED (Ch. 9 wall)"]
        direction TB
        WAVE["per-probe SRC/FTR waveforms<br/>(logged: PRES_DATA_CH0_SRC_WAVE / FTR_WAVE)"]
        GBT["get_bst_time (10,144 lines)<br/>min-max scale → atan de-rotate →<br/>min-filter → trimmed-mean baseline → argmin"]
        IDX["best_indx (NOT a plain argmin:<br/>best_indx=53 while argmin=65)"]
        WAVE --> GBT --> IDX
    end

    subgraph OUT["CHANNEL 2 · Device-logged output — VALIDATED FOR FREE"]
        direction TB
        PSI["PROBE_STEP_INFO line:<br/>step_bst_indx=52  step_bst_time=-0.004<br/>tri_pose=0.258  bst_pose=0.278  bst_zoft=0.020"]
        ZC["probe at … z=0.257500 z_compensation=0.020000"]
        STT["STEP_TIME[] series (logged)"]
    end

    IDX -. "produces (path opaque)" .-> PSI

    PSI ==>|"bst_zoft == bst_pose − tri_pose : 169/169"| C1["CLOSED: meaning of get_bst_zoft<br/>= raw − refined delta"]
    PSI ==>|"z_compensation == bst_zoft : 169/169"| C2["CLOSED: flow<br/>bst_zoft → z_compensation → mesh point (refined tri_pose)"]
    PSI -->|"step_bst_indx=52"| STT
    STT ==>|"STEP_TIME[52]=-0.0040 == step_bst_time"| C3["CLOSED: step_bst_indx IS an index<br/>(internal self-consistency)"]
    PSI ==>|"tri_time=0.000 : 204/204"| C4["CLOSED: tri_time is a literal 0"]

    GBT x-.-x|"NOT closed by Channel 2"| OPEN["OPEN: how best_indx is computed<br/>(SRC→FTR→derotate→argmin numeric repro)<br/>BRACKETED, not reproduced"]
```

Read the diagram as the chapter's contract. The **double arrows** (`==>`) are what Channel 2
*closes*: the meaning of `bst_zoft`, the flow into `z_compensation` and the mesh point, the
index round-trip, the literal-zero `tri_time`. The **crossed edge** (`x-.-x`) is what
Channel 2 *cannot* touch: the computation inside `get_bst_time`. The dotted "produces (path
opaque)" arrow from `best_indx` into `PROBE_STEP_INFO` is the seam — the output crosses from
the black box into the logged world, and that crossing is exactly where output-meaning
validation can grab it. We bracket the box: we know its inputs (the logged waveforms) and we
now know its outputs *and their meaning*. We have **not** reproduced the function between
them.

The deliverable keeps both halves of this in one breath — the win and the residual — which
is the model for how to write it up:

Source: `deliverables/prtouch_v3.md:565-567`

```text
   `deliverables/bench_validation_plan.md`. (Full get_bst_time waveform pipeline —
   SRC→FTR→atan-derotate→argmin producing `best_indx` — is nontrivial and captured
   per-probe for a future end-to-end reproduction; `best_indx` is not a plain argmin.)
```

"RESOLVED + runtime-validated" for `get_bst_zoft`, and in the *same paragraph* "captured
per-probe for a future end-to-end reproduction" for `get_bst_time`. One sentence closes a
gap; the next names the gap it leaves open. That is not hedging — it is the precise
accounting a PhD-grade writeup owes the reader: **bracketed, not closed.**

---

## 8. Recreate-anywhere recipe — close a gap with the output

The target is specific; the move is universal. When the internal computation is out of
reach, validate the output instead:

1. **Name the gap as a numeric claim, and classify it.** Is it a *computation* claim ("the
   function computes `best_indx` via pipeline P") or a *meaning/flow* claim ("the output `O`
   equals `g(other observables)` / flows to `D`")? Only the second is closeable by output
   validation. If you've conflated them (as is tempting after reading the giant function),
   split them — the computation half stays in Ch. 9's territory.
2. **Find where the device records the output for free.** Logs, debug prints, telemetry,
   a status register, an exported file, a UI readout, network frames. The output you can't
   compute is often *narrated* somewhere because the program has to act on it. (Here:
   `PROBE_STEP_INFO` + `probe at … z_compensation=`.) Prefer a channel that reports the same
   quantity under a *second name/path* — that redundancy is your cross-check (here
   `bst_zoft` vs `z_compensation`).
3. **Write the equation the static read predicted, in terms of *only logged* quantities.**
   If the equation needs a value you can't observe, you can't close it this way — pick a
   different equation or a different output. (Here: `bst_zoft == bst_pose − tri_pose`, all
   three logged.)
4. **Test the equation over the whole population, string-exact.** Not a tolerance band;
   exact equality to the logged precision, across as heterogeneous a population as you can
   capture (here: four thermal states, all bed positions). Report it as a fraction:
   *N/N matched*. The discriminating power is in the population's spread, not just N.
5. **Mine the same record for free internal-consistency checks.** An index field that
   indexes a *logged* table back to a *reported* scalar (`step_bst_indx → STEP_TIME[idx] ==
   step_bst_time`); a field the static read says is constant (`tri_time == 0`, 204/204).
   These cost nothing and harden the plumbing claims.
6. **State the boundary explicitly, every time.** Write the closed claim and the open one in
   adjacent sentences: "output meaning CONFIRMED (N/N); internal numeric path NOT
   reproduced — bracketed." Do not let the green output match imply the computation is
   understood.

**What changes off-target.** The *channels* differ; the *move* is invariant.
- **No logs?** Your output channel might be a register/memory read under a debugger at the
  function's return, a `tracepoint`/`uprobe` on the return value, a packet field, or a file
  the program writes. The equation test is identical.
- **Output not labeled with a friendly name?** You may have to *establish* the output's
  location first (the return register, a struct field) before you can test its meaning —
  that's a structural sub-task (Rung 1), then the meaning test (Rung 3).
- **No second-name redundancy?** You lose the cross-name flow check (here `bst_zoft` ==
  `z_compensation`) and keep only the equation check. Weaker, but often still decisive if the
  population spread is wide.
- **You can run the device but not log it?** Instrument: a build with a print at the return,
  a Frida hook, a hardware-trace trigger. Generating the output trace is itself an
  experiment (Ch. 1's Rung 4 / Ch. 6's stimulus escalation) — but once you have the trace,
  the closure logic here applies unchanged.

---

## 9. Pitfalls

- **Mistaking output-meaning validation for path validation.** The headline trap. "169/169
  matched, so `get_bst_time` is understood" is *false* — what's understood is what its
  *downstream output means*, not how `best_indx` is computed. Symptom: a sentence that says
  the function is "validated" without the words *output* or *meaning*. Fix: the deliverable's
  own pairing — close the meaning, *name the path residual in the next breath*
  (`prtouch_v3.md:560-567`).
- **Accepting "close" instead of exact.** A tolerance band lets too many candidate equations
  pass and dilutes the closure to near-nothing. The 169/169 is a *string-exact* identity
  across a wide population; that's what gives it discriminating power (§5). Symptom: "matches
  within ε." Fix: demand last-digit equality, and *widen the population* to break weak
  hypotheses.
- **One probe is an anecdote.** The single-probe arithmetic in §3 (`0.278 − 0.258 = 0.020`)
  is *suggestive*, not a closure. Two decimal places coinciding once is cheap. The claim is a
  population claim; test the population (169/169, 204/204) before you write CONFIRMED.
- **Forgetting the output and the input may be logged under different names.** The same
  number is `bst_zoft` on the `PROBE_STEP_INFO` line and `z_compensation` on the `probe at …`
  line. Miss that they're the same field and you'll either double-count or fail to spot the
  flow check. Fix: line up *all* the per-event log lines before reasoning (§3 shows four
  lines for one probe deliberately).
- **Validating against the wrong artifact.** As in Ch. 1's closing pitfall: the live K2 Plus
  runs *Creality's* firmware. The `z_compensation` trace validates the *reference behavior*
  (`bst_zoft = bst_pose − tri_pose`) your port must match — it does **not** validate your
  port's `get_bst_zoft` implementation. Confirming the meaning tells you *what to implement*,
  not that you implemented it right; that needs its own check.
- **Treating an index round-trip as proof of the math.** `STEP_TIME[52] == step_bst_time`
  proves `step_bst_indx` is an index into a known table — a *plumbing* fact. It does **not**
  prove how `step_bst_indx` itself was *selected* (that selection is the de-rotation pipeline,
  still open). Keep plumbing checks and computation checks in separate columns.

---

## 10. Exercise

You have the captures (`scratch/_logs/klippy_tail_E.txt`, `scratch/_logs/highlow_runA_true.txt`),
the bench-validation plan, and the deliverable.

1. **Close the meaning by hand for three probes.** In `klippy_tail_E.txt`, take the
   `PROBE_STEP_INFO` lines at L6, L151, and L274 (their values are
   `tri_pose/bst_pose/bst_zoft` = `0.258/0.278/0.020`, `0.280/0.295/0.015`,
   `0.255/0.278/0.023`). For each, compute `bst_pose − tri_pose` and confirm it equals the
   logged `bst_zoft`. Then find the matching `probe at … z_compensation=` line for each
   position and confirm `z_compensation == bst_zoft`. Write the closed claim in one sentence,
   with both the equation and the cross-name identity, and cite the exact lines.
2. **Run the index round-trip.** For the L6 probe, `step_bst_indx=52` and
   `step_bst_time=-0.004`. The bench plan asserts `STEP_TIME[52] = -0.0040`
   (`bench_validation_plan.md:78-79`). State, in one sentence, *what this proves* about the
   `step_bst_indx` field — and, crucially, what it does **not** prove about how index `52` was
   chosen. (Hint: §6, Check 1 vs the §7 boundary.)
3. **Draw the boundary in prose.** Without looking at §7, write two adjacent sentences: one
   that states what the 169/169 match CLOSED, one that states what it leaves OPEN. Then check
   yours against `deliverables/prtouch_v3.md:560-567` — did you keep the win and the residual
   in the same breath, as the deliverable does?
4. **Generalize to a fresh output.** Pick `tri_time == 0` (204/204, `bench_validation_plan.md:66-67`).
   Classify it: is it a *computation* claim or a *meaning/constant* claim? Which channel
   closed it? Could the binary alone have closed it — and if you think yes, explain why the
   runtime confirmation still earns its place (hint: a literal in the decomp is a *structural*
   prediction; 204/204 is the *behavioral* confirmation that the literal is never overwritten
   at runtime).

> **Checkpoint:** you can take a numeric gap you cannot compute, find where the device logs
> the *output* of the path that produced it, and close the output's **meaning** to the last
> digit over the whole population — while stating plainly that the **internal numeric path
> remains bracketed, not reproduced.** Different sources close different gaps; this chapter
> was the one where the device records the answer you couldn't compute, and you learned to
> take exactly as much from it as it actually gives. Next: stepping back from individual
> closures to the discipline that files *every* residual — verified, deferred, undetermined —
> into a precise taxonomy of unknown.
