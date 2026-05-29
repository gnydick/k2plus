# RE Masters · Chapter 3 — Adversarial Self-Review: The Verifier Who Tries to Refute You

> **Objective.** After this chapter you can design a *second, skeptical pass* over your
> own extraction whose explicit job is to **falsify** every arithmetic and control-flow
> claim against the *same* source region — re-deriving each formula from the cited lines
> or sending it to `fabrications`. You can read a verifier verdict
> (`confirmed` / `minor_errors` / `major_errors`) and mechanically fold its
> `corrections` back into your findings. You'll see it on the K2 Plus `prtouch_v3`
> extraction, where an adversarial verifier caught **6 major errors** that the first
> pass — written by a capable agent reading real decomp — got confidently wrong.

---

## 1. Concept

Chapter 1 gave you the grading rule: a claim is **fact** only when **two *independent*
evidence classes agree**, and one source is a HYPOTHESIS; Chapter 2 taught you to *read*
those grades as a consumer. This chapter scales their *production*. Chapter 1 also gave
you the silent failure mode — sometimes a class you'd want for triangulation is simply
*empty*. No older `prtouch.py`. No mainline analog. No safe runtime A/B for this
particular value. You are alone with one 27,874-line decompiled function and a deadline.

What do you do when there is **only one source** and you still have to ship a claim?

You manufacture a second one. Not by inventing evidence — by re-reading the *identical*
source region with the *opposite* incentive. The first pass wants to *understand* the
function; that drive makes it forgiving, it fills gaps, it rounds `argmin` up to the
more-expected `argmax`, it sees a `round()` where there's an identity helper. The second
pass wants to *break* the first one. Its mandate is not "is this plausible?" but "show
me the line, or it's a fabrication." Those two incentives **fail differently over the
same bytes** — and that difference is exactly the independence Chapter 1 demanded,
collapsed onto a single artifact.

This is the move:

> **The cheapest second evidence class is an adversary reading the same decomp.** Re-read
> the identical region with the explicit mandate to find invented thresholds, swapped
> operators (`+` vs `*`, `<` vs `>`), wrong control flow, and hallucinated steps. Default
> to skepticism: if a formula cannot be re-derived from the cited lines, it goes in
> `fabrications`.

It is *not* a free pass to triangulation — re-reading the same `.c` is still the
**decompiled-code class** from Chapter 1, so a CONFIRMED-by-verifier claim that has *no
other* independent class still carries the decomp's blind spots (a consistently misread
struct offset stays misread to both agents). What the adversarial pass buys you is the
elimination of the *first reader's* specific, incentive-driven errors: the optimistic
gap-fills, the pattern-completions, the "this is obviously a round." Chapter 1's
worked-example C said the fix for a one-class claim is "not to argue harder from the same
source." This chapter is the disciplined exception: a *structured* second read whose job
is the literal opposite of arguing harder — it argues *against*, and it is graded by how
many of the first pass's claims it can knock down.

The transferable principle: **a self-review that never finds errors is not a review.**
Chapter 1 noted the tell — "the findings doc's *verifier caught 6 major errors* is the
signature of a real one." This chapter is how that signature gets produced on purpose.

---

## 2. The contract — what a verifier must emit

A skeptical re-read that produces prose ("looks mostly right, a few concerns") is
useless: you cannot fold "a few concerns" back into a findings document. The verifier
must emit a **machine-checkable verdict with named fields**, so that corrections flow
mechanically into the next artifact. In the K2 Plus run that schema is `VERIFY_SCHEMA`,
defined in the orchestration script. Verbatim, `scratch/apax_extract_workflow.js:72-84`:

```javascript
const VERIFY_SCHEMA = {
  type: 'object',
  additionalProperties: false,
  properties: {
    target: { type: 'string' },
    verdict: { type: 'string', enum: ['confirmed', 'minor_errors', 'major_errors'] },
    fabrications: { type: 'array', items: { type: 'string' }, description: 'claims in the extraction NOT supported by the decomp' },
    corrections: { type: 'array', items: { type: 'string' }, description: 'specific fixes with line cites' },
    confirmed_points: { type: 'array', items: { type: 'string' } },
    confidence: { type: 'string', enum: ['high', 'medium', 'low'] },
  },
  required: ['target', 'verdict', 'confidence'],
}
```

Every field earns its place — walk them as the **landmarks of an adversarial contract**:

1. **`verdict` (enum: `confirmed` / `minor_errors` / `major_errors`).** A three-valued
   triage, not a number. `confirmed` means the adversary tried and *failed* to refute the
   extraction. `minor_errors` means cosmetic or low-stakes fixes (a logging count, a
   variable name). `major_errors` means at least one claim that, if shipped, would make a
   re-implementer build the *wrong algorithm* — an inverted operator, a swapped trig
   function, a `+` that's a `*`. The enum is closed (`additionalProperties: false` on the
   object, fixed `enum` on the field) so a verifier cannot dodge into a fuzzy "mostly
   confirmed."
2. **`fabrications` (array of strings).** The heart of the adversary: claims in the
   extraction *not supported by the decomp*. The schema's own description is the mandate —
   "claims in the extraction NOT supported by the decomp." This is where a re-derivation
   failure lands. Note the *default*: a claim the verifier *cannot tie to a line* belongs
   here, not in `confirmed_points`. Skepticism is the resting state.
3. **`corrections` (array of strings, "specific fixes with line cites").** Not "this is
   wrong" but "this is wrong, here's the right reading, here's the line." A correction
   without a locator is itself a HYPOTHESIS, so the description demands cites. These are
   what fold back into the findings.
4. **`confirmed_points` (array).** What the adversary *tried* to break and *couldn't* —
   the part of the extraction that survives a hostile read. This is the positive output:
   the high-confidence residue.
5. **`confidence` (enum: `high` / `medium` / `low`).** The verifier's confidence in its
   *own* verdict — distinct from the extractor's. A `major_errors / low` verdict says
   "I think this is broken but the decomp is murky here"; a `confirmed / high` says "I
   attacked it hard and it held."

Only `target`, `verdict`, and `confidence` are `required` — `fabrications`,
`corrections`, and `confirmed_points` are optional precisely because a `confirmed`
verdict legitimately has *empty* `fabrications`. The schema permits a clean bill of
health; it just doesn't permit a vague one.

Compare this to the extraction side it audits. The extractor emits an `EXTRACT_SCHEMA`
(same file, `apax_extract_workflow.js:55-70`) with a `key_arithmetic` array described as
"exact formulas/thresholds with line cites" and an `evidence_lines` array of
`"L1234: <decomp snippet>"` anchors. **The verifier's job is to take each entry in
`key_arithmetic`, walk to the `evidence_lines` anchor, and try to make the line *not*
say what the formula claims.** The two schemas are designed to lock together: the
extractor must cite, so the adversary can check the cite.

---

## 3. The mandate — engineering the skeptical incentive

A schema constrains the *output*. The *incentive* — the will to refute — comes from the
prompt. This is the load-bearing prose of the whole method, and it is worth reading as
carefully as any decompiled line. Verbatim, the adversarial verifier prompt from
`scratch/apax_extract_workflow.js:176-198`:

```javascript
  // Stage 2: adversarial verify (re-read the SAME region, hunt for fabrication)
  ({ t, extraction }) => {
    if (!extraction) return null
    return agent(
      `${LEGEND}

You are an ADVERSARIAL VERIFIER. Another agent extracted an algorithm from
${t.name} (${t.label}), decomp FILE ${t.file}, lines L${t.lo}–${t.hi}.

Their extraction:
\`\`\`json
${JSON.stringify(extraction, null, 2)}
\`\`\`

Re-read the SAME decomp region independently. Your job is to REFUTE: find any
claim in their python_equivalent / key_arithmetic that the decomp does NOT
support. Check every cited line actually says what they claim. Flag invented
thresholds, wrong operators (+ vs *, < vs >), wrong control flow, and
hallucinated steps. List what you could independently CONFIRM. Default to
skepticism: if you cannot verify a specific arithmetic claim from the lines,
put it in fabrications. Be specific with line cites.`,
      { label: `verify:${t.label}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verdict => ({ target: t.label, name: t.name, port: t.port || null, extraction, verdict }))
  }
```

Five design decisions are encoded in that prompt; each is a transferable lesson:

1. **"Re-read the SAME decomp region independently."** Same `t.file`, same `L${t.lo}–${t.hi}`
   range as the extractor (look at the interpolation — the verifier is handed the
   *identical* file and line bounds). It is *not* given a different region, a different
   tool, or a summary — it must confront the same bytes. This is what makes it the
   decompiled-code class re-read, not a new class. The independence is in the *incentive*,
   engineered next.

2. **"Your job is to REFUTE."** The verb is capitalized and unambiguous. The default
   posture of a helpful reader is to confirm; this sentence inverts it. The agent is told
   its *success condition* is finding a flaw, not agreeing. (Contrast a naïve "please
   double-check this extraction" — which produces "looks good!" and catches nothing.)

3. **A concrete error taxonomy: "invented thresholds, wrong operators (+ vs *, < vs >),
   wrong control flow, and hallucinated steps."** The prompt doesn't just say "find
   errors" — it enumerates the *kinds* an LLM extractor actually makes on decomp. Two of
   the four are operator confusions (`+`/`*`, `<`/`>`), because those are the highest-cost,
   easiest-to-misread mistakes in arithmetic recovery. Naming the failure modes focuses
   the adversary on the dangerous ones.

4. **"Check every cited line actually says what they claim."** This is the re-derivation
   mandate. The extractor's `evidence_lines` are not trusted — they're *targets*. The
   verifier opens each cited line and asks "does L8851 actually contain the `Add` this
   formula needs?" A citation that doesn't survive this becomes a `fabrication`.

5. **"Default to skepticism: if you cannot verify a specific arithmetic claim from the
   lines, put it in fabrications."** The tie-breaker rule, and the single most important
   sentence. It sets the **burden of proof on the claim, not the doubt.** A formula that
   the verifier can neither confirm nor refute is treated as *unsupported* — it goes in
   `fabrications`, not `confirmed_points`. This is the exact opposite of a courtroom's
   "innocent until proven guilty"; for extraction claims it is **guilty until
   re-derived.** That asymmetry is what stops the verifier from being a rubber stamp.

Notice what the prompt also carries: `${LEGEND}` — the same shared orientation the
extractor got (`apax_extract_workflow.js:17-53`), which tells *both* agents that
`PyNumber_Add/Subtract/Multiply/TrueDivide` mean `+ - * /`, that `__Pyx_GetAttrStr(obj,
/*=attr*/)` is `obj.attr`, that `param_1` is `self`. The adversary is not handicapped —
it reads the decomp with the *same* legend, so a disagreement is a genuine disagreement
about what the code does, not an artifact of one agent knowing the helper semantics and
the other not. **Give the adversary every advantage you gave the extractor, then ask it
to break the result anyway.**

---

## 4. The result — the adversary earned its keep

A method is only as good as what it caught. Here is the top of the findings document
that consumed this run — the provenance and the headline. Verbatim,
`scratch/transcriptions/workflow_findings_2026-05-28.md:1-12`:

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

Read the arithmetic of trust here. **17 extractions, 15 verifications, 6 major errors.**
That is not noise — it is roughly a *third* of the extractions carrying a
build-the-wrong-thing mistake that a single confident pass would have shipped. The
sentence "the *corrected* algorithms below reflect the verifier's findings **where they
conflict with the extraction**" is the fold-back rule made explicit: when extractor and
adversary disagree, the *adversary wins* — because the adversary had to cite a line to
make its correction, and the extractor's optimism did not.

The deliverable records the *kinds* of error caught, which maps straight onto the
prompt's taxonomy from §3. Verbatim, `deliverables/prtouch_v3.md:633-638`:

```text
9. **Giant-function algorithms extracted + adversarially verified** (2026-05-28).
   A multi-agent extraction pass (run `wf_21d6d647-19d`) read the ground-truth-annotated
   decomp of the largest functions, each extraction independently re-checked by an
   adversarial verifier. The verifier caught **6 major first-pass errors** (inverted
   operators, a swapped sin/cos, a mislabelled argument). Full corrected writeup in
   `scratch/transcriptions/workflow_findings_2026-05-28.md`; raw payloads in
   `scratch/apax_harvest.json`. Net resolutions (corrections folded in):
```

"Inverted operators, a swapped sin/cos, a mislabelled argument" — every one is an item
from the §3 taxonomy (`wrong operators`, and the trig swap is the most literal possible
`wrong operator`). The prompt told the adversary which mistakes to hunt; these are the
trophies. The next two sections dissect the single best example.

---

## 5. Worked example — `get_bst_time`, first pass vs. the adversary's correction

The crown specimen is `PrtouchPres.get_bst_time` (`FUN_0010d360`, 10,144 lines) — the
host-side force-waveform contact-point extractor. The findings document does something
unusual and valuable: it **keeps the wrong first pass in the file, struck through with a
SUPERSEDED banner, next to the correction**, so the history of the error is auditable.
That juxtaposition is the entire lesson. Here is the first-pass section, verbatim with
its banner, `scratch/transcriptions/workflow_findings_2026-05-28.md:55-84`:

```text
## 3. PrtouchPres.get_bst_time (FUN_0010d360, 10,144 lines)

> **SUPERSEDED — see "Unknown #1 ... CLOSED at spec level" at the end of this file.**
> The full transcription (2026-05-28) corrected this section: it is **argmin** (not
> argmax), there is **no round()** (helper is subtract-0/identity), the "mean" term is
> the **normalized index i/N**, and **K=1.2** (pinned). The section below is the
> earlier first-pass and is kept only for history.

**NOT a tick→Z linear interpolation** (the earlier `_get_linear2`-based
characterization was WRONG). It is a force-waveform **trigger-point extractor**:
1. **Min-max feature scaling** (CONFIRMED structure; min/max INFERRED):
   `t' = (v - min(list)) / (max(list) - min(list))` over the whole channel list
   (L5258/5294/5386/5396/5405).
2. **atan de-rotation** (tilt correction): `θ = atan(dy / DEN) * K` where
   `dy = pres_data[ch][-1] - pres_data[ch][0]` (atan L5506, FUN_000abbb0 L5588,
   ×K L5633; K = DAT_0015db1c, exact value unresolved — low word 0x33333333).
   **Rotation (sin/cos CORRECTED by verifier):**
   `val = round(mean,0)*sin(-θ) + round(p,0)*cos(-θ)` (mean×sin L6016, p×cos L6041).
   The first-pass extraction had sin/cos swapped — do NOT trust mean*cos+p*sin.
3. **Sliding-window min-filter**: `pd[i] = min(pd[i : i+cal_fter[0]])` (L9134-9242).
4. **Trimmed-mean baseline**: `baseline = sum(sorted(pd)[n//3 : 2n//3]) / len(slice)`
   (n//3 L7995, 2n//3 L8090, sum L8155, /len L8209) — middle-third average.
5. **argmin pick**: `best_indx = pd.index(min(pd))`; `best_time = pres_time[ch][best_indx]`.
6. **tri_time = literal 0** (L6427/6451) — CORRECTED; the first pass wrongly read
   `pres_time[ch][-1]`.
7. Optional **gain pass** (if `cal_fter[2]`): `pd[i] = pd[i-1] + pd[i-1]*cal_fter[2]`.
```

This section is *itself* a partially-corrected hybrid — read the inline notes. Three
corrections are already baked in here as parentheticals (`CORRECTED by verifier`,
`CORRECTED; the first pass wrongly read ...`), proving the verifier's `corrections`
array was folded line by line. But the banner warns even *this* is superseded. Now the
closed-at-spec version, verbatim, `scratch/transcriptions/workflow_findings_2026-05-28.md:211-235`:

```text
## Unknown #1 — get_bst_time — CLOSED at spec level (2026-05-28, full transcription of FUN_0010d360)

Transcribed the exact algorithm structure (correcting three earlier errors):
```
dy = pres_data[ch][-1] - pres_data[ch][0]            # raw endpoints (L5577)
theta = atan( dy / DEN ) * K                         # K=1.2 (PINNED); DEN=DAT_0015db14 (divide via FUN_000abbb0)
for i, p in enumerate(pres_data[ch]):                # L5886 loop, N = len
    rot[i] = (i/N)*sin(-theta) + p*cos(-theta)       # NO round(); f=FUN_0002a26c is subtract-0 = identity
pres_data[ch] = rot                                  # in-place replace (L6162)
best_indx = rot.index( min(rot) )                    # ARGMIN (DAT_0015cc1c=min), L6208/6253/6269
```
Corrections to the first-pass extraction: it is **argmin** (not argmax); there is
**no round()** (the helper is subtract-0/identity); the "mean" term is the
**normalized index i/N**; K is **1.2** (file-scan {−0.6,1.2}; +1.2 fits, −0.6 ruled out).

**Output chain runtime-validated** (380 probes): `bst_zoft = bst_pose − tri_pose`,
`z_compensation = bst_zoft` (100%), mesh stores `tri_pose`, `tri_time = 0` (204/204).

**Byte-exact numeric reproduction DEFERRED (not achievable from captured data):** feeding
the formula the logged SRC/FTR waveforms gives ~2/380, because `get_bst_time` does
multi-stage **in-place mutation of pres_data** across its 10K lines — the rotation reads
an unlogged intermediate state, not the SRC/FTR snapshots. Full numeric closure would
require transcribing the entire 10,144-line pres_data pipeline; deemed not worth it
(the mainline port triggers on the MCU via trigger_analog, doesn't use get_bst_time).
Status: algorithm SPEC complete + corrected; output chain validated; numeric repro deferred.
```

Lay the two side by side and the adversary's value is concrete. The summary line names
exactly what changed: **"correcting three earlier errors"**, then enumerates them —
*argmin not argmax; no round(); the "mean" term is the normalized index i/N.* Plus the
constant `K` got pinned to `1.2` (an INFERRED→CONFIRMED promotion via a file-scan, which
is the Chapter-1 move). Walk each correction as a landmark of *what an adversary
actually catches*:

- **`argmax` → `argmin` (a `min`/`max` inversion).** The first pass picked the *maximum*
  of the de-rotated waveform; the corrected reading is the *minimum* — `rot.index(min(rot))`.
  This is the single most dangerous class of error from the §3 taxonomy: a re-implementer
  building from `argmax` would extract the contact point at the *wrong extremum of the
  force curve* and every probe would be off. The correction is line-cited
  (`DAT_0015cc1c=min`, L6208/6253/6269) — the recovered string-tab name of the called
  builtin is literally `min`, so the adversary didn't reason about it, it *read* it.

- **`round(mean,0)*sin + round(p,0)*cos` → `(i/N)*sin + p*cos` — the "no round()"
  correction.** The first pass saw a helper wrapping each operand and read it as Python's
  `round()`. The adversary decompiled the helper body — `f=FUN_0002a26c is subtract-0 =
  identity` — and found it *subtracts zero*, i.e. it is the identity function, not a
  rounding step. A `round()` that doesn't exist is a **hallucinated step** (§3 taxonomy),
  and it's an easy one to hallucinate: a one-arg numeric helper *looks* like rounding if
  you don't open it. The fix required reading `FUN_0002a26c`'s body, not the call site —
  the adversary did the work the extractor skipped.

- **The `mean` term → the normalized index `i/N`.** The first pass labeled the first
  rotation operand `round(mean,0)` — a statistical mean of the window. The corrected
  reading is `(i/N)`: the loop counter divided by the length, i.e. the **normalized
  position** of each sample. That is a completely different quantity (a per-sample
  *coordinate*, not an aggregate), and getting it wrong would make the de-rotation rotate
  the wrong axis. It's tied to the loop at L5886 (`for i, p in enumerate(...)`, `N = len`).

- **(bonus) the trig swap `sin/cos`, caught one round earlier.** Visible in the §3
  excerpt's own note: "The first-pass extraction had sin/cos swapped — do NOT trust
  mean*cos+p*sin." That is the literal `swapped sin/cos` the deliverable lists among the
  6 major errors (§4). A rotation with `sin` and `cos` transposed rotates by the
  *complementary* angle — the de-rotation would tilt the waveform the wrong way.

Four operator/step errors, in one ~10k-line function, all of the exact types the §3
prompt told the adversary to hunt, all line-cited in the correction. And note the
**honesty floor** the corrected section keeps: the numeric reproduction is explicitly
`DEFERRED`, with the reason (in-place mutation reads an unlogged intermediate state). The
adversary fixed the *spec*; it did not pretend to a byte-exact validation it couldn't
reach. That is the Chapter-1 INFERRED/CONFIRMED discipline surviving into a corrected
artifact: spec CONFIRMED, output chain runtime-validated, numeric repro honestly open.

---

## 6. Diagram — the two-pass adversarial loop

The mechanism is a pipeline: the extractor emits a schema'd, line-cited claim set; the
verifier re-reads the *same* decomp lines, blind to the extractor's *reasoning* but given
its *claims and cites*; it emits a verdict with `fabrications` and `corrections`; the
corrections fold back into the findings, and `confirmed` claims pass through.

```{mermaid}
flowchart TD
  DECOMP["Same decomp region<br/>FUN_0010d360@…c  L{lo}–{hi}<br/>(get_bst_time)"]

  subgraph EX["Stage 1 · EXTRACT (wants to understand)"]
    E["Extract agent<br/>reads region + LEGEND"]
    ECLAIM["EXTRACT_SCHEMA<br/>python_equivalent · key_arithmetic<br/>evidence_lines: 'L5886: for i,p…'<br/><i>first pass: argmax, round(), mean*sin</i>"]
  end

  subgraph VF["Stage 2 · VERIFY (wants to REFUTE)"]
    V["Adversarial verifier<br/>SAME file + SAME L lo–hi + SAME LEGEND<br/>mandate: 'default to skepticism'"]
    VOUT["VERIFY_SCHEMA<br/>verdict: major_errors<br/>fabrications: [round() — helper is subtract-0]<br/>corrections: [argmax→argmin (L6208); mean→i/N (L5886)]<br/>confirmed_points: [min-max scale; de-rotation shape]"]
  end

  FOLD{"verdict?"}
  FINDINGS["workflow_findings_2026-05-28.md<br/>SUPERSEDED first pass kept for history<br/>+ corrected spec (argmin, no round, i/N, K=1.2)"]

  DECOMP --> E --> ECLAIM
  DECOMP --> V
  ECLAIM -->|"claims + cites only<br/>(not the reasoning)"| V
  V --> VOUT --> FOLD
  FOLD -->|"confirmed"| FINDINGS
  FOLD -->|"minor_errors / major_errors:<br/>fold corrections in, supersede the wrong claim"| FINDINGS

  style ECLAIM fill:#D55E00,color:#fff
  style VOUT fill:#117733,color:#fff
  style FINDINGS fill:#0072B2,color:#fff
```

Read it as the procedure, not a picture. The decomp feeds *both* agents independently
(two arrows out of `DECOMP`). The extractor's output feeds the verifier as **claims +
cites, not as reasoning** — the verifier is told *what* the extractor concluded and
*where* it says it's true, then sent to the source to check, never asked to agree with
*how* the extractor got there. The verdict gates the fold-back: `confirmed` passes
through; `minor_errors`/`major_errors` triggers a supersede-and-correct (exactly the
SUPERSEDED banner + corrected spec you saw in §5). The wrong first pass is *not deleted* —
it is kept, struck through, beside the correction, so the error's provenance is auditable.

---

## 7. Recreate-anywhere recipe

The target changes; the two-pass loop does not. To run adversarial self-review on *any*
extraction — a decompiled function, a reverse-engineered protocol, a recovered struct
layout:

1. **Make the extractor cite atomically.** The first pass must emit each non-trivial
   claim as a *separate* arithmetic/control-flow statement *with a source locator*
   (`L1234`, an offset, a packet byte range). No locator ⇒ the adversary has nothing to
   check ⇒ the claim is born as a `fabrication`. (This is the `key_arithmetic` +
   `evidence_lines` discipline of `EXTRACT_SCHEMA`.)
2. **Define a closed verdict schema.** Three-valued verdict
   (`confirmed`/`minor_errors`/`major_errors`), a `fabrications` list, a `corrections`
   list ("fixes *with line cites*"), `confirmed_points`, and a self-`confidence`. Lock it
   (`additionalProperties: false`, fixed enums) so the adversary cannot escape into prose.
3. **Hand the adversary the *identical* source region and the *same* orientation legend.**
   Same file, same line range, same helper-semantics legend the extractor had. The
   independence must come from *incentive*, not from withholding context — a handicapped
   adversary produces false disagreements (a "wrong" reading that's really just the
   adversary not knowing `__Pyx_GetAttrStr` is `obj.attr`).
4. **Write the REFUTE mandate explicitly.** "Your job is to REFUTE." Enumerate the error
   taxonomy for *your* domain (for decomp: inverted operators `+`/`*`, comparisons
   `<`/`>`, `min`/`max`, swapped trig, hallucinated steps, wrong control flow; for a
   protocol: wrong field width, wrong endianness, off-by-one offsets). **Set the
   tie-breaker: cannot re-derive ⇒ `fabrications`.** Skepticism is the default.
5. **Open the helper bodies, don't trust the call site.** The `no round()` catch only
   happened because the adversary decompiled `FUN_0002a26c` and found subtract-0. Build
   into the mandate: a claim about what a *called helper does* requires reading the
   helper, not the call.
6. **Fold corrections back mechanically, and supersede — don't delete.** `confirmed` →
   keep. `*_errors` → apply each `correction` at its cite, mark the old claim SUPERSEDED,
   keep it visible for provenance (the `get_bst_time` history banner). Carry the verdict's
   `confidence` downstream as a Chapter-1 grade.

**What changes off-target.** A *human* adversary substitutes for the agent — a colleague
told "your bonus is finding my bug," reading the same disassembly. A *deterministic*
adversary works for some domains: a second independently-written parser (RE-301 ch.3's
"byte-for-byte identical TSV" is exactly this — two implementations as mutual adversaries;
agreement *is* the verdict; expanded as this volume's Chapter 6 worked example). For a
network protocol the adversary
re-reads the same `.pcap` against your field map. The constant is the **inverted
incentive over a shared artifact**; the variables are who the adversary is and what
taxonomy of error you point them at.

A caution that ties back to Chapter 1: adversarial self-review **raises the floor under a
single class; it does not manufacture a second class.** A claim the verifier `confirmed`
but that has *no other* independent evidence class is still, in the strict
Chapter-1 sense, decompiled-code-only — both agents can share the decompiler's blind
spot (a structurally-misrecovered offset). Use the adversary to kill the *first reader's*
errors; use real triangulation (a runtime trace, a string, a datasheet) to kill the
*decompiler's*. The `get_bst_time` section models both: the adversary fixed the spec, and
a separate **runtime trace over 380 probes** validated the output chain (`z_compensation =
bst_zoft`, 100%) — a genuinely independent class doing the Chapter-1 job the adversary
structurally cannot.

---

## 8. Pitfalls

- **The agreeable verifier (zero errors, ever).** A self-review that always says
  "confirmed" is theatre. *Symptom:* every verdict is `confirmed`, `fabrications` always
  empty. *Fix:* the mandate must say REFUTE and default-to-skepticism (§3) — and you
  should *expect* a real run to catch errors. The K2 Plus run's "6 major errors / 17
  extractions" is the calibration: if your verifier never knocks anything down on
  genuinely hard decomp, it isn't adversarial, it's a mirror.

- **Confusing a confirmed verdict with triangulation.** `confirmed/high` from the
  adversary feels like fact, but it is still *one evidence class re-read* (§1, §7). A
  consistently misread struct offset survives both passes. *Symptom:* a CONFIRMED-graded
  claim whose only support is "extractor and verifier agree on the decomp." *Fix:* the
  adversary clears *first-reader* error; promote to fact only with a *second class*
  (string, datasheet, runtime trace) per Chapter 1.

- **Trusting the call site instead of the helper.** The `round()` that wasn't (§5) is the
  canonical trap: a one-arg numeric helper reads as `round`/`abs`/`int` unless you open
  it. *Symptom:* an extraction full of plausible Python builtins wrapping every operand.
  *Fix:* mandate (§7 step 5) that any "this helper does X" claim cites the *helper body's*
  lines, not the call.

- **Handicapping the adversary into false disagreements.** If the verifier lacks the
  legend the extractor had, it will "refute" correct readings — flagging `__Pyx_GetAttrStr`
  as a mystery call rather than `obj.attr`. *Symptom:* `fabrications` full of
  legend-resolvable helpers. *Fix:* hand the adversary the *same* `${LEGEND}` (§3); the
  independence is the incentive, never withheld context.

- **Deleting the wrong first pass.** If you overwrite the bad extraction with the
  correction, you lose the audit trail and the teaching artifact — and you can't tell
  later whether a claim was *born* right or *corrected* into rightness. *Symptom:* a clean
  findings doc with no history. *Fix:* the SUPERSEDED-banner pattern (§5): keep the wrong
  pass struck through, beside the fix, with the correction's line cites.

---

## 9. Exercise

Use only files in this repo; cite line numbers.

1. **Write the three refutations the adversary produced.** The §5 `get_bst_time` material
   gives you both the first pass (`workflow_findings_2026-05-28.md:55-84`) and the
   corrected closed-at-spec version (`:211-235`). The summary names exactly *three* earlier
   errors. For **each** of the three, write the **one-sentence refutation** a `VERIFY_SCHEMA`
   `corrections` entry would have contained — phrased as "the extraction claims X, but
   L\<n\> shows Y", citing the line the correction hinges on. Worked target for the second
   one: *the extraction claims each rotation operand is wrapped in `round()`, but the
   helper `FUN_0002a26c` (the wrapper) is `subtract-0`, i.e. the identity, so there is no
   rounding — cite the `# NO round(); f=FUN_0002a26c is subtract-0 = identity` annotation
   at line 218.* Now write the other two (argmax→argmin; mean→`i/N`), each with its
   hinge-line. *(Check: argmin hinges on the recovered builtin name `min` —
   `DAT_0015cc1c=min` at L6208/6253/6269; `i/N` hinges on the `enumerate` loop at L5886.)*

2. **Classify each against the §3 taxonomy.** For your three refutations, label which of
   the prompt's four error types it is — `invented threshold`, `wrong operator`,
   `wrong control flow`, or `hallucinated step`. (Two are arguably operator-class, one is
   hallucination-class — argue your assignment.)

3. **Assign the verdict.** Given those three errors all change the *algorithm a
   re-implementer would build*, what `verdict` enum value
   (`confirmed`/`minor_errors`/`major_errors`) should the `get_bst_time` verification have
   carried, and what `confidence`? Justify from the schema's intent in §2.

4. **Find a `confirmed` to contrast.** In the same findings file, `bed_mesh_fall_comp_diagonal`
   (§9, lines 155–158) is recorded as "verifier: confirmed/high, only a
   logging-message-count nit." Write the one-sentence note explaining why that earns
   `confirmed` (or at most `minor_errors`) while `get_bst_time` earned `major_errors` —
   in terms of whether the flagged issue changes the *recovered algorithm*.

> **Checkpoint:** you can now design a second pass whose job is to *break* your first one
> — a closed verdict schema, a REFUTE mandate with a domain error-taxonomy, a
> default-to-skepticism tie-breaker, the same source region and legend the extractor had —
> and you can read its verdict and fold its `corrections` back, superseding (not deleting)
> the wrong claim. You know the boundary, too: the adversary kills the *first reader's*
> errors; only a genuinely independent class (Chapter 1) kills the *decompiler's*. Next:
> taking the verified extraction to a clean host — re-implementation discipline, where
> every API gets verified and every divergence documented.
