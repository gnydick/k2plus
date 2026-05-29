# RE Masters · Chapter 12 — The Masters Standard: Self-Review Before You Ship

> **Objective.** After this chapter you can run a final self-review *gate* over an
> entire verified-and-ported subsystem and decide, defensibly, whether it is
> **shippable**. The gate is a fixed checklist: every numeric claim has an evidence
> file; every single-source claim is marked HYPOTHESIS; the Unknowns section is
> non-empty and honest; stop-conditions are met. You will walk that checklist across
> the *actual* `prtouch_v3` deliverable — its validation banner, its Unknowns §10, its
> graded-down `CUT_CONT` entry — and then audit one ported module
> (`load_cell_g28_precise.py`) item-by-item to a SHIP / SHIP-WITH-DIVERGENCE-NOTE /
> BLOCKED verdict.

---

## 1. Concept

Every prior chapter of this volume produced *trust locally*. Chapter 1 taught you to
grade a single claim (CONFIRMED / INFERRED / HYPOTHESIS) by counting independent
evidence classes. The multi-agent chapter scaled that to thousands of claims with an
adversarial verifier. The port chapter re-implemented the subsystem on a clean host and
logged every divergence. Each of those is a *local* guarantee about one claim, one
function, one module.

The capstone discipline is different in kind. It is the question you ask **once, over
the whole artifact, just before it leaves your hands**: *is this trustworthy as a
unit?* A subsystem can be full of individually-graded claims and still ship broken —
because a numeric constant slipped in without an evidence file, because a confident
single-source reading was never tagged HYPOTHESIS, because the Unknowns section quietly
emptied itself as the author rounded "PARTIALLY RESOLVED" up to "RESOLVED" under
deadline pressure. The self-review gate exists to catch exactly those whole-artifact
failures that no per-claim grade can see.

The transferable principle: **trust is a property you verify at the boundary, not a
feeling you accumulate.** A checklist is not bureaucracy — it is the mechanism that
converts "I'm pretty sure this is right" into "here are the five conditions that, if
each holds, make this shippable, and here is the evidence for each." If you cannot point
at the evidence for a checklist item, that item *fails*, regardless of how sure you
feel. The output of the gate is not a vibe; it is a verdict with a citation behind every
clause.

This project states the gate twice, in two registers. The **anti-fabrication rules** are
the *negative* form — five things that, if present, instantly fail the gate. The
**self-review checklist** is the *positive* form — five things that must each be present.
This chapter pulls both verbatim from `CLAUDE.md`, then walks them across the real
`prtouch_v3` deliverable as a worked audit, and closes by gating a single ported module
end-to-end.

---

## 2. The two faces of the gate, verbatim

A gate you paraphrase is a gate you will quietly soften. So the first move is to put the
*exact* rules on the page, from the project's governing document, and read them as the
hard constraints they are.

### 2a. The anti-fabrication rules (the negative form)

Here are all five, verbatim from `CLAUDE.md:127-135` (heading included so you can see
they sit under a section explicitly labelled non-negotiable):

```text
## Anti-fabrication rules

These are non-negotiable. Violating them silently corrupts later work.

1. **No invented addresses.** If you cannot find the function, say so. Do not approximate.
2. **No paraphrased decompilation as direct output.** Either paste the exact decompiler output (in a fenced code block) or summarize it explicitly with the word "summary".
3. **No "this probably does X".** Either you have evidence (cite it), or it is a HYPOTHESIS (mark it).
4. **No mirroring upstream Klipper docs as if you derived them from the binary.** If a behavior matches mainline, say "matches mainline `load_cell.py:<line>`" and stop.
5. **If blocked, write `scratch/blockers.md` and stop.** Do not guess to fill space.
```

Read each as a *failure mode with a name*, because that is how you'll use them at audit
time:

1. **Invented address.** The signature failure of fabrication: a function reference with
   no real offset behind it. The defense is brutal — *"If you cannot find the function,
   say so."* This is why every address in the deliverable carries a real `[GH]` citation
   and a stated address space (the relocatable-`.o` offset note from Chapter 1's legend).
2. **Paraphrased decomp as direct output.** Presenting your prose *as* the decompiler's
   bytes. The rule allows two honest forms only: paste the exact output, or summarize and
   *say the word "summary"*. There is no third option where prose masquerades as a tool's
   verbatim emission.
3. **"This probably does X."** The single most common self-deception in RE. The rule
   collapses it to a binary: *either cite evidence, or write `HYPOTHESIS:`*. There is no
   "probably." This is the negative-form twin of Chapter 1's grading rule — a claim with
   one source isn't "probably right," it is *a HYPOTHESIS, marked*.
4. **Mirroring mainline as derived.** Stating upstream Klipper behavior as though you read
   it out of the binary. Fabrication by omission. The fix is a citation form —
   *"matches mainline `load_cell.py:<line>`"* — that makes the provenance visible.
   (Chapter 1's pitfalls call this out as a false-CONFIRMED.)
5. **Guessing to fill space when blocked.** The escape hatch that *isn't* one: if you're
   blocked, you write `scratch/blockers.md` and **stop**. You do not manufacture content
   to look complete. (We return to this stop-condition in §7.)

### 2b. The self-review checklist (the positive form)

The same gate stated as five things that must be *present*, verbatim from
`CLAUDE.md:118-125` (the section header and its lead-in included):

```text
### 8. Self-review

Before declaring the deliverable done, write `scratch/self_review.md` and check against this list:
- Every required section present or in Unknowns with reason
- Every numerical and symbolic claim has a matching evidence file
- Every claim either has multi-source support or is marked HYPOTHESIS
- No invented addresses, no paraphrased decomp presented as exact output
- Stop conditions in TARGETS.md are met
```

Notice the structural fact that makes this auditable: the checklist is written to a
**file** (`scratch/self_review.md`), not held in the author's head. The gate is itself an
artifact, reviewable by someone who is not you. And the items are deliberately
*whole-artifact* checks — "**every** required section," "**every** numerical claim,"
"**every** claim either multi-source or HYPOTHESIS." The quantifier is `every`; a gate
that checks "most" is not a gate.

Map the five positive items to the negative rules and you see they are the same gate seen
from both sides:

| Self-review item (positive) | Anti-fabrication rule it enforces (negative) |
|---|---|
| Every section present **or in Unknowns with reason** | §5 (no guessing to fill space — an absent finding becomes an honest Unknown, not invented content) |
| Every numeric/symbolic claim has an evidence file | §1 (no invented addresses) + §3 (cite evidence) |
| Every claim multi-source **or** marked HYPOTHESIS | §3 ("probably" → HYPOTHESIS) — this *is* Chapter 1's grading rule, applied exhaustively |
| No invented addresses, no paraphrased decomp as output | §1, §2 (restated as a gate item) |
| Stop-conditions in TARGETS.md met | §5 (the positive complement of "if blocked, stop") |

The discipline: **run both passes.** The positive checklist tells you whether the good
things are present; the negative rules tell you whether the bad things are absent.
Either one alone leaves a hole.

---

## 3. Worked audit A — the validation-status banner (does the artifact tell the truth about its own completeness?)

The first thing the gate checks is the cheapest and the most often skipped: *does the
deliverable state honestly what is done versus what is not?* A deliverable that opens
"prtouch_v3: complete" when bench-validation hasn't happened has failed the gate before
you read a single claim — it has fabricated its own status.

The real deliverable opens with a banner that does this right. Verbatim, the head of the
file, `deliverables/prtouch_v3.md:6-12` (the date line above it included for bearings):

```text
> **Validation status / next step:** RE is complete; the mainline port
> (`mainline_klipper/`) is code-complete and `bed_mesh_fall_comp.py` was corrected
> this round. The remaining work is **bench-validation against the physical K2 Plus**
> — see `deliverables/bench_validation_plan.md`. The cheapest first step (zero
> flashing) is the Tier 0 fall_comp closed-loop: run stock `BED_MESH_CALIBRATE`,
> capture the `[BED_MESH_FALL_COMP]` klippy.log block, and confirm the fixed
> `_apply_diagonal`/`_apply_axis` reproduce it. Read-only SSH to `k2plus` is authorized.
```

Audit this banner against the gate and watch how much it does in seven lines:

1. **It partitions the work into three honest states.** *RE is complete* (a claim about
   the static analysis), *the port is code-complete* (a claim about the re-implementation
   existing), and *bench-validation remains* (a claim about what has **not** happened).
   It does not say "validated." Code-complete ≠ validated, and the banner refuses to
   blur them. This is anti-fabrication rule §3 at the *artifact* scale: the deliverable
   does not say it "probably works on the bench" — it says the bench step is pending.
2. **It names the next experiment concretely.** "Run stock `BED_MESH_CALIBRATE`, capture
   the `[BED_MESH_FALL_COMP]` klippy.log block, and confirm the fixed
   `_apply_diagonal`/`_apply_axis` reproduce it." A status banner that said only
   "validation pending" would be honest but useless. This one says *exactly what would
   close the gap*, which is the same move Chapter 1 demanded for every HYPOTHESIS: name
   the experiment that promotes it.
3. **It records a recent correction in the open.** "`bed_mesh_fall_comp.py` was corrected
   this round." It does not silently overwrite the prior wrong version and pretend it was
   always right — it logs that a fix happened, which is what lets a reader trust the rest.
4. **It states the access boundary.** "Read-only SSH to `k2plus` is authorized." This is
   the stop-condition (§7) inlined into the status: the author knows what they are and are
   not allowed to do, so "bench-validation remaining" is a *deferred* step, not a
   *blocked* one — a distinction the gate cares about deeply (§6 vs §7).

The gate verdict on the banner: **pass.** A reader knows, before the first technical
claim, that this is a "statically reverse-engineered and re-implemented, not yet
hardware-validated" artifact. That single honest sentence calibrates how much weight
every downstream claim bears. **A deliverable that lies about its own status poisons
every true claim inside it**, because the reader can no longer trust the author's
calibration. The banner is the gate's first checkpoint for exactly that reason.

---

## 4. Worked audit B — the Unknowns section (is it non-empty, and is every entry honestly graded?)

The checklist item *"every required section present or in Unknowns with reason"* has a
companion rule stated in the deliverable-writing step, `CLAUDE.md:116`:

```text
The `Unknowns` section is mandatory and must be non-empty unless the subsystem is genuinely fully mapped.
```

This is the gate's defense against the most seductive failure: **the Unknowns section
that empties itself.** As work progresses, items move from HYPOTHESIS toward RESOLVED, and
the natural, dangerous pull is to keep promoting until the section reads "(none)." A
genuinely complete subsystem *may* reach that — but the gate forces you to prove it
rather than drift into it. The audit question is: *of the things that remain genuinely
uncertain, is each one still listed, still honestly graded?*

The `prtouch_v3` deliverable's §10 is the model. It is **non-empty**, and — crucially — it
contains entries at **three different grades sitting side by side**, which is the
signature of an honestly-maintained Unknowns section (a dishonest one is uniform: either
all "RESOLVED" or all "open"). Here is the head of §10 with its first entry, verbatim
from `deliverables/prtouch_v3.md:410-444`:

```text
## 10. Unknowns

1. **apax semantics** — RESOLVED (see §6b): load-cell dynamic Pressure-Advance calibration.
   - **`apa_limt` / `apax_sys_pavl`** — RESOLVED. Both are wrapper instance *attributes*,
     not `[prtouch_v3]` config keys. Verified by exhaustive grep across **every** K2-family
     printer.cfg in `rootfs/usr/share/klipper/config/` (F008, F008_CR0CN240319C13,
     ...
     declare `apa_limt`, `apax_sys_pavl`, `apax_*_pin`, or `AUTO_APAX` config keys. apax is
     gcode-only with no user-tunable config surface. Access pattern in the annotated decomp is
     `FUN_00026ad8(self, name)` (= `PyObject_GetAttrString`) for reads and
     `FUN_000265b0(self, name, value)` (= `PyObject_SetAttrString`) for writes —
     `evidence/2026-05-27_ghidra_prtouch_v3_so_retry_annotated/FUN_0011a248@0011a248.c`
     L3748-9002 (`sys_pavl`), L11342-17685 (`apa_limt`). **Units: seconds**
     (Klipper's `pressure_advance` is a duration). Roles:
       - `apax_sys_pavl` = baseline PA value captured at sweep start (the "system PA"
         to restore on abort).
       - `apa_limt`      = sweep upper bound / hard ceiling.
   - **apax MCU placement** — RESOLVED (was HYPOTHESIS). Active K2 Plus `[prtouch_v3]`
     has `pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14` and **no** separate
     `apax_*_pin` / `oid_estp` config keys. apax reuses the same CS1237 hardware on
     **nozzle MCU**; the `oid_estp` is the extruder stepper's OID, not a separate apax
     OID.
   - **`CUT_CONT` arg** — PARTIALLY RESOLVED. Format string
     `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` `[STR]` confirms it's an integer gcode arg
     to `AUTO_APAX`. Decomp anchor points
     (`FUN_0011a248@0011a248.c` L1003/1053/1108/1158) show `CUT_CONT`'s string value
     written into the result-buffer offsets `local_48[iVar9+3]` and `local_34[0]`
     (the array+3 offset means it's stored alongside `pas` and `i` per `FUN_00019410@00019410.c:320`
     — `(cut_cont, pas, i)` triples are the per-iteration record). HYPOTHESIS:
     `CUT_CONT` = number of extrusion "cuts" (priming passes) to perform per PA
     candidate; default 0 → single pass. v1 prtouch.py has no apax precedent to
     cross-check against.
```

(Elided: the full ~20-printer.cfg list at L416-419, which is the *evidence* for the
"exhaustive grep" RESOLVED claim — its presence is the point, so the citation is real.)

Now audit this section *as the gate would*, item by item, and notice it is a microcosm of
the whole checklist:

- **Non-empty?** Yes — multiple numbered entries (the file continues to item 4 and
  beyond). The mandatory-section rule is satisfied not by ritual but by genuine residue.
- **Every entry graded, and the grade matched to the evidence?** Yes, and at three
  distinct levels in this one entry:
  - **`apax semantics` → RESOLVED**, because two independent classes agree: the embedded
    help string `[STR]` plus first-party decomp `[GH]`. (Same topology as Chapter 1's
    CONFIRMED `RUN_TYPE`.)
  - **`apa_limt` / `apax_sys_pavl` → RESOLVED**, and the evidence is *cited with an
    address and a line range* — `FUN_0011a248@0011a248.c L3748-9002` for `sys_pavl`,
    `L11342-17685` for `apa_limt`. This satisfies the checklist item "every symbolic
    claim has a matching evidence file." The RESOLVED is earned by an exhaustive
    config grep (the printer.cfg list) *plus* the decomp access pattern — two classes.
  - **`CUT_CONT` → PARTIALLY RESOLVED, with the semantic explicitly tagged HYPOTHESIS.**
    This is the entry that proves the section is honest.

- **The `CUT_CONT` entry separates the confirmed husk from the unconfirmed core**, exactly
  as Chapter 1 §5 taught. What is fact: it's an integer gcode arg (confirmed by the
  *string* `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` `[STR]`) stored per-iteration alongside
  `pas` and `i` (confirmed by decomp anchors `L1003/1053/1108/1158` and the declaration at
  `FUN_00019410@00019410.c:320`). What is *not* fact: the **meaning** — `HYPOTHESIS:
  CUT_CONT = number of extrusion "cuts" (priming passes)`. And the author names the
  *missing class* that caps it: `v1 prtouch.py has no apax precedent to cross-check
  against`. There is no second independent source, so the meaning cannot rise above
  HYPOTHESIS, and the author refuses to round it up.

The same `CUT_CONT` honesty is mirrored in the findings file, which is worth seeing
because it shows the grade held *steady* across a later review pass rather than drifting
upward. Verbatim, the whole Unknown #4 from
`scratch/transcriptions/workflow_findings_2026-05-28.md:464-471`:

```text
## Unknown #4 — CUT_CONT — status unchanged (instance attr confirmed)

`cut_cont` is confirmed a cdef instance attribute (declared in `FUN_00019410` L320
alongside `pas`, `i`). Its gcode surface is `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` (int
arg). Semantic role (HYPOTHESIS: number of extrusion priming "cuts"/passes per PA
candidate, default 0 → single pass) is unchanged from the deliverable §10.1 — the
per-iteration `(cut_cont, pas, i)` record is written in `cmd_AUTO_APAX`; no v1/v2
precedent to triangulate against. Remains PARTIALLY RESOLVED.
```

The phrase doing the gate's work is **"status unchanged"** and **"Remains PARTIALLY
RESOLVED."** A later review pass re-examined `CUT_CONT`, found no new independent source,
and *did not promote it.* That is the discipline the Unknowns section exists to enforce:
a claim stays at its evidence-supported grade until a genuinely new, independent class
arrives. The temptation — "I've stared at it more, surely it's RESOLVED now" — is exactly
the anti-fabrication §3 failure ("probably does X"), and the gate catches it by demanding
the grade move only on *evidence*, not on *familiarity*.

The gate verdict on §10: **pass.** Non-empty, every entry graded, every grade matched to
the cited evidence, and the one genuinely uncertain semantic held honestly at HYPOTHESIS
with its missing class named.

> **UPDATE (2026-05-29):** `CUT_CONT` was later **RESOLVED** — and, read correctly, this
> *vindicates* the re-grade discipline above rather than overturning it. The semantics are
> now CONFIRMED: `CUT_CONT` → `self.run_cont` (`gcmd.get_int('CUT_CONT', default=self.run_cont)`)
> is a **scalar integer = the number of extrusion/measurement passes**, consumed as
> `range(self.run_cont)` (`FUN_0011a248` L18913→L18955) whose loop body issues an `M82`
> extrude (`DAT_0015ee50`) + settle + capture per pass, also `range(ceil(run_cont/k))`
> (L14096) and reported as `run_cnt=%d` (L9301/L27035). What promoted it was *new
> independent evidence*, exactly as the discipline demands — so the rule "the grade moves
> only on evidence, not familiarity" held without exception. The catch is **where** that
> evidence was: not the missing v1/v2 precedent the entry named, but a **second lane inside
> the same binary** — the value's *consumption sites* (the `range()` loop, the `run_cnt=%d`
> report, the division), as opposed to its *definition site* (the `gcmd.get_int` relay) that
> the earlier pass had read. The lesson the gate should take from this: **"no second source"
> is itself a claim you must keep testing.** A value's consumption site is an independent
> triangulation lane from its definition site even when both live in one binary; do not
> conflate "no external precedent" with "only one lane." The "status unchanged" pass above
> was the correct *historical* grade — it honestly recorded that the lanes then read could
> not lift the meaning — and refusing to round it up is precisely what kept the slot open for
> the real answer. (Full transcription: deliverable §10.1 and §10 item 1; findings §1 /
> Unknown #4.)

---

## 5. Worked audit C — does every numeric claim trace to an evidence file?

The checklist item *"every numerical and symbolic claim has a matching evidence file"* is
the one most likely to fail silently, because a constant can slip into a deliverable
looking authoritative — `0.1`, `8`, `0.03` — with nothing behind it. The audit move is
mechanical: for each number, find its evidence file, or fail it.

Take the constant `RUN_TYPE` semantics, which the deliverable states flatly as fact at
`deliverables/prtouch_v3.md:644`:

```text
     `RUN_TYPE` 0/1/2/3 = stop / E-only / XYZE / in-print (CONFIRMED, help string).
```

This passes the audit and shows what passing *looks like*: the claim carries its own
evidence pointer inline — `(CONFIRMED, help string)` — so the auditor doesn't have to
hunt. The number `0/1/2/3` and its four meanings trace to the embedded help string
`[STR]`, and (per Chapter 1) the *mechanism* traces to four `Py_EQ` decomp sites. Two
classes, both citable. **Pass.**

Now contrast the gate's treatment of a constant that *could not* be pinned, the thermal
`now_comp` upper clamp, as it propagates into the port-divergence table at
`scratch/transcriptions/workflow_findings_2026-05-28.md:172`:

```text
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
```

Here is the gate working *correctly on a number that has only partial evidence*. The
constant `~0.1` is written with a tilde and tagged `INFERRED` (Chapter 1: recovered from
the IEEE low word `0x9999999a` only, so the structure is a cap but the value isn't
byte-pinned). The numeric claim still has a matching evidence trail — but the trail
supports *structure CONFIRMED, value INFERRED*, and the deliverable writes it that way.
The auditor's job is satisfied because **the grade matches the strength of the evidence
file**: a fully-pinned number would be bare; a partially-recovered one wears its `~` and
its `INFERRED`. A number that wore *neither* — a bare `0.1` with no citation — is the one
the gate is built to reject.

The rule, in one line for your own audits: **walk every constant in the deliverable and
ask "what file pins this, and does its precision match how it's written?"** A constant
written to full precision must trace to a full read; a constant written `~X (INFERRED)`
must trace to a partial read; a constant with no trace at all *fails the gate*.

---

## 6. The shipping-gate flowchart

The gate is a pipeline: a subsystem enters, passes through four conjunctive checks, and
exits as one of three verdicts. The checks are conjunctive — *any* one failing routes you
to remediation, and a hard block routes you to `blockers.md` (§7) rather than to a guess.

```{mermaid}
flowchart TD
  START([Verified + ported subsystem<br/>enters the gate]) --> Q1

  Q1{"Every numeric / symbolic claim<br/>has a matching evidence file?<br/>(no invented addresses,<br/>no paraphrased decomp as output)"}
  Q1 -->|"no — a bare constant<br/>or invented address"| FIX1["Anti-fab §1/§2 FAIL<br/>→ find the evidence file<br/>or delete the claim"]
  Q1 -->|yes| Q2

  Q2{"Every single-source claim<br/>marked HYPOTHESIS?<br/>(no 'probably does X')"}
  Q2 -->|"no — a 1-class claim<br/>stated as fact"| FIX2["Anti-fab §3 FAIL<br/>→ tag HYPOTHESIS +<br/>name the missing class"]
  Q2 -->|yes| Q3

  Q3{"Unknowns section<br/>non-empty AND honestly graded?<br/>(grades match evidence,<br/>nothing rounded up)"}
  Q3 -->|"no — emptied / drifted up"| FIX3["CLAUDE.md:116 FAIL<br/>→ restore the honest<br/>residue + grades"]
  Q3 -->|yes| Q4

  Q4{"All stop-conditions<br/>in TARGETS.md met?"}
  Q4 -->|"no — but progress is<br/>possible without device"| DEFER["DEFER<br/>→ ship-with-divergence-NOTE,<br/>log the bench step"]
  Q4 -->|"no — truly blocked<br/>(encrypted / no tool / no access)"| BLOCK["write scratch/blockers.md<br/>and STOP — do NOT guess"]
  Q4 -->|yes| SHIP

  SHIP["SHIP<br/>(fully mapped + validated)"]
  DEFER --> SHIPN["SHIP-WITH-DIVERGENCE-NOTE<br/>(code-complete, bench-pending,<br/>divergences documented)"]

  style SHIP fill:#117733,color:#fff
  style SHIPN fill:#E69F00,color:#000
  style BLOCK fill:#D55E00,color:#fff
  style FIX1 fill:#882255,color:#fff
  style FIX2 fill:#882255,color:#fff
  style FIX3 fill:#882255,color:#fff
```

Read the flowchart as the *order of operations* for an audit, and note the two distinct
exits at the bottom — they are the whole subtlety of the gate. `prtouch_v3` itself sits at
**SHIP-WITH-DIVERGENCE-NOTE**: claims are cited (Q1 ✔), single-source items are tagged
HYPOTHESIS (Q2 ✔), Unknowns is non-empty and honest (Q3 ✔), but the bench stop-condition
is *not yet met* (Q4 → DEFER) — and critically, the work is **deferred, not blocked**,
because read-only SSH is authorized and a concrete Tier-0 experiment exists. The
`BLOCK` exit (write `blockers.md`, stop) is reserved for *true* blocks; the next section
draws that line precisely.

---

## 7. Landmark — the `blockers.md` stop-condition (halt vs defer)

The gate's most important decision is at the bottom-right of the flowchart: when Q4 fails,
do you **DEFER** (ship with a documented gap) or **BLOCK** (stop and write
`scratch/blockers.md`)? Confusing the two is how RE projects go wrong — a *blocked*
project that pretends it's merely *deferred* ships guesses; a *deferred* project that
declares itself *blocked* stops short of shippable work.

The stop-conditions are defined in `CLAUDE.md`. The hard rule (anti-fabrication §5) is the
halt:

```text
5. **If blocked, write `scratch/blockers.md` and stop.** Do not guess to fill space.
```

And the conditions that *trigger* a true block are enumerated under "When to stop and
ask," `CLAUDE.md:161-172` (verbatim):

```text
## When to stop and ask

Ask the user (do not guess) when:
- The target file is encrypted or otherwise unreadable
- A required tool (Ghidra, unsquashfs) is missing or broken
- The deliverable spec in TARGETS.md is ambiguous about what counts as success
- You find evidence that contradicts CLAUDE.md and need to know whether to update it
- The work would require **writing to / executing commands on / flashing** the live
  printer. NOTE (2026-05-28): **read-only SSH is now authorized** — hostname `k2plus`,
  user `root`, the standard default credentials for this machine type (dropbear);
  reading klippy.log + configs is fine. Gcode execution and firmware flashing still
  require explicit per-step approval.
```

The landmark to internalize is the **distinction the last bullet draws**:

- **A true block** is *can't proceed safely or at all*: the file is encrypted, Ghidra is
  broken, the spec is ambiguous, or the next step requires **writing/flashing** the live
  printer (still gated behind per-step approval). In any of these, the rule is absolute —
  write `scratch/blockers.md`, stop, do not guess. The deliverable does **not** ship; it
  parks.
- **A defer** is *can proceed, just not all the way to validation*: the bench step needs
  hardware time, but read-only SSH is authorized and the experiment is concrete. The work
  ships **with a divergence note** and the deferred step logged — exactly the
  `prtouch_v3` posture in §3's banner.

The evidence that `prtouch_v3` is **deferred, not blocked**: there is *no* `blockers.md` in
`scratch/` — the directory holds `self_review.md` but no blocker file — and the validation
banner names an authorized, concrete next experiment. The *absence* of `blockers.md` plus
the *presence* of a self-review and a named next step is the file-system signature of
"SHIP-WITH-DIVERGENCE-NOTE." Had the next step required flashing custom firmware with no
approval, the same project would have a `blockers.md` and the gate would route to
**STOP**.

The transferable rule: **"I can't finish the way I'd like" is a defer; "I can't proceed
without crossing a safety/permission/tooling line" is a block.** The gate forces you to
say which, in writing, because the failure mode it prevents — guessing past a real block
to look complete — is anti-fabrication §5, the rule whose violation "silently corrupts
later work."

---

## 8. Worked audit D — gating one ported module end-to-end (`load_cell_g28_precise.py`)

The §3–§5 audits gated the *deliverable's prose*. The real test of the gate is on a
**ported module**, because a port is where a divergence from the original can hide as a
"clean" implementation. Walk `load_cell_g28_precise.py` through the four gate checks
(Q1–Q4, defined in the §6 flowchart) and reach a verdict.

First, the relevant evidence — the module's own RE-divergence header, verbatim from
`mainline_klipper/klippy/extras/load_cell_g28_precise.py:36-54` (the docstring tail and
the class-level NOTE, with the class line for bearings):

```python
# RE source: prec_get_zeor_z @ FUN_000854f8 (4235 lines).

import logging
import statistics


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
```

And the actual convergence the port *implements*, verbatim from the same file,
`load_cell_g28_precise.py:126-137`:

```python
            self._last_samples = zs
            if not zs or len(zs) < self.samples:
                continue
            spread = max(zs) - min(zs)
            if spread <= self.g28_retry_okthr:
                median_z = statistics.median(zs)
                self._last_median = median_z
                self._last_retry = retry
                break
            logging.info(
                "load_cell_g28_precise: retry %d/%d — spread %.4f > %.4f, "
                "samples=%s",
                retry + 1, retry_max, spread, self.g28_retry_okthr, zs)
```

The original behavior the NOTE diverges from is itself a graded finding in the findings
file — verbatim, `scratch/transcriptions/workflow_findings_2026-05-28.md:133-139`:

```text
- **Outlier filter (CORRECTED):** `valid = [x for x in deltas if x < self.max_chps]`
  (raw delta `< max_chps`, where `max_chps` = config `prth_max_chps`, default 8;
  Py_LT L2321). The appended value is `x+1` (FUN_0002a030), NOT `round(x,1)`.
- `bst_zps = [pro_results[v] for v in valid]`.
- **Central value:** `median(bst_zps)` if `len>=3`; `mean(bst_zps)` if `0<len<3`;
  `mean(pro_results)` if `len==0`.
- **Convergence:** `abs(bst_z) <= self.g28_prec` (Py_LE), NOT a spread test.
```

Now run the four gate checks:

**Q1 — every numeric/symbolic claim has an evidence file? No invented addresses?** ✔.
The module pins its RE source to a real address and size: `prec_get_zeor_z @
FUN_000854f8 (4235 lines)`. The divergence claims trace to the findings §7, which cites
decomp lines (`Py_LT L2321`, `Py_LE`) and the helper `FUN_0002a030`. The constant `8`
traces to `prth_max_chps` config default, line-cited. No bare numbers, no invented
offsets. **Pass.**

**Q2 — every single-source claim marked HYPOTHESIS? No "probably"?** ✔, and notably the
*corrected* divergences are tagged `(CORRECTED)` / `(CONFIRMED)` in §7, not
"probably." The findings even mark the original behavior `(CORRECTED)` — meaning a
first-pass reading was wrong and an adversarial verifier fixed it (the same verifier that
"caught 6 major errors" from Chapter 1). Where the convergence is asserted —
`abs(bst_z) <= self.g28_prec (Py_LE), NOT a spread test` — it is decomp-cited, not
hedged. **Pass.**

**Q3 — Unknowns non-empty and honest?** ✔, and this is where the module *shines*. The
divergence is not buried — it is a class-level `NOTE` that the port's `spread<=okthr`
scheme **differs** from Creality's `abs(median_z) <= g28_prec` + `max_chps` filter, and
it says so *before the code that diverges*, with the precise two-way difference
enumerated and a pointer to §7. The module does not pretend to match the original; it
documents exactly where it doesn't. This is the port-discipline twin of the Unknowns
section — the divergence *is* an open item, surfaced honestly.

**Q4 — stop-conditions met (i.e., is this validated)?** ✘ — and here is the verdict-fork.
The NOTE itself says the divergences are "worth bench-validating **before adopting**,"
and is tagged "validated 2026-05-28 against FUN_000854f8" — meaning validated *against the
decomp*, **not** against the physical printer. The convergence semantics differ from the
original (spread-test vs `abs(median) <= g28_prec`), so this is not a faithful behavioral
clone; it is a defensible re-implementation with a *documented* behavioral divergence. The
bench step (run G28 Z on the live `k2plus`, compare which scheme converges) is **deferred,
not blocked** — read-only SSH is authorized, the experiment is concrete, and no
`blockers.md` is warranted.

**Verdict: SHIP-WITH-DIVERGENCE-NOTE.** The module passes Q1–Q3 cleanly and fails Q4 only
on bench-validation, which it routes to DEFER (not BLOCK) because the divergence is
documented in-code, the original behavior is decomp-cited, and the validating experiment
is authorized and named. It is *not* SHIP (it isn't a faithful clone and isn't
bench-validated), and it is *not* BLOCKED (nothing prevents progress). This is precisely
the whole subsystem's posture (§3) reproduced at the single-module scale — which is the
point: **a subsystem ships at the grade of its weakest honestly-gated module.**

---

## 9. Recreate-anywhere recipe

The checklist is target-agnostic. To gate *any* reverse-engineered-and-reimplemented
subsystem before you ship it:

1. **Write the gate to a file, not your head.** Create a `self_review.md` (or equivalent)
   that lists the checklist items and, for each, *the evidence that satisfies it or the
   gap that fails it.* A gate you don't write down is a gate you'll skip under deadline.
2. **Run the positive pass.** For each checklist item, confirm presence:
   - **Every section present or in Unknowns with a reason.** No silent omissions.
   - **Every numeric/symbolic claim traces to an evidence file**, and its written
     precision matches the evidence (full read → bare; partial read → `~X`/INFERRED;
     §5).
   - **Every single-source claim is tagged HYPOTHESIS**, with its missing class named
     (Chapter 1's rule, applied exhaustively).
   - **Unknowns is non-empty and graded honestly** — grades match evidence, nothing
     rounded up; re-examination without new evidence keeps the grade unchanged (§4).
   - **Stop-conditions met**, or the gap is logged as a deferred experiment.
3. **Run the negative pass.** Hunt the five fabrication failure modes: invented
   addresses, paraphrased decomp posing as output, "probably," mirrored-upstream-as-
   derived, guessing-past-a-block. *Any* hit is a hard fail.
4. **Decide block vs defer.** If a stop-condition fails: is it a *block* (can't proceed
   safely/at all → write `blockers.md`, STOP) or a *defer* (can proceed, just not to
   validation → ship-with-NOTE, log the experiment)? The distinction is the difference
   between honesty and guessing-to-look-complete.
5. **Emit one of three verdicts:** **SHIP** (fully mapped + validated, Unknowns genuinely
   empty), **SHIP-WITH-DIVERGENCE-NOTE** (clean on claims, divergences documented,
   validation deferred), or **BLOCKED** (`blockers.md` written, stopped).

**What changes off-target.** The *checklist* is invariant; the *artifacts* it points at
change. A different toolchain changes what "evidence file" means (a `.gopclntab` dump, a
packet capture, a sandbox trace instead of a Ghidra `.c`). A target with live access
moves items from DEFER toward SHIP (you can run the bench experiment). A target you may
*not* touch (production system, legal boundary, no hardware) moves the same items toward
BLOCKED. The verdict is a function of *which evidence classes you can reach* — which is
the Chapter 1 lattice, asked one last time over the whole artifact.

---

## 10. Pitfalls

- **The self-emptying Unknowns section.** Under deadline, every "PARTIALLY RESOLVED"
  feels like it wants to become "RESOLVED." *Symptom:* an Unknowns section that shrank
  to "(none)" without a new evidence class arriving for each promoted item. *Fix:* a
  grade moves only on *new independent evidence*, never on familiarity — see `CUT_CONT`
  held at PARTIALLY RESOLVED across a second review pass because "no v1/v2 precedent to
  triangulate against" was still true (§4). *(Coda, 2026-05-29: `CUT_CONT` was later
  RESOLVED — and the rule held exactly: the promotion rode in on **new independent
  evidence**, the value's consumption sites (`range(run_cont)`, the `run_cnt=%d` report),
  a lane distinct from the `gcmd.get_int` definition site the earlier passes had read. The
  discipline didn't bend; the lane count had simply been undercounted — see the §4 UPDATE.)*
- **Confusing code-complete with validated.** A finished port *looks* done. *Symptom:* a
  banner or commit message that says "complete" when no hardware ever ran it. *Fix:*
  partition status into RE-complete / port-code-complete / bench-validated and state all
  three (§3); ship-with-NOTE, not SHIP, until the bench step closes.
- **Bare constants that look authoritative.** `0.1`, `8`, `0.03` printed without a
  citation read as facts. *Symptom:* a number in the deliverable with no evidence file
  and no INFERRED tag. *Fix:* §5's walk — every constant traces to a file whose precision
  matches how the number is written, or it fails the gate.
- **Calling a defer a block (or a block a defer).** *Symptom A:* a `blockers.md` written
  for work that read-only access could actually advance (over-blocking, stalls the
  project). *Symptom B:* a deliverable that ships guesses because the author treated a
  real safety/permission boundary as a mere "TODO" (under-blocking — the dangerous one;
  anti-fab §5). *Fix:* the §7 test — block only when you *cannot proceed without crossing
  a safety/permission/tooling line*; otherwise defer and document.
- **Reviewing your own work in the same frame that produced it.** The gate is only as
  independent as the eye running it. *Symptom:* a self-review that finds zero issues —
  the same tell as Chapter 1's "verifier that catches no errors isn't independent." *Fix:*
  audit against the *written* checklist mechanically (does this address exist? does this
  constant cite a file?), not against your memory of having "done it right."
- **Mirroring mainline and calling the module faithful.** Re-implementing the *upstream
  Klipper* behavior and presenting it as a clone of *Creality's* behavior. *Symptom:* a
  port with no divergence NOTE for a routine that demonstrably differs from the decomp.
  *Fix:* anti-fab §4 — if the port follows mainline rather than the binary, say so and
  log the divergence, exactly as `load_cell_g28_precise.py` does for its spread-test
  scheme (§8).

---

## 11. Exercise

Use only files in this repo; cite line numbers as you go.

1. **Gate a second module to a verdict.** Run `load_cell_outlier_check.py`'s port through
   the four gate checks (Q1–Q4, §6), using its in-code divergence NOTE and the findings entry
   it points at (the outlier criterion is the `outlier criterion` row of the divergence
   table, `scratch/transcriptions/workflow_findings_2026-05-28.md:171`: Creality's
   `global mean±(err_vari·std)` + dead-band FLOOR vs the port's 3×3 fixed threshold). For
   each check (Q1–Q4) write one line: the evidence that satisfies it, or the gap. Then
   emit a verdict — SHIP / SHIP-WITH-DIVERGENCE-NOTE / BLOCKED — and justify it the way §8
   justifies `g28_precise`.

2. **Contrast a FIXED row with a divergent one.** In the divergence table
   (`workflow_findings_2026-05-28.md:164-174`), `fall_comp_axis` is tagged **FIXED
   2026-05-28** while `apax search` is **divergent — documented … bench-validate**. Both
   are non-SHIP today. Write two sentences: which gate check (Q1–Q4) does *each* currently
   fail, and why does the FIXED one have a clearer path to SHIP than the bisection-vs-sweep
   one? (Hint: a FIXED row matches the decomp shape and waits only on bench reproduction;
   a *divergent* row is a deliberate behavioral substitution that bench data could either
   bless or force a rewrite of.)

3. **Find the missing `blockers.md` — and decide if it should exist.** Confirm there is no
   `scratch/blockers.md` (only `scratch/self_review.md`). Then argue, in three sentences,
   whether `prtouch_v3` is correctly *deferred* rather than *blocked*, citing the specific
   `CLAUDE.md:161-172` bullets that *would* trigger a block (none currently fire) and the
   banner clause (`deliverables/prtouch_v3.md:12`) that establishes the authorized path
   forward.

4. **Re-grade an Unknowns entry as if new evidence arrived.** Take the `CUT_CONT`
   HYPOTHESIS (§4). Design the runtime A/B from Chapter 1's exercise (run `AUTO_APAX
   CUT_CONT=0` vs `CUT_CONT=3` on the live `k2plus`, count per-iteration `(cut_cont, pas,
   i)` records in `klippy.log`). State exactly what observation would let the gate promote
   the §10 entry from PARTIALLY RESOLVED to RESOLVED — and what observation would instead
   send it toward UNDETERMINED, the way `high_low_temp_leveling` went (refute→infer→
   undetermined, `workflow_findings_2026-05-28.md:455-462`). Which verdict change does
   *each* outcome trigger in the gate?
   > **Note (2026-05-29):** both anchors of this exercise have since *resolved*, and the
   > resolutions are the lesson, not a footnote. `CUT_CONT` graduated to RESOLVED (a scalar
   > pass count) on new independent evidence — its **consumption sites**, a second lane in the
   > same binary — see the §4 UPDATE. And `high_low_temp_leveling` did **not** stay
   > UNDETERMINED: a later exhaustive line-by-line read of both branch arms recovered its true
   > role (a probe-traversal-**order** toggle, gated on `target_temp < 80`), a role that
   > matched *neither* rejected story — so the honest refusal to guess was what kept the slot
   > open for the real answer. A terminal verdict is provisional *with respect to method*: it
   > states what the channels you exhausted cannot show, not that the truth is unknowable.
   > Cross-link to the canonical writeup — **PhD Ch.12 §7a** ("when an honest endpoint
   > reopens", full mechanism) and deliverable `prtouch_v3.md` §10 item 7 — rather than
   > re-deriving it here. The exercise still stands as a design drill; just know its endpoints
   > both moved, each on a *new* lane of evidence.

> **Checkpoint:** you can now run the full self-review gate over a complete subsystem —
> walking the anti-fabrication rules and the §8 checklist across the banner, the Unknowns
> section, every constant, and each ported module — and emit a defensible SHIP /
> SHIP-WITH-DIVERGENCE-NOTE / BLOCKED verdict, with the `blockers.md` stop-condition
> reserved for true blocks. This closes the Masters arc: Chapter 1 graded one claim;
> the multi-agent and port chapters scaled grading and re-implementation; this chapter
> gates the whole. The next volume (PhD) takes the things this gate marked *deferred* —
> the bench experiments — and designs them to isolate one variable at a time.
