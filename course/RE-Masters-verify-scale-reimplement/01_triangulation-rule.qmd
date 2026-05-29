# RE Masters · Chapter 1 — The Triangulation Rule, Operationalized

> **Objective.** After this chapter you can take any single-source RE claim and decide
> whether it is publishable **fact**, an **INFERRED** structure, or a **HYPOTHESIS** —
> by demanding that at least two *independent evidence classes* agree, and you can label
> every claim in your writeup with that grade so a reader knows exactly how much weight
> it bears. You will see the rule applied to four real claims from the K2 Plus
> `prtouch_v3` extraction: one CONFIRMED, one INFERRED, one HYPOTHESIS, and the legend
> that names the evidence classes themselves.

---

## 1. Concept

By the time you reach this volume you can unpack an image (101), read disassembly and
reconstruct a protocol (201), recover names from a stripped binary (301), and read a
30k-line function to a spec (401). All of those produce *claims*: "this constant is
0.1", "this dispatch is a bisection", "this field is the keyword name `params`". The
Masters-level skill is not producing more claims — it is **grading** them, so that a
later reader (or a later *you*, or the engineer porting the subsystem) knows which
claims they can build on and which are scaffolding that might be kicked away.

The grading rule is one sentence, and it is the spine of the entire K2 Plus project:

> **A non-trivial claim is publishable as fact only when at least two *independent*
> evidence classes agree. One source is a HYPOTHESIS.**

The word doing the work is **independent**. Two readings of the same decompiled function
are *one* source — they can be wrong together (a misread offset stays misread no matter
how many times you stare at it). The evidence classes have to be able to fail
*differently*:

- **Decompiled MCU/host code** can be miscompiled-back, mis-typed, or misread.
- **Strings in the binary** can be stale (left over from a prior version) or
  misleading, but they don't lie about *what literal bytes shipped*.
- **Host-side Python calling pattern** tells you the public contract, but a `.pyc`/`.so`
  may not match a readable `.py` from an older version.
- **A runtime trace from the live device** is ground truth for *behavior*, but only for
  the inputs you actually exercised.
- **A diff against mainline / community RE** tells you what is *standard*, which makes a
  *deviation* conspicuous — but matching mainline proves nothing you derived yourself.

When two of these *fail differently* and still agree, the agreement is hard to fake.
That is the whole game. This is the project's own rule, stated in `CLAUDE.md`:

> ### 6. Triangulate every non-trivial claim
>
> Single-source claims are HYPOTHESIS, not facts. A claim is acceptable in a deliverable
> when at least two of these agree:
> - Decompiled MCU code
> - Strings in the binary
> - Python host-side calling pattern
> - Runtime trace from the printer (if accessible via SSH)
> - Comparison against mainline Klipper or community RE (cryoz, hudrucan, jamincollins)
>
> If only one source supports a claim, mark it `HYPOTHESIS:` in the deliverable and
> explain what would confirm or refute it.
> *(`CLAUDE.md`, "Triangulate every non-trivial claim")*

The transferable principle: **confidence is a property of evidence topology, not of how
sure you feel.** A claim's grade is determined by *how many independent classes touch
it*, which you can audit mechanically. The rest of this chapter turns that into a
labeling discipline you can apply to your own work.

---

## 2. The three grades, defined where the work happens

A grading rule is worthless if "CONFIRMED" means something different on page 3 than on
page 30. So the K2 Plus findings document opens by *defining its own grades inline*,
right under the run provenance, before a single claim is made. This is the first
landmark: **the definition lives next to the claims it governs.**

Here is the head of the findings file, verbatim — `scratch/transcriptions/workflow_findings_2026-05-28.md:1-12`:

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

Read the last three lines slowly, because they are the operational form of §1:

- **`CONFIRMED = both agents agree + line-cited.`** "Both agents agree" is the
  independence requirement (the extractor and an *adversarial* verifier reach the same
  reading — and in the project's broader sense, two evidence classes). "Line-cited" is
  the auditability requirement: a reader can open the named file at the named line and
  check. Note the proof of independence is right there — "the verifier caught **6 major
  errors**". An echo chamber catches zero errors; a genuinely independent check catches
  some. The error count is *evidence that the two sources are actually independent.*
- **`INFERRED = structure confirmed, exact constant/semantic not byte-verified.`** This
  is the crucial middle grade most beginners omit. The *shape* of a thing can be solid
  (it's a polynomial; it's a clamp; it's a bisection) while one *number* inside it is
  not pinned. INFERRED says "trust the structure, don't quote the constant as gospel."
- A grade absent from the legend but used throughout the file is **HYPOTHESIS** — the
  single-source floor: a plausible reading with no second, independent class to confirm
  it. (Where the findings doc tags such a mixed entry PARTIALLY RESOLVED, that is a
  findings-doc disposition, not a core grade: existence RESOLVED, meaning HYPOTHESIS.)

The discipline: **grade definitions are part of the artifact, not folklore.** If your
report uses CONFIRMED/INFERRED/HYPOTHESIS, define them in the report, at the top, with
the independence criterion spelled out. A reader three months from now will thank you.

---

## 3. Worked example A — a CONFIRMED claim (two classes, line- *and* string-cited)

The cleanest CONFIRMED claims have *two physically different artifacts* pointing at the
same fact. The `RUN_TYPE` dispatch in `cmd_AUTO_APAX` is the canonical example. Here is
the finding, verbatim from `scratch/transcriptions/workflow_findings_2026-05-28.md:14-26`
(the lead-in heading included so you can see where you are in the file):

```text
## 1. cmd_AUTO_APAX (FUN_0011a248, 27,874 lines) — dynamic Pressure Advance

**Search is a BISECTION, not a linear sweep.**
- `RUN_TYPE` (CONFIRMED, embedded help string): 0=stop, 1=run E-only before
  print, 2=run XYZE before print, 3=adjust during printing. Dispatch via
  EQ comparisons (L1308/2640/5172/5262).
- `CUT_CONT` (RESOLVED): `self.run_cont = gcmd.get_int('CUT_CONT', default=self.run_cont)`
  (L887/932/1053/1214). It reads-and-persists `self.run_cont`; the name + the
  up/down candidate reporting (`down_cnt = len(local_110) - 1` — at L27054 the decomp is
  `PyLong_FromSsize_t(local_110[2] + -1)`, and `local_110[2]` is the list object's
  ob_size, i.e. its length — operating on a candidate-PA list, NOT on `run_cont`, which is
  a scalar) indicate it bounds how many continue/cut iterations the bisection runs.
- Baseline capture (CONFIRMED): `self.sys_pavl = extruder.extruder_stepper.pressure_advance`
  (L3748); `self.sys_limt` snapshots max_accel / requested_accel_to_decel /
  max_velocity / square_corner_velocity (L4042/4197/4284/4435) for restore.
```

Look at exactly what makes the `RUN_TYPE` line CONFIRMED, and dissect the parenthetical
`(CONFIRMED, embedded help string)`:

1. **Evidence class 1 — strings in the binary (`[STR]`).** The semantics
   `0=stop, 1=run E-only…, 2=run XYZE…, 3=adjust during printing` are not *inferred from
   the code* — they are *read directly off the embedded gcode help string* that ships in
   the `.so`. The author did not decide what `RUN_TYPE=2` means; Creality's own help text
   says so. A string literal is independent of the decompiler: even if every offset in the
   disassembly were misread, the bytes `run XYZE before print` still ship in `.rodata`.
2. **Evidence class 2 — decompiled code (`[GH]`).** The *mechanism* — that the four
   values are dispatched by equality comparisons — is cited to four exact decompiled
   sites: `Dispatch via EQ comparisons (L1308/2640/5172/5262)`. Four `Py_EQ`
   comparisons against four literals is the code-level fingerprint of an
   integer-enum switch.

The string tells you **what the four values *mean***; the code tells you **how they're
*used***. Those are different artifacts that would fail in different ways — a stale
string wouldn't match four live comparisons; misread comparisons wouldn't spell out
coherent English semantics. They agree, so `RUN_TYPE`'s meaning is **fact**, and the
deliverable can state it flatly. Indeed it does, in `deliverables/prtouch_v3.md:644`:

```text
     `RUN_TYPE` 0/1/2/3 = stop / E-only / XYZE / in-print (CONFIRMED, help string).
```

Contrast `CUT_CONT` *on the same screen* — tagged `(RESOLVED)`, not CONFIRMED. The code
side is airtight (the `gcmd.get_int('CUT_CONT', ...)` read is line-cited four ways), so
its **existence and wiring** are fact. But the *meaning* — "bounds how many continue/cut
iterations the bisection runs" — is reasoned from "the name + the up/down candidate
reporting", i.e. **one class (the code) plus a name-based guess.** That is why the
wording downshifts to "indicate" rather than "is". We return to `CUT_CONT` in §5; note
here only that the author kept two sibling bullets at *two different grades* because their
evidence topology differs. **The grade tracks the evidence, line by line.**

---

## 4. Worked example B — an INFERRED claim (structure solid, one constant unpinned)

The most *honest* grade is INFERRED, and the thermal-compensation cap is the textbook
case. From `scratch/transcriptions/workflow_findings_2026-05-28.md:115-124` (the whole
short section, so you can see structure-confirmed and constant-unconfirmed sitting side
by side):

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

This is the grade *within a single line*, which is why it is worth memorizing. Walk the
clamp bullet — it carries **two different grades on its two operands**:

- **`max(0.0, ...)` — the lower bound is CONFIRMED.** The constant `0.0` is
  unambiguous in the decompilation: zero has one IEEE-754 representation, the comparison
  is `< 0 → 0`, and it is structurally a floor. Nothing else `0.0` could be confused
  with. Fact.
- **`min(0.1, ...)` — the upper bound is INFERRED.** And the author tells you *exactly
  why* it can't be promoted to fact: `INFERRED from IEEE low-word 0x9999999a — could be
  another value sharing that low word`. The decompiler showed a comparison against a
  float constant, but only the **low 32 bits** of the double (`0x9999999a`) were
  recoverable from how it was loaded. Many doubles share that low word — `0.1` does, but
  so do others. So the *structure* is certain (there is an upper clamp), the *constant*
  is a strong guess (`~0.1 mm`), and the grade is INFERRED.

Note the **structure is independently solid** even though the constant isn't: it's a
`min()` against a positive literal, applied to a thermal Z offset, which makes "a cap"
the only sensible reading. That is precisely the INFERRED definition from §2 —
*"structure confirmed, exact constant not byte-verified."*

The payoff of grading this honestly shows up downstream, in the port-divergence table at
`scratch/transcriptions/workflow_findings_2026-05-28.md:172`:

```text
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
```

Because the cap is *labeled* INFERRED, the divergence between Creality and the mainline
port is correctly triaged as `minor` — the engineer knows not to lose sleep matching a
constant that was never pinned, and knows exactly what a bench capture would have to
measure to settle it (drive a large thermal offset and watch whether `now_comp` saturates
near 0.1 mm). An unlabeled "0.1" would have invited someone to hardcode `0.1` into the
port as if it were ground truth. **The grade *is* the engineering guidance.**

---

## 5. Worked example C — a HYPOTHESIS (one class, no second source to triangulate)

The floor grade is HYPOTHESIS: a single-source reading with nothing independent to check
it against. `CUT_CONT`'s *semantics* are the standing example. From
`scratch/transcriptions/workflow_findings_2026-05-28.md:464-471` (the whole Unknown #4
section):

```text
## Unknown #4 — CUT_CONT — status unchanged (instance attr confirmed)

`cut_cont` is confirmed a cdef instance attribute (declared in `FUN_00019410` L320
alongside `pas`, `i`). Its gcode surface is `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` (int
arg). Semantic role (HYPOTHESIS: number of extrusion priming "cuts"/passes per PA
candidate, default 0 → single pass) is unchanged from the deliverable §10.1 — the
per-iteration `(cut_cont, pas, i)` record is written in `cmd_AUTO_APAX`; no v1/v2
precedent to triangulate against. Remains PARTIALLY RESOLVED.
```

This section is a masterclass in **separating the confirmed husk from the unconfirmed
core**, so read what is graded how:

- **What *is* confirmed (and isn't a guess):** `cut_cont` is a real `cdef` instance
  attribute — line-cited to its declaration (`FUN_00019410` L320, sitting next to `pas`
  and `i`). Its existence as a gcode parameter is confirmed by the *string* `AUTO_APAX
  RUN_TYPE=%d CUT_CONT=%d` and by the `gcmd.get_int('CUT_CONT', ...)` read from §3. So
  "this parameter exists and is an int instance attribute" is **fact** — two classes
  (code + string) agree.
- **What is HYPOTHESIS:** the *meaning*. The parenthetical is brutally explicit:
  `(HYPOTHESIS: number of extrusion priming "cuts"/passes per PA candidate, default 0 →
  single pass)`. The reading is plausible — it fits the name, the int type, and the
  per-iteration `(cut_cont, pas, i)` record — but every one of those clues is **the same
  evidence class** (the decompiled host code + its own identifier name). There is no
  second, independent class.
- **The author names the missing class:** `no v1/v2 precedent to triangulate against`.
  This is the key move. Normally a Creality module is triangulated against the
  *readable* older `prtouch.py` / `prtouch_v2` host code (evidence class `[PY]` /
  `[PRIOR]`) — but `CUT_CONT` is **new in v3**, so that class is *empty*. There is
  literally no second source to bring, so the honest grade is **HYPOTHESIS** (the findings
  doc tags the entry PARTIALLY RESOLVED — existence RESOLVED, meaning HYPOTHESIS), and the
  author refuses to round it up.

This is the discipline a beginner most often violates: a confident, name-consistent,
internally-coherent reading *feels* like a fact. It is not. **One class, however
coherent, is a HYPOTHESIS.** The fix isn't to argue harder from the same source — it is
to *name the missing class* and state what would supply it. Here the deliverable's open
issue does exactly that (`deliverables/prtouch_v3.md:441` flags `CUT_CONT` HYPOTHESIS),
and the obvious second source is a **runtime trace**: run `AUTO_APAX` with `CUT_CONT=0`
vs `CUT_CONT=3` on the live printer and count the iterations in `klippy.log`. That trace
is a different class that fails differently — and the moment it agrees with the code, the
semantic is promoted out of HYPOTHESIS.

> **Why the empty class matters.** The triangulation rule has a silent failure mode:
> when one of the five classes is *unavailable* (no runtime access, no older readable
> source, no mainline analog), a single-source claim can masquerade as triangulated
> because "there's nothing to contradict it." There isn't anything to *confirm* it
> either. Always ask **which classes are even in play for this claim** before you grade
> it. `CUT_CONT` has only one class available, so its ceiling is HYPOTHESIS no matter
> how good the reading.

> **UPDATE (2026-05-29): the ceiling was wrong — count your lanes, not your
> precedents.** `CUT_CONT`'s semantic was later **RESOLVED**: `CUT_CONT` → `self.run_cont`
> (`gcmd.get_int('CUT_CONT', default=self.run_cont)`, read L932 / stored L1214; the `cdef`
> attr from `FUN_00019410` L320; config default key `apax_run_cont`) is a **scalar integer
> = the number of extrusion/measurement passes** — not a "priming cut per PA candidate."
> It is consumed as `range(self.run_cont)` (`FUN_0011a248` L18913→L18955), whose loop body
> issues the extruder `M82` (`DAT_0015ee50`) + a wait + delay per pass; also
> `range(ceil(run_cont / k))` (L14060/L14096); and reported as `run_cnt=%d` (L9301/L27035).
>
> Read the §5 argument above against this, because the *grade at the time was honest and
> the reasoning was not*. The promotion did **not** require the missing v1/v2 precedent the
> section correctly flagged as empty. It came from a **second independent lane that was
> sitting inside the decomp the whole time** — the value's **consumption sites** (the
> `range()` loop, the `M82`-extrude body, the `run_cnt=%d` count report, the division).
> A value's *consumption* site is an independent triangulation lane from its *definition*
> site (the `gcmd.get_int` relay §3 read), **even when both live in the same binary.** The
> §5 ceiling conflated two different "second sources": *no external precedent* (real — the
> v1/v2 class genuinely was empty) with *no second lane at all* (false — the consumption
> lane existed and was promotable; it had simply not been read yet). **"No second source"
> is itself a claim you must keep testing** — count your lanes before you declare a ceiling.
> The §5 grading stays above as an honest snapshot of where the evidence stood *then*; the
> lesson is that a HYPOTHESIS ceiling is provisional with respect to the reads you have
> actually performed, not a property of the claim. (Full transcription: deliverable §10.1
> + §10 item-7 trailer; findings §1 + Unknown #4. The same "honest endpoint reopens" arc,
> for `high_low_temp_leveling`, is the canonical home at **PhD Ch. 12 §7a**.)

---

## 6. Landmark — the evidence-key legend (naming the classes by name)

§1 listed the five abstract evidence *classes*. A real project must bind those abstract
classes to **concrete files**, or "triangulated" degrades into "I looked at it twice."
The deliverable does this in its **evidence key**, the legend every citation in the
document resolves against. Verbatim, `deliverables/prtouch_v3.md:14-26`:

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

Map the legend back to the five abstract classes from §1 — this is the landmark's whole
point, that **each abstract class is realized as one or more named files**:

| §1 abstract class | Legend key(s) | What it can confirm independently |
|---|---|---|
| Decompiled code | `[GH]`, `[PRIOR]` | mechanism / control flow / offsets |
| Strings in the binary | `[STR]` | what literal bytes shipped (help text, names) |
| Host-side Python | `[PY]` (v1 readable), `[SRC]` (source shim), `[CFG]` (active config) | the public contract, defaults, version |
| Runtime trace | *(captured separately under `scratch/_logs/`)* | actual device behavior, for inputs exercised |
| Mainline / community diff | the mainline-Klipper port + community RE | what is standard ⇒ what deviates |
| Datasheet (target-specific extra) | `[DS]` | hardware register/protocol ground truth |

Two things this legend does that an informal note never would:

1. **It makes independence auditable.** When a claim cites `[STR]` *and* `[GH]` (like
   `RUN_TYPE`), a reviewer can see at a glance that two *different* classes touch it —
   not the same file twice. The bracketed tags are the unit of independence.
2. **It records the gotchas that would silently break a cross-check.** The `[GH]` note —
   "Addresses are **offsets inside the relocatable `.o`** … **not** absolute MCU flash
   addresses" — prevents the classic error of triangulating a decomp address against a
   runtime/flash address and "disagreeing" for a purely clerical reason (mismatched
   address spaces). A legend isn't bureaucracy; it encodes *how* to compare classes
   without producing false disagreements. (Compare the `+0x10000` Ghidra-rebase gotcha
   from RE-301 ch.3 — same hazard, same defense: always know which space a number is in.)

`[DS]` (the CS1237 datasheet) shows the rule scaling past the five generic classes: for
hardware claims, the **datasheet** is an independent class — the register opcodes
`0x65`/`0x56` in the decomp are confirmed by the public datasheet, not by reading the
code harder. Add target-specific classes as your target demands; the rule (two
independent ones must agree) is invariant.

---

## 7. Diagram — the triangulation lattice

One claim node, fed by the five evidence-class nodes. Each edge that *fires* (its class
actually supports the claim) is labeled; the **output grade** is decided by how many
independent edges fired. The three worked examples are overlaid: `RUN_TYPE` (2 edges →
CONFIRMED), the `0.1` cap (structure 1 edge but the *constant* unverified → INFERRED),
and `CUT_CONT` semantics (1 edge, with the v1/v2 class *empty* → HYPOTHESIS).

```{mermaid}
flowchart TD
  subgraph CLASSES["Five independent evidence classes (each fails differently)"]
    DEC["Decompiled code<br/>[GH] / [PRIOR]"]
    STR["Strings in binary<br/>[STR]  (help text, names)"]
    PY["Host-side Python<br/>[PY] / [SRC] / [CFG]"]
    RT["Runtime trace<br/>(live k2plus klippy.log)"]
    ML["Mainline / community diff<br/>(+ [DS] datasheet)"]
  end

  CLAIM(["A non-trivial claim"])

  DEC -->|"EQ comparisons L1308/2640/5172/5262"| CLAIM
  STR -->|"embedded RUN_TYPE help string"| CLAIM
  PY  -. "gcmd.get_int contract" .-> CLAIM
  RT  -. "not yet exercised" .-> CLAIM
  ML  -. "no v1/v2 precedent — class EMPTY" .-> CLAIM

  CLAIM --> RULE{"How many INDEPENDENT<br/>classes agree?"}

  RULE -->|"two or more agree"| CONF["CONFIRMED (fact)<br/>e.g. RUN_TYPE 0/1/2/3 semantics"]
  RULE -->|"structure 2+, but a constant<br/>not byte-verified"| INF["INFERRED<br/>e.g. now_comp upper clamp ~0.1<br/>(IEEE low-word 0x9999999a)"]
  RULE -->|"one class; others empty/silent"| HYP["HYPOTHESIS<br/>e.g. CUT_CONT semantic<br/>(no second source)"]

  style CONF fill:#117733,color:#fff
  style INF fill:#E69F00,color:#000
  style HYP fill:#D55E00,color:#fff
```

Read the lattice as a procedure, not a picture: a claim sits at the center; you draw an
edge from every class that *actually* supports it (solid = fires, dotted = available but
silent, or *empty* = class not in play for this target); then you read the grade off the
edge count and the constant-verification check. `RUN_TYPE` has two solid edges (decomp +
strings) → CONFIRMED. The thermal cap has solid structural support but its constant rides
on a single un-disambiguated 32-bit pattern → INFERRED. `CUT_CONT` semantics has exactly
one solid edge and its natural second class (older readable v1/v2 host code) is *empty* →
HYPOTHESIS, with the dotted `RT` edge marking the experiment that would promote it.

---

## 8. Recreate-anywhere recipe

The classes differ per target; the lattice does not. For *any* RE claim:

1. **State the claim atomically.** Not "I understand AUTO_APAX" but "`RUN_TYPE=2` means
   *run XYZE before print*" and, separately, "the search is a bisection." Grade *each
   atom* — §3 graded the `RUN_TYPE` *meaning* and the `CUT_CONT` *semantic* differently
   though they sit in the same function.
2. **Enumerate which evidence classes are even *in play*.** For a stripped firmware blob:
   decomp, strings, any readable host glue, a runtime trace (if you have device access),
   a mainline/community analog, and any datasheet. **Mark the empty ones** — a class that
   doesn't exist for your target can never be your second source (the `CUT_CONT` lesson).
3. **For each class, record the concrete artifact** — a legend like §6. Bind `[DEC]` to
   exact files, `[STR]` to the strings dump, etc. Note each class's *address space /
   version / units* so cross-checks don't false-disagree.
4. **Attach citations from as many classes as touch the claim**, with line/offset/address
   so a reviewer can re-open them. A citation without a locator is not a citation.
5. **Grade by edge count + constant check:**
   - ≥2 independent classes agree, and any constants are unambiguous → **CONFIRMED**.
   - ≥2 agree on *structure* but a constant/semantic isn't byte-pinned → **INFERRED**;
     say *why* (e.g. "only the IEEE low word recovered").
   - exactly one class (others empty or silent) → **HYPOTHESIS**; name the missing class
     and the experiment that would supply it.
6. **Propagate the grade downstream.** When the claim feeds a port or a divergence table,
   carry the tag with it (§4: the `~0.1` cap is logged `minor … INFERRED`), so the next
   reader inherits the uncertainty instead of rediscovering it.

**What changes off-target.** Different runtime ⇒ different classes: a Go binary's
`.gopclntab` is a *strings*-class source for function names; a network protocol adds a
*packet-capture* runtime class; malware adds a *sandbox-trace* class. A non-PIE binary
removes the relocation-table tricks but the grading rule is untouched. The constant
described as "IEEE low word only" generalizes to *any* partially-recovered value — a
truncated immediate, a register you couldn't fully resolve, an enum where you saw the
comparisons but not the labels: structure CONFIRMED, value INFERRED.

---

## 9. Pitfalls

- **One source read twice ≠ two sources.** Re-reading the same decompiled function, or
  having a second person read the *same* `.c`, is still *one* evidence class — it can be
  wrong the same way both times. The `CONFIRMED = both agents agree` rule only bites when
  the agents (or classes) are genuinely independent. *Symptom:* high confidence, zero
  disagreements ever. *Fix:* if your check never finds errors, it isn't independent — the
  findings doc's "verifier caught **6 major errors**" is the signature of a real one.
- **Promoting INFERRED to CONFIRMED because the structure is obvious.** A
  `min(0.1, x)` *clearly* caps `x` — but "clearly a cap" is structure, not the constant.
  *Symptom:* a number quoted to full precision from a partially-recovered value. *Fix:*
  if you only recovered the IEEE low word (or a truncated immediate), the structure is
  CONFIRMED and the value stays INFERRED until a second class pins it.
- **Treating an *empty* class as a *silent* one.** "Nothing contradicts my reading" is
  meaningless when the class that could contradict it doesn't exist (no v1/v2 precedent;
  no device access). *Symptom:* a single-source claim that feels safe because it's
  "unchallenged." *Fix:* explicitly mark classes empty (§2 step) and cap such claims at
  HYPOTHESIS.
- **Cross-checking across mismatched address spaces / units.** Comparing a Ghidra-rebased
  decomp address (`+0x10000`) or a relocatable-`.o` offset against an absolute flash
  address produces a *false disagreement* and can sink a true claim. *Symptom:* two
  classes "disagree" by a constant offset. *Fix:* the legend's per-class notes (§6) —
  record the space/units before comparing.
- **Mirroring mainline and calling it derived.** Stating an upstream Klipper behavior as
  though you reverse-engineered it from the binary is fabrication by omission. *Symptom:*
  a CONFIRMED claim whose only support is "matches mainline." *Fix:* matching mainline is
  a *diff* class for spotting *deviations*; it is not independent confirmation of
  something you read out of the target.

---

## 10. Exercise

Use only files in this repo; cite line numbers as you go.

1. **Re-grade from raw text.** Open `scratch/transcriptions/workflow_findings_2026-05-28.md`
   and find the `probe_outlier_check` section (§4, lines 86–101). The spread is computed
   `var**0.5` and the section says `(std-dev; exponent INFERRED 0.5)`. **Why is the
   *exponent* INFERRED while the *formula shape* (global mean ± k·std) is CONFIRMED?**
   Name the evidence class that would promote the `0.5` to CONFIRMED. *(Answer sketch:
   the structure is `var` then a power; that a std-dev uses `**0.5` is near-certain by
   convention, but the decompiled power operand wasn't byte-pinned — a runtime trace that
   matches the std-dev numerically, or a clean constant read, would confirm it.)*

2. **Find a graded-down sibling.** In §1 of the same file, `Baseline capture` is tagged
   CONFIRMED while `CUT_CONT` is `(RESOLVED)`. Write one sentence each explaining which
   evidence classes support each, and why `Baseline capture` earns CONFIRMED but the
   `CUT_CONT` *semantic* cannot. (Hint: count *independent* classes, and recall §5's
   "empty class.")

3. **Build a mini-legend for a new target.** Pick any stripped binary on your machine.
   List which of the five classes (§1) are *in play*, which are *empty*, and bind each
   live class to a concrete artifact (a `readelf --dyn-syms` dump, a `strings` file, a
   `ltrace`/packet capture, an upstream source). Then pick one fact about the binary and
   grade it CONFIRMED / INFERRED / HYPOTHESIS using your legend. The deliverable
   gets the grade right; do you?

4. **Design the promotion experiment.** For `CUT_CONT`'s semantic (HYPOTHESIS, §5),
   write the exact runtime A/B you would run on the live `k2plus` (read-only-safe: it's a
   gcode-arg sweep), what you'd capture from `klippy.log`, and what observation would
   promote the claim to CONFIRMED vs what would *refute* it. Compare your design to the
   `high_low_temp_leveling` refute→infer arc in the same file (lines 322–462) — note how
   *that* claim went single-source-HYPOTHESIS → bench-disproven → role UNDETERMINED, and
   what your `CUT_CONT` test borrows from it.

> **UPDATE (2026-05-29): both endpoints in this exercise have since reopened — and the
> *way* they reopened is the deeper lesson.** Neither closed on the runtime A/B this
> exercise asks you to design. `CUT_CONT` resolved to a **scalar pass count** (`range(run_cont)`
> driving the `M82` loop, `run_cnt=%d`; see the §5 UPDATE) via a *second decomp lane* (its
> consumption sites), not the bench. `high_low_temp_leveling` resolved to a **probe-traversal-ORDER
> toggle** (`FUN_000ddc1c`): when the flag is true it reads `self.heater_bed.target_temp` and
> tests `target_temp < 80` (`Py_LT` against `DAT_0015dbe0 = PyLong_FromLong(0x50)`,
> `FUN_0001e2cc:161`), and only then transposes the serpentine to X-major; on a hot bed
> (`≥ 80`) it `goto`s the identical false-arm code (`LAB_000e29a8`). Its true role matched
> **neither** rejected story — *that* is why the bench saw nothing: a serpentine and its
> transpose visit the same (x, y) set, so the only thing the flag changes is probe VISIT
> ORDER, which a mesh-point comparison can never expose. The takeaway for designing a
> promotion experiment: a terminal verdict (HYPOTHESIS, UNDETERMINED) is provisional **with
> respect to method** — it states what your exhausted channels cannot show, not that the
> answer is unknowable; and refusing to guess is what kept the slot open for the true
> answer to land in. The cross-link for the full `high_low` mechanism and the "honest
> endpoint reopens" lesson is **PhD Ch. 12 §7a** (do not duplicate its excerpt here);
> deliverable §10 item 7 holds the transcription.

> **Checkpoint:** you can now take any RE claim, decompose it into atoms, enumerate which
> independent evidence classes touch each atom (and which are *empty*), and assign
> CONFIRMED / INFERRED / HYPOTHESIS by edge count plus a constant-verification check — and
> you can name, for every HYPOTHESIS, the experiment that would promote it. Next chapter:
> reading those grades as a *consumer* — separating byte-proven from structurally-inferred
> from labeled-guess at operator resolution, so a downstream porter weights each claim
> correctly. (The adversarial machinery that produced the "verifier caught 6 major errors"
> line you trusted in §2 then arrives in Chapter 3.)
