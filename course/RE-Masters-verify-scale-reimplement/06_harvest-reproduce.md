# RE Masters · Chapter 6 — Harvest, Dedupe, Reproduce: Trusting Output at Scale

> **Objective.** After this chapter you can take *hundreds* of raw agent payloads, collapse
> them to the **unique** findings (the run that produced this volume's source notes did
> `596 payloads → 17 extractions + 15 verifications, deduped`), and then apply the
> strongest verification primitive the whole series knows: **byte-for-byte reproduction by
> an independent re-implementation.** Two parsers, written in two languages, that emit the
> same 1,335-row table to the byte certify the underlying arithmetic in a way no amount of
> re-reading one parser ever could. You will run both extractors yourself and diff them.

---

## 1. Concept

This volume opened (ch.1) with the triangulation rule — a claim is fact only when two
*independent evidence classes* agree — and then taught the machinery that operationalizes
it at scale: ch.3's adversarial verification (scaled by ch.4's pipeline), which is where the
"verifier caught **6 major errors**" line came from (dissected in ch.3 §4). Adversarial verification grades
*semantic* claims ("`RUN_TYPE=2` means run XYZE"). But it leaves two problems unsolved that
this chapter closes.

**Problem one — the flood.** When you fan a subsystem out to many agents, you do not get a
tidy list of findings. You get a *pile*: hundreds of payloads, most of them redundant
(three agents independently re-derived the same bisection; a verifier re-states an
extraction to agree with it; a retry resubmits a near-duplicate). The raw pile is not the
finding set — it is the *ore*. You have to **harvest and dedupe** it down to the unique
extractions and the unique verifications before you can even *read* what you learned.

**Problem two — the gold standard of correctness.** Triangulation across evidence
*classes* tells you a claim is *probably* right. But some artifacts admit a far stronger
test. When a finding is the output of a *mechanical procedure over bytes* — "walk these
relocations, apply this triad test, emit this table" — you can verify it not by reading the
procedure twice, but by **re-implementing the procedure from scratch, in a different
language, and checking that it produces the identical output.** Two completely independent
implementations that agree *to the byte* is the gold standard. Self-consistency (a parser's
own internal check) can be satisfied by a parser that is *consistently wrong*. An
independent re-implementation can only agree if both got the arithmetic *right*, because
they fail differently:

- A different language has different integer-width quirks (PowerShell's `[uint32]` hashtable
  vs Python's `dict`), different default I/O, different string handling.
- A second author re-reading the spec re-derives the field offsets and section logic
  *without* inheriting the first author's bug.
- They share *no code*. The only thing they share is the ELF on disk and the spec in §3 of
  RE-301 ch.3.

If two such implementations emit byte-identical rows, the agreement cannot be a shared bug
— it can only be the truth about the bytes. This is the exact standard that **closed the
strtab extractor in RE-301** (its §8), and this chapter shows you how to apply that same
standard, and the harvest/dedupe that feeds it, at *subsystem* scale.

The transferable principle: **for any finding that is the deterministic output of a
procedure, the cheapest path to certainty is a second independent implementation of the
procedure, diffed byte-for-byte.** Reproduction beats inspection.

---

## 2. The harvest: from 596 payloads to a deduped finding set

Start where the source notes start. The very head of this volume's primary source —
`scratch/transcriptions/workflow_findings_2026-05-28.md:1-12`, verbatim — records the
provenance of the entire `prtouch_v3` algorithm extraction:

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

Read the parenthetical as a *pipeline shape*, not a footnote. Four numbers and one run id
encode the entire harvest:

1. **`Run wf_21d6d647-19d`** — the run *provenance*. Every payload in the pile is tagged
   with this id, so the finding set is auditable back to a single fan-out. (This is the
   same discipline as the legend in ch.1 §6: a finding without a locator is not a finding.
   A *pile* without a run id is not auditable.) When you later ask "where did the bisection
   claim come from?", the answer is "run `wf_21d6d647-19d`, deduped extraction #1" — a
   coordinate, not a vibe.
2. **`596 payloads`** — the raw ore. This is what the fan-out actually emitted: every
   agent's every message, including retries, re-statements, and near-duplicates. Nobody
   reads 596 payloads.
3. **`→ 17 extractions + 15 verifications`** — the deduped finding set. The 596 collapse to
   **32 unique artifacts**: 17 *extractions* (an agent's reading of one function/algorithm)
   and 15 *verifications* (an adversarial agent's independent check of an extraction). The
   near-1:1 pairing (17 vs 15) is itself a structural signal — most extractions drew a
   matching verification, which is the topology ch.1 demanded (a claim and an *independent*
   check of it).
4. **`deduped`** — the operation that turns ore into findings. This is the harvest verb.

And the payoff line — **`the verifier caught 6 major errors`** — is the proof that the
dedupe preserved *independence*. If dedupe had merged extractions with their own
verifications (collapsing a claim into its echo), the error count would be zero. Six caught
errors means the 15 verifications were genuinely separate artifacts that *disagreed* with
the extractions in six places — and those six disagreements are exactly the `CORRECTED`
tags scattered through the rest of the file (`AUTO_APAX[2/5]: monotonicity ... NOT the
inverse the first pass wrote`, L51–53; the `min/max were inverted` fix at L91; the argmin
correction at L213, etc.). **The harvest must dedupe *redundancy* without collapsing
*independence*.** That is the entire art of it.

### What "dedupe" actually does

Concretely, going from 596 to 32 means classifying each payload and keeping one
representative per unique `(artifact, role)`:

- **Many payloads, one target.** Three agents asked to read `cmd_AUTO_APAX` produce three
  payloads that are ~90% the same prose. Dedupe keeps the most complete / most line-cited
  one as *the* extraction for that function, and folds the others' unique line cites in.
- **Role matters, so keep both halves of a pair.** An extraction of `get_bst_time` and a
  *verification* of `get_bst_time` describe the same function but are **not** duplicates —
  they are the two independent classes from ch.1. Dedupe keys on `(function, role)`, never
  on `function` alone, or it would destroy the verification topology.
- **Retries and truncations are discarded.** A payload that bailed out mid-chunk ("agents
  couldn't summarize 5.5k-line blind chunks", L179–180, the reason `cmd_BED_MESH_CALIBRATE`
  was done *solo* by call-site grep instead) is dropped, not counted as a finding.

The deduped set is what the rest of `workflow_findings_2026-05-28.md` is written *from*: the
9 numbered sections, the port-divergence table, and the resolved Unknowns are the
human-readable rendering of those 17+15 surviving artifacts. The 596 never appear again —
they live only in `scratch/apax_harvest.json`, addressable by run id if anyone ever needs
to re-audit.

---

## 3. The reproduction test — concept

Harvest gives you a *deduped* finding set. Reproduction tells you which of those findings
you can trust *absolutely*. The candidates for absolute trust are the findings that are
**deterministic functions of bytes on disk** — and the strtab extraction from RE-301 ch.3
is the purest example in the whole project. Recall what it produces: a 1,335-row table
mapping every stripped `DAT_<addr>` global to its recovered Cython identifier, derived by
walking `.rel.dyn` relocations and applying a three-field triad test (§3 of that chapter).

That table is not a *reading* — it is a *computation*. And a computation can be checked the
strongest way there is. Here is the standard, verbatim, from
`course/RE-301-compiled-protections/03_name-recovery.md:353-363` — the §8 that closed the
extractor:

```text
## 8. How do you know you're *right*? (verification)

A recovered table is a hypothesis until checked. Two independent confirmations here:

- **Self-consistency**: every emitted row required `strlen(bytes@s) == n`. Garbage pairs
  don't satisfy that, so the 1,335 survivors are structurally sound.
- **Reproduction**: re-implemented from scratch in a second language, the parser produced
  a TSV **byte-for-byte identical** (all 1,335 rows) to the prior run. When two
  independent implementations of an extractor agree to the byte, the ELF arithmetic is
  right. (This is the golden rule from Vol 101: a claim is solid when two independent
  sources agree.)
```

These two bullets are *not* the same strength, and the gap between them is the lesson of
this chapter:

- **Self-consistency** (`strlen(bytes@s) == n`) is a check the parser runs *on itself*. It
  is genuinely useful — it filters out coincidental relocation pairs that don't point at a
  real string-tab entry, and it is *why* the 1,335 survivors aren't garbage. But it has a
  ceiling: **a parser that mis-reads a field consistently can still satisfy its own
  consistency check.** If both the length read and the string read shared the same wrong
  base offset, `strlen == n` could still hold for the wrong reason. Self-consistency proves
  the rows are *internally coherent*; it does not prove the *arithmetic that located them*
  is right.
- **Reproduction** breaks that ceiling. A second implementation, written from the spec in a
  different language, shares *no code* with the first. The only way both can emit the same
  1,335 rows — the same Ghidra addresses, the same ELF addresses, the same string offsets,
  the same lengths, the same decoded bytes — is if **both performed the ELF arithmetic
  correctly.** A shared bug is essentially impossible because the two implementations don't
  share the buggy code. This is the triangulation rule from ch.1, but with the two
  "independent sources" being **two independent programs** rather than two evidence classes
  — the highest-resolution form the rule takes.

So the move is: take the reference extractor, re-implement it cleanly in a second language,
run both on the same `.so`, and **diff the outputs**. Zero differences across all 1,335
rows is the certificate.

---

## 4. Worked example — the two independent extractors

The repo ships *both* implementations, which is what makes this reproducible by you right
now. They were written to the same spec but share no source.

### 4a. The reference extractor (Python)

`scripts/extract_strtab_relocs.py` is the reference. Its header states the spec it
implements and — crucially — that it is a **port of a prior PowerShell implementation**,
which is the whole point: it was written *second*, against the *same algorithm*, in a
*different language*. Verbatim, `scripts/extract_strtab_relocs.py:1-20`:

```python
#!/usr/bin/env python3
# Extract a Cython __pyx_string_tab from a PIE 32-bit-LE ARM shared object by
# walking .rel.dyn dynamic relocations. (Bash/Python port of the original
# PowerShell implementation — same algorithm, same output format.)
#
# Why this works: each __pyx_string_tab[] entry has
#     { PyObject **target;  // slot in .bss/.data/.got  (needs a reloc)
#       const char  *s;     // ptr in .rodata           (needs a reloc)
#       Py_ssize_t   n;     // static length, no reloc
#       const char  *enc;   // NULL, no reloc
#       ...flags... }
# So an entry shows up as TWO adjacent relocations at vaddr V and V+4 whose
# addends point into .bss/.data/.got and .rodata respectively, with a static
# 4-byte length at V+8 that equals strlen(s) (Cython 0.29.x) or strlen(s)+1.
#
# Image is PIE -> R_ARM_RELATIVE (type 23) / R_ARM_ABS32 (type 2, sym 0)
# addends ARE the target vaddrs. Ghidra rebases the image by +0x10000 on
# display, so we emit both the raw ELF vaddr and the Ghidra address.
#
# usage: extract_strtab_relocs.py <input.so> <output.tsv>
```

The core triad test — the heart of the procedure that both implementations must agree on —
is the scan loop, verbatim `scripts/extract_strtab_relocs.py:145-172` (lead-in: the `start_v`
setup and the `print` so you can see where in the file the loop sits; lead-out: the emit):

```python
v = start_v
while v < end_v:
    this_v = v
    v += 4
    add_a = rel_addend.get(this_v)
    if add_a is None:
        continue
    add_b = rel_addend.get(this_v + 4)
    if add_b is None:
        continue
    if not (bss_lo <= add_a < bss_hi):
        continue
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

Every branch here is a *byte-level decision*: which relocations exist (`rel_addend.get`),
which sections their addends land in (`bss_lo`/`rodata_hi`), the static length read
(`u32(len_off)`), the string decode (`read_str`), and the `strlen == n (or n+1)`
self-consistency gate. If the second implementation gets *any* of these wrong, a row will
differ.

### 4b. The independent re-implementation (PowerShell)

`scripts/extract_strtab_relocs.ps1` implements the *same spec* with *no shared code* — a
different language, different list/hashtable types, different string and file APIs. Its
header restates the same record layout independently, `scripts/extract_strtab_relocs.ps1:1-16`:

```powershell
# Extract Cython __pyx_string_tab from a PIE 32-bit-LE ARM shared object by
# walking .rel.dyn dynamic relocations.
#
# Why this works: each __pyx_string_tab[] entry has
#     { PyObject **target;  // slot in .bss   (needs R_ARM_ABS32/RELATIVE reloc)
#       const char  *s;     // ptr in .rodata (needs R_ARM_ABS32/RELATIVE reloc)
#       Py_ssize_t   n;     // static length, no reloc
#       const char  *enc;   // NULL, no reloc
#       ...flags... }
# So an entry shows up as TWO adjacent relocations at file-offset O and O+4
# with addends pointing into .bss/.data and .rodata respectively, with a
# static 4-byte length at O+8.
#
# Image is PIE → all R_ARM_RELATIVE addends are the target vaddrs directly.
# (Ghidra rebases the image by +0x10000 when displaying, but we work in raw
# ELF vaddrs here. We translate to Ghidra form on output by adding 0x10000.)
```

And the same triad test, expressed in PowerShell's idiom — `scripts/extract_strtab_relocs.ps1:114-138`
(note this is genuinely *different code*: hex-string hashtable keys to dodge a `[uint32]`
hashtable quirk, an explicit increment-first comment, `[uint32]` casts everywhere ARM
arithmetic could wrap):

```powershell
while ($v -lt $endV){
  $thisV = $v
  $v = [uint32]($v + 4)  # increment FIRST so any continue still advances
  $iter++
  $ka = "{0:x8}" -f $thisV
  $kb = "{0:x8}" -f ([uint32]($thisV + 4))
  if (-not $relAddend.ContainsKey($ka)){ continue }
  $hasKa++
  if (-not $relAddend.ContainsKey($kb)){ continue }
  $hasBoth++
  $addA = [uint32]$relAddend[$ka]
  $addB = [uint32]$relAddend[$kb]
  if ($addA -lt $bss_lo -or $addA -ge $bss_hi){ continue }
  if ($addB -lt $rodata_lo -or $addB -ge $rodata_hi){ continue }
  $lenOff = V2F ($thisV + 8)
  if ($lenOff -lt 0){ continue }
  $declaredLen = U32 $lenOff
  $s = ReadStrAt $addB
  if ($s -eq $null -or $s.Length -eq 0){ continue }
  # Accept either Cython 0.29.x convention (n = strlen) or 3.x (n = strlen + 1 = sizeof).
  if ($declaredLen -ne $s.Length -and $declaredLen -ne ($s.Length + 1)){ continue }
  $safe = $s -replace '\\','\\\\' -replace "`t",'\t' -replace "`n",'\n' -replace "`r",'\r'
  $ghidraAddr = [uint32]($addA + 0x10000)
  $lines.Add(("0x{0:x8}`t0x{1:x8}`t0x{2:x8}`t{3}`t{4}" -f $ghidraAddr, $addA, $addB, $declaredLen, $safe))
  $emitted++
}
```

Put the two loops side by side and you can *see* the independence: same five-field emit
format, same `+0x10000` Ghidra rebase, same `n == strlen || n == strlen+1` gate — but
written by hand in two languages with no copy-paste. That is precisely the condition under
which byte-identical output is meaningful. Note also a detail the PowerShell version
exposes that the Python one hides: it prints `loop iters`, `ka-hit`, `both-hit` counters,
and a *probe* for a known pair (`0x14a2a8`/`0x14a2ac`) before scanning — diagnostics the
author needed to debug the `[uint32]` hashtable quirk. The Python port doesn't need them.
Different bugs, different scaffolding, same answer.

### 4c. The script emits BOTH address spaces — so the diff is meaningful

A subtle but load-bearing design choice: **each row carries the slot address in *two*
address spaces** — `slot_addr_ghidra` (ELF + `0x10000`) and `slot_addr_elf` (raw). This is
the §7 gotcha from RE-301 ch.3 (Ghidra rebases by `+0x10000`) turned into a *reproduction
asset*. Because both columns are emitted, the diff in §5 compares *both* the raw-ELF
arithmetic *and* the rebase arithmetic. If either implementation got the `+0x10000` wrong,
the `slot_addr_ghidra` column would diverge while `slot_addr_elf` agreed — and the diff
would catch it. Emitting only one space would make the diff blind to half the arithmetic.
The header row names them, verbatim from the run in §5:

```text
# slot_addr_ghidra	slot_addr_elf	string_addr_elf	length	string
```

**The lesson:** a reproduction test is only as strong as the columns it diffs. Emit every
derived quantity you want certified — every address space, every length, every decoded
byte — so that the byte-diff actually exercises every line of arithmetic.

---

## 5. Worked example — run both and diff (the certificate)

Now the actual reproduction. Run the reference Python extractor:

```text
$ py -3 scripts/extract_strtab_relocs.py binaries/prtouch_v3_wrapper.cpython-39.so out_py.tsv
sections: .rodata 0x12be7c+33845; .data 0x145000+31724; .bss 0x14cbf0+9176; .rel.dyn @file 0x2158 (25496 bytes)
relocations of interest: 3140 / 3187
scanning vaddr 0x00144d00 .. 0x0014efc8
wrote 1335 entries -> out_py.tsv
```

Run the independent PowerShell re-implementation on the same `.so`:

```text
$ powershell -NoProfile -File scripts/extract_strtab_relocs.ps1 binaries/prtouch_v3_wrapper.cpython-39.so out_ps.tsv
sections: .rodata 0x12be7c+33845; .data 0x145000+31724; .bss 0x14cbf0+9176; .rel.dyn @file 0x2158 (25496 bytes)
relocations of interest: 3140 / 3187
relAddend entries: 3140
probe lookup A=0x0014a2a8: present=True; B=0x0014a2ac: present=True
  addend A: 0x0014e318
  addend B: 0x0013189b
scanning vaddr 0x00144d00 .. 0x0014efc8
loop iters: 10418 ; ka-hit: 3138 ; both-hit: 1587 ; emitted: 1335
wrote 1335 entries -> out_ps.tsv
```

First reproduction signal, *before* the diff: both report **the same section geometry**
(`.rodata 0x12be7c+33845`, `.data 0x145000+31724`, `.bss 0x14cbf0+9176`), the **same
relocation count** (`3140 / 3187`), the **same scan range** (`0x00144d00 .. 0x0014efc8`),
and the **same emit count** (`wrote 1335 entries`). Two independently-written ELF parsers
agreeing on all four of those is already strong; but the count agreeing could in principle
hide *which* rows differ. So diff the content.

The Python writer forces `newline="\n"` (LF); PowerShell's `WriteAllLines` emits CRLF on
Windows — so a raw `cmp` will "differ at char 63" on the **line-ending convention only**,
which is *not* a finding about the extraction. The reproduction claim is about **row
content** (the recovered table), so normalize line endings and diff the content, then hash
both:

```text
$ diff <(tr -d '\r' < out_py.tsv) <(tr -d '\r' < out_ps.tsv) && echo "ZERO DIFFERENCES across all rows"
ZERO DIFFERENCES across all rows

$ tr -d '\r' < out_py.tsv | sha256sum
dfbfe9495833e3044eec4d2f0f19dbde69eb2d8afb41593821b2a50edf185f3c  -
$ tr -d '\r' < out_ps.tsv | sha256sum
dfbfe9495833e3044eec4d2f0f19dbde69eb2d8afb41593821b2a50edf185f3c  -

$ grep -c '^0x' out_py.tsv     # data rows, header excluded
1335
```

**Identical SHA-256 over the content of all 1,335 rows.** That hash is the certificate. It
says: every Ghidra address, every ELF address, every string offset, every length, and every
decoded byte produced by the Python parser is the same as the one produced by the PowerShell
parser — and since the two share no code, the ELF arithmetic *is right*. A spot-check of the
shared header and four real rows (identical in both outputs):

```text
# slot_addr_ghidra	slot_addr_elf	string_addr_elf	length	string
0x0015df9c	0x0014df9c	0x0012d348	39	PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR
0x0015d808	0x0014d808	0x0012f745	17	cmd_NOZZLE_CLEAR
0x0015df94	0x0014df94	0x0012ee93	22	cmd_NOZZLE_CLEAR_help
0x0015cfbc	0x0014cfbc	0x0012ecca	23	high_low_temp_leveling
```

These are the same `cmd_NOZZLE_CLEAR` and `high_low_temp_leveling` rows quoted in RE-301
ch.3 §5 — recovered identically by an extractor written in an entirely different language.
That is what "the ELF arithmetic is right" *looks like*.

> **Honesty note on the line endings.** The raw files are *not* byte-identical — they differ
> in CR bytes because the two languages' default file writers disagree on newline
> convention. RE-301 ch.3 §8 says "byte-for-byte identical (all 1,335 rows)," and that is
> exactly true **of the row content** (the thing being certified): same SHA-256 after the
> clerical CRLF/LF difference is removed. This is itself a small lesson in the same spirit as
> ch.1's address-space gotcha: **normalize the irrelevant encoding differences before you
> diff, or you'll declare a false disagreement over something that isn't a finding.** A CR
> byte is not ELF arithmetic.

---

## 6. The other end of the spectrum — when byte-repro is honestly DEFERRED

Reproduction is the gold standard, but not every finding is reproducible, and a Masters-level
report says so *out loud*. The string-tab table reproduces perfectly because it is a *pure*
function of bytes on disk. Contrast the most-honest non-reproduction in the same source file:
`get_bst_time`, whose numeric output could **not** be reproduced from captured data — and the
author refused to pretend otherwise. Verbatim,
`scratch/transcriptions/workflow_findings_2026-05-28.md:228-235`:

```text
**Byte-exact numeric reproduction DEFERRED (not achievable from captured data):** feeding
the formula the logged SRC/FTR waveforms gives ~2/380, because `get_bst_time` does
multi-stage **in-place mutation of pres_data** across its 10K lines — the rotation reads
an unlogged intermediate state, not the SRC/FTR snapshots. Full numeric closure would
require transcribing the entire 10,144-line pres_data pipeline; deemed not worth it
(the mainline port triggers on the MCU via trigger_analog, doesn't use get_bst_time).
Status: algorithm SPEC complete + corrected; output chain validated; numeric repro deferred.
```

This paragraph is the *negative space* that makes §5's certificate meaningful — it shows the
author applies reproduction as a real test that some findings *fail*, not a rubber stamp.
Dissect the honesty:

- **The spec is CLOSED, the numeric repro is DEFERRED — they are graded separately.** Exactly
  the ch.1 discipline: "Status: algorithm SPEC complete + corrected; output chain validated;
  numeric repro deferred" carries *three* sub-grades on one finding. The structure (argmin,
  atan de-rotation, K=1.2, trimmed-mean baseline — §3 of the source file) is solid; the
  *byte-exact numeric output* is not, and the report does not let the strong sub-grade
  launder the weak one.
- **The author quantifies the failure: `~2/380`.** Feeding the logged waveforms to the
  transcribed formula reproduces only ~2 of 380 probes. A weaker report would hide that. The
  Masters report *publishes the failed reproduction number* — `~2/380` — because the number is
  itself the evidence that repro was honestly attempted and honestly failed.
- **The author gives the *mechanism* of the failure, not an excuse.** The reason is specific
  and physical: `get_bst_time` does `multi-stage in-place mutation of pres_data` — so the
  rotation step reads an *unlogged intermediate state*, not the `SRC/FTR` snapshots that were
  captured. The inputs needed to reproduce the output were never on disk. This is the inverse
  of the strtab case: there, *everything* the procedure consumes (relocations, bytes) is on
  disk, so reproduction is trivial; here, the procedure consumes a transient in-memory state
  that the printer never logged, so reproduction is *impossible from the available data*.
- **The author justifies the cost decision.** `deemed not worth it (the mainline port triggers
  on the MCU via trigger_analog, doesn't use get_bst_time)`. The reproduction would cost
  transcribing 10,144 lines of pipeline, and the *port doesn't even use this path*, so the
  return is near zero. Deferring is an engineering decision, stated with its justification —
  not a quiet omission.

**The pairing is the lesson.** The strtab table (§5) and `get_bst_time` (here) are the two
poles of reproducibility. One is a pure byte-function → reproduces to identical SHA-256. The
other reads unlogged transient state → reproduces ~2/380 → DEFERRED. A trustworthy report
*reaches both verdicts by the same standard*, and labels which it got. Reproduction is not a
badge you award; it is a test you run, and sometimes report that it failed.

---

## 7. Diagram — the two halves: harvest, then reproduce

The chapter is two motions. Left: the *harvest* collapses 596 raw payloads to a deduped
finding set (one of whose findings is the strtab table). Right: the *reproduction test*
certifies the byte-reproducible findings — two independent extractors emit a 1,335-row TSV,
and a byte-diff of zero (identical SHA-256) certifies the ELF arithmetic. The `get_bst_time`
node hangs off the finding set as the pole that *cannot* be reproduced (DEFERRED).

```{mermaid}
flowchart TB
  subgraph HARVEST["Harvest & dedupe  (run wf_21d6d647-19d)"]
    direction TB
    RAW["596 raw payloads<br/>(scratch/apax_harvest.json)"]
    DD{"dedupe on (artifact, role)<br/>drop retries/truncations<br/>KEEP extraction≠verification"}
    FIND["deduped finding set:<br/>17 extractions + 15 verifications<br/>(verifier caught 6 errors)"]
    DOC["workflow_findings_2026-05-28.md<br/>(9 sections + port table + Unknowns)"]
    RAW --> DD --> FIND --> DOC
  end

  subgraph REPRO["Reproduction test  (the gold standard)"]
    direction TB
    SO["binaries/prtouch_v3_wrapper.cpython-39.so<br/>(the only shared input)"]
    V1["extractor v1 — Python<br/>extract_strtab_relocs.py"]
    V2["extractor v2 — PowerShell<br/>extract_strtab_relocs.ps1<br/>(no shared code)"]
    T1["out_py.tsv<br/>1,335 rows<br/>(both addr spaces)"]
    T2["out_ps.tsv<br/>1,335 rows<br/>(both addr spaces)"]
    DIFF{"byte-diff of row content<br/>(normalize CRLF/LF first)"}
    CERT["ZERO differences · identical SHA-256<br/>⇒ ELF arithmetic CERTIFIED"]
    SO --> V1 --> T1
    SO --> V2 --> T2
    T1 --> DIFF
    T2 --> DIFF
    DIFF --> CERT
  end

  DOC -. "the strtab table is ONE byte-reproducible finding" .-> REPRO
  FIND -. "get_bst_time: spec CLOSED but numeric repro DEFERRED (~2/380, reads unlogged state)" .-> DEFER["NOT byte-reproducible<br/>(honest endpoint)"]

  style CERT fill:#117733,color:#fff
  style DEFER fill:#D55E00,color:#fff
  style FIND fill:#0072B2,color:#fff
```

Read the figure as the chapter's claim: harvest reduces *quantity* (596 → 32) so the
findings are *readable*; reproduction maximizes *certainty* (two programs, one hash) so the
byte-reproducible findings are *unimpeachable* — and the dotted `DEFER` edge marks where that
certainty is honestly out of reach.

---

## 8. Recreate-anywhere recipe

The artifacts change per target; the two motions don't.

**A. Harvest & dedupe a fan-out**

1. **Tag the run.** Give every payload a single run id (`wf_…`) and persist the raw pile to
   one addressable file (here `scratch/apax_harvest.json`). Ore you can't trace back is ore
   you can't audit.
2. **Classify each payload by `(artifact, role)`.** The *artifact* is what it's about (a
   function, an algorithm); the *role* is what it is (extraction vs verification, or for
   other domains: claim vs check, sample vs replication). **Never dedupe on artifact alone**
   — that collapses a claim into its independent check and destroys the topology ch.1 needs.
3. **Keep one representative per `(artifact, role)`**, folding unique locators (line cites)
   from the duplicates into the survivor. Discard retries and truncated payloads.
4. **Audit independence by the error count.** If your verification role caught *zero*
   disagreements, it wasn't independent — re-check that extractions and verifications were
   produced separately (the "6 major errors" signature).

**B. Reproduce a byte-deterministic finding**

5. **Decide if the finding is reproducible at all.** Is it a *pure function of bytes/inputs
   you have on disk* (→ reproducible, like the strtab table) or does it consume *transient/
   unlogged state* (→ DEFER, like `get_bst_time`)? Answer this *before* you invest.
6. **Re-implement the procedure from the spec, in a different language, sharing no code.** A
   different language is best because it fails differently (integer widths, hashtable
   quirks, default I/O). A second author re-deriving the offsets is the minimum.
7. **Emit every derived quantity in the output** — every address space, every length, every
   decoded field — so the diff exercises all the arithmetic (§4c). A column you don't emit is
   arithmetic you don't certify.
8. **Normalize irrelevant encoding, then diff + hash.** Strip CRLF/LF, whitespace-only, and
   ordering differences that aren't part of the finding; then `diff` and compare SHA-256.
   Zero content differences = certificate.
9. **If reproduction fails, publish the failure honestly** — the number (`~2/380`), the
   mechanism (reads unlogged state), and the cost/benefit of closing it. Grade the spec and
   the numeric repro *separately*.

**What changes off-target.** A different format/arch changes the *parser* (64-bit doubles the
pointer fields; big-endian flips your `u32`; non-PIE reads pointers directly with no
relocations) but not the *reproduction discipline* — re-implement and diff regardless. For a
*non-deterministic* artifact (a network fuzzing run, an ML inference) "byte-identical" is the
wrong test; reproduce the *distribution* or a fixed-seed run instead. For findings that are
*readings* rather than computations (a semantic claim about what a flag does) you cannot
byte-reproduce at all — fall back to ch.1 triangulation (and ch.7's bench A/B), as the
`high_low_temp_leveling` arc does.

> **UPDATE (2026-05-29):** `high_low_temp_leveling` was later RESOLVED — and the *way* it
> resolved sharpens the point above rather than overturning it. It is still a *reading*, not a
> byte-reproducible computation, so byte-repro was correctly never the tool for it. But the
> channel that finally settled it was **not** the bench A/B this paragraph names — those runs
> saw nothing, for a reason now understood. The flag is a **probe-traversal-ORDER toggle** in
> `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`): the false arm runs a Y-major serpentine, the true
> arm transposes it to X-major *only when* `heater_bed.target_temp < 80` (`DAT_0015dbe0 =
> PyLong_FromLong(0x50)`, `Py_LT`), otherwise it `goto`s the identical false-arm code
> (`LAB_000e29a8`). A serpentine and its transpose visit the **same** (x,y) set, so the grid
> and regional snap are invariant to the flag — which is exactly why every bench A/B was blind:
> the only thing the flag changes is probe *visit order*, and that is outside everything
> `klippy.log` exposes. The resolving channel was an **exhaustive line-by-line read of both
> arms of the branch** — a channel the earlier arc had skipped. The transferable lesson, in
> this chapter's terms: a terminal verdict ("settle by bench A/B," `UNDETERMINED`) is
> provisional *with respect to method* — it states what the channels you exhausted cannot show,
> not that the answer is unknowable; revisit it when you gain a new tool, a new rule, or the
> patience for a read you skipped. (Full verified mechanism + excerpt: PhD Ch. 12 §7a; see also
> deliverable §10 item 7. The honest hold paid off: probe-order matched *neither* rejected
> story, so any confident guess would have shipped a third fabrication.)

---

## 9. Pitfalls

- **Deduping on artifact, collapsing the verification.** Merging the extraction of
  `get_bst_time` with its verification because "they're about the same function" destroys the
  exact independence ch.1 requires. *Symptom:* your verifier "caught 0 errors" and the deduped
  count has no extraction/verification split. *Fix:* dedupe key is `(artifact, role)`; keep both
  halves of every pair (the source kept `17 + 15`, not `17`).
- **Trusting self-consistency as if it were reproduction.** `strlen == n` filters garbage but
  cannot catch a *consistently* wrong base offset that happens to keep the length and string
  reads in sync. *Symptom:* "my parser's own check passes, so it's right." *Fix:* a parser
  checking itself is one source; only a second *independent implementation* (or a second
  evidence class) certifies the arithmetic.
- **Calling a re-run a reproduction.** Running the *same* script twice and getting the same
  output proves determinism, not correctness — it shares 100% of the code, so it shares 100%
  of the bugs. *Symptom:* "I ran it again and got 1,335 again." *Fix:* the second
  implementation must be *independently written* (different language is the gold standard);
  that is why the repo ships both `.py` *and* `.ps1`.
- **Declaring a false disagreement over encoding.** A raw `cmp` of the two TSVs "differs at
  char 63" purely because PowerShell wrote CRLF and Python wrote LF — a clerical artifact, not
  an arithmetic disagreement. *Symptom:* a diff that fails on line 1, column ~63, on otherwise
  identical-looking rows. *Fix:* normalize line endings (`tr -d '\r'`) before diffing; certify
  the *content* (same SHA-256), and note the encoding difference as the non-finding it is.
- **Diffing too few columns.** If you emit only `slot_addr_elf` and not `slot_addr_ghidra`, a
  bug in the `+0x10000` rebase would pass undetected. *Symptom:* a reproduction that "passes"
  but a downstream Ghidra paste lands on the wrong global. *Fix:* emit every derived address
  space and field; the diff is only as strong as the columns it sees (§4c).
- **Rubber-stamping a non-reproducible finding.** Claiming "reproduced" for something that
  reads transient state you never logged. *Symptom:* a confident numeric claim with no diff
  behind it. *Fix:* the `get_bst_time` discipline — if the inputs aren't on disk, the honest
  status is DEFERRED, with the failure number and mechanism stated.

---

## 10. Exercise

You have both extractors and the `.so`.

1. **Reproduce the certificate.** Run `scripts/extract_strtab_relocs.py` and
   `scripts/extract_strtab_relocs.ps1` on
   `binaries/prtouch_v3_wrapper.cpython-39.so`, producing two TSVs. Confirm each emits
   **1,335** data rows (`grep -c '^0x'`). Normalize line endings and diff the contents;
   confirm **zero differences across all 1,335 rows** and identical SHA-256. You have just
   re-derived this volume's strongest correctness result with your own hands.

2. **Argue the strength gap.** In one paragraph, explain *why the byte-identical reproduction
   is a stronger correctness claim than the self-consistency (`strlen == n`) test alone.*
   (Answer sketch: self-consistency is the parser checking *itself* — a parser that reads the
   length and the string with the *same* wrong base offset can still satisfy `strlen == n` and
   emit a coherent-but-wrong row; the check shares the bug. The PowerShell re-implementation
   shares *no code* with the Python one — different language, different integer types,
   different I/O — so the only way both emit the same 1,335 rows is if both performed the ELF
   arithmetic correctly. Two independent implementations cannot share a bug they don't share
   the code for; their agreement to the byte therefore certifies the arithmetic, which
   self-consistency alone cannot.)

3. **Break one extractor on purpose and watch the diff catch it.** Copy the `.ps1`, change the
   Ghidra rebase from `$addA + 0x10000` to `$addA + 0x20000` (one wrong constant), re-run, and
   diff against the Python output. Confirm that **only the `slot_addr_ghidra` column diverges**
   (all 1,335 rows) while `slot_addr_elf`, `string_addr_elf`, `length`, and `string` still
   match — demonstrating §4c's point that emitting both address spaces makes the diff catch a
   rebase bug that emitting one would have hidden.

4. **Classify a finding's reproducibility.** Without running anything, decide for each of these
   whether byte-exact reproduction is *achievable from on-disk data* (→ reproduce) or *DEFERRED*
   (→ explain why), using the §6 test: (a) the strtab table; (b) `get_bst_time`'s numeric output
   from logged `SRC/FTR` waveforms; (c) the `high_low_temp_leveling` gate role
   (§5c of the source file). (Answer sketch: (a) pure byte-function → reproducible; (b) reads
   unlogged in-place-mutated state → DEFERRED, ~2/380; (c) a *semantic* claim about behavior,
   not a computation → not byte-reproducible at all, settle by bench A/B per ch.1/ch.7.)
   *(2026-05-29: classification (c) still holds — it is a reading, never byte-reproducible. But
   note the resolution: bench A/B was blind because the flag only changes probe **visit order**,
   which `klippy.log` does not expose; what actually settled it was an exhaustive read of both
   branch arms — i.e. a different reading channel, not a different reproduction. See §8's update
   coda and PhD Ch. 12 §7a.)*

> **Checkpoint:** you can now take a fan-out's worth of raw payloads, harvest them down to a
> deduped, independence-preserving finding set (with a run id you can audit back to), and you
> can apply the gold-standard verification — an independent re-implementation that agrees
> byte-for-byte — to any finding that is a deterministic function of bytes on disk, while
> honestly DEFERRING the ones (like `get_bst_time`) that read state you never logged. Next:
> turning these verified findings into a faithful re-implementation on a clean host.
