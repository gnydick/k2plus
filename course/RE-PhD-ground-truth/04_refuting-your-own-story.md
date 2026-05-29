# RE PhD · Chapter 4 — Refuting Your Own Story: The Binary Says No

> **Objective.** After this chapter you can audit a *finished-looking* reconstruction —
> one that is internally coherent, has a module, even shipped — against the binary with a
> **cheap, targeted query**, and *refute* it the right way: not with doubt ("I'm not
> sure"), but with a **constructive proof of absence** — enumerate the observable
> fingerprints the story *requires*, then show the binary lacks **every one**. You'll
> watch the port's two-temperature `high_low_temp_leveling` model die in thirty seconds of
> grep, and you'll learn the honest fix that follows.

---

## 1. Concept — refutation is a proof, not a feeling

The most dangerous artifact in reverse engineering is a tidy story with exactly one
source: **your own head.** A reconstruction can be internally coherent, can be tested
against its own assumptions, can be packaged into a module and *shipped*, and still be
fiction. Coherence is not correspondence. The story hangs together; that says nothing
about whether it matches the binary.

Chapter 3 left you with a clean dependent-variable series, pulled out of a noisy log and
ready to feed a comparison — the raw input an experiment consumes. Before you spend a slow
bench run on it, this chapter adds the cheap filter that runs *first*. Chapter 1's authority
ladder taught the difference between a *structural* claim ("a branch exists") and a
*behavioral* one ("the branch fires and is observable"). This chapter is about a third
hazard that lives one level above both: the **narrative** —
a whole multi-step model of *what the subsystem does*, assembled from plausible
inferences, each individually reasonable, that nonetheless describes a machine the
firmware is not. Narratives are seductive precisely because they are *useful*: they let
you write a module, name its methods, structure its config. The very productivity is the
trap. A wrong address gets caught the moment the code won't link. A wrong *story* compiles,
runs, passes its own tests, and ships — because nothing in your toolchain knows it is
fiction. Only the binary knows, and the binary will not volunteer the correction. You have
to *ask*.

The skill is asking *constructively*. "I'm not sure the two-temperature model is right" is
worthless — it's a mood, not evidence, and it cannot be acted on. The PhD-grade move is to
**convert your own story into a checklist of required fingerprints and then prove their
absence**:

1. **Enumerate what the story REQUIRES.** If the feature does X, the binary *must* contain
   the observable traces of X. A two-temperature double-mesh *must* set a bed temperature
   (some `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode, or a `heater.set_temp` call)
   and *must* build the mesh twice (a second `build_mesh`/probe pass). These are not
   optional flourishes of the model — they are its *load-bearing* claims. Strip them and
   the story is no longer the story.
2. **Query for each fingerprint, cheaply and exhaustively.** One grep per fingerprint over
   the whole function. The cost is seconds; the binary is the supreme authority on "does
   this token exist in this code" (Ch. 1, Rung 1).
3. **Count the hits.** Zero hits, for *every* required fingerprint, is a **constructive
   proof of absence** — far stronger than "I couldn't find it." You searched for the
   specific things the model demands, named them in advance, and the binary returned
   nothing for each. The story is refuted: it is not *unsupported*, it is *contradicted*.

The asymmetry that makes this work: **proving presence is hard; proving a complete
fingerprint set is absent is easy and decisive.** You can't grep your way to "this
function does region-aware leveling" — that's a positive claim requiring you to read and
understand the code. But you *can* grep your way to "this function does **not** set a bed
temperature anywhere" with total confidence, because if it did, the token would be there.
Refutation by absence is one of the few cheap, *sound* moves in RE. Reach for it whenever
your story makes a hard presence-claim.

---

## 2. The story on trial — the port's two-temperature model

The defendant is a real module the project shipped and later had to recant. Early in the
mainline port, `high_low_temp_leveling.py` implemented a clean, plausible idea. The
findings doc records the model verbatim
(`scratch/transcriptions/workflow_findings_2026-05-28.md:324-326`):

```text
The mainline port `high_low_temp_leveling.py` was built on the model "run
BED_MESH_CALIBRATE at two bed temperatures (cold + hot), capture both matrices, fold
the per-cell delta into the active mesh." **The decomp does not support this.**
```

Sit with how *reasonable* this is. Bed plates warp with temperature; a mesh probed cold
mispredicts the hot geometry; "mesh cold, mesh hot, fold the delta" is exactly what a
thoughtful engineer *would* build, and exactly the kind of feature a flag named
`high_low_temp_leveling` *sounds* like. The name fits. The physics fits. The module fit
together and ran. The deep-transcription source note names the failure mode precisely
(`course/13_deep_transcription_limits.md:117-120`):

```text
The sharpest version of the Chapter 0 failure mode isn't a wrong address — it's a
wrong *story*. Our port had a module, `high_low_temp_leveling.py`, implementing a
clean, plausible idea: probe the bed mesh cold, probe it hot, fold the per-cell delta
in. Reasonable. Also **not what the firmware does.**
```

Now we put the story in the dock. What would have to be true *in the binary* if this model
were correct? Two non-negotiable fingerprints:

- **Fingerprint A — it sets a bed temperature.** You cannot "mesh at two bed temperatures"
  without commanding the bed to those temperatures and waiting. In Klipper that is
  `M190`/`M140`/`SET_HEATER_TEMPERATURE`/`TEMPERATURE_WAIT` gcode, or a direct
  `heater.set_temp` / `set_temperature` call. At least one *must* appear.
- **Fingerprint B — it builds the mesh twice.** "Capture both matrices" means two probe
  passes. There must be a *second* mesh-build invocation — two calls to the routine that
  generates the probe grid and produces a matrix.

These two fingerprints are the model's load-bearing walls. The trial is: does
`cmd_BED_MESH_CALIBRATE` — the *only* consumer of the flag — contain them? We don't reason
about it. We grep for them.

---

## 3. The single-consumer fact — where the whole story has to live

Before searching for the fingerprints, pin down *where* they would have to be. A model
this specific cannot hide in arbitrary corners of a 200-module firmware — it has to live
wherever the flag is consumed. So the first cheap query is: **how many places read this
flag, and what do they do with the value?**

The flag is referenced in exactly two places in the whole `.so`: a cdef
attribute-declaration helper (boilerplate, not logic) and **one** functional consumer.
The findings doc states it (`workflow_findings_2026-05-28.md:328-331`):

```text
Ground truth: `high_low_temp_leveling` is referenced in only two places — the cdef
attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), where it is read once as a boolean at
**decomp L13010 / py source L1857**.
```

This is not a claim to take on faith — it's directly checkable, and it is the *foundation*
of the whole refutation, so we check it. The annotated decomp of `cmd_BED_MESH_CALIBRATE`
is one file; grep it for the flag name:

```text
$ grep -n high_low_temp_leveling \
    evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
13010:                                                                                  ,DAT_0015cfbc/*=high_low_temp_leveling*/);
```

**One line.** In a 32,592-line function (`wc -l` on the same file), the flag is touched
exactly once. (The `DAT_0015cfbc → high_low_temp_leveling` annotation is the recovered name
from the RE-301 string-tab method — strtab row 775, verbatim:
`evidence/2026-05-27_prtouch_v3_so_strtab.tsv:775` →
`0x0015cfbc␉0x0014cfbc␉0x0012ecca␉23␉high_low_temp_leveling`.) Here is that lone read in
its surrounding context — note the wall of `local_xx = 0x0` is Cython refcount teardown,
shown so you can feel *where in the function you are* (deep inside the exception-cleanup
lattice, right after a `Py_DECREF` chain at L13004–13006).

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:13003-13050`

```c
LAB_000e15d4:
                                                      FUN_00026bb0/*=Py_DECREF*/(local_5c);
                                                      local_5c = (undefined4 *******)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(local_150);
                                                      pppppppuVar2 = (undefined4 *******)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)
                                                                                   (local_a0 + 0x10)
                                                                                  ,DAT_0015cfbc/*=high_low_temp_leveling*/);
                                                      if (pppppppuVar2 == (undefined4 *******)0x0) {
                                                        pcVar20 = "\a";
                                                        local_144 = 0x741;
                                                        local_150 = (undefined4 *******)0x0;
                                                        local_14c = (undefined4 *******)0x0;
                                                        /* … ~30 lines of refcount-cleanup
                                                           local_xx = 0x0 elided (L13016–13045) … */
                                                        local_dc = (undefined4 *******)0x0;
                                                      }
                                                      else {
                                                        iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                        pppppppuVar23 = (undefined4 *******)0x0;
                                                        if (iVar3 < 0) {
```

The same two landmarks Ch. 1 §3 established (L13010 `__Pyx_GetAttrStr`, L13048
`__Pyx_PyObject_IsTrue`) carry the single-consumer fact here — but the work this chapter
puts them to is different: Ch. 1 ranked the *behavioral* claim, this section uses the
*grep* to fix the model's blast radius.

1. **L13010 — the lone read.** `FUN_00026ad8/*=__Pyx_GetAttrStr*/( … , DAT_0015cfbc )`
   is `getattr(self, "high_low_temp_leveling")`. The grep above proved this is the *only*
   occurrence of the token in the function — there is no other place the model could be
   hiding. Whatever this feature does, it does it from this single fetch.
2. **L13048 — the truth test.** The very next operation in the `else` (the path taken when
   the fetch succeeded) is `iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();`. The value
   is *immediately* coerced to a boolean. So the flag is a **mode bit** — `if
   high_low_temp_leveling:` — not a temperature, not a list of setpoints, not a delta
   table. It carries one bit of information.

That single boolean read, immediately truth-tested, is the **only surviving fact** at the
end of this chapter. Hold onto it; the diagram in §6 puts it at the bottom as the lone
fingerprint that *is* present.

Now the trap is sprung. The two-temperature story needs Fingerprints A and B somewhere in
the feature's code. The feature's code is reachable from *one* line, L13010, inside *one*
function, `FUN_000ddc1c`. So the fingerprints — if they exist — are in this 32,592-line
file. We grep the whole file. If the model is right, the tokens are here. If they're not
here, the model is dead.

---

## 4. The refutation — zero of every required fingerprint

### 4.1 Fingerprint A: bed-temp-setting — *absent*

The story requires the code to *command a bed temperature*. Enumerate every token that a
two-temperature mesh would have to emit, and grep the whole function for the alternation in
one pass:

```text
$ grep -nE 'M190|M140|SET_HEATER|TEMPERATURE_WAIT|set_temp|set_temperature' \
    evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
$
```

(That was a real `grep -c` over the file: **0 total occurrences across the function.**) No
heat-and-wait gcode. No heater setter. In the *entire* 32,592-line calibrate function there
is not a single token by which it could set a bed temperature. The findings doc states the
same result, in the same terms the grep just confirmed
(`workflow_findings_2026-05-28.md:332-334`):

```text
- **NO bed-temp-setting** — zero `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode
  and zero `heater.set_temp`/`set_temperature` calls; and
- **NO second mesh pass**.
```

This is the difference between *doubt* and *refutation*. We did not fail to find evidence
*for* the model; we searched, by name, for the specific things the model *requires* and the
binary returned **nothing for each**. Fingerprint A is not weakly supported — it is
**positively, constructively absent**.

### 4.2 Fingerprint B: a second mesh pass — *absent*

"Capture both matrices" demands two mesh builds. Grep for the mesh-build call:

```text
$ grep -n build_mesh \
    evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
19657:                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppuVar2,DAT_0015e894/*=build_mesh*/);
```

**Exactly one** `build_mesh` invocation, at L19657. One mesh build, not two. Here it is in
context — note `local_144 = 0x767` two lines down, the embedded Python source line `0x767
= 1895`, which lets you place this call in the original `.py` even through the cleanup
noise:

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:19654-19663`

```c
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppuVar23);
                                                  pppppppuVar23 =
                                                       (undefined4 *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppuVar2,DAT_0015e894/*=build_mesh*/);
                                                  local_58 = pppppppuVar23;
                                                  if (pppppppuVar23 == (undefined4 *******)0x0) {
                                                    pcVar20 = "";
                                                    local_144 = 0x767;
                                                    local_14c = (undefined4 *******)0x0;
                                                    local_124 = (undefined4 *******)0x0;
```

A single calibration builds a single mesh. There is no second pass to fold a delta into,
because there is no second pass at all. Fingerprint B: **absent.**

Both load-bearing walls of the story are gone. A model that requires bed-temp-setting and a
second mesh pass has been put in front of a function that does neither — and we proved
*neither*, by name, with two greps. The findings doc draws the only available conclusion
(`workflow_findings_2026-05-28.md:340`):

```text
**Consequence:** the port's two-temperature double-mesh is a fabricated reconstruction.
```

### 4.3 The near-miss that seduced the story — `target_temp` is READ, never SET

Here is the subtle part, and the reason a careful author still got it wrong. The function
*does* touch the bed's target temperature — which is exactly the kind of partial evidence
that lets a wrong story feel confirmed. But it only ever **reads** it. The tell is a log
string the read is wired to:

Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:18990-18994`

```c
                                                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/);
                                                        pppppppuVar8[iVar3 + 3] = DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/;
                                                        pppppppuVar8[iVar3 + 4] = pppppppuVar6;
                                                        local_4c = (undefined4 *******)0x0;
                                                        local_58 = (undefined4 *******)
                                                                   FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppuVar23,
```

The literal is `[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s` — a *logging* format
string. The code fetches `target_temp` (via `getattr(..., DAT_0015dc84/*=target_temp*/)`
at L15019, L18880, L19173 — three reads, all `__Pyx_GetAttrStr`, never an assignment) so it
can **report** the current bed target and feed the **fall-comp gate**, the `chamber_temp_now
> start_print_temp` test from Chapter 1. The findings doc spells out the distinction
(`workflow_findings_2026-05-28.md:335-338`):

```text
It only *reads* `heater_bed.target_temp` (3×, tied to the log string
`[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s`) to feed the **fall_comp
gate**. So the real feature branches on the *current* bed target temperature
(high vs low) inside a single calibration — it never heats to two temps or re-meshes.
```

This is the most instructive moment in the chapter. The seduction was *real evidence*: the
function genuinely involves the bed's temperature. The error was confusing **read** with
**set**. A two-temperature mesh *sets* two temperatures and meshes at each; this code
*reads* one temperature and branches on whether it is high or low — inside a single pass.
"branches on the current bed temperature" and "drives the bed to two temperatures" are
adjacent in English and opposite in the binary. The grep for the *setter* tokens (§4.1)
is what cleanly separates them: a reader produces no `set_temp`, no `M190`. The honest
reading is "high vs low *current* temp selects a mode," which is why the flag is named
`high_low_temp_leveling` — and which is *not* the port's two-pass story.

---

## 5. The honest fix — relabel, don't silently delete

You have refuted your own shipped module. What now? The wrong instinct is to quietly delete
it (erasing the record of the mistake — and of the cheap method that caught it) or to leave
it running (shipping fiction). The discipline is to **relabel it honestly and drop its
claims to their true authority level.** The deep-transcription source note states the fix
(`course/13_deep_transcription_limits.md:131-135`):

```text
The fix wasn't to delete the module — it was to **label it honestly** (a prominent
`MODEL UNVERIFIED` header pointing at the decomp evidence) and drop it to
HYPOTHESIS-grade. A grep for temperature-setting gcode — thirty seconds — was enough to
refute a model that *looked* finished. Always ask the binary whether your tidy story is
true.
```

This is what the shipped module's header now reads — the refutation *codified into the
code*, so the next reader cannot re-adopt the dead story. Note that the header does not just
assert what the flag *is*; it has a dedicated **`WHAT IT IS NOT`** section that records the
refuted model *and the positive evidence that killed it* — exactly Fingerprints A and B:

Source: `mainline_klipper/klippy/extras/high_low_temp_leveling.py:21-26`

```python
# WHAT IT IS NOT:
#   NOT a two-temperature double-mesh. An earlier port here implemented that
#   ("mesh cold + mesh hot + fold the delta") — the decomp REFUTED it: the
#   calibrate does no bed-temp-setting (no M190/M140/SET_HEATER/heater.set_temp)
#   and no second mesh pass; it only *reads* heater_bed.target_temp for the
#   fall_comp gate. (findings doc §5c.)
```

Three properties make this an *honest* fix, not a cover-up:

- **It preserves the refuted story.** A future reader sees the dead model named explicitly,
  so they won't independently re-derive it and re-ship it. The mistake becomes a guardrail.
- **It carries the positive-absence evidence inline.** "no bed-temp-setting (no
  M190/M140/SET_HEATER/heater.set_temp) and no second mesh pass" is the §4 grep result,
  embedded where the code lives. The refutation travels with the artifact.
- **It states the residual at the right grade.** The module's `ROLE UNDETERMINED` line
  (L14, read it alongside) does not over-claim a replacement story; it records that the
  branch is real but its observable effect is null — the Chapter 1 endpoint. Refuting the
  *wrong* story does not entitle you to assert a *right* one; it entitles you to mark the
  slot HYPOTHESIS/UNDETERMINED until a higher rung settles it.

The module is kept as a no-op shim (so a stray `[high_low_temp_leveling]` config section
doesn't break startup) that **does not run the refuted routine** — the lie is removed from
behavior, the lesson is retained in documentation. That is the shape of every honest fix
after a self-refutation: kill the behavior, keep the record, downgrade the claim.

> **UPDATE (2026-05-29): the residual was provisional — and it later RESOLVED.** This
> chapter ends correctly: refuting the two-temperature model bought a *downgrade*, not a
> replacement, and the slot stayed `UNDETERMINED`. Read that endpoint the right way. The
> refutation proved what the *grep channel* cannot show — it did **not** prove the role was
> unknowable. Marking it `UNDETERMINED` instead of guessing is precisely what kept the slot
> honest: the flag's true role matched **neither** rejected story (not the two-temp mesh
> here, nor the regional enable-gate that was inferred and refuted later), so any confident
> answer would have been a *third* fabrication. The honest label is **provisional with
> respect to method** — it states what the channels you exhausted cannot reach, and it
> reopens the moment you bring a channel you skipped. That is what happened: a deeper,
> line-by-line static read of *both arms* of the `cmd_BED_MESH_CALIBRATE` branch
> (`FUN_000ddc1c`) — not the mesh log — settled it. `high_low_temp_leveling` is a
> **probe-traversal-ORDER toggle**: the false arm (`LAB_000e29a8`) is a Y-major serpentine;
> the true arm reads `heater_bed.target_temp` and only when `target_temp < 80` runs the
> X-major (axes-transposed) serpentine, else it runs the *identical* false-arm code
> (L15141). It does **not** gate leveling and does **not** change which points are probed —
> a serpentine and its transpose visit the same (x,y) set, which is exactly why §4.3's
> near-miss and every bench observable saw nothing. The branch was real (this chapter's one
> surviving fact); its observable effect was null in *this channel*; the residual was true
> *and* later closed. Full mechanism, the verified excerpt, and the "honest endpoint
> reopens" lesson live in **PhD Ch. 12 §7a** (cross-linked, not duplicated here); see also
> deliverable `prtouch_v3.md` §10 item 7.

> **Where this sits in the volume's discipline.** Chapter 1 ranked a *single claim* across
> the authority ladder and ended at `UNDETERMINED` when the supreme rungs disagreed; Chapters
> 2–3 then built the controlled experiment and the clean dependent-variable read it consumes.
> This chapter refuted a whole *narrative* with the cheapest rung alone (one grep over the
> binary). Note the order the volume *presents* (experiment design first, in Ch. 2) is not the
> order you *work* in: **refute the story with §4's free query *before* you spend a run on the
> expensive ladder.** It is wasteful to design a bench A/B (Ch. 2) for a two-temperature model
> that thirty seconds of grep proves the firmware cannot possibly run. Refutation-by-absence is
> the *first* filter; the experiment and the authority ladder are what you spend on whatever
> survives it.

---

## 6. The refutation matrix, drawn

```{mermaid}
flowchart TB
    STORY["THE STORY (one source: my own head)<br/>high_low_temp_leveling.py:<br/>'mesh cold + mesh hot + fold the per-cell delta'<br/>internally coherent · tested · SHIPPED"]

    STORY --> REQ["Enumerate REQUIRED fingerprints<br/>(what the binary MUST contain if the story is true)"]

    subgraph MATRIX["REFUTATION MATRIX — required fingerprint vs decomp evidence"]
        direction TB
        F1["REQUIRES: set a bed temperature<br/>(M190/M140/SET_HEATER/TEMPERATURE_WAIT/heater.set_temp)"] --> E1["grep over FUN_000ddc1c (32,588 lines):<br/>0 matches  ❌ ABSENT"]
        F2["REQUIRES: a second mesh pass<br/>(two build_mesh / probe passes)"] --> E2["grep build_mesh:<br/>1 hit @ L19657  ❌ NO SECOND PASS"]
        F3["REQUIRES: per-cell delta of two matrices"] --> E3["no two matrices exist to subtract<br/>❌ ABSENT (depends on F2)"]
        F4["NEAR-MISS: it does touch target_temp"] --> E4["target_temp is READ only (L15019/18880/19173)<br/>for the fall-comp LOG/gate — never SET<br/>⚠ seduced the story, refutes it"]
    end

    REQ --> MATRIX
    MATRIX ==>|every required fingerprint ABSENT| VERDICT["VERDICT: two-temperature model REFUTED<br/>'fabricated reconstruction'"]

    VERDICT --> SURVIVE["THE ONE SURVIVING FACT<br/>L13010: getattr(self, high_low_temp_leveling)<br/>L13048: __Pyx_PyObject_IsTrue<br/>⇒ read exactly once, as a boolean mode bit"]

    SURVIVE --> FIX["HONEST FIX: relabel MODEL UNVERIFIED /<br/>drop to HYPOTHESIS · ROLE UNDETERMINED ·<br/>keep the record, kill the behavior"]
```

Read the matrix top-down: the story declares its required fingerprints; each is met by a
column of *positive absence* (a grep that returned zero, or one where two were required);
the verdict is refutation; and at the bottom sits the single fact that *did* survive — one
boolean read at L13010. The story claimed a four-step machine; the binary supports a
one-bit branch. The gap between them is the fiction.

---

## 7. Recreate-anywhere recipe — audit a finished reconstruction in one pass

The flag is specific to this firmware; the audit is universal. Run it on *any* model you
or a teammate already believes — especially one that already shipped.

1. **Write the story as a mechanism, in steps.** Not "it does temperature leveling" —
   that's unfalsifiable mush. Force it into concrete operations: *"it (a) sets the bed to
   T1, (b) meshes, (c) sets the bed to T2, (d) meshes again, (e) subtracts."* Vague stories
   can't be refuted; that's why they survive.
2. **Derive the REQUIRED fingerprints.** For each step, name the *observable token* the
   binary would have to contain: a syscall, an opcode, an imported symbol, a string literal,
   a method name, a gcode mnemonic. "Sets a temperature" → the setter API tokens. "Meshes
   twice" → two calls to the build routine. Be exhaustive about *alternatives* (here:
   gcode `M190` **or** a direct `heater.set_temp`) so a present-but-renamed trace can't slip
   the net.
3. **Locate the story's blast radius.** Find where the feature *must* live — the consumers
   of its flag/entry symbol. (Here: one grep for the flag name → one consumer,
   `FUN_000ddc1c`.) If it has one consumer, you only have one function to search. The
   single-consumer fact is itself a cheap, powerful constraint.
4. **Grep each fingerprint over the blast radius. Count.** One alternation-grep per
   fingerprint. **Zero** hits, across *every* required fingerprint, is a constructive proof
   of absence. One-where-two-are-required (the lone `build_mesh`) is equally decisive.
5. **Watch for the near-miss.** Note any token that is *adjacent* to a required one but
   semantically opposite — a **read** where the story needs a **write**, a *report* where it
   needs an *action*, a getter where it needs a setter. The near-miss is what seduced the
   author; naming it explicitly is what inoculates the next reader.
6. **If absent: relabel, don't delete.** Add a `WHAT IT IS NOT` record with the
   positive-absence evidence inline; drop the claim to HYPOTHESIS/UNDETERMINED; neutralize
   the behavior (no-op shim) but keep the artifact as a guardrail.
7. **Only now climb the ladder** (Ch. 1) on whatever the refutation left standing.

**What changes off-target.** The *move* is invariant; the *fingerprints* are domain-specific.
- *Malware "it beacons to C2 over HTTPS":* required fingerprints = a socket/`connect`, a TLS
  library import, a URL/IP string or a domain-generation routine. Grep imports +
  strings; zero network imports refutes it.
- *Game "this is the anti-cheat hook":* required = a debugger-detection syscall
  (`ptrace`/`NtQueryInformationProcess`), a thread-creation call, a checksum loop. Absent →
  it's something else.
- *Kernel driver "this path sleeps":* required = a `schedule()`/`msleep`/`wait_event` call
  in the path. A path with none cannot sleep — refuted, regardless of how "blocking" it
  looks.
- *Stripped Go/C++:* the fingerprints become *symbol/RTTI* tokens or *runtime-table* entries
  (the RE-301 tables) rather than gcode strings — but "enumerate required, grep, count zero"
  is unchanged.
The constant: **a presence-claim is refuted by proving the complete absence of its required
traces**, and that proof is cheap exactly when the claim is specific.

---

## 8. Pitfalls

- **Refuting with doubt instead of evidence.** "I'm not confident in the two-temp model" is
  a feeling and is unactionable. Symptom: a deliverable hedges ("possibly", "unclear") with
  no query behind it. Fix: convert the doubt into a required-fingerprint list and grep it.
  The output is "0 matches", not "I'm unsure."
- **Vague stories that can't be falsified.** "It does temperature-aware leveling" has no
  required token, so no grep can touch it — and it survives forever. Symptom: you can't
  write step (a). Fix: refuse to audit a model until it's stated as concrete operations
  with named fingerprints (recipe step 1).
- **Confusing READ with SET — the near-miss trap.** The function *does* involve
  `target_temp`; the careless conclusion is "so it sets temperatures." It only reads it
  (L15019/18880/19173, all `__Pyx_GetAttrStr`) for a log string and the fall-comp gate.
  Symptom: citing a getter as proof of an action. Fix: grep specifically for the *setter*
  tokens; a feature that sets a temperature emits `set_temp`/`M190`, and this one emits
  neither.
- **Searching the wrong scope.** Greatness of the single-consumer fact: if you grep the
  whole `.so` for `M190` you may find it in *some other* module and wrongly "confirm"
  the story. Symptom: a fingerprint hit that's outside the feature's blast radius. Fix:
  scope the grep to the function(s) the flag actually reaches (here: only `FUN_000ddc1c`).
- **Deleting the refuted module.** Erasing it loses the record *and* the cheap method that
  caught it, so the next author re-derives the same wrong story. Fix: keep it as a
  documented no-op shim with the `WHAT IT IS NOT` section (§5).
- **Over-claiming the replacement.** Refuting the two-temp story does **not** prove what the
  flag *does* do. The chapter ends with one surviving fact (a boolean read) and an
  `UNDETERMINED` role — not a confident new narrative. Symptom: "it's not X, therefore it's
  Y." Fix: the right of refutation buys you a downgrade to HYPOTHESIS, not a new assertion;
  earn the replacement on the ladder (Ch. 1), separately.
- **Address-space slip when you cite the lone read.** The decomp shows `DAT_0015cfbc`
  (Ghidra-rebased); the strtab row's ELF column is `0x0014cfbc` (+0x10000 apart). Cite the
  space you mean or your "single consumer at L13010" points at the wrong global.

---

## 9. Exercise

You have the annotated decomp
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`), the
strtab TSV, the findings doc, and the shim header.

1. **Reproduce the refutation from scratch.** Grep the function for
   `M190|M140|SET_HEATER|TEMPERATURE_WAIT|set_temp|set_temperature` and confirm **0**
   matches; grep for `build_mesh` and confirm exactly **1** (L19657). Write the two-sentence
   verdict: name the two required fingerprints and state that each is absent/singular.
   Cite line numbers.
2. **Pin the single-consumer fact.** Grep the function for `high_low_temp_leveling`; confirm
   one hit (L13010). Open L13010 and L13048 and confirm the read is `__Pyx_GetAttrStr(...,
   DAT_0015cfbc)` immediately followed (in the `else`) by `__Pyx_PyObject_IsTrue`. Confirm
   `DAT_0015cfbc → high_low_temp_leveling` in
   `evidence/2026-05-27_prtouch_v3_so_strtab.tsv:775` and note **both** address columns.
   Argue in one sentence why "read once as a boolean" is incompatible with the
   two-temperature model.
3. **Catch the near-miss.** Grep the function for `target_temp`. List the line numbers; for
   each, classify it READ or SET by checking whether it's a `__Pyx_GetAttrStr` (getter) or
   an assignment/setter call. Then explain, in two sentences, how the presence of
   `target_temp` *plus* the absence of any setter is exactly the pattern that seduced the
   original author — and what grep cleanly separates the two.
4. **Audit a fresh story.** Pick the `cmd_NOZZLE_CLEAR` "it boosts acceleration during
   brushing" claim (findings doc §5a mentions `SET_VELOCITY_LIMIT ACCEL=5000`). Write its
   required fingerprint, grep the relevant function for it, and classify the result
   CONFIRMED (token present, in scope) or REFUTED (absent). Then state which rung of the
   Chapter 1 ladder you used and whether it could settle the claim alone.

> **Checkpoint:** you can take a finished-looking reconstruction — your own, even one that
> shipped — write down the fingerprints it *requires*, grep the binary for each, and refute
> it with a constructive proof of absence (zero of every required trace), distinguishing the
> seductive near-miss (read vs set) from the real thing. And when you refute, you relabel
> honestly to HYPOTHESIS/UNDETERMINED rather than deleting or over-claiming. Next: filling the
> vacuum a refutation leaves — bounding the surviving truth from config placement and embedded
> source-line numbers, then naming the one experiment that closes the residual.
