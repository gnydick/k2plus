# RE Masters · Chapter 9 — Divergence as a First-Class Artifact

> **Objective.** After this chapter you can document every place your re-implementation
> intentionally or unavoidably differs from the original binary as a **tracked record** —
> carrying the *verified Creality behavior*, the *port behavior*, a *severity* grade
> (`none` / `cosmetic` / `behavioral` / `critical`), and a *bench-validation flag* that
> names the experiment which would settle it. By the end, a divergence in your port is a
> labeled engineering decision someone can audit and act on — never a silent bug waiting
> to surprise the next reader. You'll see it done on five real divergences from the K2
> Plus `prtouch_v3` mainline port, all carried as in-code `NOTE (RE divergence …)` blocks
> *and* rolled up into one master table.

---

## 1. Concept

By this point in the volume you can grade a claim (ch. 1: the triangulation rule),
verify it adversarially, and re-implement a subsystem on a clean host. Re-implementation
forces a question the earlier volumes could dodge: **what do you do when your port and
the binary disagree?**

The naïve answers are both wrong. *"Match the binary bit-for-bit"* is usually impossible
— the binary calls helpers you didn't port, depends on MCU-side state you re-derived
differently, or encodes constants you only recovered as an IEEE low word (ch. 1, §4). And
*"close enough, ship it"* is dishonest: a behavioral difference you didn't write down is
indistinguishable, six months later, from a bug you introduced by accident.

The professional move is the third option: **make each divergence a first-class
artifact.** A divergence record states four things, every time:

1. **What the binary actually does** — *verified*, graded, line-cited (the ch. 1
   discipline applied to the original).
2. **What the port does** — the design you chose instead, and *why* (often: avoid an
   MCU-side dependency, or use a mainline-native mechanism).
3. **The severity** — how much the difference matters: cosmetic, behavioral, or critical.
4. **The bench-validation flag** — the experiment that would *settle* whether the
   divergence is acceptable, promote it, or refute the port.

The transferable principle: **a re-implementation should be self-documenting about its
own fidelity.** No reader — not a teammate, not a future you, not the upstream maintainer
reviewing your PR — should have to *diff the decomp against your source* to discover that
you took a shortcut. The shortcut announces itself, in the source, at the point of
divergence, with the evidence and the test attached.

The K2 Plus port implements this two ways that reinforce each other:

- **In-code `NOTE (RE divergence …)` blocks** sit at the top of each ported class,
  pinning the divergence to the exact code that embodies it.
- **A master divergence table** in the findings document rolls all of them up into one
  matrix you can scan in ten seconds: feature × {Creality verified, port behavior,
  severity/status}.

This chapter teaches both, and the severity vocabulary that grades them.

---

## 2. The severity vocabulary — defined where it's used

A severity label is worthless if "behavioral" means something different in two modules.
So — exactly as ch. 1 demanded that *grade* definitions live next to the claims they
govern — the divergence machinery defines its **severity enum** in the one place every
divergence record is produced: the PortCheck phase of the extraction workflow.

Here is that definition, verbatim, from `scratch/apax_extract_workflow.js:86-98` (the
whole `PORTCHECK_SCHEMA` object, with its sibling `VERIFY_SCHEMA` tail above it for
bearings — this is the third of the three phase schemas in the file):

```javascript
const PORTCHECK_SCHEMA = {
  type: 'object',
  additionalProperties: false,
  properties: {
    target: { type: 'string' },
    port_file: { type: 'string' },
    divergences: { type: 'array', items: { type: 'string' }, description: 'behavioral differences between Creality algo and the port' },
    matches: { type: 'array', items: { type: 'string' } },
    severity: { type: 'string', enum: ['none', 'cosmetic', 'behavioral', 'critical'] },
    recommended_fixes: { type: 'array', items: { type: 'string' } },
  },
  required: ['target', 'port_file', 'severity'],
}
```

Read the schema as a contract — every field is doing a job:

- **`target`** and **`port_file`** — the two things being compared. `target` is the
  verified Creality artifact (a function like `cmd_AUTO_APAX @ FUN_0011a248`); `port_file`
  is the mainline `.py` that re-implements it. A divergence record is meaningless without
  *both* endpoints named.
- **`divergences`** — the list of *behavioral differences* between the two. Note the
  description says **behavioral differences**, not "lines that look different": you are
  comparing *what they do*, not *how they're spelled*.
- **`matches`** — equally important, and beginners always forget it. A credible
  divergence report says what *agrees* as well as what differs. "Everything is different"
  is as useless as "everything matches"; the value is in the *partition*.
- **`severity`** — the graded enum, the heart of this chapter:
  - **`none`** — verified identical behavior. No divergence; recorded so the reader knows
    it was *checked*, not merely unexamined.
  - **`cosmetic`** — differs in a way no observable output depends on (a log message
    count, an internal variable name, a different-but-equivalent code path).
  - **`behavioral`** — produces a *different observable result on some inputs*, but both
    are *valid* ways to meet the goal (e.g. a different brush pattern that still cleans
    the nozzle, a different search that still finds a good PA). The port is not *wrong*;
    it is *different*, and you must be able to say so.
  - **`critical`** — the difference makes the port produce a *wrong* result, or fail to
    meet the subsystem's contract. A critical divergence is a **bug**, and the record
    exists to force it onto someone's fix list — or to get FIXED before merge.
- **`recommended_fixes`** — what you'd change to close the divergence (often: "switch to
  the global-statistic criterion and wire the `err_vari`/`err_dead` config keys").

The single non-obvious discipline here: **`severity` is `required`** (bottom line of the
schema — `required: ['target', 'port_file', 'severity']`), but `divergences`,
`matches`, and `recommended_fixes` are **not**. The schema *forces* you to grade the
divergence and name both endpoints; it does not force you to enumerate every difference.
That is deliberate — the grade is the load-bearing decision; the enumeration is
supporting evidence. You may not skip the grade.

The transferable rule, exactly as in ch. 1 for confidence grades: **the severity
vocabulary is part of the artifact, not folklore.** Define the four levels in the schema
that emits them, with the criterion for each, so "behavioral" on module A means the same
thing as "behavioral" on module B.

---

## 3. Worked example — the master divergence table

A per-module `NOTE` is the *detail*; the master table is the *index*. Here is the entire
port-divergence summary from `scratch/transcriptions/workflow_findings_2026-05-28.md:162-174`,
verbatim, with its lead-in header so you can see it sits right after the nine per-function
findings sections that precede it in the file:

```text
## Port-divergence summary (Creality vs mainline_klipper port)

| Feature | Creality (verified) | My port | Status |
|---|---|---|---|
| apax search | bisection `(a+b)/2`, up+down candidates, persist to `[prtouch default]` | linear sweep `pa+=step`, peak-vs-steady score | divergent — documented in `load_cell_pa_tune.py` NOTE, bench-validate |
| apax score | de-rotation residual (get_bst_time pipeline) | 95th-pct vs median | divergent — documented |
| PRES amplitude | `max-min` peak-to-peak + threshold-pass count | `max-min` percentile in `_score` | minor (sign confirmed) |
| **fall_comp_axis** | per-column `z[:,j] += fit(comp_value)[j]`, comp resized to N | ~~3×3 quantised grid~~ → **per-column resize-to-N** | **FIXED 2026-05-28** (`bed_mesh_fall_comp.py`) |
| **fall_comp_diagonal** | rot90 + per-column resize-to-N on rotated, rot90 back | ~~(i+j)%n modulo band~~ → **rot90 + per-column resize** | **FIXED 2026-05-28** (rotate-back dir + index validated-pending-bench) |
| outlier criterion | global mean±(err_vari·std), dead-band FLOOR | 3×3 neighbourhood, fixed threshold | divergent — documented in `load_cell_outlier_check.py` NOTE |
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
| precise G28 | `abs(median Z) <= g28_prec`; `delta<max_chps` outlier filter | spread `<= okthr`, no max_chps filter | divergent — documented in `load_cell_g28_precise.py` NOTE |
| STATE gate | `STATE==0 → preview` | `STATE==0 → preview` | matches |
```

This is the artifact the whole chapter is about, so read it as a *structured object*, not
prose. The four columns map exactly onto §1's four required things:

- **`Feature`** — the unit of divergence. Eight rows; note the granularity. `apax search`
  and `apax score` are *two separate rows* even though both live in `cmd_AUTO_APAX` — the
  same atomic-claim discipline from ch. 1, §3 (grade the *atom*, not the function). A
  divergence is per-behavior, not per-file.
- **`Creality (verified)`** — column 2 is the *verified original behavior*. Every cell is
  a finding that earned its grade in the sections above it: `bisection (a+b)/2` is the
  §1 CONFIRMED reading; `clamp [0, ~0.1]` carries its INFERRED `~` from §6; `global
  mean±(err_vari·std)` is the §4 CORRECTED criterion. **The "verified" column inherits
  ch. 1's grades** — a divergence is only as trustworthy as the original-side claim it
  diverges *from*.
- **`My port`** — column 3 is what the re-implementation does instead. Read it honestly:
  `linear sweep pa+=step`, `3×3 neighbourhood`, `no max_chps filter`. These are *not*
  apologies; they are design choices, often made to keep the port host-only (no MCU
  dependency) or mainline-idiomatic.
- **`Status`** — column 4 fuses *severity* and *disposition*:
  - **`matches`** — the `STATE gate` row: severity `none`. Verified identical; recorded so
    the reader knows it was checked.
  - **`minor (…)`** — `PRES amplitude` and `thermal now_comp`: ≈ `cosmetic`/low-`behavioral`,
    with the *reason* it's minor in parens (`sign confirmed`, `0.1 cap INFERRED`). The
    INFERRED tag from ch. 1 *propagates here* (ch. 1, §4 traced exactly this).
  - **`divergent — documented …, bench-validate`** — `apax search`, `outlier criterion`,
    `precise G28`: `behavioral`. Each cell names the **in-code NOTE** that carries the
    detail (`load_cell_pa_tune.py` NOTE, `load_cell_outlier_check.py` NOTE, …) and flags
    `bench-validate`. This is the arrow from the table row to the source (§5's diagram).
  - **`FIXED 2026-05-28`** — `fall_comp_axis` and `fall_comp_diagonal`: these *were*
    `critical` (a wrong matrix is a wrong mesh is a wrecked first layer) and were
    **corrected**. The `~~strikethrough~~` literally shows the dead approach
    (`~~3×3 quantised grid~~ → per-column resize-to-N`). The per-column-vs-3×3 arithmetic
    and the `(i+j)%n` refutation are *derived* in Chapter 8 (encoding); here the point is
    only how that fix is *recorded* as a FIXED row. A critical divergence isn't
    documented-and-shipped; it's documented-*and-fixed*, and the record keeps the scar so
    nobody re-introduces the old approach.

The two `**bold**` `FIXED` rows are the most instructive thing in the table. They are the
proof that **the severity grade drives action**: `behavioral` divergences are documented
and deferred to bench validation; `critical` ones are *fixed before merge* and the
record preserves what was wrong. A table where everything is "documented" and nothing is
ever "FIXED" is a table whose author never graded anything `critical` — which, on a real
port, means they weren't looking hard enough.

> **The strikethrough is a methodology, not a typo.** `~~3×3 quantised grid~~ →
> per-column resize-to-N` records *the refuted port hypothesis and its replacement in one
> cell*. This is the same refute-then-correct arc as the `high_low_temp_leveling` saga
> elsewhere in this file (a port model REFUTED by the binary, then rebuilt) — a divergence
> table that shows its corrections is showing its *work*, which is exactly what makes it
> trustworthy.

---

## 4. Worked example — the in-code `NOTE` blocks (where the table grounds out)

The table's `Status` cells point at NOTE blocks "in `load_cell_pa_tune.py`",
"in `load_cell_outlier_check.py`", and so on. Those NOTEs are where a divergence stops
being a table row and becomes *attached to the code that embodies it*. Walk three of
them — they are the same artifact at three severities.

### 4a. `apax search` — a `behavioral` NOTE with a bisection-vs-sweep divergence

Here is the divergence NOTE at the head of the PA-tuning port, verbatim from
`mainline_klipper/klippy/extras/load_cell_pa_tune.py:53-71` (the `class` line and the
start of `__init__` included so you can see the NOTE is bound to the class, not floating
in a comment block elsewhere):

```python
class LoadCellPATune:
    # NOTE (RE divergence, validated 2026-05-28 against FUN_0011a248):
    #   Creality's AUTO_APAX is a BISECTION search, not the linear sweep this
    #   module implements:
    #     - tracks an up-bound and a down-bound, midpoint
    #       `sys_pavl = (a + b)/2 + self.oft_rest` clamped to >= 0;
    #     - RUN_TYPE 0/1/2/3 = stop / run-E-only / run-XYZE / adjust-in-print;
    #     - CUT_CONT = gcmd int stored as self.run_cont, a scalar pass count
    #       (number of extrusion/measurement passes; the len-1 is on the
    #       up/down candidate-PA lists, NOT on run_cont);
    #     - candidate SCORING uses the get_bst_time de-rotation residual
    #       (min-max scaling -> atan de-rotation -> window min-filter ->
    #       trimmed-mean baseline -> argmin), NOT this module's peak-vs-steady;
    #     - on finish it persists the tuned PA:
    #       configfile.set("prtouch default", "sys_pavl", v) + SAVE_CONFIG,
    #       then SET_PRESSURE_ADVANCE ADVANCE=%.3f.
    #   This module's linear sweep + peak-to-peak score is a simpler, working
    #   approximation. A bit-faithful port needs the bisection bounds + the
    #   get_bst_time waveform pipeline; bench-validate before adopting.
    #   See scratch/transcriptions/workflow_findings_2026-05-28.md §1 and §3.
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")
```

Dissect this NOTE against §1's four required things — it is the template every divergence
NOTE follows:

1. **What the binary does (verified).** The first 14 comment lines are *pure Creality
   behavior*: the bisection midpoint `sys_pavl = (a + b)/2 + self.oft_rest`, the
   `RUN_TYPE` enum, the `CUT_CONT → self.run_cont` wiring, the five-stage `get_bst_time`
   scoring pipeline, and the `SAVE_CONFIG` persistence. Every one of these is a finding
   from the workflow document — and crucially, the NOTE is `validated 2026-05-28 against
   FUN_0011a248`: it *names the verified original* (the function address) and the date,
   so the reader can trace it back to the ch.-1-graded source. This column is only as good
   as its triangulation; the NOTE says where to check.
2. **What the port does.** `This module's linear sweep + peak-to-peak score is a simpler,
   working approximation.` Honest, in one sentence: the port is *simpler* and *works*, but
   it is *not* the original algorithm. No hand-waving.
3. **The severity (implied `behavioral`).** It produces a different PA value by a
   different search and a different score — a different observable result, but a valid one
   ("a … working approximation"). In the master table this is exactly the `divergent —
   documented` (behavioral) row.
4. **The bench-validation flag.** `bench-validate before adopting.` and the *pointer to
   the exact findings sections* (`§1 and §3`) that specify what a faithful port would need.
   The NOTE doesn't just say "this differs"; it says **what experiment settles it** and
   **where the spec lives**.

The architectural choice is stated too — *why* the port diverged: an earlier line in the
file's header (`load_cell_pa_tune.py:43-47`) says the port "intentionally stays host-only
to avoid an MCU-side dependency." That is the legitimate reason a `behavioral` divergence
is *acceptable* rather than a bug: matching the binary would require the MCU-side
`get_bst_time` waveform pipeline the port deliberately doesn't carry.

> **UPDATE (2026-05-29) — the corrected line, and the lane it teaches.** The NOTE above
> originally bounded `CUT_CONT → self.run_cont` as a "continue/cut iteration count
> (`down_cnt = len(run_cont)-1`)" — a misread, corrected **in place** in the quoted block:
> `self.run_cont` is a **scalar pass count** (the number of extrusion/measurement passes),
> consumed as `range(self.run_cont)` over an `M82`-extrude loop (`FUN_0011a248`
> L18913→L18955), also as `range(ceil(run_cont/k))` (L14096) and reported as `run_cnt=%d`;
> the `len-1`/sort lives on the *separate* up/down candidate-PA lists, not on `run_cont`.
> (Fixing the verified-original text inside an existing NOTE is itself the §2 discipline —
> *quote the original; if the quote was wrong, correct it* — not a rewrite of the divergence
> record.) The methodology worth carrying forward: the **`gcmd.get_int` relay** that
> *defines* `run_cont` and its **consumption sites** that *spend* it (the `range()` loop, the
> `%d` count report, the division) are **two independent triangulation lanes**, even though
> both live in the same binary. The semantics were promoted by reading the consumption lane —
> not by waiting for an external v1/v2 precedent that never existed. So "no second source" is
> itself a claim to keep testing: a value's *consumption* site can corroborate its
> *definition* site without any external artifact. Full transcription: deliverable
> `prtouch_v3.md` §10.1; the matching endpoint write-up is PhD Ch.12 §7 (its `CUT_CONT`
> UPDATE blockquote).

### 4b. `precise G28` — a `behavioral` NOTE with two concrete, testable differences

From `mainline_klipper/klippy/extras/load_cell_g28_precise.py:42-54` (class line through
the start of `__init__`):

```python
class LoadCellG28Precise:
    # NOTE (RE divergence, validated 2026-05-28 against FUN_000854f8):
    #   Creality's prec_get_zeor_z differs from this module's
    #   spread<=okthr scheme in two ways worth bench-validating before
    #   adopting:
    #     1. Outlier filter on the raw per-sample deltas:
    #          valid = [d for d in deltas if d < self.max_chps]
    #        where max_chps is the config `prth_max_chps` (K2 Plus default 8).
    #     2. Central value = median(valid Z) if len>=3, else mean; and
    #        convergence is `abs(median_z) <= g28_prec` (NOT a max-min spread
    #        test). The loop is nested (inner range(samples) with a 3-substep
    #        do-loop), converging per-sample rather than per-round.
    #   See scratch/transcriptions/workflow_findings_2026-05-28.md §7.
    def __init__(self, config):
```

Same template, and notice the **specificity** that makes a NOTE actionable rather than
vague. It does not say "the outlier handling is different." It says exactly what the
binary does — `valid = [d for d in deltas if d < self.max_chps]` with `max_chps` bound to
the real config key (`prth_max_chps`) and its real default (`8`) — and exactly what the
port does instead (`spread<=okthr`). A reader can implement the fix *from the NOTE alone*,
because the verified original is quoted as runnable Python, not paraphrased. This is the
ch. 1 anti-fabrication rule applied to a NOTE: **quote the verified behavior; don't
summarize it.**

The two numbered differences are *separable atoms* (the outlier filter; the
median-vs-spread convergence). Each could be bench-validated independently. That is why
the master table can carry the whole module as one `divergent — documented` row while the
NOTE carries the two atoms — the table indexes, the NOTE specifies.

### 4c. `nozzle_clean` — three divergences, all explicitly *behavioral, not correctness*

The most important severity *distinction* — `behavioral` vs `critical` — is taught best by
a NOTE that makes it explicitly. From
`mainline_klipper/klippy/extras/load_cell_nozzle_clean.py:35-48`:

```python
# NOTE — documented divergences from the decompiled Creality routine (verified
# 2026-05-28; see scratch/transcriptions/workflow_findings_2026-05-28.md §5b):
#   1) Brush path: Creality jitters with random.uniform (FUN_00065888
#      L1339-1381) to spread brush wear; this port randomizes only the anchor
#      (random.Random) then serpentines deterministically around it (alternating
#      L-R, y stepped by p%4). Behavioural, not correctness — both scrub the
#      configured rectangle and both spread wear via randomness.
#   2) Motion: Creality delegates the physical scrub to a `BOX_NOZZLE_CLEAN`
#      gcode macro (L4159); this port inlines toolhead.manual_move so it needs
#      no Creality-specific macro.
#   3) Creality boosts accel (`SET_VELOCITY_LIMIT ACCEL=5000 ACCEL_TO_DECEL=
#      30000`, restored after) during the scrub; this port leaves limits alone.
# Matches confirmed: HOT_MIN_TEMP/HOT_MAX_TEMP gcode args, M104/M109 heat
# bracket, requires-homed-XYZ, and a probe-for-reference-Z step.
```

Three things make this the exemplar NOTE of the chapter:

1. **It grades each divergence in-line.** Divergence (1) is tagged `Behavioural, not
   correctness` *in the text*, with the justification immediately after: `both scrub the
   configured rectangle and both spread wear via randomness`. That clause is the severity
   *argument* — it says why a `random.uniform` jitter and a seeded serpentine are
   *equivalent for the goal* (spread brush wear over the pad), so the difference is
   `behavioral`/`cosmetic`, never `critical`. **A severity grade you can't justify is a
   guess; this one shows its reasoning.**
2. **It carries the `matches` partition** (the schema's optional-but-valuable field, §2):
   the last two lines, `Matches confirmed: HOT_MIN_TEMP/HOT_MAX_TEMP …`, enumerate what
   *agrees*. Without it the reader can't tell whether the three divergences are the *whole*
   story or just the differences the author happened to notice. With it, the comparison is
   a partition: these things differ, those things match, nothing is unexamined.
3. **It states the *why* for each divergence** — and the why is always "avoid a
   Creality-specific dependency": (2) inlines `toolhead.manual_move` so the port `needs no
   Creality-specific macro` (`BOX_NOZZLE_CLEAN` doesn't exist on mainline). That is the
   same legitimate-reason pattern as 4a: a divergence is *acceptable* when it buys
   portability and *costs* only an equivalent-result behavioral difference.

Stack 4a/4b/4c and the pattern is mechanical: **every NOTE names the verified original
(with address + date), quotes what it does, states what the port does instead, grades the
difference (with a justification when it's `behavioral`-not-`critical`), and either points
at a bench test or — for `cosmetic` — argues equivalence.** That is a divergence record.

---

## 5. Diagram — the table-to-NOTE map, colored by severity

The two artifacts are one system: the master table (§3) is the *index*, each in-code NOTE
(§4) is the *detail*, and the `Status` cell is the *arrow* between them. The diagram
renders the table as a matrix — feature × {Creality verified, port behavior, severity /
status} — with each row's color set by severity, and an arrow from each `behavioral`/
`critical` row to the source NOTE that documents it.

```{mermaid}
flowchart LR
  subgraph TABLE["Master divergence table — workflow_findings_2026-05-28.md:162-174"]
    direction TB
    H["feature │ Creality (verified) │ port behavior │ severity/status"]
    R1["apax search │ bisection (a+b)/2, up+down, SAVE_CONFIG │ linear sweep pa+=step │ behavioral"]
    R2["outlier criterion │ global mean±(err_vari·std), dead-band FLOOR │ 3×3 + fixed threshold │ behavioral"]
    R3["precise G28 │ abs(median Z)<=g28_prec; delta<max_chps │ spread<=okthr │ behavioral"]
    R4["nozzle clean │ random.uniform jitter + BOX_NOZZLE_CLEAN macro │ seeded serpentine, inline │ cosmetic/behavioral"]
    R5["thermal now_comp │ clamp [0, ~0.1] (0.1 INFERRED) │ clamp >=0, no upper cap │ cosmetic/minor"]
    R6["STATE gate │ STATE==0 -> preview │ STATE==0 -> preview │ none (matches)"]
    R7["fall_comp_axis │ per-column z[:,j]+=fit(comp)[j] │ was 3×3 grid → FIXED │ was critical"]
  end

  R1 -->|"NOTE @ load_cell_pa_tune.py:53-71<br/>bench-validate"| N1["NOTE (RE divergence) FUN_0011a248"]
  R2 -->|"NOTE @ load_cell_outlier_check.py:61-75<br/>bench-validate"| N2["NOTE (RE divergence) FUN_000c26f0"]
  R3 -->|"NOTE @ load_cell_g28_precise.py:43-54<br/>bench-validate"| N3["NOTE (RE divergence) FUN_000854f8"]
  R4 -->|"NOTE @ load_cell_nozzle_clean.py:35-48<br/>'Behavioural, not correctness'"| N4["NOTE (RE divergence) FUN_00065888"]
  R7 -->|"FIXED 2026-05-28<br/>bed_mesh_fall_comp.py"| N7["corrected: per-column resize-to-N"]

  SEV{{"severity enum (apax_extract_workflow.js:94)<br/>none · cosmetic · behavioral · critical"}}
  SEV -. "grades every row" .-> TABLE

  style R6 fill:#117733,color:#fff
  style R5 fill:#88CCEE,color:#000
  style R4 fill:#88CCEE,color:#000
  style R1 fill:#E69F00,color:#000
  style R2 fill:#E69F00,color:#000
  style R3 fill:#E69F00,color:#000
  style R7 fill:#D55E00,color:#fff
  style N1 fill:#222,color:#fff
  style N2 fill:#222,color:#fff
  style N3 fill:#222,color:#fff
  style N4 fill:#222,color:#fff
  style N7 fill:#222,color:#fff
```

Read the diagram as the system it is: the **severity enum** (bottom) grades every row;
each row's *fill color* is its grade — green `none` (matches), blue `cosmetic`/minor,
amber `behavioral` (documented, bench-validate), red `critical` (must be FIXED, here shown
as the corrected `fall_comp_axis`). Every amber and red row has an **arrow to its in-code
NOTE**, labeled with the file:line and the disposition (`bench-validate`, or the explicit
`'Behavioural, not correctness'` argument for the blue nozzle-clean row). The green
`STATE gate` row has *no* arrow — `none` severity needs no NOTE beyond "matches", because
there is nothing to document or defer. **The presence or absence of an outgoing arrow is
itself information**: every divergence that matters reaches down into the source; the one
that doesn't, doesn't.

---

## 6. Recreate-anywhere recipe

The K2 Plus specifics (Cython, Klipper, `prtouch_v3`) drop away; the discipline is
target-agnostic. For *any* re-implementation of a reverse-engineered subsystem:

1. **Compare behavior, not text.** For each *atom* of behavior (ch. 1, §1 — grade atoms,
   not functions), ask: does the port produce the same observable result as the verified
   original on the same inputs? Spelling differences are not divergences; *result*
   differences are.
2. **For every divergence, record four fields** (the §1 contract / the `PORTCHECK_SCHEMA`):
   the *verified original behavior* (quoted, line-cited, ch.-1-graded — never paraphrased),
   the *port behavior*, the *severity*, and the *bench-validation flag* (or, for
   `cosmetic`, the equivalence argument).
3. **Grade with a fixed vocabulary, defined in the artifact.** `none` / `cosmetic` /
   `behavioral` / `critical` works for most targets; pin the criterion for each level in
   the schema/template that emits the records, so the grade is consistent module-to-module.
4. **Make severity drive disposition.** `none`/`cosmetic` → document and move on.
   `behavioral` → document, attach the bench test, *defer with eyes open*. `critical` →
   **fix before shipping**; keep the record (with the dead approach struck through) so it
   can't regress.
5. **Carry the record where the code lives.** A divergence in the *source* belongs in an
   in-code NOTE at the point of divergence (bound to the class/function), pinned to the
   verified original's address/symbol and date. The master table is the *index over* those
   NOTEs, not a substitute for them.
6. **Always record the `matches`, not just the `divergences`.** A comparison without a
   "what agrees" partition can't tell the reader whether your divergence list is complete.
7. **Propagate the upstream grade** (ch. 1, §8, step 6): if the verified-original side of a
   divergence is `INFERRED`, say so in the divergence record (the `thermal now_comp` row's
   `0.1 cap INFERRED` is the model) — the divergence is at most as solid as the claim it
   diverges from.

**What changes off-target.** Re-implementing a *network protocol* → a divergence is "we
send field X where the original sent Y"; the bench test is a packet capture A/B. A *game
mod* → divergences are visual/behavioral, bench-validated by a recorded playthrough. A
*driver* → divergences are register-write sequences, validated against a bus trace. The
record's four fields and the severity ladder are invariant; only the *evidence class* of
the bench test (ch. 1, §6) changes with the target.

---

## 7. Pitfalls

- **The silent shortcut.** You take a simpler approach under deadline and *don't* write it
  down, intending to "come back to it." *Symptom:* months later, a behavioral difference
  that's indistinguishable from a bug — nobody can tell if it was a decision or an
  accident. *Fix:* the NOTE goes in *when you make the choice*, at the point of divergence,
  not "later." A divergence you didn't document is a divergence you'll re-discover the hard
  way.
- **Grading by feeling instead of by criterion.** Calling something `cosmetic` because it
  *seems* minor. *Symptom:* a `cosmetic` grade with no equivalence argument. *Fix:* a
  `cosmetic`/`behavioral` grade needs the justification the nozzle-clean NOTE shows —
  *why* the different brush pattern is equivalent for the goal. No justification ⇒ you
  don't actually know it's not `critical`.
- **Paraphrasing the verified original.** Writing "the outlier handling differs" instead
  of quoting `valid = [d for d in deltas if d < self.max_chps]`. *Symptom:* a NOTE nobody
  can implement the fix from. *Fix:* quote the verified original as runnable code with the
  real config keys and defaults (ch. 1's anti-fabrication rule applies to NOTEs too).
- **Documenting a `critical` divergence and shipping it anyway.** Treating "I wrote it
  down" as sufficient for a *wrong result*. *Symptom:* a `critical`/`divergent` row that
  never becomes `FIXED`. *Fix:* `critical` means fix-before-merge; the `fall_comp_axis`
  row was a wrong-matrix bug and the disposition was `FIXED 2026-05-28`, not "documented."
  Documentation is for *acceptable* differences; bugs get fixed.
- **Inheriting a false grade from a weak original.** Marking a divergence `behavioral`
  when the *verified-original* side is itself only `HYPOTHESIS`. *Symptom:* a confident
  divergence record built on an un-triangulated claim. *Fix:* propagate the upstream grade
  (§6, step 7) — a divergence can be no more certain than the original behavior it claims
  to differ from. If the original is `INFERRED`, say so in the record (the `~0.1` model).
- **Forgetting the `matches`.** Listing only differences. *Symptom:* the reader can't tell
  if your divergence list is exhaustive. *Fix:* always record what agrees; a partition,
  not a difference list.

---

## 8. Exercise

Author a divergence record for the **`apax search`** divergence (bisection vs linear
sweep) — using *only* the verified findings and the port NOTE already in this repo, and
the `PORTCHECK_SCHEMA` shape from §2.

1. **Gather the two endpoints from real files.**
   - *Verified Creality behavior:* `scratch/transcriptions/workflow_findings_2026-05-28.md`
     §1 (the bisection midpoint `sys_pavl = (a + b)/2 + self.oft_rest`, up+down candidate
     tracking, `SAVE_CONFIG` persistence) and §3 (the `get_bst_time` scoring pipeline).
   - *Port behavior:* the NOTE at `load_cell_pa_tune.py:53-71` (the linear sweep
     `pa += step` + peak-vs-steady score).

2. **Write a `PORTCHECK_SCHEMA`-shaped record** — a JSON object with exactly the fields
   `target`, `port_file`, `divergences` (array), `matches` (array), `severity` (one of
   `none`/`cosmetic`/`behavioral`/`critical`), `recommended_fixes` (array). Populate
   `target` with the verified function (`cmd_AUTO_APAX @ FUN_0011a248`) and `port_file`
   with `klippy/extras/load_cell_pa_tune.py`. Put each *atom* of difference in its own
   `divergences` entry (the search shape; the candidate scoring; the persistence step) —
   line-cited to §1/§3 as the NOTE does.

3. **Justify the severity you assign — in one paragraph.** Is bisection-vs-linear-sweep
   `cosmetic`, `behavioral`, or `critical`? Argue it from the *observable result*: do the
   two searches reach the *same* PA value, a *close* one, or potentially a *wrong* one?
   (Sketch: it is `behavioral`, not `cosmetic` — the two searches can converge to
   *different* PA values from the same captures, so the observable output differs — but not
   `critical`, because the port's linear sweep is "a simpler, working approximation"
   (per the NOTE) that still produces a *usable* PA. Contrast `fall_comp_axis`, which was
   graded `critical` because a wrong matrix is a wrong mesh, not merely a different one.)

4. **Fill `recommended_fixes` and the bench-validation flag.** From the NOTE: a bit-faithful
   port needs `the bisection bounds + the get_bst_time waveform pipeline`. Name the *bench
   test* that would settle whether the divergence matters in practice: run `AUTO_APAX` on
   the live `k2plus` and compare the port's converged PA against the firmware's
   `SET_PRESSURE_ADVANCE ADVANCE=…` / saved `[prtouch default] sys_pavl` for the same
   filament — what numeric agreement would let you *downgrade* the severity, and what gap
   would *promote* it toward `critical`?

> **Checkpoint:** you can now take any divergence between your port and the original and
> turn it into a record that names both endpoints, quotes the verified original, grades the
> difference against a fixed severity vocabulary, justifies that grade, and either attaches
> the bench test (`behavioral`) or argues equivalence (`cosmetic`) — and you know that a
> `critical` divergence is a bug to fix, not a note to file. Combined with ch. 1's
> triangulation grades flowing *into* the "verified" column, your port is now
> self-documenting about its own fidelity. The volume's remaining work is the one thing a
> divergence record can only *defer*: the bench validation that settles the
> `behavioral` rows — which is where Volume PhD picks up.
