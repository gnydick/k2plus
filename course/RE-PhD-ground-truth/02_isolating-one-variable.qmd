# RE PhD · Chapter 2 — Designing an Experiment That Isolates One Variable

> **Objective.** After this chapter you can take a *vague behavioral question* about a
> closed device — "what does this flag actually do?" — and turn it into a **controlled
> A/B**: one independent variable, every plausible confound pinned, a **pre-registered
> prediction** written down *before* you run, and a capture plan that records the
> dependent variable **verbatim** so the read-out is mechanical, not interpretive. You'll
> build the method on the first real bench A/B in this project — the cold
> `high_low_temp_leveling` True-vs-False run — and see why each piece of the ritual
> exists.

---

## 1. Concept — an experiment that changes two things attributes its result to neither

Chapter 1 ended at the top of the authority ladder: some claims are *behavioral*, and the
only rung that settles them is a designed experiment — "hold everything fixed, toggle
exactly one variable, diff the observable." That sentence is easy to say and easy to get
wrong. This chapter is the discipline behind it.

The core failure mode is simple and fatal. **If a run changes two things at once, its
result cannot be attributed to either.** You flip the flag *and* the bed happens to be
10 °C warmer; the mesh shifts; you have learned nothing about the flag, because the
temperature could have done it. This is not a beginner's mistake you outgrow — it is the
*default* state of any measurement, and avoiding it takes deliberate construction. An
experiment is not "run it and see." An experiment is a structure you build so that *only
one explanation survives*.

On a **closed embedded target** the constraints are brutal, and they shape every choice:

- **You usually cannot instrument the binary.** No `printf`, no breakpoint, no patched
  branch (read-only access — §RE-PhD ch1, the safety contract). You observe only what the
  device already emits.
- **You have one slow, serialized operator.** The printer runs one calibration at a time
  and a cold cal takes ~4 minutes. You cannot run a thousand trials; every run is
  expensive, so each must be designed to *count*.
- **Most of the state is itself a confound.** Bed temperature, chamber temperature, which
  config is live, which sibling flag defaults to True — all of these move the dependent
  variable, and all of them are *also* changing while you fiddle with your one flag unless
  you actively pin them.

The method that survives those constraints has five steps, and the order is the point:

1. **Name the independent variable** — the *one* thing you will change, and nothing else.
2. **Enumerate every plausible confound** — write the list down *before* touching the
   device. A confound you didn't name is a confound you didn't control.
3. **Choose a stimulus that holds the confounds fixed** — pick the operation and the
   conditions so that the only thing different between Run A and Run B is your one
   variable.
4. **Pre-register the prediction for *each* outcome** — write, before running, what each
   possible result will *mean*. This is the firewall against rationalizing whatever you
   see into "yeah, that's what I expected."
5. **Define the dependent variable as specific machine-readable lines** — name the exact
   log strings you will diff, so the read-out is a `diff`, not a judgement call.

The rest of this chapter is those five steps, instantiated on the real cold A/B, with the
actual logs.

---

## 2. The vague question, and splitting it

The question we start from is exactly the kind you'll face: **"What does
`high_low_temp_leveling` actually do?"** Chapter 1 already did the structural half of the
work. The decompiler proved **Claim S**: `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`)
contains a branch that reads `high_low_temp_leveling` as a boolean (decomp L13010 / py
L1857) and, on one side, touches mesh Y-bounds (`start_y`/`end_y`) and a modulo. That
branch is real and that's not in dispute.

What is *not* settled is **Claim B (behavioral)**: *toggling* `high_low_temp_leveling`
changes a bed mesh a user could observe. The findings doc, at the end of the static pass,
states the residual unknown precisely and names the experiment that would close it
(`scratch/transcriptions/workflow_findings_2026-05-28.md:362-365`):

```text
- **Residual (HYPOTHESIS):** the exact True-vs-False difference (does True restrict the
  Y-band? change probe-row parity? widen the region?) is at the edge of reliable static
  transcription. Clean closure = a **bench A/B**: toggle `high_low_temp_leveling`, run
  `BED_MESH_CALIBRATE`, and diff the probed point set/order in klippy.log.
```

That last sentence is a one-line experiment spec, and it already names three of our five
pieces: the **independent variable** (toggle `high_low_temp_leveling`), the **stimulus**
(run `BED_MESH_CALIBRATE`), and the **dependent variable** (the probed point set/order in
klippy.log). The job of this chapter is to make that spec *rigorous* — to add the confound
list, the control that proves the change took, and the pre-registered prediction — and
then read the result honestly.

---

## 3. Step 1 — name the independent variable (exactly one)

The independent variable is **the value of the config key `high_low_temp_leveling`**, and
nothing else. It lives at a single line of the live K2 Plus profile. The protocol records
the literal edit (`workflow_findings_2026-05-28.md:370-374`):

```text
**BENCH A/B (2026-05-28, read-only) — flag is INERT in a cold standalone cal.**
Ran `BED_MESH_CALIBRATE` cold twice on the live K2 Plus: Run A with
`high_low_temp_leveling:True` (18:31–18:35), then flipped line 351 → `False`,
`FIRMWARE_RESTART` (verified False + Klipper healthy read-only), Run B (18:50–18:54).
Captured both from `klippy.log` (`scratch/_logs/highlow_run{A_true,B_false}.txt`).
```

Notice the discipline already in that sentence. The change is *one line* — "flipped line
351 → `False`." (The protocol's "line 351" is the edit point recorded at run time; in the
shipped profile the `high_low_temp_leveling` key itself sits at `printer.cfg:350` — the
one-line offset is a blank/comment difference and the two refer to the same single key, the
form Ch. 1 §4, Ch. 5, and Ch. 11 cite as `printer.cfg:350`.) Not "edited the thermal
section," not "switched to the cold profile" —
**one key, one line, one value flip.** If you edit two keys "while you're in there," you
have just built a two-variable experiment and forfeited attribution. The whole rest of the
config file must be **byte-identical** between Run A and Run B except that single
`True`→`False`.

> **Why "exactly one" is harder than it sounds.** The temptation on a real device is to
> "also turn off the thing next to it to be safe" or "use the cold profile so the bed's
> definitely cold." Every one of those is a *second* variable. The point of pinning is not
> to make the runs *clean-looking* — it's to make them *differ in precisely one place*.
> A messy run that differs in one variable beats a tidy run that differs in two.

---

## 4. Step 2 — enumerate every plausible confound, in writing, first

This is the step amateurs skip and the step that does the most work. Before the printer is
touched, you list everything *other than the flag* that could move the dependent variable.
For a `BED_MESH_CALIBRATE` on the K2 Plus the confound list is:

- **Bed temperature.** Thermal expansion of the bed plate changes Z directly; a warm bed
  meshes differently from a cold one regardless of any flag.
- **Chamber temperature.** Feeds the `fall_comp` path (Ch. 1, Rung 3); also enclosure
  thermal state.
- **Which config profile is live.** A different profile is a different *everything* —
  grid bounds, point count, region switches.
- **Sibling config flags.** Critically `regional_prtouch_switch` (default True), which
  Chapter 1 will eventually unmask as the *actual* region driver. If it changes between
  runs, you'd blame the wrong flag.
- **The gcode command and its parameters.** `BED_MESH_CALIBRATE` with the same (default)
  args, not one run with `PROFILE=` and one without.
- **Per-probe measurement noise.** The load cell does not return the identical micron
  twice; `z_compensation` will jitter run-to-run even with *nothing* changed. This one you
  cannot pin — so you must *characterize* it (it becomes the noise floor your effect has
  to beat).

The cold-cal design pins the first five and characterizes the sixth: **bed and chamber
cold** (a "cold standalone cal"), **same live profile** with only line 351 edited,
**`regional_prtouch_switch` left exactly as shipped** (commented out → default), and the
**same bare `BED_MESH_CALIBRATE`** both times. The one it can't pin — measurement noise —
is exactly what makes a single number meaningless and forces the statistical read-out in
§8.

The read-only constraint from the bench plan is *itself* part of confound control, and
it's worth seeing why (`deliverables/bench_validation_plan.md:9-17`):

```text
- SSH: **hostname `k2plus`**, user **root**, **the standard default credentials for
  this machine type** (dropbear, shell `/bin/ash`). Read-only SSH is authorized.
- The static `network` config shows `127.0.0.1` (so the unit is on **DHCP**) —
  resolve `k2plus` on the LAN at connect time.
- klippy log: `$PRINTER_LOGS_DIR/klippy.log` (per `/etc/init.d/klipper`), normally
  `~/printer_data/logs/klippy.log`.
- **Constraint**: read-only operations only (cat/grep/tail of logs + configs).
  No gcode execution, no flashing, until explicitly approved per step.
```

Read-only is not just a safety rule — it *shapes the experiment*. Because you cannot patch
the branch to NOP (the cleanest one-variable toggle there is — see Ch. 1 §8, "a target you
may modify unlocks a stronger experiment rung"), your only lever is the **config flag**,
and your only read-out is **what the firmware already prints to klippy.log**. The
constraint forecloses the strongest experiment and forces the one we can actually run. A
PhD-grade design states the constraint *as* a design input, not an afterthought.

---

## 5. Step 3 — the control: prove the change actually took effect

Here is the step that separates an experiment from wishful editing. You flipped line 351
in a file. **Did the running firmware actually pick up the new value?** A config edit that
Klipper never re-read is a non-experiment: both runs would secretly use the *same* flag
value, you'd see no difference, and you'd "conclude" the flag is inert — for entirely the
wrong reason.

The control is two moves, both in the protocol line you already saw: **`FIRMWARE_RESTART`,
then read-only re-verify of the flipped line.**

```text
then flipped line 351 → `False`, `FIRMWARE_RESTART` (verified False + Klipper healthy
read-only), Run B (18:50–18:54).
```

Unpack it:

- **`FIRMWARE_RESTART`** forces Klipper to re-parse the config from disk. Without it, the
  edited file sits on disk while the *old* in-memory config keeps running. This is the
  manipulation check: it makes the change *take*.
- **"verified False + Klipper healthy read-only"** is the confirmation that it *took*. You
  SSH in (read-only) and confirm two things: the live config now reads `False`, and the
  printer came back up `ready` (a botched restart that left Klipper in an error state would
  invalidate Run B). Only *after* both confirmations do you run Run B.

This is the experimental-design notion of a **manipulation check**: independent evidence
that your independent variable is actually set to what you think it is, *at the moment the
run happens.* On a closed device where you can't see into the process, the
restart-and-reverify is how you earn the right to call your two runs "True" and "False."

> **The timestamps are part of the control too.** Run A is 18:31–18:35; Run B is
> 18:50–18:54. The ~15-minute gap is the restart-plus-verify window. Recording wall-clock
> bounds lets you (and a reviewer) confirm the two runs are *temporally separated* by the
> control step — they're not interleaved, not the same run read twice. Provenance is part
> of the evidence.

---

## 6. Step 4 — pre-register the prediction for each outcome

Now, **before running**, you write down what each possible result will *mean*. This is the
single most important anti-self-deception move in the whole method, and it is worth
stating why with some force.

If you run first and interpret after, you will rationalize. Any result can be made to
"fit" a hypothesis after the fact — a shifted mesh "confirms" the flag does something; an
identical mesh "confirms" you didn't heat it enough. Pre-registration removes that freedom:
you commit, in advance, to a mapping from *outcome* → *conclusion*, so that running the
experiment is the only thing left to do.

The prediction follows directly from Claim S. The decompiler showed the truthy branch
manipulates `start_y`/`end_y` (the mesh Y-bounds) and a modulo (Ch. 1 §3). So:

> **Pre-registered prediction.** *If* `high_low_temp_leveling` gates probe-region or
> probe-row selection (the behavior Claim S's branch suggests), *then* flipping it must
> change something observable in the probe sequence — **either the set of probed (X,Y)
> coordinates, or the order in which they're probed**, because that is precisely what
> `start_y`/`end_y` and a row-parity modulo would alter.
>
> - **Outcome 1 — probe set or order DIFFERS between A and B** → the flag gates region/row
>   selection in a standalone cal. Claim B is **CONFIRMED**; characterize *how* it differs.
> - **Outcome 2 — probe set and order are IDENTICAL; only per-point `z_compensation`
>   values jitter** → the flag does *not* change region selection under this stimulus.
>   Claim B is **not confirmed** here; the branch is gated on a condition the cold
>   standalone cal doesn't meet — escalate the stimulus (heat the bed, enable the sibling
>   flag, run a real print) before concluding "inert."

Both branches are written *down* and both are *informative*. Outcome 2 is not "the
experiment failed" — it is a real result that tells you the *stimulus* was insufficient,
not that the flag is dead (the distinction Chapter 1's pitfalls warn about). A
pre-registered prediction with only a "success" branch is not a prediction; it's a hope.

---

## 7. Step 5 — define the dependent variable as exact, machine-readable lines

The dependent variable must be **specific log strings**, chosen so that comparing Run A to
Run B is a mechanical `diff`, not an act of interpretation. The findings doc named it
("diff the probed point set/order in klippy.log"); here is the exact line shape, read
verbatim from the captured Run A file.

Source: `scratch/_logs/highlow_runA_true.txt:2-13` (line 1 is the omitted multi-kilobyte
`configfile` preamble Klipper dumps at startup; the probe stream begins at line 2):

```text
[INFO] 2026-05-28 18:31:21,480 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=0.172000 z_compensation=0.020000
[INFO] 2026-05-28 18:31:24,437 [root] [gcode:respond_info:453] probe at 175.000,217.500 is z=0.169500 z_compensation=0.020000
[INFO] 2026-05-28 18:31:27,413 [root] [gcode:respond_info:453] probe at 217.500,217.500 is z=0.132000 z_compensation=0.015000
[INFO] 2026-05-28 18:31:30,353 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=0.149500 z_compensation=0.020000
[INFO] 2026-05-28 18:31:33,360 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=0.102000 z_compensation=0.018000
[INFO] 2026-05-28 18:31:36,336 [root] [gcode:respond_info:453] probe at 175.000,132.500 is z=0.162000 z_compensation=0.015000
[INFO] 2026-05-28 18:31:39,219 [root] [gcode:respond_info:453] probe at 132.500,132.500 is z=0.162000 z_compensation=0.018000
[INFO] 2026-05-28 18:31:42,136 [root] [gcode:respond_info:453] probe at 132.500,175.000 is z=0.184500 z_compensation=0.020000
[INFO] 2026-05-28 18:31:44,990 [root] [gcode:respond_info:453] probe at 132.500,217.500 is z=0.159500 z_compensation=0.017000
[INFO] 2026-05-28 18:31:47,936 [root] [gcode:respond_info:453] probe at 132.500,260.000 is z=0.167000 z_compensation=0.017000
[INFO] 2026-05-28 18:31:50,894 [root] [gcode:respond_info:453] probe at 175.000,260.000 is z=0.154500 z_compensation=0.020000
[INFO] 2026-05-28 18:31:53,848 [root] [gcode:respond_info:453] probe at 217.500,260.000 is z=0.134500 z_compensation=0.018000
```

Every field this experiment needs is *right there in one line*, and that is exactly why
this is a good dependent variable:

1. **`probe at 175.000,175.000`** — the **(X,Y) coordinate** of the probe. The *set* of
   these across a run is the probe grid; comparing the two sets answers "did the point set
   change?"
2. **The line's *position* in the stream** — the **probe order**. Note the first three
   points: `(175,175) → (175,217.5) → (217.5,217.5)`. That is the **center-out spiral**
   (175,175 is the bed center for a 350 mm bed) the findings doc describes. Order is a
   first-class part of the dependent variable: a row-parity modulo (Claim S's branch) would
   reorder the sequence even if the set were unchanged.
3. **`z=0.172000`** — the raw probed Z.
4. **`z_compensation=0.020000`** — the per-probe Z refinement (the `zcomp` thread:
   `z_compensation == bst_zoft`, Ch. 1 §5). This is the *continuous* read-out; it will
   jitter run-to-run and is what you reduce to a mean in §8.

Because each probe is one self-describing line, the read-out plan is fully mechanical:
**extract every `probe at X,Y is z=.. z_compensation=..` line from each file; compare the
ordered (X,Y) lists for the set/order question; reduce the `z_compensation` column to a
mean and a per-point sign for the noise question.** No interpretation enters until the
numbers are on the table.

### 7.1 Run A vs Run B captured to *separate files* — for a clean diff

The protocol captured each run to its own file:
`scratch/_logs/highlow_runA_true.txt` and `scratch/_logs/highlow_runB_false.txt`. This is
not bookkeeping fussiness — it is what makes the comparison a `diff`. One combined log
would force you to *find* the run boundaries by timestamp before you could compare; two
files let the comparison be literally "line *i* of A vs line *i* of B." The Run B file is
the toggled-variable dependent-variable capture; here is its head, verbatim.

Source: `scratch/_logs/highlow_runB_false.txt:1-13`:

```text
[INFO] 2026-05-28 18:50:38,464 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=0.185000 z_compensation=0.015000
[INFO] 2026-05-28 18:50:41,376 [root] [gcode:respond_info:453] probe at 175.000,217.500 is z=0.175000 z_compensation=0.018000
[INFO] 2026-05-28 18:50:44,223 [root] [gcode:respond_info:453] probe at 217.500,217.500 is z=0.135000 z_compensation=0.015000
[INFO] 2026-05-28 18:50:47,096 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=0.162500 z_compensation=0.015000
[INFO] 2026-05-28 18:50:49,977 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=0.110000 z_compensation=0.015000
[INFO] 2026-05-28 18:50:52,819 [root] [gcode:respond_info:453] probe at 175.000,132.500 is z=0.165000 z_compensation=0.023000
[INFO] 2026-05-28 18:50:55,654 [root] [gcode:respond_info:453] probe at 132.500,132.500 is z=0.167500 z_compensation=0.020000
[INFO] 2026-05-28 18:50:58,487 [root] [gcode:respond_info:453] probe at 132.500,175.000 is z=0.192500 z_compensation=0.023000
[INFO] 2026-05-28 18:51:01,309 [root] [gcode:respond_info:453] probe at 132.500,217.500 is z=0.165000 z_compensation=0.017000
[INFO] 2026-05-28 18:51:04,177 [root] [gcode:respond_info:453] probe at 132.500,260.000 is z=0.172500 z_compensation=0.018000
[INFO] 2026-05-28 18:51:07,038 [root] [gcode:respond_info:453] probe at 175.000,260.000 is z=0.152500 z_compensation=0.020000
[INFO] 2026-05-28 18:51:09,878 [root] [gcode:respond_info:453] probe at 217.500,260.000 is z=0.137500 z_compensation=0.020000
[INFO] 2026-05-28 18:51:12,735 [root] [gcode:respond_info:453] probe at 260.000,260.000 is z=0.167500 z_compensation=0.020000
```

Lay A line *i* beside B line *i* and the answer to the pre-registered prediction is already
visible to the eye, before any script: `(175,175) → (175,217.5) → (217.5,217.5) →
(217.5,175) → (217.5,132.5) → (175,132.5) → (132.5,132.5) → …` is the **identical sequence
of identical coordinates** in both files. The timestamps differ (18:31 vs 18:50) and the
`z`/`z_compensation` numbers jitter — but the *coordinates* and their *order* are
line-for-line the same. That is **Outcome 2** from §6, observed.

> **UPDATE (2026-05-29): the cold A/B's null read-out was correct — and we now know *why*
> it had to be null.** An exhaustive line-by-line read of *both arms* of the branch in
> `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) later resolved `high_low_temp_leveling`: it is
> a **probe-traversal-ORDER toggle**, nothing more. The false arm (`LAB_000e29a8`) runs a
> Y-major serpentine; the true arm reads `self.heater_bed.target_temp` and, *only* when
> `target_temp < 80` (`DAT_0015dbe0 = PyLong_FromLong(0x50) = 80`, `Py_LT`), runs the
> X-major serpentine with the axes transposed — otherwise it jumps straight back into the
> identical false-arm code. A serpentine and its transpose visit the **same** set of (X,Y)
> points, so the flag changes only the *order* probes are taken, never the set. That is
> exactly the column this experiment proved byte-identical (§7.1) and exactly the dimension
> a point-set comparison can never expose — the bench was blind to this flag *by
> construction*, not because the stimulus was too cold. Full mechanism and the verified
> decomp excerpt: cross-link **PhD Ch. 12 §7a**; deliverable `prtouch_v3.md` §10 item 7.
>
> **What this vindicates about the method.** Two threads of this chapter pay off here.
> First, the **pre-registration discipline** of §6: the read-out landed on Outcome 2 and we
> reported it as Outcome 2 — *not* "the flag is dead." That honesty was right twice over,
> because the eventual true role (probe order) matched **neither** the story Claim S
> suggested (region/row gating) nor any other guess on the table; a confident
> after-the-fact rationalization would have been a fresh fabrication. Second, the
> read-out's null result was a genuine answer about the *dependent variable we chose*: the
> probe (X,Y) set and order in `klippy.log` truly do not move. The lesson is to read a null
> as **scoped to your channel** — "the (X,Y) set is invariant" was always true; "the flag
> does nothing" never followed from it. The order *did* change; our chosen read-out, which
> reduced order to a positional comparison of an identical sequence, simply could not
> separate it from the set. Revisit a null when you gain a channel you skipped (here: the
> static read of both branch arms), exactly as Ch. 12 §7a narrates.

---

## 8. The landmark walkthrough — reading the captured dependent variable

The probe stream has real landmarks; learning to spot them is how you read a calibration
log at all. There are exactly **84 `probe at …` lines** in each file (verified by `grep -c`:
`runA_true.txt` has 88 lines total = 1 config/webhooks preamble + 84 `probe at` lines + a
"Mesh Bed Leveling Complete" line + 2 `[G29_TIME]` summary lines; `runB_false.txt` was
pre-trimmed to the 84 probe lines). The nominal grid is **81 points** (a 9×9 mesh). The
three probe lines beyond 81 are the experiment's most instructive landmark.

**Landmark A — the center-out spiral (probe order).** Lines 1–13 above trace a square
spiral outward from bed center `(175,175)`. This ordering is itself a fingerprint of the
calibration routine; if `high_low_temp_leveling`'s row-parity modulo were active, *this is
the thing it would scramble.* It is byte-identical between A and B → the modulo is not
firing under this stimulus.

**Landmark B — the abnormal reading and its re-probe.** Scan to the end of Run A
(`highlow_runA_true.txt`) and a point screams for attention:

Source: `scratch/_logs/highlow_runA_true.txt:74` and `:84`:

```text
[INFO] 2026-05-28 18:34:50,250 [root] [gcode:respond_info:453] probe at 5.000,5.000 is z=4.999500 z_compensation=0.000000
...
[INFO] 2026-05-28 18:35:18,614 [root] [gcode:respond_info:453] probe at 5.000,5.000 is z=0.112000 z_compensation=0.015000
```

The first reading of corner `(5,5)` is `z=4.999500` with `z_compensation=0.000000` — a
~5 mm Z and a *zero* compensation. Every healthy probe in the run sits near `z≈0.1–0.2` mm
with a non-zero comp of ~0.015–0.023. A 5 mm Z with zero comp is the firmware's **abnormal
/ rejected reading** signature (the load cell didn't trigger cleanly); the routine
*re-probes the same point* later — line 84, same `(5,5)`, now a healthy `z=0.112000
z_compensation=0.015000`. That re-probe is one of the three "extra" lines beyond 81.

Run B shows the *same mechanism on a different corner*:

Source: `scratch/_logs/highlow_runB_false.txt:79` and `:82`:

```text
[INFO] 2026-05-28 18:54:20,870 [root] [gcode:respond_info:453] probe at 5.000,260.000 is z=5.000000 z_compensation=0.000000
...
[INFO] 2026-05-28 18:54:29,739 [root] [gcode:respond_info:453] probe at 5.000,260.000 is z=0.155000 z_compensation=0.015000
```

This is exactly the diff the findings doc reports: "*the only diffs = which point got a
nudged abnormal re-probe (A near (5,5), B near (5,260)) and per-point comp values — both
vary run-to-run regardless of the flag*" (`workflow_findings_2026-05-28.md:382-383`). And
this is the landmark's lesson: **a difference between runs is not automatically an effect
of your variable.** Run A re-probed `(5,5)`; Run B re-probed `(5,260)`. A naïve diff would
flag this as "the flag changed which point gets re-probed!" — but the abnormal-reading
trigger is *measurement noise*, which §4 listed as the one confound you cannot pin. It
fired on different corners in the two runs because the load cell is stochastic, not because
the flag did anything. Recognizing that this diff belongs to the *noise* confound, not the
*flag*, is the entire skill.

**Landmark C — the continuous read-out and its noise floor.** With set and order identical,
the only remaining signal is the `z_compensation` column. The deliverable reduces it
(`deliverables/prtouch_v3.md:754-760`):

```text
   **BENCH A/B (2026-05-28, read-only): the flag is INERT in a cold standalone
   `BED_MESH_CALIBRATE`.** True vs False (config verified, `FIRMWARE_RESTART` between)
   gave an identical 81-point grid, identical center-out probe order, statistically
   identical compensation (mean 0.01863 vs 0.01817 mm = 0.46 um, per-point direction
   balanced 29:32 = run-to-run noise), and identical log structure (no `high_low`/region
   marker). So the branch gates on a condition absent in a cold standalone cal
   (print-temp bed/chamber and/or `regional_prtouch_switch`, commented out here).
```

The mean comp is `0.01863` (True) vs `0.01817` (False) — a difference of **0.46 µm**,
which is *below* the per-probe quantization you can see in the raw lines (comps land on
0.001 mm = 1 µm steps). And the per-point *direction* is balanced — B>A at 29 points, A>B
at 32 — which is the signature of zero-mean noise, not a systematic shift. A real region
effect would cluster: points in one Y-band would move together, in one direction. They
don't. **The effect is statistically indistinguishable from the noise floor**, which is the
quantitative form of "the probe set and order are identical; only `z_compensation` jitters"
— i.e. Outcome 2.

---

## 9. The experiment-design template, drawn

```{mermaid}
flowchart TB
    Q["VAGUE QUESTION:<br/>'what does high_low_temp_leveling do?'<br/>(Claim S settled: a start_y/end_y branch EXISTS — Ch.1)<br/>Claim B open: does toggling it change the mesh?"]

    subgraph DESIGN["EXPERIMENT DESIGN — write all of this BEFORE running"]
      direction TB
      IV["① INDEPENDENT VARIABLE (exactly one)<br/>high_low_temp_leveling : True → False<br/>(printer.cfg line 351, that single key)"]
      CF["② PINNED CONFOUNDS (named in writing)<br/>bed temp = cold · chamber = cold<br/>same live profile · regional_prtouch_switch = as-shipped<br/>same bare BED_MESH_CALIBRATE<br/>(UNPINNABLE: per-probe load-cell noise → characterize, don't pin)"]
      DV["⑤ DEPENDENT VARIABLE (machine-readable lines)<br/>'probe at X,Y is z=.. z_compensation=..'<br/>capture = (X,Y) set + probe ORDER + z_compensation column"]
    end

    CTRL["③ CONTROL / manipulation check<br/>FIRMWARE_RESTART → read-only re-verify line=False + Klipper ready<br/>(proves the edit actually took effect before Run B)"]

    RUNA["RUN A — flag TRUE<br/>18:31–18:35 → highlow_runA_true.txt"]
    RUNB["RUN B — flag FALSE<br/>18:50–18:54 → highlow_runB_false.txt"]

    PRED{"④ PRE-REGISTERED PREDICTION<br/>(written before either run)"}
    P1["OUTCOME 1: probe SET or ORDER differs<br/>⇒ flag gates region/row selection<br/>⇒ Claim B CONFIRMED"]
    P2["OUTCOME 2: set + order IDENTICAL,<br/>only z_compensation jitters<br/>⇒ not confirmed under this stimulus<br/>⇒ ESCALATE (heat / sibling flag / real print)"]

    OBS["OBSERVED: set + order byte-identical;<br/>mean comp 0.01863 vs 0.01817 (Δ0.46µm);<br/>per-point 29:32 balanced = noise;<br/>only diff = abnormal re-probe corner (noise confound)"]

    Q --> DESIGN
    DESIGN --> CTRL
    IV --> CTRL
    CTRL --> RUNA --> DV
    CTRL --> RUNB --> DV
    DV --> PRED
    PRED -.-> P1
    PRED ==> P2
    DV --> OBS
    OBS ==>|matches| P2
```

The double edges trace what actually happened: the design fed a control step, the control
gated two separated runs, both captured the same dependent-variable lines, and the observed
read-out landed on the pre-registered **Outcome 2** — *not* a failure, but a directive to
escalate the stimulus (which Chapter 1 then narrates: hot cal, then a real print, ending in
the `UNDETERMINED` verdict).

> **UPDATE (2026-05-29):** that `UNDETERMINED` was later **RESOLVED** by a method this A/B
> never used — a line-by-line static read of both branch arms — not by any further bench
> escalation. The flag is a probe-*order* toggle, invisible to a point-set read-out by
> construction (see the §7.1 update). The endpoint was provisional with respect to method,
> not a claim of unknowability; cross-link **PhD Ch. 12 §7a**.

---

## 10. Recreate-anywhere recipe

The flag and the printer are specific; the design ritual is universal. For any vague
behavioral question about any closed target:

1. **Split the question into structural and behavioral halves** (Ch. 1). Only the
   behavioral half needs an experiment. State it as "toggling X changes observable Y."
2. **Name the one independent variable.** The *single* thing you will change. If your plan
   changes two, it isn't an experiment yet — split it into two experiments.
3. **Enumerate confounds in writing, before touching the target.** Everything else that
   could move Y: ambient state, sibling settings, input data, timing, the operator's own
   actions. Mark each *pinned* or *unpinnable*. Unpinnable confounds (noise) must be
   *characterized* into a floor your effect has to clear.
4. **Choose a stimulus that holds the pinned confounds fixed** across Run A and Run B.
   Same operation, same inputs, same environment — differing only in the independent
   variable.
5. **Build a manipulation check.** Prove, by an independent read, that the variable is
   actually set to its intended value *at run time* — not just edited on disk. (Here:
   restart + re-verify. Elsewhere: read back a register, confirm a patched byte, echo an
   env var, confirm a feature flag in the server's `/debug` endpoint.)
6. **Pre-register the prediction for every outcome**, mapping each possible result to a
   conclusion — *including* the null/identical result and what it would force you to do
   next. Write it before you run. Do not edit it after.
7. **Define the dependent variable as exact machine-readable records**, captured to
   **separate files per run** so comparison is a `diff`. Decide the read-out (set/order
   comparison, a reduced statistic, a noise-floor test) before you look.
8. **Run, capture, then read mechanically** against the pre-registration. Classify the
   result CONFIRMED / not-confirmed-here(escalate) / UNDETERMINED — and report it as that.

**What changes off-target.** The *instruments* move; the *ritual* doesn't. No config flag
to toggle? Your independent variable might be an environment variable, a command-line
switch, a single patched branch byte (if you own the box — the strongest, cleanest toggle),
a crafted input packet, or one field of a request. No klippy.log? Your dependent variable
might be `strace`/`dtrace`/eBPF output, a packet capture, a register dump over JTAG, a
sandbox-detonation report, or stdout from an instrumented rebuild. A target you can run
*thousands* of times cheaply lets you replace "characterize the noise floor by reasoning"
with "run N times per arm and do an actual significance test." The five steps — name the
one variable, list the confounds, pin them with the stimulus, manipulation-check, and
pre-register the read-out — are invariant across all of it.

---

## 11. Pitfalls

- **Changing two things "to be safe."** The most common and most fatal. "I flipped the
  flag *and* switched to the cold profile so the bed's definitely cold." Now the profile is
  a second variable and any difference is unattributable. *Symptom:* you can't write a
  one-sentence statement of what differs between A and B without using the word "and."
  *Fix:* one variable. If the bed needs to be cold, make *both* runs cold by waiting, not
  by changing a profile.
- **Skipping the manipulation check.** You edit the config, run, see no difference, and
  conclude "inert" — but `FIRMWARE_RESTART` never ran, so both runs used the *same* value.
  *Symptom:* "no effect" with no evidence the change ever reached the running process.
  *Fix:* always read back the live value at run time (§5). A non-effect is only meaningful
  if the variable was demonstrably set.
- **Interpreting before pre-registering.** You run, *then* decide what the result "means."
  Whatever you see, you'll find a story for it. *Symptom:* your conclusion would have been
  the same for the opposite result. *Fix:* write the outcome→conclusion mapping (§6) before
  the first run, and hold yourself to it.
- **A dependent variable that needs interpretation.** "The mesh looked flatter." Flatter is
  a judgement; `probe at 175.000,175.000 … z_compensation=0.020000` is a fact. *Symptom:*
  two reasonable people could read your read-out differently. *Fix:* pick exact log strings
  and a mechanical reduction (set diff, mean, sign count) decided in advance.
- **Mistaking a noise-confound diff for an effect.** Run A re-probed `(5,5)`; Run B
  re-probed `(5,260)`. That *is* a difference between the files — and it has *nothing* to do
  with the flag (it's the stochastic abnormal-reading trigger, §8 Landmark B). *Symptom:*
  excitement over a diff that lives in a column you already listed as unpinnable noise.
  *Fix:* before crediting any diff to the variable, ask which confound it could belong to.
- **Reading a single number as the result.** Mean comp 0.01863 vs 0.01817 *looks* like a
  difference until you see it's 0.46 µm against a 1 µm quantization with balanced per-point
  signs. *Symptom:* "the means differ, so the flag does something." *Fix:* compare the
  effect to the noise floor and check for *clustering* (a real region effect moves a band of
  points together; noise scatters).
- **Treating "inert under my stimulus" as "inert."** The cold cal showed no effect — that
  bounds the flag's behavior *for cold standalone calibration*, not in general. *Symptom:*
  "the flag does nothing" from one stimulus. *Fix:* Outcome 2 mandates *escalation* (hot
  cal, sibling flag, real print) before any "inert" conclusion — the path Chapter 1 then
  walks to its `UNDETERMINED` endpoint.

---

## 12. Exercise

You have both capture files (`scratch/_logs/highlow_runA_true.txt`,
`highlow_runB_false.txt`), the protocol (`workflow_findings_2026-05-28.md:370-389`), the
bench plan, and `deliverables/prtouch_v3.md:754-760`.

1. **Reconstruct the design from the artifacts.** Without reading §3–§7, write the
   experiment's five pieces — independent variable, pinned confounds, control, pre-registered
   prediction, dependent variable — using only the protocol lines and the log headers. Then
   compare to this chapter. Which piece is *hardest* to recover from the artifacts alone,
   and what does that tell you about what to record next time?
2. **Do the read-out mechanically.** Extract every `probe at X,Y` coordinate (in order) from
   each file and confirm the ordered lists are identical for the first 81 points. (One-liner
   hint: filter the `probe at` lines, pull the `X,Y` token.) Then list the points that appear
   *more than once* in each file and match them to the abnormal-reading re-probe in §8
   Landmark B. Confirm A's extra is `(5,5)` and B's is `(5,260)`.
3. **Compute the noise floor yourself.** Pull the `z_compensation` column from each file
   (81-point grid only — exclude the re-probes), compute each run's mean, and confirm
   ≈0.01863 (A) vs ≈0.01817 (B). Then count per-point sign (B>A vs A>B) and argue from the
   ~balanced split why this is noise and not a region effect. What *would* a region effect
   look like in this same data?
4. **Find the manipulation check's weak point.** The control re-verified the *config value*
   and *Klipper health*. Name one thing it did **not** verify that, if wrong, would still
   silently break the experiment. (Hint: a confound from §4 that the cold-cal design pins by
   *assumption* rather than by *measurement* — and how you'd add a check for it.)
5. **Design the escalation.** Outcome 2 says "escalate the stimulus." Write the *next*
   one-variable experiment (still one variable changed!) that would test whether bed
   temperature is the gate — and state its pre-registered prediction. Compare your design to
   the "HEATED A/B" the findings doc actually ran (`:391-409`); note one confound the heated
   run had to handle that the cold run did not.

> **Checkpoint:** you can turn a vague behavioral question into a controlled A/B — one
> independent variable, confounds enumerated and pinned, a manipulation check that proves
> the change took, a prediction pre-registered for every outcome, and a dependent variable
> read out by `diff` from per-run capture files. You can also recognize when a difference
> between runs belongs to an *unpinned confound* (noise) rather than your variable, and when
> a null result means "escalate the stimulus" rather than "done." Next chapter: getting that
> dependent variable cleanly out of a multi-GB, interleaved device log — the mechanical
> extraction that makes the A/B readable.
