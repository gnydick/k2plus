# RE 301 · Chapter 10 — Verifying a Recovered Map: Self-Consistency, Reproduction, and the Limits of Static Recovery

> **Objective.** After this chapter you can treat every recovered name, table, and
> transcribed algorithm as a **hypothesis** and discharge it with at least two
> *independent* checks: (1) a **self-consistency invariant** the data must satisfy on
> every row (e.g. `strlen(bytes@s) == n`), (2) an **independent re-implementation** that
> reproduces the output **byte-for-byte**, and (3) **triangulation** against a second
> source class (CPython source, the MCU data dictionary, a runtime trace, or mainline).
> And — the harder skill — you can recognize when *no available source can close a claim*
> and assign it one of the two honest **non-closure verdicts** — **DEFERRED** or
> **UNDETERMINED** — rather than guess to fill the gap. (These two are *terminal verdicts*,
> not confidence grades: the book's six grades are CONFIRMED / INFERRED / HYPOTHESIS /
> CORRECTED / RESOLVED / DEFERRED; **UNDETERMINED** is the PhD volume's terminal state for a
> claim whose *structure* is CONFIRMED but whose *behavior* no reachable experiment could
> observe — see `RE-PhD-ground-truth/01_authority-ladder.md`.)

---

## 1. Concept

By Chapter 3 you can turn a wall of `DAT_xxxxxxxx` into 1,335 named identifiers, and by
Chapter 5 you can turn the `FUN_` helpers into `Py_DECREF`, `__Pyx_GetAttrStr`, and the
rest. Both chapters *ended* with a verification section that you may have read as a
formality. It is not a formality. It is the load-bearing part.

A recovered table or a transcribed algorithm is **a claim, not a fact**. The extractor
emitted `0x0015df9c → cmd_NOZZLE_CLEAR`; the transcriber wrote down "the apax search is a
bisection." Each of those is a *proposition about the binary* that could be wrong — a
mis-aligned relocation, a length convention you didn't handle, an offset read one field
too far, a `min` that was really a `max`. And here is the corrosive property of a wrong
recovered name: **it does not announce itself.** It silently propagates. Every downstream
annotation that reads `DAT_0015df9c` inherits the error; every port written against "it's
a bisection" implements the wrong algorithm. The cost of a single un-verified claim is not
one bad line — it is every conclusion that rests on it.

So the transferable skill of this chapter is the **verification toolkit for recovered
metadata**, four tools in increasing order of strength and decreasing order of
availability:

1. **Self-consistency invariants.** A property the recovered data must satisfy *on every
   emitted row*, derived from the format itself, not from any external source. For the
   string-tab it is `strlen(bytes@s) == n`. Garbage doesn't satisfy a tight invariant, so
   surviving the invariant is itself evidence — and it is *free*, computed from the same
   bytes you already read.
2. **Independent re-implementation.** Write the extractor a *second* time, in a second
   language, from the spec — and demand the two outputs match **to the byte**. Two
   independent programs that agree on 1,335 rows did not both make the same arithmetic
   error. This is the strongest *static* check you can run.
3. **Triangulation against a second source class.** Cross-check the recovery against
   something that *fails differently*: the CPython 3.9.12 source for a helper body, the
   nozzle-MCU data dictionary for a wire field, a runtime trace from the live printer, or
   mainline Klipper for what is standard. (This is the golden rule from RE 101 and the
   Masters triangulation chapter, applied to recovered *metadata*.)
4. **The maturity to say "no source closes this."** Sometimes none of the above can
   settle a claim — because the information needed was never written down (an in-place
   mutation of unlogged state) or the branch never fires under any condition you can
   reach. The disciplined answer is one of two **terminal non-closure verdicts**:
   **DEFERRED** (we know what would close it; it's not worth doing — DEFERRED is also one
   of the six confidence grades) or **UNDETERMINED** (we tried every reachable experiment
   and the world stayed silent; the PhD volume's terminal state for *structure confirmed,
   behavior unobservable*). Guessing to fill that gap is the cardinal sin; naming the gap
   is the craft.

The principle: **confidence is earned by surviving independent checks, not by how clean
the recovery looked.** The cleaner a recovery looks, the more it tempts you to skip the
checks — which is exactly when a convention error slips through.

---

## 2. Why first passes fail — the evidence that motivates all of this

Before the toolkit, internalize *why* you need it: **first passes are wrong at a rate that
would shock you if it weren't measured.** Two numbers from this very project make the case,
and they are not estimates — they are counted.

**The thunk identification: 5 of 13 wrong.** Chapter 5's hand-identification of Cython
helpers — exactly the kind of "read the body, match the shape" work that *feels* reliable —
was audited and failed on more than a third of its rows. Verbatim from
`course/08_thunks_and_helpers.md:51-57`:

```text
## We got 5 of 13 wrong on the first pass — and caught them

The first hand-identification of 13 thunks had **5 errors**. They were caught by
going back and decompiling the helper bodies and comparing to CPython source — the
fingerprints above didn't match for those five. This is exactly the failure mode
Chapter 0 warns about: a plausible label, believed too early. The fix was mechanical
verification, not cleverness.
```

(The source note's "Chapter 0" is its own draft numbering; in this curriculum the
believe-a-label-too-early hazard is the **evidence rule** of RE 101 Chapter 1,
`01_why-re-and-the-evidence-rule.md` — that is the real target.)

Read the last sentence twice: *the fix was mechanical verification, not cleverness.* The
five were not caught by a smarter analyst staring harder. They were caught by reaching for
an **independent source** (the CPython 3.9.12 body) and finding the fingerprint didn't
match. Cleverness produced the five errors; verification removed them.

**The algorithm extraction: 6 major errors caught by an adversarial second pass.** When
the same discipline was scaled up to a multi-agent extraction of the giant functions, the
*verifier* — a second agent reading independently — caught six substantive errors in the
first-pass extractions. The provenance header states it plainly
(`scratch/transcriptions/workflow_findings_2026-05-28.md:1-11`):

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

Those errors weren't typos. They were *semantic inversions* that would have shipped into a
port: `get_bst_time` was first read as **argmax** when it is **argmin**; the rotation had
`sin`/`cos` **swapped**; the outlier-check dead-band was read as a **cap** when it is a
**floor**; `bed_mesh_fall_comp_axis` was read as a **3×3 quantised grid** when it is a
**per-column fit** (`workflow_findings_2026-05-28.md:62-80, 91-93, 144-154`). Each is the
kind of error that *looks right* in isolation and is only exposed by a second independent
reading.

The lesson is not "be more careful." You were careful. The lesson is **structural**: build
the check into the process so the error has nowhere to hide. The header even encodes the
result of that discipline as a *grading vocabulary* — `CONFIRMED = both agents agree +
line-cited; INFERRED = structure confirmed, exact constant/semantic not byte-verified` —
which the Masters volume operationalizes in full. For this chapter, the takeaway is that
the grade is a *function of the verification performed*, not of how sure the author felt.

> **One source read twice ≠ two sources.** A second agent reading the *same* decompiled
> `.c` is still one evidence class if it can be wrong the same way. What makes the "6
> errors" and "5 of 13" counts meaningful is that the check fired *against something that
> fails differently* — the CPython source, the embedded strings, a re-derivation from a
> different field. An audit that never finds an error isn't rigorous; it isn't
> *independent*.

---

## 3. Tool 1 — the self-consistency invariant (`strlen == n`)

The cheapest verification is the one that needs no second source at all: a property the
*format itself* forces every valid row to satisfy. For Chapter 3's string-tab recovery
that property is the triad test from §3 of that chapter, and its sharp edge is the
length field.

Recall the record layout. Each `__Pyx_StringTabEntry` carries a pointer `s` to the C
string bytes and a static length `n`. Those two fields are not independent: `n` is, by
construction, the length of the string `s` points at. So **for every genuine entry,
`strlen(bytes@s)` must equal `n`** (modulo the Cython length convention). A relocation pair
that *happens* to point one slot at `.rodata` and another at `.bss` but isn't really a
string-tab entry will, with overwhelming probability, have a "length" field that is just
some unrelated 32-bit word — and that word will *not* equal the strlen of whatever bytes
the other pointer lands on. The invariant is a **per-row falsifiable test**: each emitted
row had to pass it, and garbage pairs don't.

Here is the test exactly as the production extractor applies it
(`scripts/extract_strtab_relocs.py:159-172`, verbatim — the lead-in shows the two
pointer-section checks that precede it, so you see where in the scan loop the length gate
sits):

```python
    if not (rodata_lo <= add_b < rodata_hi):
        continue
    len_off = v2f(this_v + 8)
    if len_off is None:
        continue
    declared_len = u32(len_off)
    s = read_str(add_b)
    if not s:
        continue
    # Accept Cython 0.29.x (n = strlen) or 3.x (n = strlen + 1 = sizeof).
    if declared_len != len(s) and declared_len != len(s) + 1:
        continue
    ghidra_addr = (add_a + 0x10000) & 0xFFFFFFFF
    lines.append("0x%08x\t0x%08x\t0x%08x\t%d\t%s" % (
        ghidra_addr, add_a, add_b, declared_len, esc(s)))
    emitted += 1
```

The line `if declared_len != len(s) and declared_len != len(s) + 1: continue` **is** the
self-consistency invariant. A candidate that survives the two section checks but whose
declared length doesn't match the bytes is rejected — it was a coincidental relocation
pair, not a string-tab entry. The author of Chapter 3 states the verification value of this
explicitly (`course/RE-301-compiled-protections/03_name-recovery.md:357-359`, verbatim):

```text
- **Self-consistency**: every emitted row required `strlen(bytes@s) == n`. Garbage pairs
  don't satisfy that, so the 1,335 survivors are structurally sound.
```

That is the whole tool: *a property the format guarantees, checked on every row, with no
external source consulted.* It costs nothing — you already read `s` and `n` to emit the
row — and it converts "I found some relocation pairs" into "I found 1,335 things that are
**structurally** string-tab entries." It cannot prove a recovery *complete* or that a
particular string *means* what you think (that's Tools 2–3), but it powerfully prunes false
positives, and it does so without a second artifact.

> **Design invariants to be tight.** The strength of a self-consistency check is how hard
> it is for garbage to pass. A weak invariant ("the pointer is non-NULL") catches nothing;
> a tight one ("a 32-bit field equals the strlen of bytes at an *unrelated* pointer")
> catches almost everything. When you design a self-consistency test for *your* format,
> reach for the relationship that is most over-determined — a length that must match a
> string, a CRC that must match a payload, a count that must match the number of records
> that follow. The tighter the coupling, the more verification you get for free.

---

## 4. Tool 2 — independent re-implementation, byte-for-byte

The self-consistency invariant proves each row is well-formed. It does *not* prove your
ELF arithmetic is right — a systematic bug (wrong section base, off-by-one in the entry
stride, the `+0x10000` rebase applied in the wrong place) can produce 1,335 rows that all
pass `strlen == n` and are all shifted by a constant. The check for *that* is a second,
**independently written** implementation of the same extraction, compared to the byte.

The K2 Plus project did exactly this, and the result is the strongest static evidence in
the whole name-recovery effort. The Chapter 3 verification section states it
(`course/RE-301-compiled-protections/03_name-recovery.md:360-363`, verbatim, with the
self-consistency bullet kept as lead-in so you see both halves of §8 together):

```text
- **Self-consistency**: every emitted row required `strlen(bytes@s) == n`. Garbage pairs
  don't satisfy that, so the 1,335 survivors are structurally sound.
- **Reproduction**: re-implemented from scratch in a second language, the parser produced
  a TSV **byte-for-byte identical** (all 1,335 rows) to the prior run. When two
  independent implementations of an extractor agree to the byte, the ELF arithmetic is
  right. (This is the golden rule from Vol 101: a claim is solid when two independent
  sources agree.)
```

This is not a thought experiment in this repo — both implementations exist on disk. The
production extractor you read in §3 is the **Python** one
(`scripts/extract_strtab_relocs.py`), and its own header records that it is itself a port
of the original (`scripts/extract_strtab_relocs.py:1-4`, verbatim):

```python
#!/usr/bin/env python3
# Extract a Cython __pyx_string_tab from a PIE 32-bit-LE ARM shared object by
# walking .rel.dyn dynamic relocations. (Bash/Python port of the original
# PowerShell implementation — same algorithm, same output format.)
```

So the lineage is concrete: a **PowerShell** implementation (`scripts/extract_strtab_relocs.ps1`)
and a **Python** implementation (`scripts/extract_strtab_relocs.py`), written against the
same spec but executing on different runtimes with different string/byte handling, both
emitting the same TSV format. When two programs that share *no code* — different language,
different `struct`/`BitConverter` unpacking, different file I/O — agree on all 1,335 rows
including the exact bytes of every recovered string, the probability that they share a
*latent arithmetic bug* collapses. A wrong section base or a stride error would have to be
reproduced *identically* by an author writing in a different language, which is exactly the
kind of mistake that does **not** survive independent re-derivation.

The byte-for-byte standard matters. "Both produced 1,335 rows" is weak — two buggy
extractors can each emit 1,335 rows. "Both produced **the same 1,335 rows, identical to the
byte**" is strong, because it constrains every field of every row simultaneously: the
Ghidra slot, the ELF slot, the string address, the length, *and* the recovered bytes. The
diff being empty is the proof.

The run output you are diffing against is the verbatim transcript from Chapter 3
(`course/RE-301-compiled-protections/03_name-recovery.md:292-298`, the exact stdout of the
Python extractor):

```text
$ py -3 scripts/extract_strtab_relocs.py binaries/prtouch_v3_wrapper.cpython-39.so out.tsv
sections: .rodata 0x12be7c+33845; .data 0x145000+31724; .bss 0x14cbf0+9176; .rel.dyn @file 0x2158 (25496 bytes)
relocations of interest: 3140 / 3187
scanning vaddr 0x00144d00 .. 0x0014efc8
wrote 1335 entries -> out.tsv
```

The number to fixate on for the reproduction test is the last line: **`wrote 1335
entries`**. The independent PowerShell run must produce a TSV whose every row matches, and
whose count is also 1,335. If either the count or any byte differs, *exactly one* of your
two implementations has a bug, and the diff tells you which rows to investigate. The empty
diff is the verification.

---

## 5. Tool 3 — triangulation against a second source class

Tools 1 and 2 are *internal*: they check the recovery against itself (the format) and
against a re-derivation (the same spec, different code). The third tool reaches *outside*
the target to a source that fails differently. This is the golden rule from RE 101 and the
Masters triangulation chapter, applied to recovered metadata: a name or algorithm is
publishable as fact when **two independent evidence classes** agree.

The cleanest example in this repo is the thunk table, whose ground-truth header is a
manifesto for triangulated recovery. Verbatim, `evidence/2026-05-28_plt_thunks.tsv:1-9`:

```text
# Cython-helper / PLT-thunk address → resolved name.
#
# GROUND TRUTH (2026-05-28): every entry below was decompiled directly
# (Ghidra, scripts/ghidra_headless.bat + ghidra_scripts/DumpThunksAndRetryDecomp.java,
# 1800s budget). The decompiled bodies are in
# evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_<addr>@<addr>.c — each
# name here is verified against the actual function body, not inferred from
# call pattern. CPython signatures cross-checked at reference/Python-3.9.12/.
```

Three verification claims are packed into those nine lines, and each is a *different
class*:

1. **"verified against the actual function body, not inferred from call pattern"** — the
   recovery is grounded in the **decompiled code** (the body of `RETRY_FUN_<addr>`), not a
   guess from how the function is *called*. This is the trap that produced the "5 of 13
   wrong": a plausible label assigned from context. The fix is to read the body.
2. **"CPython signatures cross-checked at `reference/Python-3.9.12/`"** — the body is then
   matched against an **independent source**: the actual CPython 3.9.12 implementation kept
   in-repo. The decompiled body is one class; the published C source is a second, and it
   *fails differently* (a misread offset in the decomp won't accidentally match the real
   source). When `RETRY_FUN_00026bb0`'s body shows `*rc-=1; if (rc-1==0) _Py_Dealloc()`
   and that matches the `Py_DECREF` macro in the CPython source, you have two classes
   agreeing (`evidence/2026-05-28_plt_thunks.tsv:20`).
3. **The provenance is reproducible** — the exact script, the exact budget (`1800s`), the
   exact output directory. A reviewer can re-run it. That is the auditability half of
   "CONFIRMED."

Triangulation has a *second* face for this target: the **MCU data dictionary**, an
independent artifact that lets you confirm host-side recoveries against the wire protocol.
The `_handle_resault` recovery is the model. The host-side decomp says the handler ingests
three parallel streams; the nozzle-MCU dictionary — a *completely separate* binary's
self-description — confirms exactly those three streams
(`workflow_findings_2026-05-28.md:249-254`, verbatim):

```text
**MCU side (ground truth from the nozzle-MCU data dictionary,
`evidence/2026-05-28_noz_mcu_F008.dict.json`):**
`resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s`
→ 3 parallel packed streams per channel: ticks, datas (load-cell pressure), espds
(extruder speeds). (`start_prtouch_apax … cfg_regs=%c acq_tick=%u` starts it.)
```

The host decomp (one class) says "unzip three streams: ticks, datas, espds"; the MCU
dictionary (a second, independently-generated class) says the wire format *is*
`ticks=%.*s datas=%.*s espds=%.*s`. They agree, so the three-stream structure is CONFIRMED —
and the findings note explicitly that *because* the streams are raw MCU data with no lossy
math, this recovery "closes cleanly," unlike `get_bst_time`
(`workflow_findings_2026-05-28.md:277`). The choice of *which* second class to bring is the
skill: for a wire field, the MCU dictionary; for a helper body, the CPython source; for a
constant, a runtime trace; for a behavior, a bench A/B (the next two volumes).

---

## 6. Tool 4 — the honest non-closure: DEFERRED and UNDETERMINED

The hardest verification skill is knowing when to stop and *what to write when you stop*.
Not every claim closes. Static recovery has two structural limits, and this repo has a
clean exemplar of each. Naming the limit honestly — and refusing to guess past it — is the
maturity the whole curriculum is building toward.

### 6.1 DEFERRED — the information was never written down (`get_bst_time` numeric repro)

`PrtouchPres.get_bst_time` was transcribed to a complete, corrected *spec*: the algorithm
is min-max scaled, atan de-rotated, min-filtered, trimmed-mean-baselined, and the trigger
is an **argmin** (three first-pass errors corrected — argmin not argmax, no `round()`,
`K=1.2` pinned). The *spec* closed. But the **byte-exact numeric reproduction did not**,
and the findings document is unflinching about why
(`workflow_findings_2026-05-28.md:211-235`, verbatim — the whole "Unknown #1" block, so you
see the closed half and the deferred half side by side):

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

Study the *anatomy* of this verdict, because it is a template for honest non-closure:

- **What closed, and how.** The *spec* closed (transcribed + three errors corrected). The
  *output chain* closed against a **runtime trace** — 380 probes confirm `z_compensation =
  bst_zoft` 100% of the time and `tri_time = 0` in 204/204. That's triangulation (Tool 3):
  decomp structure + live behavior agree.
- **What did NOT close, and exactly why.** The byte-exact numeric reproduction. Feeding the
  transcribed formula the *logged* SRC/FTR waveforms reproduces only ~2 of 380 probes. The
  failure is diagnosed, not hand-waved: `get_bst_time` does **in-place mutation of
  pres_data** across 10,000 lines, so the rotation reads an *unlogged intermediate state*,
  not the snapshots that were captured. The data needed to verify numerically **was never
  written down by the running program.** No re-implementation can match output the source
  data doesn't contain.
- **Why it's DEFERRED, not abandoned.** The author states the cost of closure (transcribe
  all 10,144 lines of the pipeline) and the reason it isn't paid (the mainline port doesn't
  use `get_bst_time` — it triggers on the MCU via `trigger_analog`). DEFERRED means *we
  know what would close it and we've made a reasoned decision not to spend it*, not *we
  forgot* and not *we gave up*.

That is the discipline: a `~2/380` reproduction rate is **disconfirming evidence for the
numeric claim**, and the author *reports it as such* rather than burying it or rounding the
spec up to "verified." The status line is exact: `algorithm SPEC complete + corrected;
output chain validated; numeric repro deferred.` Three sub-claims, three different grades,
in one sentence.

### 6.2 UNDETERMINED — the world stayed silent (`high_low_temp_leveling`)

The second limit is worse: a claim where you *have* device access, you run the
experiments, and reality refuses to distinguish the hypotheses. `high_low_temp_leveling` is
the full arc — a single-source port model **refuted** by the binary, then **bounded** by
the binary + config, then **probed** by a battery of bench A/Bs that all came back inert,
ending **UNDETERMINED**. The whole arc lives in
`workflow_findings_2026-05-28.md:322-462`; here are the load-bearing turns.

It begins with a single-source model being refuted by the binary
(`workflow_findings_2026-05-28.md:322-341`, verbatim head of "Unknown #5c"):

```text
## Unknown #5c — high_low_temp_leveling — port model REFUTED (2026-05-28)

The mainline port `high_low_temp_leveling.py` was built on the model "run
BED_MESH_CALIBRATE at two bed temperatures (cold + hot), capture both matrices, fold
the per-cell delta into the active mesh." **The decomp does not support this.**

Ground truth: `high_low_temp_leveling` is referenced in only two places — the cdef
attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), where it is read once as a boolean at
**decomp L13010 / py source L1857**. Crucially, `cmd_BED_MESH_CALIBRATE` contains:
- **NO bed-temp-setting** — zero `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode
  and zero `heater.set_temp`/`set_temperature` calls; and
- **NO second mesh pass**.
```

This is verification *refuting* a recovered claim: the port author's own two-temperature
model was a single-source reconstruction, and the binary — checked by grepping for the
mechanisms that model *requires* (`M190`, a second pass) and finding **zero** — refutes it.
A negative finding is a finding. The model was "a fabricated reconstruction"
(`workflow_findings_2026-05-28.md:340`).

Then the experiments. A cold A/B (`workflow_findings_2026-05-28.md:370-389`), a hot A/B at
≤110 °C (`391-409`), and a print-context run (`430-449`) all probe the flag. The cold and
hot standalone verdict is stark (`workflow_findings_2026-05-28.md:403-406`, verbatim):

```text
Verdict: **high_low_temp_leveling has NO detectable effect on standalone
BED_MESH_CALIBRATE, cold OR hot (≤110 °C)** — never changes probed points, order, or
region. Its decomp branch (start_y/end_y + modulo) does not manifest in standalone
calibration; the only untested gate is `regional_prtouch_switch:True` (commented out).
```

And the decisive gate test, which *disproves the last standing hypothesis* (that the flag
gates regional meshing) and ends in the honest verdict
(`workflow_findings_2026-05-28.md:451-460`, verbatim):

```text
**GATE TEST DONE — DISPROVEN (Run F, 2026-05-28, read-only).** Flipped
`high_low_temp_leveling:False` (verified at line 351), `regional_prtouch_switch` left
default-True, FIRMWARE_RESTART, printed the same model. The mesh **still
regional-restricted identically** — log: `[MINX..MAXY]=[222.88,135.03,240.38,152.53],
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4` (byte-identical to the True run).
Capture `scratch/_logs/highlow_runF_false_print.txt`. CONCLUSION: **`high_low_temp_leveling`
does NOT gate regional meshing** — `regional_prtouch_switch` (default True) is the driver.
Combined with the standalone-inert result, high_low has **no observable effect on bed
meshing in ANY tested condition** (standalone cold/hot, or print True/False); its real
role is **UNDETERMINED** (its decomp branch affects something not visible in the mesh).
```

The distinction from DEFERRED is sharp and worth memorizing:

- **DEFERRED** (`get_bst_time`): we *could* close it (transcribe 10K more lines) but chose
  not to; the obstacle is *cost*. The claim's structure is known; only the numeric proof
  is unpaid.
- **UNDETERMINED** (`high_low role`): we *ran every experiment available* — cold, hot,
  print-True, print-False, the gate test — and the binary's branch *provably exists* (it's
  read at L13010, it builds an args tuple at L13085-13260) yet has **no observable effect**
  in any reachable condition. The obstacle is not cost; it's that the input that fires the
  branch was never found, so behavior can't be observed. The existence question is
  CONFIRMED by the decomp; the *behavior* question is genuinely open.

Both verdicts share the non-negotiable property: **the author did not guess.** The
two-temperature model was killed rather than defended; the gate role was disproven by Run F
rather than asserted; the residual role is written `UNDETERMINED`, not invented. The port
was corrected to match what was *known* (`regional_bed_mesh.py` gates on
`regional_prtouch_switch` only) and the fictional module was reduced to a documented no-op
(`workflow_findings_2026-05-28.md:461-462`). This is the limit of static recovery stated
honestly — and the PhD volume (`RE-PhD-ground-truth/01_authority-ladder.md`) takes exactly
this arc as its spine: the binary is supreme on *structure* ("a branch exists") and lowest
on *behavior* ("the branch fires and is observable").

> **UPDATE (2026-05-29) — the UNDETERMINED reopened, and that is the lesson.**
> `high_low_temp_leveling`'s real role was later **RESOLVED**: it is a
> **probe-traversal-ORDER toggle** inside `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`). It does
> *not* gate leveling and does *not* change which points are probed — it picks the serpentine
> raster *orientation*. The false arm (`LAB_000e29a8`) is a Y-major serpentine; the true arm
> reads `self.heater_bed.target_temp` and runs the X-major (transposed) serpentine **only**
> when `target_temp < 80` (`Py_LT` against `DAT_0015dbe0 = PyLong_FromLong(0x50)` = 80, from
> module-init `FUN_0001e2cc:161`) — on a hot bed (`≥ 80`) it falls straight back into the
> identical false-arm code (`L15141`). A serpentine and its transpose visit the *same* set of
> `(x, y)` points, so the 81-point grid and the regional snap — *everything `klippy.log`
> reports for bed meshing* — are invariant to the flag. That is exactly **why every bench A/B
> in §6.2 came back inert:** the only thing the flag changes is the *order* probes are visited,
> and a point-set comparison can never reveal an ordering. (Full mechanism + the verified
> excerpt: cross-link to **PhD Ch. 12 §7a** `RE-PhD-ground-truth/12_honest-endpoints.md`;
> deliverable `prtouch_v3.md` §10 item 7. Cite from there — it is *not* duplicated here.)
>
> **What this does to the chapter's verdict — it sharpens it, it does not refute it.** The
> `UNDETERMINED` written above was correct *at that endpoint*. The crucial reading: a terminal
> verdict is **provisional with respect to method**. `UNDETERMINED` never meant "the truth is
> unknowable"; it meant "the channels I exhausted — cold/hot/print A/Bs reading the *mesh log*
> — cannot expose this." A channel we had **not** exhausted (an exhaustive line-by-line read of
> *both arms* of the branch, not the log) could, and did. So revisit your `UNDETERMINED`s when
> you gain a new tool, a new rule, or the patience for a read you skipped. And note what the
> honest refusal to guess *bought*: the recovered role — probe **order** — matched **neither**
> rejected story (not the two-temperature double-mesh refuted at the top of §6.2, not the
> regional-gate hypothesis disproven by Run F). Any confident guess would therefore have been a
> *third* fabrication. The `UNDETERMINED` was the placeholder that kept the slot empty until the
> real answer could land in it — which is the whole point of refusing to guess, not a failure
> of it.

---

## 7. Diagram — the verification lattice

A recovered claim enters at the top. It is discharged by whichever checks are *available*
for its class; surviving two independent ones promotes it to CONFIRMED. The escape edge —
when no source can close it — routes to DEFERRED (cost) or UNDETERMINED (silence), the two
honest non-closures.

```{mermaid}
flowchart TD
  CLAIM(["RECOVERED CLAIM<br/>(a name / table / algorithm)<br/>— a hypothesis, not a fact"])

  CLAIM --> SC["Tool 1 · SELF-CONSISTENCY<br/>invariant on every row<br/><b>strlen(bytes@s) == n</b><br/>(free; no external source)"]
  CLAIM --> RI["Tool 2 · INDEPENDENT RE-IMPL<br/>second language, same spec<br/><b>byte-identical TSV, all 1,335 rows</b>"]
  CLAIM --> TRI["Tool 3 · TRIANGULATION<br/>a second class that fails differently"]

  subgraph SOURCES["Independent evidence classes (Tool 3)"]
    CP["CPython 3.9.12 source<br/>(helper body match)"]
    DICT["MCU data dictionary<br/>(wire field: ticks/datas/espds)"]
    RT["runtime trace<br/>(380 probes; klippy.log)"]
    ML["mainline / community<br/>(what is standard)"]
  end
  TRI --- CP
  TRI --- DICT
  TRI --- RT
  TRI --- ML

  SC --> GATE{"≥ 2 INDEPENDENT<br/>checks agree?"}
  RI --> GATE
  TRI --> GATE

  GATE -->|"yes"| CONF["CONFIRMED (fact)<br/>e.g. cmd_NOZZLE_CLEAR row;<br/>_handle_resault 3-stream;<br/>Py_DECREF body"]
  GATE -->|"no source can close it"| ESC{"why can't it close?"}

  ESC -->|"data was never logged<br/>(in-place mutation of<br/>unlogged state) — cost to fix known"| DEF["DEFERRED<br/>get_bst_time numeric repro<br/>(~2/380; spec closed, repro deferred)"]
  ESC -->|"every reachable experiment<br/>inert; branch exists but<br/>behavior unobservable"| UND["UNDETERMINED<br/>high_low_temp_leveling role<br/>(cold/hot/print A/Bs all inert)"]

  style CONF fill:#117733,color:#fff
  style DEF fill:#E69F00,color:#000
  style UND fill:#D55E00,color:#fff
```

Read it as a procedure, not a picture. Drop a recovered claim in at the top; run whichever
tools its class supports (a row-table gets all three; a *behavior* claim can only be
settled by the runtime/bench class). If two independent checks fire and agree → CONFIRMED.
If none can → ask *why* and take the correct escape edge: **DEFERRED** when the obstacle is
cost (the data exists in principle, here it doesn't because of unlogged in-place mutation),
**UNDETERMINED** when the obstacle is observability (you ran the experiments and the world
stayed silent). The two escape verdicts are *results*, not failures — the failure is
pretending the gate said "yes" when it didn't.

---

## 8. Recreate-anywhere recipe

The specific invariants and second-sources change per toolchain; the verification *moves*
do not. For any recovered map or transcribed algorithm:

1. **Treat the recovery as a hypothesis and name what it claims, atomically.** Not "I
   recovered the string tab" but "row `0x0015df9c` is the identifier `cmd_NOZZLE_CLEAR`",
   and separately "the search is a bisection." Verify each atom; they may earn different
   grades.
2. **Find a self-consistency invariant the format forces** (Tool 1). Ask: what field must
   match another field for a record to be valid? A length that must equal a string's
   `strlen`; a CRC that must match its payload; a record count that must match the records
   that follow; a magic that must repeat per entry. Check it on *every* emitted row and
   reject failures. This is free and catches false positives.
3. **Re-implement the extractor independently and diff to the byte** (Tool 2). Different
   language, written from the spec, *not* a copy. Demand byte-identical output (same row
   count *and* same bytes per field). An empty diff is the proof; any diff localizes the
   bug to one implementation.
4. **Triangulate against a second evidence class that fails differently** (Tool 3). For a
   helper body → the runtime's published source (CPython here; libc/glibc, the Go runtime,
   a vendor SDK elsewhere). For a wire field → the device's own self-description (the MCU
   data dictionary here; a `.proto`, an IDL, a USB descriptor elsewhere). For a constant or
   behavior → a runtime trace or bench A/B. For "is this standard?" → the upstream/community
   analog (which proves *deviation*, not derivation).
5. **Grade by what survived.** Two independent checks agree → CONFIRMED. Structure agrees
   but a constant rode on a partially-recovered value (e.g. only the IEEE low word) →
   INFERRED. One class, no second available → HYPOTHESIS.
6. **When nothing closes it, take the honest escape edge — and say which one.**
   **DEFERRED**: you know the experiment/transcription that would close it and have made a
   reasoned cost decision not to do it (state the cost and the reason it's not worth it, as
   `get_bst_time` does). **UNDETERMINED**: you ran the reachable experiments and they were
   inert; the structure exists but behavior is unobservable (state the experiments run and
   the one untested condition, as the `high_low` arc does). **Never guess to fill the gap.**
7. **Propagate the grade downstream.** Carry DEFERRED/UNDETERMINED/INFERRED into the port
   and the divergence table so the next reader inherits the uncertainty instead of
   rediscovering it the hard way.

**What changes off-target.** A Go binary's `pclntab` is verified by the *same* invariant
move (offsets must self-consistently index the function-name table) and triangulated
against the Go runtime source. A `.NET` metadata stream is verified by its table-row counts
and triangulated against the ECMA-335 layout. A network protocol adds a packet-capture
class for triangulation; malware adds a sandbox trace. The DEFERRED case generalizes to
*any* algorithm that mutates state the program never logs (a stream cipher's internal
state, a PRNG you only see outputs of); the UNDETERMINED case generalizes to *any* branch
whose firing condition you cannot reach (anti-debug paths, hardware-gated code, a feature
flag tied to a license you don't have). The four tools are invariant; the sources rotate.

---

## 9. Pitfalls

- **Believing a clean recovery without checking it.** The cleaner the output looks, the
  more it tempts you to skip verification — which is exactly when a convention error
  slips through. *Symptom:* "it obviously worked, look how tidy the table is." *Fix:* run
  the self-consistency invariant and an independent re-impl *anyway*. "5 of 13 wrong" and
  "6 major errors" were all clean-looking first passes.
- **A weak self-consistency invariant.** "The pointer is non-NULL" catches nothing; garbage
  passes it. *Symptom:* your row count barely drops when you add the check. *Fix:* use the
  most over-determined relationship the format has — a length that must equal a strlen, not
  a flag that's "usually" set.
- **"Both produced N rows" mistaken for reproduction.** Two buggy extractors can each emit
  1,335 rows. *Symptom:* you compare counts, not contents. *Fix:* diff the full TSVs **to
  the byte** — same rows, same fields, same recovered strings. Only an empty `diff` is
  reproduction.
- **One source read twice called "triangulation."** A second agent reading the *same*
  decompiled `.c`, or re-running the *same* extractor, is one class — it can be wrong the
  same way. *Symptom:* your verification never finds an error. *Fix:* bring a class that
  *fails differently* (CPython source vs decomp; MCU dict vs host decomp; runtime trace vs
  static read). A check that never disagrees isn't independent.
- **Rounding a partial reproduction up to "verified."** `get_bst_time`'s formula reproduced
  ~2/380 probes — that is *disconfirming*, and the honest report says so. *Symptom:* "close
  enough, mark it confirmed." *Fix:* a low reproduction rate is evidence *against* the
  numeric claim; report DEFERRED with the diagnosed reason, don't bury it.
- **Treating UNDETERMINED as "didn't try."** The `high_low` role is UNDETERMINED *after*
  cold, hot, and two print A/Bs — that is a rigorously bounded open question, not laziness.
  *Symptom:* an `UNDETERMINED` with no list of experiments run. *Fix:* an honest
  UNDETERMINED enumerates what was tested, what was inert, and the one untested condition
  (`regional_prtouch_switch:True`) — so the next person knows where to start.
- **Guessing to fill the gap.** The cardinal sin. When no source closes a claim, inventing
  a value or a behavior corrupts everything downstream and is unfalsifiable later. *Symptom:*
  a specific constant or behavior with no citation and no grade. *Fix:* DEFERRED or
  UNDETERMINED, with the closing experiment named.

---

## 10. Exercise

You have `binaries/prtouch_v3_wrapper.cpython-39.so` and both extractors
(`scripts/extract_strtab_relocs.py`, `scripts/extract_strtab_relocs.ps1`).

1. **Reproduce the baseline.** Run the Python extractor and confirm the last line reads
   `wrote 1335 entries` (matching §4's transcript). Then run the **PowerShell**
   implementation against the same `.so` and `diff` the two TSVs. Confirm the diff is empty
   — that is Tool 2 (independent re-implementation, byte-for-byte) executed by your own
   hand. If it isn't empty, exactly one implementation has a bug; the differing rows tell
   you which.

2. **Break a self-consistency invariant on purpose and predict the casualties.** Copy the
   Python script and **loosen the length test to accept only `strlen`** — change

   ```python
   if declared_len != len(s) and declared_len != len(s) + 1:
   ```

   to

   ```python
   if declared_len != len(s):
   ```

   (i.e. drop the `+1` case). Re-run, and `diff` the new TSV against the 1,335-row baseline.
   **Which rows vanish, and why?** State the exact count that disappears and explain it in
   terms of the Cython length convention: the `strlen+1` (`sizeof`) rows from Cython 3.x —
   e.g. the `cmd_NOZZLE_CLEAR` row whose `len = 39` for a 38-char string
   (`03_name-recovery.md:230, 304`) — no longer satisfy the now-too-strict invariant and
   are dropped. You have just watched a self-consistency invariant catch (in reverse) a
   *convention error*: too tight a length test silently loses half your real entries, which
   is precisely the failure mode the production code's `or strlen+1` clause prevents
   (`03_name-recovery.md:345-347`).

3. **Promote or refute one INFERRED claim — write the second source.** Open
   `scratch/transcriptions/workflow_findings_2026-05-28.md` and pick a claim tagged
   **INFERRED** (e.g. the `now_comp` upper clamp `~0.1` from §6, INFERRED from the IEEE
   low-word `0x9999999a`; or the `probe_outlier_check` std-dev exponent `0.5` from §4). For
   your chosen claim, **name the second evidence class** that would settle it and **describe
   the concrete check**: which file or runtime capture you'd consult, what reading would
   *promote* it to CONFIRMED, and what reading would *refute* it. (Worked sketch for
   `~0.1`: the second class is a **runtime trace** — drive a large thermal offset on the
   live `k2plus`, watch whether `now_comp` saturates near `0.1 mm` in `klippy.log`;
   saturation at `0.100` promotes the constant, saturation at a different value refutes it
   and re-opens which double shares low-word `0x9999999a`.)

4. **Classify a non-closure.** Re-read the `get_bst_time` block
   (`workflow_findings_2026-05-28.md:211-235`) and the `high_low` gate test
   (`451-460`). In one sentence each, state *why* one is **DEFERRED** and the other
   **UNDETERMINED** — i.e. name the obstacle for each (cost of transcribing unlogged
   in-place state vs. inability to reach the condition that fires the branch). Then propose,
   for the UNDETERMINED case, the single experiment the findings doc itself flags as
   untested (hint: a sibling config flag left commented-out).

> **Checkpoint:** you can now take any recovered name, table, or algorithm and discharge it
> with a self-consistency invariant, an independent byte-for-byte re-implementation, and
> triangulation against a second source class — and, just as importantly, you can recognize
> the two honest non-closures (DEFERRED when the data was never logged; UNDETERMINED when
> every reachable experiment is inert) and write them down as results instead of guessing.
> This is the verification discipline that the Masters volume scales with adversarial
> multi-agent runs (`RE-Masters-verify-scale-reimplement/01_triangulation-rule.md`) and the
> PhD volume hardens into an authority ladder
> (`RE-PhD-ground-truth/01_authority-ladder.md`), where the binary wins the *existence*
> question and loses the *behavior* question to the bench.
