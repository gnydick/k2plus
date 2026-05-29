# RE 101 · Chapter 1 — Why Reverse Engineer, and How Not to Fool Yourself

> **Objective.** After this chapter you can state, and apply to your own findings, the
> **two-source evidence rule** and the **anti-fabrication discipline** that separates a
> *fact* from a *confident guess*. You will be able to take any candidate finding, count
> its independent supporting sources, and put the correct label on it — `CONFIRMED`,
> `HYPOTHESIS`, or *discarded* — and you will have seen, on a real project, five times
> this discipline caught a wrong reading before it shipped.

---

## 1. Concept — the failure mode that destroys RE work

Reverse engineering is not "decode the binary." It is **disciplined guessing that you
then disprove.** The artifact you study (firmware, a game, a driver, a malware sample)
was written by someone who is not in the room, with intent you cannot ask about, through
a compiler that threw away most of the human-readable structure. Everything you recover
is a *reconstruction*. Reconstructions are wrong by default until you make them right.

The single most dangerous moment is not "I can't find it." That failure is loud — you
know you're stuck. The dangerous moment is the *quiet* one: you find something
**plausible**, you believe it, and you build the next ten findings on top of it. Now the
error is load-bearing. Every conclusion downstream inherits it, and because the original
guess *felt* solid, nobody re-checks it. This is how RE writeups end up confidently,
elaborately wrong.

The discipline in this chapter exists to make that quiet failure *loud* — to force every
non-trivial claim to declare its evidence before it is allowed to carry weight. Stated as
the project's own mindset note opens (`course/00_mindset.md:1-6`):

```text
# Chapter 0 — The mindset: what RE is, and how to not fool yourself

Reverse engineering is **disciplined guessing that you then disprove.** The single
biggest failure mode is not "I couldn't find it" — it's "I found something
plausible, believed it, and built on top of it." This whole project is a sequence
of plausible-but-wrong readings getting caught. Internalize that before any tooling.
```

The rest of this chapter is the machinery that turns "I believe this" into "this is
supported by N independent sources, here they are."

---

## 2. The one rule, stated exactly

Here is the rule, verbatim from `course/00_mindset.md:8-20` — the whole "one rule"
section, with the authority ranking and the HYPOTHESIS clause it ends on. Read it once
fully; the rest of the chapter is commentary on it.

```text
## The one rule

A non-trivial claim is acceptable only when **two independent sources agree.**
Sources, roughly in order of authority:

1. Decompiled machine code (what the chip actually runs).
2. Strings embedded in the binary (names, format strings, error messages).
3. The host-side calling pattern (how the Python that talks to the chip uses it).
4. A runtime trace from the real device (the ground-truth oracle).
5. Upstream / community references (mainline Klipper, prior RE writeups).

If only one source supports a claim, it is a **HYPOTHESIS** and must be labeled as
such, with a note on what would confirm or refute it.
```

Three things to internalize about this list:

- **"Two *independent* sources."** Independence is the whole game. Two readings of the
  same decompiled function are *one* source, not two — they share the same possible
  misread. A string in the binary *and* the decompiled code that uses that string are
  two sources, because a typo in one would not match the other. The CLAUDE.md project
  charter says the same thing in operational terms (`CLAUDE.md:99`): *"A claim is
  acceptable in a deliverable when at least two of these agree."*
- **The ranking is an authority ranking, not a truth ranking.** Decompiled machine code
  is what the chip *actually runs*, so it outranks a community writeup that might be
  about a different firmware revision. But a high-authority source is still just *one*
  source. The decomp alone, no matter how authoritative, is a HYPOTHESIS until a second
  independent source agrees.
- **#4, the runtime trace, is special — it is the *oracle*.** Static sources (1, 2, 3,
  5) all reason about what the code *should* do. A runtime trace from the real device is
  what it *did do*. When a static reading and the device disagree, the device wins. (RE
  101 is mostly the static sources; the live device shows up in Volume PhD as the
  tie-breaker.)

The CLAUDE.md restatement lists the same five classes in the same spirit
(`CLAUDE.md:100-104`):

```text
- Decompiled MCU code
- Strings in the binary
- Python host-side calling pattern
- Runtime trace from the printer (if accessible via SSH)
- Comparison against mainline Klipper or community RE (cryoz, hudrucan, jamincollins)
```

These are the **five feeder classes** in the diagram in §6. Memorize them; every finding
you ever make will be supported by some subset of these five.

---

## 3. The four anti-fabrication rules, quoted verbatim

The two-source rule tells you *when a claim is allowed*. The anti-fabrication rules tell
you *how to not corrupt the evidence itself*. They are the four bright lines you do not
cross even when you are tired and the answer "feels obvious." Verbatim from
`course/00_mindset.md:22-28`:

```text
## Anti-fabrication rules we held to

- **No invented addresses.** If you can't find the function, say so.
- **No paraphrased decompiler output presented as exact.** Either paste it, or label
  it a summary.
- **No "this probably does X"** without either evidence (cite it) or a HYPOTHESIS tag.
- **If blocked, stop and write down the blocker** — don't guess to fill space.
```

The project charter states the same four (plus a fifth about not mirroring upstream docs)
in slightly sterner language. Verbatim from `CLAUDE.md:131-135`:

```text
1. **No invented addresses.** If you cannot find the function, say so. Do not approximate.
2. **No paraphrased decompilation as direct output.** Either paste the exact decompiler output (in a fenced code block) or summarize it explicitly with the word "summary".
3. **No "this probably does X".** Either you have evidence (cite it), or it is a HYPOTHESIS (mark it).
4. **No mirroring upstream Klipper docs as if you derived them from the binary.** If a behavior matches mainline, say "matches mainline `load_cell.py:<line>`" and stop.
5. **If blocked, write `scratch/blockers.md` and stop.** Do not guess to fill space.
```

Why each rule exists — the *symptom* it prevents:

1. **No invented addresses.** An address like `FUN_00065888` is a *coordinate* a later
   reader will navigate to. If you approximate it ("around 0x65000"), the reader opens
   the wrong function, "confirms" your claim against unrelated code, and the error
   compounds. An address is either copied exactly from tool output or it does not appear.
2. **No paraphrased decompiler output presented as exact.** The decompiler's output is
   *evidence*. The moment you "clean it up" while presenting it in a fenced block, you've
   smuggled your interpretation into the evidence record, and the next reader can no
   longer tell what the tool said from what you *think* it said. Either paste it
   untouched, or use the word **"summary"** out loud.
3. **No "this probably does X."** "Probably" is the linguistic tell of a single-source
   guess wearing a fact's clothes. Either you can cite the evidence (then say so), or you
   cannot (then label it **HYPOTHESIS** and state the test that would settle it).
4. **No mirroring upstream docs as derived findings.** This is the subtle one. When the
   target matches a known open-source project, it is tempting to describe the *upstream*
   behavior as if you read it out of *this* binary. You didn't. Say "matches mainline
   `load_cell.py:<line>`" and stop — that's an honest #5-class citation, not a fabricated
   #1-class one.

And the escape hatch, rule 5: **when blocked, stop and write the blocker.** Do not fill
the gap with plausible prose. A documented "I couldn't determine X" is worth more than a
fabricated answer, because the next person knows exactly where to dig instead of
inheriting a confident error.

---

## 4. CONFIRMED vs INFERRED vs HYPOTHESIS — the labels in practice

The rules above produce three outcomes for any claim, and the project labels them
explicitly. The clearest statement of the labeling discipline is the header of the
verified-findings file (`scratch/transcriptions/workflow_findings_2026-05-28.md:1-11`):

```text
# prtouch_v3 algorithm extraction — workflow findings (2026-05-28)

Source: multi-agent extraction + adversarial verification over the
ground-truth-annotated decomp (`evidence/2026-05-28_ghidra_prtouch_v3_so_*_annotated/`).
Run `wf_21d6d647-19d`; raw harvested payloads in `scratch/apax_harvest.json`
(596 payloads → 17 extractions + 15 verifications, deduped). The verifier
caught **6 major errors** in the first-pass extractions; the *corrected*
algorithms below reflect the verifier's findings where they conflict with the
extraction. Confidence tags: CONFIRMED = both agents agree + line-cited;
INFERRED = structure confirmed, exact constant/semantic not byte-verified.
```

That last sentence is the operational definition you carry forward:

| Label | Meaning | What it requires | Example shape |
|---|---|---|---|
| **CONFIRMED** | two independent sources agree, *and* you can cite a line for each | ≥2 feeder classes (or two independent readings that can't share a misread) + exact citations | `RUN_TYPE` values 0–3, *"CONFIRMED, embedded help string"* + dispatch lines `L1308/2640/5172/5262` (`workflow_findings_2026-05-28.md:18-20`) |
| **INFERRED** | the *structure* is confirmed but a specific constant or semantic is not byte-verified | ≥1 source for the shape; a named gap on the exact value | a `% CONST` where *"the `CONST` is a non-string PyLong I could not resolve statically"* (`workflow_findings_2026-05-28.md:355-356`) |
| **HYPOTHESIS** | exactly one source, or a model not yet checked against the binary/device | label it + state the confirming/refuting test | the residual True-vs-False behavior, closeable only by *"a **bench A/B**"* (`workflow_findings_2026-05-28.md:362-365`) |

The verifier line — *"caught 6 major errors in the first-pass extractions"* — is itself
a receipt: a single extraction pass is one source, so an adversarial second pass is the
independence that turned guesses into CONFIRMED facts (or exposed them as wrong). That
6-error catch is one of the five receipts in §5.

---

## 5. A model citation scheme — the Evidence key

Labels are worthless if the reader can't trace a claim back to *the exact bytes*. The
prtouch_v3 deliverable opens with an **Evidence key**: a compact legend mapping a
one-or-two-letter tag to a concrete file, so every claim in the 600-line writeup can cite
its source as `[GH]` or `[NOZ]` or `[STR]` without repeating the path each time. Verbatim
from `deliverables/prtouch_v3.md:14-26`:

```text
**Evidence key** (files under `evidence/` unless noted):
- `[GH]` first-party Ghidra decomp of `binaries/prtouch_v3.o` →
  `evidence/2026-05-27_ghidra_prtouch_v3/<fn>@<addr>.c` (run log: `..._ghidra_prtouch_v3.log`).
  Addresses are **offsets inside the relocatable `.o`** (Ghidra image base 0x10000), **not**
  absolute MCU flash addresses (the `.o` is pre-link).
- `[NOZ]`/`[MCU]` = inflated firmware dictionaries `2026-05-27_{noz0,mcu0}_F008_klipper_dict.json`.
- `[STR]` = `2026-05-27_prtouch_v3_wrapper_strings.txt` (strings of the host `.so`).
- `[SRC]` = Creality source shim `i:/k2_series_klipper/.../src/prtouch_v3_compile.c`.
- `[CFG]` = `rootfs/usr/share/klipper/config/F008/printer.cfg`.
- `[PY]` = readable v1 host `rootfs/.../klippy/extras/{prtouch.py,hx711s.py,dirzctl.py,filter.py}`.
- `[PRIOR]` = annotated decomp from prior project `i:/IdeaProjects/k2plus_re/re/decompiled/prtouch_v3_decompiled.c` (corroborating, author-annotated).
- `[DS]` = CS1237 datasheet (public).
```

Notice how the tags map cleanly onto the five feeder classes from §2:

- `[GH]` (and `[PRIOR]`) — **class 1**, decompiled machine code (`[PRIOR]` is explicitly
  flagged *"corroborating, author-annotated"*, i.e. an independent second reading, not a
  primary).
- `[STR]` — **class 2**, strings embedded in the binary.
- `[PY]` — **class 3**, the host-side calling pattern.
- `[NOZ]`/`[MCU]`, `[CFG]`, `[SRC]`, `[DS]` — supporting artifacts (the firmware command
  dictionaries, the shipped config, Creality's own source shim, and the public
  datasheet) that function as **class 5**-style independent references.

This is the model you should copy into your own writeups. Two details make it *good*
rather than decorative:

1. **It pins down the address space.** The `[GH]` note says addresses are *"offsets
   inside the relocatable `.o`"* with *"Ghidra image base 0x10000"*, **not** absolute
   flash addresses. Without that line, a reader could chase a "0x14df9c" against the
   wrong base and "confirm" a claim against unrelated code. (RE 301's name-recovery
   chapter dedicates a whole pitfall section to exactly this `+0x10000` address-space
   gotcha.) A citation that doesn't say *which address space* is half a citation.
2. **It distinguishes primary from corroborating.** `[PRIOR]` being marked
   *corroborating, author-annotated* is the difference between "two independent sources"
   and "the same source twice." If you cite `[GH]` and `[PRIOR]` for one claim, you must
   know whether that's genuine independence or a shared annotation lineage.

Build the key first, then every claim costs you only a tag.

---

## 6. The claim lifecycle (diagram)

This is the algorithm you run, in your head, on *every* candidate finding. The five
feeder classes from §2 sit on the left, ranked by authority; a finding flows through a
count of independent supporting sources and exits with exactly one label.

```{mermaid}
flowchart TB
  subgraph FEEDERS["The five source classes (by authority)"]
    direction TB
    S1["① Decompiled machine code<br/>(what the chip runs) — [GH]/[PRIOR]"]
    S2["② Strings in the binary<br/>(names, formats, errors) — [STR]"]
    S3["③ Host-side calling pattern<br/>(how Python uses it) — [PY]"]
    S4["④ Runtime trace from device<br/>(the ground-truth ORACLE)"]
    S5["⑤ Upstream / community refs<br/>(mainline, prior RE) — [SRC]/[DS]"]
  end

  C["Candidate finding<br/>('I think X does Y')"]
  S1 --> C
  S2 --> C
  S3 --> C
  S4 --> C
  S5 --> C

  C --> CNT{"Count INDEPENDENT<br/>supporting sources<br/>(same source twice = 1)"}

  CNT -->|">= 2"| FACT["FACT / CONFIRMED<br/>cite a line for EACH source<br/>(tag them: [GH], [STR], …)"]
  CNT -->|"== 1"| HYP["HYPOTHESIS<br/>label it + state the test<br/>that would confirm/refute"]
  CNT -->|"0"| DROP["Discard, or write a BLOCKER<br/>(scratch/blockers.md) — never<br/>guess to fill space"]

  HYP -. "second independent source found" .-> FACT
  HYP -. "binary/device REFUTES it" .-> DROP
  FACT -. "structure ok but a const<br/>unverified" .-> INF["INFERRED<br/>(name the exact gap)"]

  S4 == "static reading vs device disagree → device wins" ==> FACT
```

The dotted edges are the parts beginners skip. A HYPOTHESIS is not a dead end — it is a
*queue* waiting for a second source; when one arrives it promotes to FACT, and when the
binary or device *refutes* it (the §5c receipt below), it drops. And a FACT can degrade
to INFERRED the moment you notice the structure is solid but one constant was never
byte-verified.

---

## 7. The five receipts — the method catching a wrong reading

The reason to trust this process is that it has a track record *on this very project*.
The mindset note lists five real corrections up front, *"so you trust the process when
your own first reading turns out wrong."* Verbatim from `course/00_mindset.md:30-48`:

```text
## Receipts: times the method caught us in this very project

These are real corrections from later chapters. They're here up front so you trust
the process when your own first reading turns out wrong:

- A config byte (`cfg_regs=60`) proved my CS1237 register encoder had the **wrong
  bit layout** — it would have configured the ADC to the wrong rate *and* gain.
  Caught by cross-checking three known hardware values (Ch. 4, 8, 12).
- A function I "knew" was a 3×3 grid correction turned out to be a **per-column**
  correction — caught by decompiling the function body instead of trusting a summary
  (Ch. 11).
- A waveform routine I characterized as a "linear interpolation" was actually a
  **trigonometric de-rotation + arg-min** — caught by reading the actual math (Ch. 13).
- An automated extraction's first pass had **6 inverted operators / swapped sin&cos**;
  an adversarial second pass caught all six (Ch. 10).
- A whole port module (`high_low_temp_leveling`) was built on a tidy "mesh-cold,
  mesh-hot, fold the delta" story — and the binary **refuted the premise**: the
  firmware never sets a temperature or re-meshes. A 30-second grep for heater gcode
  undid a model that looked finished (Ch. 13).
```

Map each receipt to the lifecycle in §6 — this is the diagram running for real:

- **Receipt 1 (`cfg_regs=60`).** A single-source register encoder (class 1, the decomp
  reading) was a HYPOTHESIS. Cross-checking against *three known hardware values* (the
  shipped config byte + the datasheet, classes 5/2 vs. the device, class 4) supplied the
  independent sources — and they *disagreed*, exposing a wrong bit layout. The encoder
  would have set the ADC to the wrong rate **and** gain. Caught before flashing.
- **Receipt 2 (3×3 vs per-column).** This is anti-fabrication rule #2 in action: the
  claim came from a *summary* ("I knew it was a 3×3 grid correction"). Decompiling the
  function **body** — getting the actual class-1 evidence instead of the paraphrase —
  showed it was a per-column correction. Trusting a summary is the failure; reading the
  exact output is the fix.
- **Receipt 3 ("linear interpolation" → trig de-rotation + arg-min).** Same shape:
  a prose characterization (a guess) versus the actual math in the decomp. Reading the
  real arithmetic refuted the tidy story. (This is the same `get_bst_time` de-rotation
  that `cmd_AUTO_APAX`'s candidate scoring reuses —
  `workflow_findings_2026-05-28.md:35-36`.)
- **Receipt 4 (6 inverted operators / swapped sin&cos).** This is *independence
  manufactured on purpose*: one extraction pass is one source. An **adversarial second
  pass** is the second, independent source — and it caught all six sign/operator
  inversions. This is precisely the *"verifier caught 6 major errors"* line from the
  findings header in §4 (`workflow_findings_2026-05-28.md:7-8`). Two independent
  implementations agreeing is how you reach CONFIRMED; here they *disagreed*, which is
  how you catch the bug.
- **Receipt 5 (`high_low_temp_leveling` refuted).** The headline receipt for this
  chapter — a finished-looking model killed by the binary in 30 seconds. It gets its own
  walkthrough next.

---

## 8. Landmark walkthrough — a single-source model killed by the binary, then re-bounded

Receipt 5 is worth reading in full because it shows the *entire* lifecycle: a HYPOTHESIS
that looked like a FACT, refuted by a single high-authority source, then carefully
re-bounded — and finally pinned down by the **device oracle**. This is the
`high_low_temp_leveling` arc, verbatim from
`scratch/transcriptions/workflow_findings_2026-05-28.md:322-368`.

**Landmark A — the model that looked finished** (`:322-326`):

```text
## Unknown #5c — high_low_temp_leveling — port model REFUTED (2026-05-28)

The mainline port `high_low_temp_leveling.py` was built on the model "run
BED_MESH_CALIBRATE at two bed temperatures (cold + hot), capture both matrices, fold
the per-cell delta into the active mesh." **The decomp does not support this.**
```

A whole port *module* had already been written on a clean, plausible story: mesh cold,
mesh hot, fold the per-cell delta. It read like a finished feature. But trace its
sourcing: the model came from *one* place — the author's own reconstruction. One source.
By the rule in §2, that was never a FACT; it was a HYPOTHESIS wearing a finished module's
clothes.

**Landmark B — the refutation, by the highest-authority source** (`:328-338`):

```text
Ground truth: `high_low_temp_leveling` is referenced in only two places — the cdef
attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), where it is read once as a boolean at
**decomp L13010 / py source L1857**. Crucially, `cmd_BED_MESH_CALIBRATE` contains:
- **NO bed-temp-setting** — zero `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode
  and zero `heater.set_temp`/`set_temperature` calls; and
- **NO second mesh pass**.
It only *reads* `heater_bed.target_temp` (3×, tied to the log string
`[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s`) to feed the **fall_comp
gate**. So the real feature branches on the *current* bed target temperature
(high vs low) inside a single calibration — it never heats to two temps or re-meshes.
```

This is class-1 evidence (decompiled machine code) refuting the model directly. Note the
*shape* of the refutation: it is stated as **absence proofs you can check** — "zero
`M190`/`M140`/`SET_HEATER`", "NO second mesh pass". Those are falsifiable: if the model
were right, those gcode calls would *have* to exist in `cmd_BED_MESH_CALIBRATE`. They
don't. The flag is read exactly once, as a boolean, at a cited line (`decomp L13010 / py
source L1857`). One authoritative source, pointed straight at the premise, and the
premise fails.

The mindset note's one-liner for this — *"A 30-second grep for heater gcode undid a model
that looked finished"* — is the whole lesson. The model had elaborate structure; the
refutation was a single grep for the gcode commands the model *required* to exist.

**Landmark C — the honest consequence** (`:340-341`):

```text
**Consequence:** the port's two-temperature double-mesh is a fabricated reconstruction.
Flagged prominently in the module header as HYPOTHESIS-grade / not-Creality-faithful.
```

The word used is *"fabricated reconstruction."* The fix is not to quietly delete the
module and move on — it is to **flag it prominently** as HYPOTHESIS-grade so no
downstream reader inherits the error. This is anti-fabrication rule #3 applied
retroactively: the moment a claim is exposed as single-source-and-wrong, it gets the
HYPOTHESIS label loudly.

**Landmark D — re-bounding the real feature** (`:343-361`, shown trimmed at the marked
elisions; the full passage names the config cluster and the decomp arithmetic):

```text
**Deeper transcription (2026-05-28, "figure it out" pass) — what it actually is:**
- **Config ground truth:** `high_low_temp_leveling` is a boolean key, **default True**,
  and set `True` on the active K2 Plus profile
  (`rootfs/.../config/F008_CR0CN240319C13/printer.cfg:350`, also `GS_03_…`). It sits in
  the **thermal/region-leveling config cluster** — immediately above
  `bed_mesh_fall_comp_diagonal/axis` and beside `regional_prtouch_switch/_percentage`,
  `need_steady_regional`, `elevated_chamber_temp`. Not near any temperature setpoint.
/* … decomp ground truth: the L13010 read → __Pyx_PyObject_IsTrue (L13048); the
   conditional spans py lines 1857→1864→1866, ballooning to ~700 decompiled lines … */
- **Verdict:** `high_low_temp_leveling` is a **single-pass probe-region/leveling MODE
  flag** evaluated in cmd_BED_MESH_CALIBRATE's grid-setup — most consistent with
  selecting probe rows/region (the modulo + start_y/end_y) for the temperature-aware
  leveling path, alongside the `regional_*` switches it's configured with. It is
  **definitively not** a two-temperature double-mesh (no temp-set, no 2nd pass).
- **Residual (HYPOTHESIS):** the exact True-vs-False difference (does True restrict the
  Y-band? change probe-row parity? widen the region?) is at the edge of reliable static
  transcription. Clean closure = a **bench A/B**: toggle `high_low_temp_leveling`, run
  `BED_MESH_CALIBRATE`, and diff the probed point set/order in klippy.log.
```

This is the disciplined recovery. After refuting the wrong model, the author does **not**
substitute a new tidy story. Instead the feature is re-bounded with *two* independent
sources — the shipped config (where the flag lives, what it defaults to, what it sits
next to) and the decomp arithmetic (`start_y`/`end_y` + a modulo) — which together
support a **bounded** verdict ("single-pass probe-region MODE flag, definitively not a
double-mesh"). And the part that *those* two sources cannot settle — the exact True-vs-
False behavior — is left explicitly as **Residual (HYPOTHESIS)** with the precise test
that would close it.

**Landmark E — the oracle settles it** (`:370-389`, trimmed):

```text
**BENCH A/B (2026-05-28, read-only) — flag is INERT in a cold standalone cal.**
Ran `BED_MESH_CALIBRATE` cold twice on the live K2 Plus: Run A with
`high_low_temp_leveling:True` (18:31–18:35), then flipped line 351 → `False`,
`FIRMWARE_RESTART` (verified False + Klipper healthy read-only), Run B (18:50–18:54).
/* … */
Result — **no observable difference**:
- Probe grid IDENTICAL (81 points, same coords); probe ORDER identical (center-out spiral).
/* … z_compensation statistically identical: Δ0.46 µm, balanced per-point → noise … */
Conclusion: the decomp branch (start_y/end_y + modulo, py 1857) is **gated on a
condition not met by a cold standalone cal** — most likely bed/chamber at *print* temp
and/or `regional_prtouch_switch` enabled (commented out in this config). For normal cold
meshing the flag does nothing.
```

This is feeder class **④, the runtime trace**, doing exactly what §2 said it would: the
static reading proposed a branch; the device was *asked* (toggle the flag, run the cal,
diff the output) and answered "inert under these conditions." The static HYPOTHESIS is now
**bounded by ground truth** — not "we think it does X" but "under a cold standalone cal it
provably does nothing; the branch must be gated on a condition not present here." And even
that closes with an honest remaining open: *"a heated A/B and/or regional-enabled A/B to
find the condition under which the branch actually diverges."*

The author's own one-line summary of the whole arc (`:367-368`):

```text
This is the golden rule working twice: a single-source (my own port's) model refuted by
the binary, then the binary + shipped config used to bound the real feature.
```

That is the lifecycle diagram from §6, traversed end to end: a candidate finding that
counted as **1** source (HYPOTHESIS), refuted by a higher-authority source (drop), then
rebuilt to **2** independent sources for a bounded FACT, with the device oracle pinning
the residual.

> **UPDATE (2026-05-29) — the residual closed, and why that *strengthens* the lesson.**
> Landmark E left an honest remaining open: the device, asked under a *cold standalone
> cal*, said "inert," and the arc closed at a residual the channel could not expose. That
> residual is now **RESOLVED** — by the one channel the arc had not yet exhausted: a
> line-by-line read of *both arms* of the branch in `cmd_BED_MESH_CALIBRATE`
> (`FUN_000ddc1c`), not the mesh log. `high_low_temp_leveling` is a **probe-traversal-ORDER
> toggle**: it does not gate leveling and does not change *which* points are probed. The
> false arm (`LAB_000e29a8`) is a Y-major serpentine; the true arm reads
> `heater_bed.target_temp` and, only when `target_temp < 80` (the compare is `Py_LT`
> against `DAT_0015dbe0 = PyLong_FromLong(0x50) = 80`, set at `FUN_0001e2cc:161`), runs the
> *transposed* X-major serpentine — and on a hot bed (`>= 80`) it jumps straight back into
> the **identical false-arm code** (`L15141`). This is exactly why every bench A/B in
> Landmark E saw nothing: a serpentine and its transpose visit the **same (x,y) set**, so
> the grid and the regional snap are invariant to the flag, and the hot legs literally run
> the false code — the only thing the flag changes is probe *visit order*, an effect
> `klippy.log`'s point-set never exposed.
>
> Read this against §6's own framing, because it sharpens it rather than breaking it. An
> `UNDETERMINED`/HYPOTHESIS endpoint is provisional **with respect to method** — it states
> what *the channels you exhausted* could not show, not that the truth is unknowable. The
> residual closed the moment we paid for a read we had skipped, not because the earlier
> verdict was sloppy. And the refusal to guess is what *earned* this: the true role —
> probe order — matched **neither** rejected story (the two-temperature double-mesh of
> Landmark B, nor the region/leveling-gate hypothesis of Landmark D), so any confident
> guess would have been a **third** fabrication. The honest residual was the empty slot
> that kept the real answer reachable. Full mechanism and the "honest endpoint reopens"
> treatment live in **RE PhD Ch. 12 §7a** (which holds the verified decomp excerpt — cited
> there, not duplicated here); see also deliverable `prtouch_v3.md` §10 item 7.

---

## 9. Recreate-anywhere recipe

The target was firmware; the discipline is universal. Run this on *any* RE finding —
game logic, a network protocol, a driver, a malware C2 routine.

1. **Enumerate your source classes for this target.** The five from §2 generalize:
   ① the disassembly/decompilation (what runs); ② embedded strings/resources (names,
   format strings, asset paths); ③ the *caller* side (the script/app/protocol peer that
   drives the artifact); ④ a runtime trace (debugger, packet capture, syscall/strace,
   instrumented run) — your **oracle**; ⑤ external references (upstream source if it's a
   fork, prior writeups, vendor docs, datasheets).
2. **Build an Evidence key first** (copy §5). Assign a short tag per concrete artifact,
   pin the address space / version / capture conditions in the tag's note, and mark which
   sources are *primary* vs *corroborating* so you never miscount independence.
3. **For each candidate finding, count independent supporting sources.** Same source read
   twice is **one**. A string and the code that uses it are **two**. An extraction and an
   *adversarial re-extraction* are two (receipt 4).
4. **Apply the label** (the §6 diagram): `≥2 → FACT/CONFIRMED` (cite a line per source);
   `==1 → HYPOTHESIS` (label it + write the test that would confirm/refute); `0 → discard
   or write a blocker`. Degrade FACT→INFERRED if the structure is solid but a specific
   constant was never byte-verified.
5. **Never present a paraphrase as exact.** Paste tool output verbatim in a fenced block,
   or say the word **"summary."** Never approximate an address.
6. **When a higher-authority source refutes a finding, refute it loudly** — flag the
   downstream artifact as fabricated/HYPOTHESIS, don't silently patch it (landmark C).
7. **When static sources can't settle it, ask the oracle** — design the smallest runtime
   experiment that toggles exactly the one variable in question and diff the output
   (landmark E). State what the oracle could *not* yet reach.

**What changes off-target.** The *classes* are constant; the *artifacts* differ. No
decompiler? Class ① is raw disassembly — still authoritative. Source-available fork
(e.g. a Klipper derivative)? Upstream jumps in authority for the unchanged parts (but
beware anti-fabrication rule #4 — cite the upstream line, don't claim you derived it).
No device access? Class ④ is unavailable; your strongest static FACT stays a FACT but
genuinely device-gated questions stay HYPOTHESIS (the honest RE-101 default). Malware?
The runtime trace (sandbox) often *outranks* static analysis because the sample may be
self-modifying or packed — the bytes on disk aren't what runs.

---

## 10. Pitfalls

- **Counting one source as two.** Re-reading the same decompiled function, or citing both
  `[GH]` and an annotation *derived from* `[GH]`, is **one** source. Symptom: two
  citations that would both break on the *same* misread. Fix: ask "could a single error
  invalidate both?" If yes, it's one source — find a genuinely independent second
  (a string, the caller, the device).
- **"Probably" / "presumably" / "appears to" creeping into a fact sentence.** These are
  the linguistic tell of a single-source guess (anti-fabrication rule #3). Symptom: a
  claim with no citation and a hedging adverb. Fix: either cite the evidence and drop the
  hedge, or relabel it **HYPOTHESIS** and write the confirming test.
- **Polishing decompiler output inside a fenced block.** Tidying variable names or
  "fixing" an operator while presenting code as verbatim corrupts the evidence record
  (rule #2). Symptom: your fenced "decomp" reads cleaner than any decompiler emits. Fix:
  paste it raw, or label your cleaned version **summary** explicitly.
- **Address-space confusion.** Citing a number without saying which base it's in
  (`.o` offset vs. Ghidra's `+0x10000` rebase vs. absolute flash). Symptom: a reader
  navigates to your address and finds unrelated code. Fix: state the address space in the
  Evidence key (as `[GH]` does) and emit both forms when they differ.
- **Letting a tidy story outrank the binary.** A clean, complete-sounding model
  (`high_low_temp_leveling`'s two-temperature mesh) *feels* like evidence. It is not. A
  story is a single source — your own reasoning. Symptom: a "finished" finding you never
  traced to a second class. Fix: grep the binary for the artifacts the story *requires*
  to exist (heater gcode, a second pass); absence refutes.
- **Filling a blocked gap with plausible prose.** Symptom: a confidently-worded paragraph
  where you actually couldn't find the function/constant. Fix: anti-fabrication rule #5 —
  stop, write the blocker, leave the gap visible (the INFERRED `% CONST` that *"I could
  not resolve statically"* is the honest model).

---

## 11. Exercise

Use only files already in this repo; do not flash or command the device.

1. **Classify ten findings.** Open `scratch/transcriptions/workflow_findings_2026-05-28.md`
   and pick ten claims. For each, write the source class(es) backing it (①–⑤ from §2) and
   the label it carries (`CONFIRMED` / `INFERRED` / `HYPOTHESIS`). Confirm the file's own
   tags match your independent count. (Start with `RUN_TYPE` at `:18-20` and the
   `% CONST` at `:355-356`.)
2. **Find a single-source claim and write its test.** Locate one HYPOTHESIS in that file
   (the residual True-vs-False at `:362-365` is a clean one). State, in one sentence, the
   *exact* experiment or second source that would promote it to FACT — and which feeder
   class that source belongs to.
3. **Audit one deliverable claim's citation.** In `deliverables/prtouch_v3.md`, pick any
   claim that cites a tag from the Evidence key (`:14-26`). Resolve the tag to its file,
   and decide: is the claim backed by *two independent* tags, or one? If one, it should be
   a HYPOTHESIS — is it labeled as such? (You are the verifier from receipt 4.)
4. **Build your own Evidence key.** Take any binary on your machine (`/bin/ls` works).
   List the source classes available to it (you have ①, ②, and ④; you likely lack ③ and
   the matching upstream commit for ⑤). Write a five-line Evidence key in the §5 style,
   pinning the address space you'd use (`readelf -h` gives the type and base). Then state:
   for a stripped internal function in it, what is the *most* you could ever label
   CONFIRMED, and what stays HYPOTHESIS without source ③ or ⑤?

> **Checkpoint.** You can now take any candidate finding, count its independent
> supporting sources against the five-class ranking, attach the correct label, and cite
> it the way a reader can verify. You've seen the discipline catch five real errors —
> including a finished-looking module the binary refuted in a single grep. Next chapter:
> scoping a target — deciding *what* to reverse and *how far*, before you open a single
> binary.
