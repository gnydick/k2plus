# RE Masters · Chapter 2 — Reading Against the Grade: CONFIRMED vs INFERRED vs HYPOTHESIS in the Wild

> **Objective.** After this chapter you can read a *finished* RE writeup — a findings
> doc, a deliverable, a port comment — and instantly separate what is **byte-proven**
> (CONFIRMED) from what is **structurally inferred** (INFERRED) from what is a **labeled
> guess** (HYPOTHESIS) — even when all three sit on the *same line*. And you can write
> claims that **carry their own grade inline**, so a downstream consumer — the engineer
> porting the subsystem to a clean host — never over-trusts a number you never pinned.
> You'll see the grade ride *next to each operator and each constant* in the K2 Plus
> `prtouch_v3` findings, then watch the same grade survive the trip into a port file's
> code comment.

---

## 1. Concept

Chapter 1 taught you to *assign* a grade by counting independent evidence classes. That
is the **producer** side: you have the binary open, you do the triangulation, you decide
CONFIRMED / INFERRED / HYPOTHESIS. This chapter is the **consumer** side, and it is a
different skill — the one that sits between Chapter 1's grading rule and Chapter 3's
adversarial *production* of grades at scale. Most of the time you are not the one who reverse-engineered the
function — you are the porter, the security reviewer, the next-quarter-you who inherited
a 700-line findings doc and has to *act* on it. You cannot re-derive every claim. You
have to **read the grades that are already written down and weight your actions by them.**

That only works if the grade is *legible* — and the load-bearing insight of this chapter
is that a grade attached to a *whole section* is nearly useless to a consumer, while a
grade attached to a *single operator or constant* is gold. Consider a formula like
`max(0.0, min(0.1, now_comp))`. If the section header says "INFERRED", the porter does
not know whether the `max`, the `0.0`, the `min`, or the `0.1` is the soft part. If the
*line* says `lower 0 CONFIRMED; upper bound 0.1 INFERRED`, the porter knows *exactly*
which screw is loose — and ships the floor as a hard constant while making the cap a
config-tunable with a NOTE. **Grade granularity is the difference between a port that
ships a bug and one that ships a documented assumption.**

The transferable principle, stated as a contract:

> **Evidence grading is not decoration. It is the contract between the RE author and
> whoever acts on the findings.** A claim that does not carry its grade *at the
> granularity of the thing that could be wrong* is a claim that invites over-trust.

This is the project's own discipline. Chapter 1 quoted the findings-file legend that
*defines* the grades (`CONFIRMED = both agents agree + line-cited; INFERRED = structure
confirmed, exact constant/semantic not byte-verified`). This chapter shows what those
definitions look like when they are **applied at operator resolution** — and what happens
to the grade when the claim crosses out of the findings doc and into shipping Python.

A consumer's reading loop, which the rest of the chapter trains:

1. Find the claim's **grade tag** (CONFIRMED / INFERRED / RESOLVED / CORRECTED /
   HYPOTHESIS / DEFERRED).
2. Ask **what granularity** it covers — the whole formula, or one operand?
3. For anything below CONFIRMED, find the **stated reason** it isn't fact, and the
   **named experiment** that would promote it.
4. Carry that grade **into whatever you build** — a hard line of code for CONFIRMED, a
   tunable + NOTE for INFERRED, a deferred/bench-flagged item for HYPOTHESIS.

---

## 2. The grade vocabulary, read at operator resolution

Before the worked examples, fix the vocabulary as a *reader* sees it in this project —
not just the three textbook grades, but the other core grades (CORRECTED, RESOLVED,
DEFERRED) and the PARTIALLY RESOLVED transitional tag the findings doc uses that a
consumer must not skim past. This is the volume's single authoritative legend, covering
all six canonical grades — CONFIRMED / INFERRED / HYPOTHESIS / CORRECTED / RESOLVED /
DEFERRED:

- **CONFIRMED** — two independent classes agree, line-cited. The consumer treats it as
  fact: hard-code it.
- **INFERRED** — structure confirmed, but a *specific constant or semantic* is not
  byte-verified. The consumer treats the *shape* as fact and the *value* as a strong
  default that must remain changeable.
- **HYPOTHESIS** — one class, no independent second. The consumer must not build a
  correctness-critical path on it; defer it or flag it for the bench.
- **CORRECTED** — *a grade that flipped.* The first pass read something one way; an
  independent verifier read it the other way and won. This tag is a **warning to the
  consumer**: this exact claim was wrong once, so the obvious-but-wrong reading is
  *known* and named. A consumer who sees CORRECTED should be *more* careful here, not
  less — the trap has already caught someone.
- **RESOLVED / PARTIALLY RESOLVED** — existence/wiring is fact, but the *meaning* may
  still be HYPOTHESIS. Chapter 1 dissected `CUT_CONT (RESOLVED)` exactly here. (PARTIALLY
  RESOLVED is a transitional tag, not a core grade: existence RESOLVED, meaning
  HYPOTHESIS.)

  > **UPDATE (2026-05-29): `CUT_CONT`'s meaning is now CONFIRMED — and how it promoted is
  > a lesson for the *consumer* about counting evidence lanes.** The exemplar this entry
  > leans on has graduated: `CUT_CONT` → `self.run_cont` is a **scalar integer = the number
  > of extrusion/measurement passes**, consumed as `range(self.run_cont)` driving an
  > `M82`-extrude loop (`FUN_0011a248` L18913 → L18955), also `range(ceil(run_cont/k))`
  > (L14096) and reported as `run_cnt=%d` (L9301/L27035); the `gcmd.get_int('CUT_CONT')`
  > relay reads at L932 and stores at L1214, with the cdef attr at `FUN_00019410` L320 and
  > the `apax_run_cont` config-default key. The "existence RESOLVED, meaning HYPOTHESIS"
  > split this entry teaches was the honest *reader's* snapshot at the time — but a consumer
  > should keep testing the very claim that *kept* it HYPOTHESIS, namely "there is no second
  > source." There was. **"No second source" is itself a claim with a granularity.** The
  > value's *definition* site (the `get_int` relay) and its *consumption* sites (the
  > `range()` loop, the `%d` count report, the division) are **independent triangulation
  > lanes** — and a consumer reading a `RESOLVED`-meaning-`HYPOTHESIS` tag should ask whether
  > the author exhausted the consumption lane or only read the relay. The missing v1/v2
  > precedent (the "external" lane) was never needed: a second lane lived *inside the same
  > binary*. Do not conflate "no external precedent" with "only one lane." Cross-links:
  > deliverable `prtouch_v3.md` §10.1 + §10 item-7 trailer; PhD Ch. 12 §7 UPDATE (the
  > endpoint-side telling, including why no external precedent was required).
- **DEFERRED** — navigable/spec-complete, but numeric or behavioral closure was not
  achieved or not attempted; graded *separately* from the spec grade. The consumer treats
  the structure at its stated grade but knows the *numbers* are unvalidated until a bench
  or numeric reproduction closes them (the `get_bst_time` "numeric repro DEFERRED" at §6,
  and ch.6 §6's "byte-repro honestly DEFERRED"). This completes the six canonical grades —
  CONFIRMED / INFERRED / HYPOTHESIS / CORRECTED / RESOLVED / DEFERRED.

The reason these matter at *operator* resolution is that a real formula mixes them. The
findings doc's bisection-midpoint claim is CONFIRMED *per arithmetic op*. The outlier
criterion is CONFIRMED in shape, INFERRED in one exponent, and CORRECTED in one
comparison — **all in the same five lines.** Learn to read each token's grade
separately, because the author wrote them separately.

---

## 3. Worked example A — a CONFIRMED formula, graded *per operator*

The gold standard for "this is byte-proven" is not a section that *says* CONFIRMED — it
is a formula where **every arithmetic operation carries its own decompiled line cite.**
The `cmd_AUTO_APAX` bisection midpoint is exactly that. Here is the finding verbatim,
`scratch/transcriptions/workflow_findings_2026-05-28.md:29-44` (the surrounding bullets
included so you can see *where in the AUTO_APAX section* this sits and what frames it):

```text
- **Bisection midpoint (CONFIRMED ops)**: `sys_pavl = (a + b)/2 + self.oft_rest`,
  then clamp `<0 → 0` (Add L8851, TrueDivide-by-2 L8863, Add oft_rest L8887,
  RichCompare-vs-0 L8922). This is binary search between an up-bound and a
  down-bound, not `pa += step`.
- **Candidate scoring reuses the get_bst_time de-rotation** (see §3): per-element
  `round((acc/idx)*(-sin θ) + round(item-acc)*cos θ)` (L26300-26390) — the same
  atan-derived rotation used to flatten the force waveform; the residual after
  de-rotation scores each PA candidate.
- Convergence/apply (CONFIRMED): reports `run_cnt/up_cnt/up_pas` (UPAS, L26908)
  and `run_cnt/down_cnt/down_pas` (DPAS, L27178), then
  `SET_PRESSURE_ADVANCE ADVANCE=%.3f % self.sys_pavl` (L27317) and — gated by a
  flag — `configfile.set("prtouch default", "sys_pavl", value)` + `SAVE_CONFIG`
  (L27554-27647). **apax persists the tuned PA to the `[prtouch default]` config
  section.**
- Search is **upward-and-downward** (both UPAS and DPAS candidates tracked) →
  consistent with bisection, contradicting the earlier "upward only" note.
```

Read the parenthetical `(CONFIRMED ops)` as a *consumer*, and notice what makes this the
strongest possible grade — stronger than a section-level CONFIRMED:

1. **Each operator in the formula has its own line cite.** The claim is
   `sys_pavl = (a + b)/2 + self.oft_rest`, and it does **not** stop at "this is a
   midpoint." It decomposes into four decompiled operations, each pinned:
   - **`Add L8851`** — the `a + b`.
   - **`TrueDivide-by-2 L8863`** — the `/2`.
   - **`Add oft_rest L8887`** — the `+ self.oft_rest`.
   - **`RichCompare-vs-0 L8922`** — the `< 0 → 0` clamp tail.

   A consumer can open `cmd_AUTO_APAX`'s decomp at L8851 and *see the `PyNumber_Add`*.
   This is the finest grade granularity in the document: not "the formula is CONFIRMED"
   but "**this `+` is at L8851, that `/2` is at L8863.**" If a porter mis-implements the
   midpoint, the finding tells them which of four lines to re-check.

2. **The grade is anchored to a structural claim, not just arithmetic.** The same bullet
   asserts *what the formula is* — `binary search between an up-bound and a down-bound,
   not pa += step` — and the final bullet supplies the *independent* second class for
   that structural claim: the reporting strings `UPAS`/`DPAS` (with their own cites
   L26908/L27178) show **both** an up-candidate and a down-candidate are tracked. That
   is the bisection's fingerprint visible in a *different* artifact (the help/log
   strings) than the arithmetic (the decompiled ops). Two classes → the *structure* is
   CONFIRMED, same as Chapter 1's `RUN_TYPE`.

3. **Note what is NOT graded CONFIRMED in the same block.** The very next bullet —
   candidate scoring — is *not* tagged CONFIRMED ops. It says the score `round((acc/idx)
   *(-sin θ) + round(item-acc)*cos θ)` (L26300-26390) *reuses the get_bst_time
   de-rotation*, and that pipeline is the one the findings doc elsewhere marks
   **numeric-repro DEFERRED** (workflow_findings L226-235: "Byte-exact numeric
   reproduction DEFERRED … feeding the formula the logged SRC/FTR waveforms gives
   ~2/380"). So a careful consumer reads this block as: *midpoint = CONFIRMED arithmetic;
   scoring = structurally identified but numerically unclosed.* Two sibling bullets, two
   grades — exactly the per-claim discipline Chapter 1 §3 flagged on `RUN_TYPE` vs
   `CUT_CONT`.

**Consumer action for CONFIRMED-ops arithmetic:** hard-code it. There is nothing to
tune. A port that computes the next PA candidate writes `mid = (a + b) / 2.0 + oft_rest`
and clamps `< 0`, and the porter knows the four operations are each pinned to a line
they can re-open if a bench number disagrees. This is the bar an INFERRED or HYPOTHESIS
claim *fails to meet* — and §4 and §5 show exactly how they fail it.

---

## 4. Worked example B — INFERRED and CORRECTED in the *same five lines*

The outlier-criterion section is the chapter's centerpiece because it carries **three
different grades on three different parts of one formula**, written inline so a consumer
can tell them apart at a glance. Verbatim, `scratch/transcriptions/workflow_findings_2026-05-28.md:86-100`
(the whole `probe_outlier_check` head, so the graded tokens sit in context):

```text
## 4. probe_outlier_check (FUN_000c26f0, 19,828 lines)

- **Detection criterion uses GLOBAL mean + std-dev** (CONFIRMED), not a 3×3
  neighbourhood: `mean = sum(errs)/len`; `var = sum((x-mean)**2)/len`;
  `spread = var**0.5` (std-dev; exponent INFERRED 0.5).
- **Limits with dead-band as a FLOOR (CORRECTED — min/max were inverted):**
  `up_lim = max(mean + err_vari*spread, +err_dead)`,
  `dn_lim = min(mean - err_vari*spread, -err_dead)`.
  So `err_dead` is a **minimum band half-width** (prevents over-flagging when
  statistical spread is tiny), NOT a cap. A cell is an outlier if its residual
  is outside `[dn_lim, up_lim]`; flagged cells recorded as `(i, j, ext[i][j])`.
- Reprobe (outlier_check[3/4]): each retained outlier re-probed up to 5× with a
  hard-coded per-retry XY-nudge matrix; outer retry gated on `self.err_trys`
  (the exact `!= 0` vs other operator was contested — treat as INFERRED).
```

Now read it as a consumer, token by token. There are **four** distinct grades hiding in
this block, and the author put each one exactly where the uncertainty lives:

1. **`(CONFIRMED)` on the *shape* — global mean + std-dev.** "Detection criterion uses
   GLOBAL mean + std-dev … not a 3×3 neighbourhood" is fact: two independent agents
   agreed, and (per the section preamble at L9) the verifier *grep-confirmed* the
   absence of neighbourhood logic. The formulas `mean = sum(errs)/len` and
   `var = sum((x-mean)**2)/len` are the confirmed husk. A porter can build the band on
   `mean ± k·spread` with confidence that the *structure* is right.

2. **`(std-dev; exponent INFERRED 0.5)` — the constant inside the confirmed shape.**
   This is the §2 INFERRED definition in miniature: the structure is `var` raised to a
   power, and "a std-dev uses `**0.5`" is near-certain *by convention* — but the
   decompiled power operand was **not byte-pinned**. So the author writes `var**0.5` and
   tags only the *exponent* INFERRED. The shape is CONFIRMED; the `0.5` is a strong
   default. (This is the exact atom the chapter-1 exercise asked you to re-grade, and
   the deliverable carries it forward identically at `deliverables/prtouch_v3.md:667`:
   "probe_outlier_check uses a GLOBAL `mean ± err_vari·std` criterion".)

3. **`(CORRECTED — min/max were inverted)` — a grade that *flipped*.** This is the
   landmark a consumer must never skim. The first-pass extraction wrote the limits one
   way; the adversarial verifier read them the *other* way and won. The corrected reading
   is:

   ```
   up_lim = max(mean + err_vari*spread, +err_dead)
   dn_lim = min(mean - err_vari*spread, -err_dead)
   ```

   and the consequence is spelled out in plain English so it cannot be misread: **"`err_dead`
   is a minimum band half-width … NOT a cap."** Read what `CORRECTED` does for the
   consumer: it names the *wrong* reading explicitly (min/max inverted), so the
   "obvious" mistake — treating `err_dead` as an upper *cap* on the band — is flagged as a
   known trap. If `up_lim` used `min` instead of `max`, the dead-band would *shrink* the
   band when spread is small, flagging *more* cells; the `max` makes it a *floor* that
   *widens* the band to at least `err_dead`, flagging *fewer*. The sign of that effect is
   exactly inverted between the two readings — which is why getting min/max wrong is a
   correctness bug, not a cosmetic one. `CORRECTED` is the author saying: *I made this
   exact mistake; do not repeat it.*

4. **`treat as INFERRED` on the *comparison operator* — `self.err_trys != 0`.** The
   reprobe gate's exact operator "was contested" between agents (no clean agreement), so
   the author refuses to assert `!= 0` as fact and downgrades it to INFERRED. A consumer
   building the retry loop knows the *gate exists* (CONFIRMED structure: outer retry on
   `err_trys`) but should treat the precise `!= 0` as a default to re-check against a
   trace.

**The payoff a consumer gets from this granularity:** when the porter opens
`load_cell_outlier_check.py` (§6), they can see exactly which knobs to expose. The
`mean ± k·std` shape → hard code. The `0.5` exponent → use `** 0.5` but know it's a
convention, not a byte. The `max`/`min` floor direction → *get this right or ship a bug*
(it's CORRECTED for a reason). The `!= 0` gate → tunable. **A section-level "INFERRED"
tag would have told the porter none of this.**

---

## 5. Worked example C — the INFERRED constant that the *port* must carry forward

INFERRED is only as useful as its survival into the thing you build. The thermal-comp
clamp is the textbook case of an INFERRED constant making the trip from findings doc →
divergence table → port code. Start at the source. Verbatim,
`scratch/transcriptions/workflow_findings_2026-05-28.md:115-124` (the whole short
`cmd_SET_TEMP_NOT_LINEAR` section, so the CONFIRMED gate and the split-grade clamp sit
together):

```text
## 6. cmd_SET_TEMP_NOT_LINEAR (FUN_0002e788, 995 lines)

- Reads `a,b,c` floats + `STATE` (default 0). **Gate is `STATE == default` (Py_EQ,
  hardcoded in helper FUN_00029ee4), NOT `STATE < default`** (CORRECTED). With
  default 0: `STATE==0 → preview` (caches now_comp only), else → apply (writes
  `temp_non_linaer_a/b/c`). My port's STATE=0 preview / STATE=1 apply is consistent.
- Polynomial `offset(T) = a*T*T + b*T + c` lives in `get_temp_compensate` (delegated).
- **now_comp clamp = `max(0.0, min(0.1, now_comp))`** (lower 0 CONFIRMED; upper
  bound 0.1 INFERRED from IEEE low-word 0x9999999a — could be another value
  sharing that low word). i.e. thermal Z comp may be capped at ~0.1 mm per apply.
```

The clamp bullet carries **two grades on its two operands** — this is the same
operator-resolution split as §4, but now we follow it *out of the doc*:

- **`max(0.0, ...)` — lower bound CONFIRMED.** Zero has one IEEE-754 representation; the
  comparison is structurally a floor. Fact.
- **`min(0.1, ...)` — upper bound INFERRED**, and the author states *exactly why it can't
  be promoted*: `INFERRED from IEEE low-word 0x9999999a — could be another value sharing
  that low word`. Only the low 32 bits of the double were recovered; `0.1` fits, but so
  do other doubles. Structure certain (there is a cap), constant a strong guess (~0.1mm).

Now watch the grade **propagate**. First it lands in the divergence table verbatim,
`scratch/transcriptions/workflow_findings_2026-05-28.md:172`:

```text
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
```

The table triages the Creality-vs-port divergence as `minor … INFERRED` — precisely
*because* the cap was never pinned. And then it lands in the **shipping port code**.
Here is the exact clamp the port implements, `mainline_klipper/klippy/extras/load_cell_thermal_comp.py:165-174`:

```python
        comp_t   = self.get_temp_compensate(target)
        comp_g28 = self.get_temp_compensate(g28_temp)
        comp = comp_t - comp_g28
        if abs(comp) < self.comp_floor:
            comp = 0.0
        if comp < 0:
            comp = 0.0
        self._last_target = target
        self._cached_comp = comp
        return comp
```

Read what the port did with each grade — this is the whole point of the chapter:

1. **The CONFIRMED lower bound became a hard line of code.** `if comp < 0: comp = 0.0`
   is the byte-proven floor, shipped as an unconditional clamp. No config, no NOTE — it's
   fact, so it's hard-coded. That mirrors the `RichCompare-vs-0` clamp from the §3
   bisection: a CONFIRMED `< 0 → 0` becomes a literal `if x < 0: x = 0.0`.
2. **The INFERRED upper cap became a *config-tunable*, not a hard `0.1`.** Critically,
   the port did **not** write `comp = min(0.1, comp)`. The `0.1` was INFERRED, so the
   port refused to bake it in. Instead it exposed `self.comp_floor` (a configurable
   magnitude threshold, `comp_floor` config key at line 107-108) and left the upper cap
   *out* — exactly what the divergence table records as "clamp `≥0` + floor, no upper
   cap." The INFERRED constant became a **deliberate, documented divergence** rather than
   a smuggled-in guess.
3. **The choice of curve carries forward too.** The port's module header documents both
   compensation curves — verbatim, `mainline_klipper/klippy/extras/load_cell_thermal_comp.py:13-21`:

   ```python
   # Two compensation curves are supported:
   #
   #  - LINEAR (per `prth_tmp_comp` 4-tuple [T0, Tmax, comp_at_T0, slope]):
   #        offset(T) = slope * clamp(T - T0, 0, Tmax - T0) + comp_at_T0
   #    Selected when `temp_non_linear: False`.
   #
   #  - NON-LINEAR (per `temp_non_linear_a/b/c` quadratic):
   #        offset(T) = a*T*T + b*T + c
   #    Selected when `temp_non_linear: True`.
   ```

   The non-linear branch `a*T*T + b*T + c` is exactly the CONFIRMED polynomial the
   findings doc attributes to `get_temp_compensate` ("Polynomial `offset(T) = a*T*T + b*T
   + c`"), and the port implements it verbatim at line 147
   (`return self.nl_a * temp * temp + self.nl_b * temp + self.nl_c`). The CONFIRMED
   formula shipped as a hard formula; the INFERRED cap did not.

This is the contract working end to end: **a CONFIRMED operand becomes a hard line; an
INFERRED constant becomes a tunable + a documented divergence; the grade is never
silently dropped between the doc and the code.** A porter who saw only "clamp [0, 0.1]"
with no grades would have hard-coded `0.1` and shipped a number the binary never proved.

---

## 6. Landmark — the RESOLVED-but-not-transcribed honesty note

There is a fourth thing a finished writeup must grade, and it is the one beginners forget:
**how completely a thing was read.** A function can be perfectly *navigable* — every name
recovered, every call site annotated — and still not be *byte-transcribed*. Conflating
"I can read it" with "I read every line" is how a consumer over-trusts coverage. The
deliverable handles this with an explicit honesty note. Verbatim,
`deliverables/prtouch_v3.md:454-465`:

```text
4. **Host `.so` is stripped** — RESOLVED structurally (math navigable, not transcribed).
   **2026-05-28 update**: PLT-thunk → CPython API name mapping added, raising the
   decomp's named-call coverage from ~2% (Ghidra's auto-resolution alone, ~41 names)
   to **90% on cmd_AUTO_APAX** (1,757 of 1,943 call sites annotated). Mapping verified
   against the CPython 3.9.12 source tree at `reference/Python-3.9.12/` (Include/ headers
   give the actual function signatures); see `evidence/2026-05-28_plt_thunks.tsv` for
   the 13-entry table (8 HIGH confidence Py* APIs, 4 MEDIUM confidence Cython runtime
   helpers, 1 LOW). Annotator: `scripts/annotate_thunks.ps1`. Annotated output:
   `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/` (171 files, 8,511 call
   sites named — across the full decomp dir) and
   `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/` (the 2 retry-budget
   functions: `cmd_AUTO_APAX`, `probe_outlier_check`). Top thunks:
```

This is a *coverage* grade, and it is brutally precise about three different numbers a
consumer must not conflate:

1. **`RESOLVED structurally (math navigable, not transcribed)`** — the headline grade.
   The `.so` is no longer an opaque wall (301 recovered the names; 401 read the giant
   functions), so the math is *navigable* — but "navigable" is explicitly **not**
   "byte-transcribed line by line." The author draws the line in the parenthetical so a
   consumer doesn't read "RESOLVED" as "fully transcribed."
2. **Named-call coverage, quantified with both numerator and denominator.**
   `90% on cmd_AUTO_APAX (1,757 of 1,943 call sites annotated)`. Not "mostly annotated" —
   *1,757 of 1,943.* A consumer can compute the residual (186 unnamed sites) and weight
   accordingly. And the *confidence breakdown of the mapping itself* is graded:
   `8 HIGH confidence Py* APIs, 4 MEDIUM … 1 LOW` — the annotation map that produced the
   90% is itself triangulated (verified against the CPython 3.9.12 source headers, a
   second class).
3. **Each evidence artifact is a real, openable file.** The honesty note doesn't just
   *claim* coverage — it cites the annotated output dirs (`..._so_fully_annotated/`,
   171 files), the thunk table (`evidence/2026-05-28_plt_thunks.tsv`), and the annotator
   script (`scripts/annotate_thunks.ps1`). A consumer can re-open any of them. (And the
   continuation, `deliverables/prtouch_v3.md:483-499`, even *self-corrects* the layer of
   that mapping — "the addresses I annotated … are **not** PLT thunks … they sit in the
   `0x2xxxx` Cython-helper range" — a CORRECTED tag on the author's *own* prior claim,
   the same flip-the-grade honesty as §4.)

Why this is a landmark and not a footnote: a consumer reading "cmd_AUTO_APAX: RESOLVED"
with no coverage note would assume the function is fully transcribed and trust *any*
claim about it equally. The honesty note tells them: **the structure and the named call
graph are solid (90%, two-class-verified); a claim about a specific unnamed call site or
an un-transcribed inner block is correspondingly weaker.** It grades the *map*, not just
the *territory* — and that is what lets a downstream consumer know the edge of the known
region without re-doing the decomp. (Compare the get_bst_time "numeric repro DEFERRED"
note at workflow_findings L229-235: same move — *spec complete, numeric closure not
achieved* — graded so no one mistakes a navigable algorithm for a validated one.)

---

## 7. Diagram — how a grade flows from decomp to port

The chapter's whole argument in one figure: a piece of decompiled evidence is graded,
and **the grade decides what the port does with it.** CONFIRMED arithmetic becomes a hard
line of code; an INFERRED constant becomes a config-tunable plus a NOTE; a HYPOTHESIS
becomes a deferred/bench-flagged item. The three worked examples are overlaid on their
three lanes.

```{mermaid}
flowchart TD
  subgraph EV["Decomp evidence (operator-resolution)"]
    A["bisection midpoint<br/>Add L8851 / TrueDivide L8863<br/>/ Add oft_rest L8887 / RichCompare L8922"]
    B["outlier band shape<br/>mean ± k·std (grep-confirmed)<br/>+ exponent var**0.5<br/>+ max/min floor (was inverted)"]
    C["now_comp upper cap<br/>min(0.1, ..) from IEEE<br/>low-word 0x9999999a"]
    D["CUT_CONT semantic<br/>name + per-iter record only"]
  end

  A --> GA["CONFIRMED ops<br/>(each operator line-cited)"]
  B --> GB1["CONFIRMED shape"]
  B --> GB2["INFERRED exponent 0.5"]
  B --> GB3["CORRECTED min/max floor<br/>(known-wrong reading named)"]
  C --> GC["INFERRED constant<br/>(structure certain, value not pinned)"]
  D --> GD["HYPOTHESIS<br/>(one class, second empty)"]

  GA  --> PA["HARD line of code<br/>(a + b)/2 + oft_rest; if &lt;0: 0"]
  GB1 --> PA2["HARD: mean ± k·std band"]
  GB2 --> PB["TUNABLE/default + NOTE<br/>** 0.5 by convention"]
  GB3 --> PC["GET IT RIGHT: floor = max(.., +dead)<br/>NOTE the inverted trap"]
  GC  --> PD["config-tunable + NOTE<br/>(comp_floor key; no hard 0.1)"]
  GD  --> PE["DEFERRED / bench-flagged<br/>(runtime A/B to promote)"]

  style GA  fill:#117733,color:#fff
  style GB1 fill:#117733,color:#fff
  style PA  fill:#117733,color:#fff
  style PA2 fill:#117733,color:#fff
  style GB2 fill:#E69F00,color:#000
  style GC  fill:#E69F00,color:#000
  style PB  fill:#E69F00,color:#000
  style PD  fill:#E69F00,color:#000
  style GB3 fill:#CC6677,color:#000
  style PC  fill:#CC6677,color:#000
  style GD  fill:#D55E00,color:#fff
  style PE  fill:#D55E00,color:#fff
```

Read it left-to-right as the **consumer's decision procedure**, not a static picture: you
land on a piece of evidence, you read its grade *at the granularity it was written*, and
the grade dictates the action. The bisection midpoint (green) is CONFIRMED per operator →
four hard lines. The outlier criterion splits: its band shape is green (hard-code), its
`0.5` exponent is amber (tunable + NOTE), and its floor direction is rose — CORRECTED,
meaning *the wrong reading is known*, so the port must implement the floor and annotate
the trap. The thermal cap (amber) is INFERRED → a `comp_floor` config key and a NOTE, no
hard `0.1`. `CUT_CONT`'s semantic (vermillion, from Chapter 1) is HYPOTHESIS → deferred
to a bench A/B. **The colour of the evidence is the shape of the code.**

> **UPDATE (2026-05-29):** the vermillion `CUT_CONT` node is a *historical* colour — the
> diagram captures the grade at the time, and the consumer's-decision-procedure reading
> above is still exactly how you'd act on a HYPOTHESIS. But that node has since gone green:
> `CUT_CONT`'s semantic is now **CONFIRMED** (scalar pass count → `range(self.run_cont)` +
> the `M82` loop + `run_cnt=%d`; see the §2 coda and `prtouch_v3.md` §10.1). It did **not**
> take a bench A/B — it took reading the value's *consumption* sites, an evidence lane that
> was always there and never required the missing v1/v2 precedent. The recolouring would be:
> vermillion HYPOTHESIS → green CONFIRMED, action "deferred/bench-flagged" → "hard line
> (`for _ in range(run_cont)`)." A live reminder that **a grade in a diagram is a snapshot,
> not a fixed property of the bytes** — re-read the lanes before you trust the colour.

---

## 8. Recreate-anywhere recipe

This is the consumer-side discipline; it is target-agnostic. Given *any* finished RE
writeup you must act on:

1. **Locate the grade legend first.** Before reading a single claim, find where the doc
   *defines* CONFIRMED / INFERRED / HYPOTHESIS (Chapter 1 §2). If there is no legend, the
   grades are folklore — treat *everything* as HYPOTHESIS until you can re-derive it.
2. **For each claim you intend to act on, find the grade *at the granularity of the thing
   that could be wrong*.** A section-level grade is a smell. Push for operator/constant
   resolution: which `+`? which constant? which comparison operator? If the doc grades
   per-operator (like the §3 midpoint), trust it more; if it grades per-section, *you*
   must decompose it before acting.
3. **Treat transitional tags as instructions, not noise.** `CORRECTED` = "the obvious
   reading is wrong and here's the wrong one"; be *more* careful. `RESOLVED` (vs
   CONFIRMED) = "wiring is fact, meaning may not be." `DEFERRED` = "navigable, not
   numerically closed." Each changes what you may build.
4. **Map grade → artifact you produce:**
   - **CONFIRMED** (≥2 classes, constants unambiguous) → **hard implementation.** Hard
     line of code, fixed constant, no NOTE needed (cite the source).
   - **INFERRED** (structure ≥2 classes, one constant/semantic unpinned) → **config-tunable
     default + a code NOTE** stating the grade and the reason it's soft (e.g. "IEEE
     low-word only"). Never hard-code an INFERRED constant.
   - **HYPOTHESIS** (one class, second empty/silent) → **deferred / bench-flagged item.**
     Do not put a correctness-critical path on it; record the experiment that would
     promote it.
5. **Carry the grade *into the code*.** The port's job is not to launder grades into
   confident-looking constants. Put the grade in the comment next to the constant (§5's
   `comp_floor` + the module NOTE), so the *next* maintainer of the port inherits the
   uncertainty instead of rediscovering it the hard way.
6. **Grade your coverage, not just your claims.** State *how completely* you read a
   function (§6: "90%, 1,757 of 1,943 call sites; math navigable, not transcribed"), so a
   consumer knows the edge of the known region.

**What changes off-target.** The grade *vocabulary* is invariant; the *evidence classes*
that earn a grade change with the target (Chapter 1 §8). A constant recovered as "only
the low IEEE word" generalizes to *any* partially-recovered value — a truncated immediate,
a register you couldn't fully resolve, an enum where you saw the comparisons but not the
labels: structure CONFIRMED, value INFERRED, and the port must make it tunable. A Go or
.NET writeup will have different artifacts behind its CONFIRMED tags, but a consumer reads
them the same way: find the grade, find its granularity, map grade → action.

---

## 9. Pitfalls

- **Reading a section-level grade as a claim-level grade.** A section titled "CONFIRMED"
  can contain an INFERRED constant and a CORRECTED operator (the §4 outlier block is
  literally this). *Symptom:* you hard-code a constant because "the section said
  CONFIRMED." *Fix:* always grade at operator/constant resolution; if the doc didn't,
  decompose the claim yourself before acting.
- **Skimming past `CORRECTED`.** `CORRECTED` is not "fixed, move on" — it is "the obvious
  reading is wrong, and here is the wrong one." *Symptom:* re-introducing the inverted
  min/max because the corrected form "looks backwards." *Fix:* treat CORRECTED tokens as
  the *most* hazardous, not the safest — the trap already caught a competent first pass.
- **Hard-coding an INFERRED constant.** The most expensive mistake in porting. `0.1`
  *looked* like a real number; it was an IEEE low-word guess. *Symptom:* `comp =
  min(0.1, comp)` shipped with no NOTE. *Fix:* INFERRED constants become config defaults
  with a code comment carrying the grade and the reason (§5's port did exactly this).
- **Mistaking *navigable* for *transcribed*.** "RESOLVED" / "90% annotated" means you can
  *follow* the code, not that every line was read or every number reproduced. *Symptom:*
  trusting a claim about an un-transcribed inner block as if it were byte-proven. *Fix:*
  read the coverage note (§6) and the DEFERRED tags; weight claims about un-read regions
  down.
- **Stripping the grade at the doc→code boundary.** A finding can be perfectly graded and
  still ship a bug if the port comment drops the tag. *Symptom:* a port constant with no
  provenance comment. *Fix:* the grade rides into the code (the port NOTE), not just the
  findings doc — that is the contract, and the next maintainer is the consumer.

---

## 10. Exercise

Use only files in this repo; cite line numbers as you go.

1. **Re-grade the outlier criterion, token by token.** Open
   `scratch/transcriptions/workflow_findings_2026-05-28.md:86-100`. For each of these
   tokens, write its grade and the one-sentence reason: (a) the band *shape*
   `mean ± err_vari·spread`; (b) the exponent in `var**0.5`; (c) the `max(...)` /
   `min(...)` *direction* on the dead-band; (d) the reprobe gate `self.err_trys != 0`.
   You should produce **CONFIRMED, INFERRED, CORRECTED, INFERRED** — and you should be
   able to say which one would *ship a sign-flipped bug* if a porter got it wrong.
   *(Answer sketch: (c) — the `max`/`min` floor direction; inverting it turns a band
   *floor* into a band *cap*, flipping the over-/under-flagging behaviour, which is
   precisely why the doc tagged it CORRECTED rather than CONFIRMED.)*

2. **Write the graded port comment.** Open `mainline_klipper/klippy/extras/load_cell_outlier_check.py`.
   The existing NOTE at lines 61-75 already states the global criterion as a divergence.
   **Rewrite it (in a copy, or propose the diff)** so that *every constant carries its
   grade inline*: tag the `mean ± err_vari*std` shape **CONFIRMED**, the `** 0.5`
   exponent **INFERRED (convention; decompiled power operand not byte-pinned)**, and the
   `max(..,+err_dead)` / `min(..,-err_dead)` floor direction **CONFIRMED-via-CORRECTED
   (first pass inverted min/max — see workflow_findings §4)**. Then answer: **which single
   constant is a future maintainer most likely to get wrong if its grade were dropped?**
   *(Answer: the dead-band* direction *— `err_dead` is a band-half-width* floor *(use
   `max`/`min` as shown), not a* cap*. Drop the CORRECTED grade and a maintainer "tidying"
   the clamp to `min(mean + k·std, +err_dead)` silently inverts the over-flagging
   behaviour. The numeric* value *of `err_dead`, by contrast, is just a tunable — getting
   it slightly wrong degrades gracefully; getting the* direction *wrong is a sign bug.)*

3. **Trace one grade end-to-end.** Pick the thermal `now_comp` clamp. Cite the three
   places its grade appears: the finding
   (`scratch/transcriptions/workflow_findings_2026-05-28.md:122-124`), the divergence
   table (same file, line 172), and the port code
   (`mainline_klipper/klippy/extras/load_cell_thermal_comp.py:170-171` for the CONFIRMED
   lower bound; lines 107-108 + 168-169 for how the INFERRED upper cap became the
   `comp_floor` tunable instead of a hard `0.1`). Write one sentence on why the lower
   bound is a hard `if comp < 0` while the upper cap is *absent* from the port.

4. **Grade a coverage claim.** Read `deliverables/prtouch_v3.md:454-465`. The author
   claims 90% named-call coverage on `cmd_AUTO_APAX`. Is "cmd_AUTO_APAX is RESOLVED" a
   claim you can build a *numeric* port on? Argue from the parenthetical
   "(math navigable, not transcribed)" and from the get_bst_time "numeric repro DEFERRED"
   note (`scratch/transcriptions/workflow_findings_2026-05-28.md:229-235`). What is the
   strongest thing you may assert about AUTO_APAX, and what must wait for a bench trace?

> **Checkpoint:** you can now read a finished RE writeup and separate byte-proven from
> structurally-inferred from labeled-guess *at the granularity of each operator and
> constant* — and you can write a port comment that carries each grade forward so a
> downstream maintainer inherits the uncertainty instead of shipping it as a bug. Next
> chapter: scaling the *production* of these grades with adversarial self-review (and, in
> Chapter 4, the multi-agent pipeline that runs it at scale) — the machinery that produced
> the "verifier caught 6 major errors" and the CORRECTED min/max flip you just learned to
> read.
