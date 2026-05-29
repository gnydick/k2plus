# RE 201 · Chapter 11 — Two Sources or It's a Hypothesis: Triangulation Discipline for Static Claims

> **Objective.** After this chapter you can *grade your own static-analysis claims* by
> the project's evidence rule — **CONFIRMED** (two independent sources agree) vs
> **HYPOTHESIS** (a single source) — and you can structure a writeup so that **every
> numeric and symbolic claim cites the file that backs it**, explicitly marking what
> only the binary can tell you, what only the datasheet can, and what only the host
> config can. You'll consolidate the whole volume by re-deriving the CS1237
> identification as a *six-source convergence*, watch one place where a single observed
> byte (`0x3C`) overruled a plausible reading, and watch one place where two MCU
> dictionaries *looked* like proof of ownership and weren't.

---

## 1. Concept

Everything you have done in this volume — parsing the ELF header (ch.1), decoding the
ISA and calling convention (ch.2), reading struct offsets out of decompiled code (ch.3),
mining the Klipper data dictionary (ch.4), identifying command handlers (ch.5) — is a
machine for producing **hypotheses**. A decompiler tells you `iVar4 = 0x1b`. That is a
*reading*, not a fact about the world. The chip really does clock 27 times only when a
*second, independent* source says so too.

The transferable principle is uncomfortable for people who like reading code: **static
analysis alone cannot confirm a claim about runtime behaviour.** It can only confirm
claims about the *bytes* ("the immediate at this offset is `0x1b`"). To promote a
byte-level reading into a behaviour-level fact you need a second witness from a
*different epistemic lane* — a lane that could have disagreed:

- **decomp + datasheet** — the binary emits `0x65`; the CS1237 datasheet says `0x65`
  *means* WRITE-register. Two lanes: one is "what the code does," the other is "what the
  hardware spec says that does."
- **decomp + data dictionary** — the binary has a command-format string; the MCU's own
  self-describing dict lists the same command with the same parameter types.
- **decomp + host config** — the firmware reads a config byte; a real `printer.cfg` on
  the device sets that byte to a real value with an inline comment.
- **decomp + an independent re-implementation that matches byte-for-byte** — you rebuild
  the extractor in a second language and get the same output (the golden rule from
  RE 101, used in RE 301 ch.3 §8).
- **decomp + prior independent RE** — a different analyst's decompile of the same routine
  shows the same constants.

The skill is not the cleverness of any one reading; it is the **bookkeeping**. Three
habits, enforced on every claim:

1. **Tag the confidence.** The project's canonical grade vocabulary is exactly six labels:
   **CONFIRMED** (≥2 independent sources agree), **INFERRED** (structure confirmed, exact
   constant/semantic not byte-verified), **HYPOTHESIS** (a single source), **CORRECTED** (a
   prior reading overturned by new evidence), **RESOLVED** (an item that was open and is now
   closed with a cited answer), and **DEFERRED** (deliberately not pursued on this pass).
   This chapter foregrounds the CONFIRMED ↔ HYPOTHESIS axis because it is the one that
   separates fact from guess; the others record *history and intent*. The project's own
   transcription notes use exactly this convention — "CONFIRMED = both agents agree +
   line-cited; INFERRED = structure confirmed, exact constant/semantic not byte-verified"
   (`scratch/transcriptions/workflow_findings_2026-05-28.md:9-11`). (Compound labels you'll
   see in deliverables — "PARTIALLY RESOLVED" — are just RESOLVED on one facet with a
   residual HYPOTHESIS on another, as §8 shows.)
2. **Cite the evidence file inline**, with a line range, next to the claim — so a
   reviewer can re-open the byte you read. The deliverable does this with a one-letter
   *evidence key* (`[GH]`, `[DS]`, `[CFG]`, …) defined once at the top
   (`deliverables/prtouch_v3.md:14-25`) and stamped after every assertion.
3. **Keep a non-empty Unknowns section.** What you could *not* confirm is part of the
   result, not an embarrassment to hide. An RE writeup with an empty Unknowns section is
   lying about its own coverage.

This chapter is the capstone of RE 201: it takes the artifacts the earlier chapters
taught you to read and shows the *discipline* that turns them into defensible claims.

---

## 2. What "independent" means — and why it's the whole game

The rule is "*two independent* sources," and the load-bearing word is **independent**.
Two readings of the same decompiled function are not two sources; they are one source
read twice. The test is: **could the second source have disagreed with the first for a
reason unrelated to the first?** If yes, agreement is informative. If no, you have
fooled yourself.

The cleanest negative example in this project is a self-inflicted one, preserved on
purpose as a teaching scar. An early draft of the MCU chapter wrote:

```text
> **CORRECTION (the golden rule biting back).** An earlier draft of this chapter
> listed the commands as `config_cs1237` / `query_cs1237` / `cs1237_data` and called
> them "confirmed from the chip's own self-description." **That was wrong** — those
> are the names *my mainline port* invented (modeled on Klipper's `hx71x` sensor),
> not Creality's. Pulling the *actual* dict (above) shows Creality never exposed a
> generic "cs1237" sensor at all; the CS1237 is baked directly into the
> `prtouch_pres` command family. This is precisely the anti-pattern from Chapter 0:
> *mirroring your own re-implementation back as if you'd derived it from the binary.*
> Ground truth — the dict — is what caught it.
```

*(verbatim, `course/04_mcu_and_cs1237.md:30-38`)*

Dissect the failure, because it is the most common one in RE. The "two sources" were
(a) the author's mainline re-implementation, which *named* the commands
`config_cs1237`/`query_cs1237`, and (b) the author's own write-up, which repeated those
names. These are **not independent**: source (b) was *derived from* source (a). They
could not disagree, because one was a copy of the other. The illusion of confirmation
came entirely from the names appearing in two files. The genuinely independent source —
the MCU's own data dictionary, which the firmware build emits and the host consumes —
had never been consulted; when it finally was, it showed the real command family is
`config_prtouch_pres` / `start_prtouch_pres` / `read_prtouch_pres`, with no `cs1237`
sensor at all. (This same correction is retold against the published dict in Ch. 4 §3's
golden-rule callout, `04_klipper-data-dict.md:292-303`; the verbatim CORRECTION block
above is preserved from the source notes, `course/04_mcu_and_cs1237.md`.) The re-impl
names were a hypothesis wearing a CONFIRMED badge.

The fix is procedural, not cleverness: **a claim's two sources must come from two
different production processes.** The decompiler and the datasheet were produced by
different organizations for different reasons; they cannot collude. Your port and your
prose were produced by the same person in the same week; their agreement is worthless.
Keep this picture in mind for the rest of the chapter — every "CONFIRMED" below earns
the tag only because the witnesses are genuinely independent.

---

## 3. The model claim — six independent sources for "the part is a CS1237"

The flagship CONFIRMED claim of the whole deliverable is the chip identification. It is
worth studying *as a literal triangulation table* because the author did the bookkeeping
in the open — six numbered sources, each tagged, before the conclusion is stated:

```text
## 4. Load-cell ADC — CS1237 (HX711 is a build-time fallback)

**Conclusion: the active K2 Plus part is the Chipsea CS1237** (24-bit, register-configured,
2-wire). Six independent sources agree:
1. `[GH]` `pres_csx_w_cfg@00010154` emits 7-bit opcode **`0x65`**; `pres_csx_r_cfg@000103e8`
   emits **`0x56`** — the exact CS1237 WRITE/READ register opcodes `[DS]`.
2. `[GH]` symbol/function names `pres_csx_w_cfg`/`pres_csx_r_cfg` = write/read a **config
   register**, which HX711 does not have.
3. `[CFG] pres_cfg_regs: 60` with the inline note `60(1280/128) 44(640/128)` = CS1237 config
   register selecting sample-rate / PGA gain.
4. `[STR]:248` error `"The GPIO port of the ADC or CS1237 must be specified."`
5. `[CFG]` toggle `pres_use_hx711` (default not set on F008) and generic `pres_adc%d_pin`.
6. `[PRIOR]` decomp shows the same `0x65`/`0x56` (independent decompile).
```

*(verbatim, `deliverables/prtouch_v3.md:149-161`)*

Notice the *form* of this paragraph before you read its content. The conclusion is stated
once, in bold; then **six numbered lines, each carrying its evidence tag** (`[GH]`,
`[CFG]`, `[STR]`, `[PRIOR]`) so a reviewer can open the exact file. This is what "cite the
file inline" looks like in practice. Now classify each source by *epistemic lane* — that
is what makes them count as independent:

| # | Source (tag) | Lane it speaks from | Could it have disagreed? |
|---|---|---|---|
| 1 | decomp opcode `0x65`/`0x56` (`[GH]`) | what the **code emits** | yes — the byte could have been anything |
| 2 | symbol names `pres_csx_w_cfg` (`[GH]`) | what the **author named it** | yes — a register write implies a register exists |
| 3 | `pres_cfg_regs: 60` + note (`[CFG]`) | what the **device is configured to** | yes — a real on-disk value |
| 4 | error string "…or CS1237…" (`[STR]`) | what the **author wrote in prose** | yes — they named the part |
| 5 | `pres_use_hx711` toggle (`[CFG]`) | what the **alternative path is** | yes — implies CS1237 is the *non*-HX711 path |
| 6 | prior RE shows same `0x65` (`[PRIOR]`) | a **different analyst's** decompile | yes — could have read a different byte |

Six lanes, six chances to disagree, zero disagreements. Compare that to §2's failure,
where the "two" sources were one process copied. *This* is what a CONFIRMED claim looks
like when the bookkeeping is honest.

### The landmark behind source #1 — read the actual byte

Source #1 is a decomp reading, so it is a *byte-level* claim ("the immediate is `0x65`"),
not yet a behaviour claim. Here is the byte, verbatim, in `pres_csx_w_cfg` — the opcode
loop that source #1 points at:

```c
  uVar5 = gpio_out_setup((char)pr_pres.sdx_pin_val[ch],0);
  pr_pres.sdo_pin[ch].pin = uVar5;
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    j_4 = 10;
    do {
      j_4 = j_4 - 1;
    } while (j_4 != 0);
    gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x65 << (uVar3 & 0xff)) << 0x19) >> 0x1f);
    j_5 = 10;
    do {
      j_5 = j_5 - 1;
    } while (j_5 != 0);
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_6 = 10;
    do {
      j_6 = j_6 - 1;
    } while (j_6 != 0);
    uVar3 = uVar3 + 1;
  } while (uVar3 != 7);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c:72-92`)*

Read it the way ch.3 taught: the data line is switched to **output**
(`gpio_out_setup`, line 72), then the loop shifts `0x65` out **MSB-first, one bit per SCK
pulse**, for `uVar3 != 7` iterations — **7 bits**, the CS1237 command-word width. The
decompiler is certain about the *byte*: it is `0x65`, and it is clocked 7 times. What the
decompiler **cannot** tell you is that `0x65` *means* "write the config register" — that
meaning lives only in the datasheet (`[DS]`, source #1's other half). Two lanes, and the
claim "this is a CS1237 register write" needs both. The eight-bit `cfg_regs` write that
follows (the `while (uVar3 != 8)` loop a few lines down, lines 104–121 of the same file)
is the payload — and *that* byte is the subject of §5.

> **What only each lane can tell you.** This is the heart of the chapter, so name it
> explicitly:
> - **Only the binary** can tell you the opcode is `0x65` and it is clocked 7 times. The
>   datasheet doesn't know what *this* firmware emits.
> - **Only the datasheet** can tell you `0x65` = WRITE-register and that the part is
>   24-bit with SPEED/PGA fields. The binary never spells "CS1237."
> - **Only the host config** can tell you the *deployed* value is `60` and that an HX711
>   fallback exists but is off. The binary supports both paths; the config picks one.
>
> A claim that crosses lanes ("the firmware configures a CS1237 for 1280 SPS / gain 128")
> is only as strong as the *weakest* lane it rests on — and is CONFIRMED only when at
> least two lanes independently support it.

---

## 4. The second landmark behind the read — the 27-clock sample

Source #1 above is the *register-write* path. The everyday path is the **sample read**,
and it carries its own CONFIRMED claim — "a normal read is 27 SCK pulses" — that again
needs two lanes. Ch. 7 §2 read this loop's *geometry* in full (the 24 + 3 clock split, the
`>> 3`, the bit-23 sign-extend); here we re-read it through the *grading* lens, tagging each
landmark as a byte-level fact (one lane) or a behaviour fact (needs two). The read loop,
verbatim:

```c
  if (pr_pres.use_adcx == 0) {
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_1 = 10;
    do {
      j_1 = j_1 - 1;
    } while (j_1 != 0);
    iVar4 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
    if (iVar4 != 0) {
      uVar5 = pr_pres.buf_pres.dly_tick[ch];
      uVar3 = timer_read_time();
      if (uVar5 < uVar3) {
        uVar3 = uVar3 - uVar5;
      }
      if (uVar3 < 600000) {
        return 0x80000000;
      }
    }
    uVar2 = timer_read_time();
    j_2 = 10;
    pr_pres.buf_pres.dly_tick[ch] = uVar2;
    do {
      j_2 = j_2 - 1;
    } while (j_2 != 0);
    iVar4 = 0x1b;
    uVar3 = 0;
    do {
      gpio_out_write(pr_pres.clk_pin[ch].pin,1);
      j_3 = 10;
      do {
        j_3 = j_3 - 1;
      } while (j_3 != 0);
      uVar5 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
      uVar3 = uVar3 * 2 + (uVar5 & 1);
      gpio_out_write(pr_pres.clk_pin[ch].pin,0);
      j_4 = 10;
      do {
        j_4 = j_4 - 1;
      } while (j_4 != 0);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    uVar2 = uVar3 >> 3;
    if ((int)(uVar3 * 0x20) < 0) {
      return uVar2 | 0xff000000;
    }
  }
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c:19-63`)*

Walk the landmarks the way the volume taught, and note for each whether it is a
*byte-level* fact (one lane) or a *behaviour* fact (needs two):

1. **DRDY wait + timeout.** Pull SCK low, read the data line; if it's still high, compare
   `timer_read_time()` against the last tick and bail with `0x80000000` if more than
   `600000` ticks elapse (line 32). *Byte-level:* the constant is `600000`. *Behaviour:*
   "≈ 5 ms at 120 MHz" requires a **second** source — the clock frequency, which comes
   from the dict (`[NOZ]`, `gd32f303xb` CLOCK_FREQ 120 MHz, `deliverables/prtouch_v3.md:142`),
   not from this file. The deliverable correctly writes it as "**600000 ticks (~5 ms
   @120 MHz)**" (`deliverables/prtouch_v3.md:171`) — the tick count is decomp, the
   millisecond gloss is decomp+dict.
2. **`iVar4 = 0x1b;`** (line 42) → the loop counter is **27**. This is the single most
   cited constant in the protocol doc. *Byte-level* from `[GH]`; promoted to the
   *behaviour* claim "27 SCK pulses = 24 data + 3 trailing config clocks" only when the
   datasheet's read framing agrees — and `mainline_klipper/docs/cs1237_protocol.md:55`
   independently titles the operation "**Normal sample read (27 SCK pulses total)**" and
   splits it 24 + 3 (`cs1237_protocol.md:60-65`). Decomp + datasheet = CONFIRMED.
3. **`uVar2 = uVar3 >> 3;`** (line 59) — drop the 3 trailing clocks to recover the 24-bit
   value. The `>> 3` is the structural twin of "27 = 24 + 3": the same two lanes confirm
   it.
4. **Sign-extend.** `if ((int)(uVar3 * 0x20) < 0)` tests bit 23 (shift left 5 makes bit
   23 the sign bit) and ORs `0xff000000` (lines 60-61) — the datasheet's "24-bit signed,
   MSB-first" framing is the second lane.
5. **The `else` branch (`use_adcx != 0`, lines 64-75)** reads the GD32 *internal* ADC
   instead. This is the structural proof that the CS1237 path is *one of two* — exactly
   what host-config source #5 (`pres_use_hx711` / `pres_adc%d_pin`) says from the other
   lane.

Every behaviour claim here is a *pair*: a byte from `[GH]` and a meaning from `[DS]` (or a
frequency from the dict). Pull either lane and the claim drops to HYPOTHESIS.

---

## 5. When one observed value outweighs a plausible reading — `0x3C`

Triangulation is not democracy; sources are not equal. A *measured* value from the device
can overrule a *plausible reading* of a spec, because the device is ground truth and the
reading is interpretation. This is exactly what happened with the config byte, and it is
the most instructive single episode in the volume.

The CS1237 config register packs four fields into one byte. The author's first
re-implementation placed them one bit too high — SPEED at bits [6:5], PGA at [4:3]. In
isolation that layout *looks* fine; nothing in a lone decomp reading contradicts it. Then
three real values were read off the live printer:

```text
My first re-implementation shifted everything one bit too high (SPEED at [6:5], PGA
at [4:3]). It *looked* fine in isolation. Then we read three real `pres_cfg_regs`
values off the live printer: **60 (0x3C), 44 (0x2C), 56 (0x38)** for 1280/128,
640/128, 1280/64. Decode with the *correct* layout:

```
0x3C = 0011 1100 → SPEED=11(1280) PGA=11(128) ✓
0x2C = 0010 1100 → SPEED=10(640)  PGA=11(128) ✓
0x38 = 0011 1000 → SPEED=11(1280) PGA=10(64)  ✓
```

My buggy encoder would have produced `0x78` for 1280/128 — wrong rate *and* gain.
```

*(verbatim, `course/04_mcu_and_cs1237.md:99-110`)*

Here is the discipline lesson. The buggy [6:5]/[4:3] layout was a single-source
HYPOTHESIS dressed as a fact — it had never been tested against a value the device
actually uses. The three observed bytes are a **second, decisive lane**: only the layout
SPEED@[5:4], PGA@[3:2] is consistent with *all three* of `0x3C`, `0x2C`, `0x38`
simultaneously (`mainline_klipper/docs/cs1237_protocol.md:43-46`). One value (`0x3C`)
already strains the wrong layout (it would have to be produced as `0x78`); three values
in a system of constraints kill it outright. The deliverable records the resolved decode
with the matching inline note as a second witness:

```text
**`cfg_regs=60` bit decode (RESOLVED, see `mainline_klipper/docs/cs1237_protocol.md`):**
`0x3C = 0b00111100` per the CS1237 datasheet's register layout —
REFO(bit7)=0, SPEED(bits6:5)=11 → 1280 SPS, PGA(bits4:3)=11 → gain 128,
CH(bits2:1)=00 (single-channel), bit0=0 (reserved). Matches the `[CFG]`
inline note "60(1280/128) 44(640/128) 56(1280/64)" exactly.
```

*(verbatim, `deliverables/prtouch_v3.md:180-184`)*

The transferable rule: **when a measured device value contradicts a plausible reading of
a spec, the measurement wins** — and you go back and find which lane you over-trusted.
The plausible reading was never confirmed; it was a hypothesis that *felt* like a fact
because it was internally consistent. Internal consistency is not triangulation. A second
lane that *could have agreed and instead disagreed* is the only thing that settles it.

> Note the tag on the bit-decode label: **RESOLVED**, not "obvious." The author treats the
> corrected layout as a finding with a citation, not as something they always knew. That
> humility is the bookkeeping working.

---

## 6. When two sources look like proof and aren't — presence ≠ ownership

Now the subtler trap, and the one that catches careful people: two *genuinely
independent* sources can agree and still not prove the claim you think they prove, if both
sources answer a **different question** than the one you're asking.

The claim under test: *"the load cell (`pres`) runs on the nozzle MCU."* The tempting
evidence: the `prtouch_pres` command family appears in the nozzle MCU's data dictionary
(`[NOZ]`) **and** in the main MCU's dictionary (`[MCU]`). Two independent dicts, both
listing the command — surely that's CONFIRMED? No. Read what the deliverable says:

```text
### Ownership (which MCU runs which object)
The full command set is compiled into BOTH GD32 firmwares (`[NOZ]` ≈ `[MCU]`), so *presence
≠ ownership*. The host binds each object to an MCU via its config pins:
- **pres → nozzle MCU** (`gd32f303xb`, CLOCK_FREQ 120 MHz, `[NOZ]`): `[CFG]` pins are
  `nozzle_mcu:*`. The CS1237 is on the nozzle board.
- **step → main MCU** (`gd32f303xe`, 120 MHz, `[MCU]`): `[CFG] step_swap_pin: !PC7` (no prefix).
```

*(verbatim, `deliverables/prtouch_v3.md:138-143`)*

The two dicts *do* agree, and they *are* independent — but they answer **"was this module
compiled into this firmware?"**, not **"is the sensor wired to this MCU?"** Klipper flashes
the same build to both GD32 parts, so the command family is present in both regardless of
where the hardware lives. The MCU chapter states the diagnosis in one line:

```text
A command existing in a dict means the *firmware was built with that module*, not
that the sensor is wired to that chip. What actually binds the load cell to the
nozzle MCU is the **pin's MCU prefix in the host config** (`nozzle_mcu:…`),
cross-checked on hardware (Ch. 12).
```

*(verbatim, `course/04_mcu_and_cs1237.md:53-56`)*

The resolution is a **third source from the lane that actually answers the ownership
question**: the host config's pin prefix. The active `[prtouch_v3]` declares
`pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14`
(`deliverables/prtouch_v3.md:144-147`) — the `nozzle_mcu:` prefix *binds* the pins to a
specific MCU, which the dict presence never could. That is what promotes
`pres → nozzle MCU` to CONFIRMED.

The discipline lesson: **before counting two agreeing sources as confirmation, ask what
question each source is actually answering.** Two dicts answering "is it compiled in?"
agree trivially and tell you nothing about wiring. The presence-not-ownership trap is the
mirror image of §2's failure — there, two sources were secretly the *same* process; here,
two sources are genuinely independent but secretly the *wrong question*. Both produce a
fake CONFIRMED. The cure for both is the same: name the lane and name the question before
you tally the votes.

### Contrast — a claim that *is* two-source on the same kind of artifact

To show the dict can be a legitimate second source when the question matches, look at the
protocol-signature claim in §3 of the deliverable:

```text
Authoritative signatures from `[SRC]:21-32` (identical in `[NOZ]`/`[MCU]` dicts). Three MCU
sub-objects: **pres** (load cell), **step** (synchronised X/Y/Z), **apax** (extruder-related).
```

*(verbatim, `deliverables/prtouch_v3.md:106-107`)*

Here the question is "**what are the command names and parameter types?**" — and for *that*
question the source shim `[SRC]` (the `DECL_COMMAND` strings) and the inflated dicts
`[NOZ]`/`[MCU]` are two independent lanes that *do* answer it. "Identical in `[NOZ]`/`[MCU]`
dicts" is a legitimate CONFIRMED for *signatures*, even though the very same `[NOZ]`≈`[MCU]`
identity was a **trap** for *ownership*. Same artifacts, different question, opposite
verdict. That is the entire chapter in one comparison: a source's value depends on the
question, not on how authoritative it feels.

---

## 7. The grading rubric in practice — what the verifier caught

The CONFIRMED/HYPOTHESIS discipline is not just for the final writeup; it is a *process*
you run while extracting. The project's multi-agent extraction did exactly this: one agent
extracts an algorithm, a second agent adversarially verifies it against the same annotated
decomp, and only line-cited agreement earns CONFIRMED. The header of the findings file
states the rubric and the score:

```text
Source: multi-agent extraction + adversarial verification over the
ground-truth-annotated decomp (`evidence/2026-05-28_ghidra_prtouch_v3_so_*_annotated/`).
Run `wf_21d6d647-19d`; raw harvested payloads in `scratch/apax_harvest.json`
(596 payloads → 17 extractions + 15 verifications, deduped). The verifier
caught **6 major errors** in the first-pass extractions; the *corrected*
algorithms below reflect the verifier's findings where they conflict with the
extraction. Confidence tags: CONFIRMED = both agents agree + line-cited;
INFERRED = structure confirmed, exact constant/semantic not byte-verified.
```

*(verbatim, `scratch/transcriptions/workflow_findings_2026-05-28.md:1-11`)*

Six errors caught by a second pass over the *same* decomp is the empirical answer to "why
isn't one careful reading enough?" A first-pass reading of a 27,874-line function
(`cmd_AUTO_APAX`, `workflow_findings_2026-05-28.md:14`) gets the *structure* right and the
*orientation of operators* wrong. Watch a representative correction:

```text
AUTO_APAX[2/5]: monotonicity do/while loops while `a_i <= b` (exits when `a_i > b`),
NOT the inverse the first pass wrote. AUTO_APAX[5/5]: `FUN_0002e468` is a subscript
helper, NOT PyNumber_Subtract; `down_cnt` uses the list `ob_size` (len) slot.
```

*(verbatim, `scratch/transcriptions/workflow_findings_2026-05-28.md:51-53`)*

Both errors are single-source readings that *looked* right: a loop direction guessed from
shape, a helper guessed from its position. The second pass — a genuinely independent lane,
because it re-derives rather than copies — flipped both. And notice the **INFERRED** tag is
not a failure state; it is an honest middle: "structure confirmed, exact constant not
byte-verified." The trigger-window write-up uses it precisely: "Min-max feature scaling
(**CONFIRMED** structure; min/max **INFERRED**)"
(`scratch/transcriptions/workflow_findings_2026-05-28.md:65-67`). The *shape* of the math
is two-source; the *exact* min/max operands were not byte-pinned, so they stay INFERRED
rather than being silently promoted. **Granular tagging — confirming the structure while
flagging the constant — is more honest than an all-or-nothing CONFIRMED.**

---

## 8. The mandatory non-empty Unknowns section

The final piece of the discipline is structural: **the writeup must end with what you
could not confirm.** This is not optional politeness — in this project it is enforced
(`CLAUDE.md`: "The `Unknowns` section is mandatory and must be non-empty unless the
subsystem is genuinely fully mapped"). The deliverable's §10 is the model. Even items that
were eventually *resolved* keep their resolution history and their residual:

```text
## 10. Unknowns

1. **apax semantics** — RESOLVED (see §6b): load-cell dynamic Pressure-Advance calibration.
   /* … apa_limt / apax_sys_pavl / apax MCU placement, all RESOLVED with citations … */
   - **`CUT_CONT` arg** — PARTIALLY RESOLVED. Format string
     `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` `[STR]` confirms it's an integer gcode arg
     to `AUTO_APAX`. Decomp anchor points
     (`FUN_0011a248@0011a248.c` L1003/1053/1108/1158) show `CUT_CONT`'s string value
     written into the result-buffer offsets `local_48[iVar9+3]` and `local_34[0]`
     /* … */ HYPOTHESIS:
     `CUT_CONT` = number of extrusion "cuts" (priming passes) to perform per PA
     candidate; default 0 → single pass. v1 prtouch.py has no apax precedent to
     cross-check against.
```

*(verbatim excerpts, `deliverables/prtouch_v3.md:410-444`; intervening resolved sub-items elided)*

Read the *grammar* of that entry, because it is the template for honest endpoints:

1. **A confidence verb leads every item.** RESOLVED / PARTIALLY RESOLVED / HYPOTHESIS —
   never an unmarked assertion. `CUT_CONT` is "PARTIALLY RESOLVED": one fact about it *is*
   two-source ("it's an integer gcode arg" — confirmed by the `[STR]` format string *and*
   the decomp anchor points), while the *meaning* ("number of priming passes") is openly
   tagged **HYPOTHESIS**.
2. **The single source is named.** The HYPOTHESIS rests on the name plus the buffer-offset
   pattern — one lane (`[GH]` decomp shape). The author even names *why* a second lane is
   missing: "v1 prtouch.py has no apax precedent to cross-check against." Stating the
   *absence* of a second source is itself part of the discipline.
3. **The residual is explicit.** The section closes (`deliverables/prtouch_v3.md:445-446`)
   with "the host PA-search math … line-by-line — annotated decomp is the source of truth
   at the giant-function scale," i.e. what would close the gap.

> **UPDATE (2026-05-29) — the missing lane was inside the binary all along.** `CUT_CONT`
> is now **RESOLVED** (deliverable §10.1; findings §1). It relays to `self.run_cont`
> (`gcmd.get_int('CUT_CONT', default=self.run_cont)`, read `FUN_0011a248` L932, stored
> L1214; cdef instance attr `FUN_00019410` L320; config key `apax_run_cont`), a **scalar
> integer = the number of extrusion/measurement passes** — consumed as `range(self.run_cont)`
> (L18913 → L18955) whose loop body issues `run_script_from_command` + the extruder `M82`
> (`DAT_0015ee50`) + wait_moves per pass, also `range(ceil(self.run_cont / k))` (L14060/L14096),
> and reported as `run_cnt=%d` (L9301/L27035). The "number of passes" reading the chapter
> filed as **HYPOTHESIS** turned out essentially right — but for a reason that re-teaches §2's
> independence rule from the other direction. Re-read item 2 above: the author named *why* the
> second lane was missing — "v1 prtouch.py has no apax precedent." That is true, and it is
> **not the same as "only one lane."** The grade was right *for the question it was answering*
> (no external/historical precedent), but it conflated "no precedent across versions" with "no
> second witness anywhere." A value's **consumption sites are an independent triangulation lane
> from its definition site**, even when both live in the same binary: the `gcmd.get_int` relay
> *defines* `CUT_CONT`, while `range(run_cont)`, the `M82` per-pass loop, the `range(ceil(...))`
> division, and the `run_cnt=%d` report *consume* it — and they could have disagreed with the
> "pass count" reading (a stride, a flag, a list length would each drive those sites differently).
> They didn't; they all only make sense if the value is a scalar pass count. That convergence,
> entirely within the decomp, is the second lane that promotes the meaning to CONFIRMED. The
> 1-lane HYPOTHESIS grade was the correct snapshot of what had been *looked at* then; the lesson
> is that "no second source" is itself a claim you must keep testing — count your lanes before
> you conclude you have only one. (For the analogous reopening of a verdict that matched *neither*
> rejected story, see PhD Ch.12 §7a.)

An RE writeup with an empty Unknowns is making the §2 mistake at document scale: claiming
total coverage it did not earn. A *non-empty* Unknowns with confidence verbs is the
deliverable telling the truth about its own edges. The capstone exercise (§11) ends by
asking you to take one of these and propose the experiment that would close it — the
hand-off from RE 201's static discipline to RE PhD's bench design (RE PhD ch.2, designing
an experiment that isolates one variable).

---

## 9. Diagram — the triangulation matrix

Rows are claims; columns are evidence lanes. A cell is marked where that lane supports the
claim. CONFIRMED requires **≥2 marked cells in independent lanes answering the same
question**; the ownership row is flagged because two of its cells answer the *wrong*
question (presence, not wiring) and the verdict comes from the host-config lane.

```{mermaid}
flowchart TB
  subgraph LEGEND["evidence lanes (columns)"]
    direction LR
    L1["decomp .o<br/>[GH]"]
    L2["datasheet<br/>[DS]"]
    L3["MCU dict<br/>[NOZ]/[MCU]"]
    L4["host config<br/>[CFG]"]
    L5["bench value<br/>(observed 0x3C/0x2C/0x38)"]
    L6["prior RE<br/>[PRIOR]"]
  end

  subgraph M["claim × lane — ✓ = lane supports"]
    direction TB
    R1["<b>part is CS1237</b><br/>[GH] 0x65/0x56 ✓ · [DS] opcodes ✓ · [CFG] pres_cfg_regs/pres_use_hx711 ✓<br/>· [STR] 'CS1237' string ✓ · [PRIOR] same 0x65/0x56 ✓ → <b>CONFIRMED (6 lanes)</b>"]
    R2["<b>cfg byte layout SPEED@5:4 / PGA@3:2</b><br/>[DS] register table ✓ · bench 0x3C/0x2C/0x38 ✓ (overruled the [6:5]/[4:3] guess)<br/>· [CFG] inline note '60(1280/128)' ✓ → <b>CONFIRMED — measurement broke the tie</b>"]
    R3["<b>normal read = 27 SCK clocks</b><br/>[GH] iVar4=0x1b ✓ · [DS]/protocol-doc '24+3' ✓ → <b>CONFIRMED (decomp + datasheet)</b>"]
    R4["<b>pres OWNED BY nozzle MCU</b><br/>[NOZ] dict has cmd ✓ &amp; [MCU] dict has cmd ✓ — but BOTH answer 'compiled in?', NOT 'wired where?'<br/>resolved by [CFG] pin prefix nozzle_mcu:PB13/PB14 ✓ → <b>CONFIRMED, but dict cells are PRESENCE≠OWNERSHIP ⚠</b>"]
    R5["<b>CUT_CONT = # priming passes</b><br/>[GH] buffer-offset pattern ✓ · (no v1 precedent, no datasheet, no bench) → <b>HYPOTHESIS (1 lane)</b>"]
  end

  L1 --> R1
  L2 --> R1
  L3 -.-> R4
  L4 --> R2
  L5 --> R2
  L6 --> R1
  R4 -->|flagged| WARN["⚠ presence ≠ ownership:<br/>two dicts agree on the WRONG question;<br/>host-config pin prefix is the deciding lane"]
  R5 -->|single source| HYP["HYPOTHESIS — name the one source;<br/>state the missing second lane<br/>(bench: instrument AUTO_APAX, count cuts vs CUT_CONT)"]
```

The matrix is the chapter's whole method made visible: count marked cells, *but first*
check each marked cell is (a) in an independent lane and (b) answering the claim's actual
question. R1 has six honest checks; R2 shows a bench value overruling a guess; R4 shows two
checks that look like proof but answer the wrong question; R5 shows the honest single-cell
HYPOTHESIS with its missing lane named.

> **UPDATE (2026-05-29).** R5 is the correct snapshot of what had been *looked at* when this
> matrix was drawn, so it stays as-is. But the parenthetical "no datasheet, no bench" double-checks
> "only one lane" the wrong way: as §8's update shows, `CUT_CONT`'s **consumption sites** inside the
> very same decomp (`range(run_cont)`, the `M82` per-pass loop, the `run_cnt=%d` report, the
> `range(ceil(...))` division) are a *second* independent lane against its definition site — and
> they converge on "scalar pass count," promoting the row to CONFIRMED. The matrix's own discipline
> applies to itself: before writing "1 lane," audit whether a marked cell you already have answers
> the question from a second, independent direction.

---

## 10. Recreate-anywhere recipe

The target changes; the bookkeeping does not. To grade static claims on *any* binary:

1. **Define your evidence key once.** List your lanes up front with a short tag each —
   e.g. decomp, datasheet, runtime dict/metadata, deployed config, bench/runtime trace,
   prior independent RE. (The deliverable's `[GH]`/`[DS]`/`[CFG]`/… key,
   `deliverables/prtouch_v3.md:14-25`, is the template.) Every claim will cite at least
   one of these by tag + line range.
2. **For each claim, separate the byte-level fact from the behaviour claim.** "The
   immediate is `0x1b`" is one lane (decomp). "The chip clocks 27 times" is a behaviour
   claim that needs a second lane (datasheet/protocol). Never let a byte reading silently
   become a behaviour fact.
3. **Tag confidence, granularly.** Use the six canonical grades and nothing else:
   CONFIRMED (≥2 independent lanes, same question), INFERRED (structure confirmed, exact
   constant not byte-pinned), HYPOTHESIS (one lane), CORRECTED (a prior reading overturned),
   RESOLVED (an open item now closed with a citation), DEFERRED (intentionally not pursued).
   Use INFERRED freely — it is more honest than rounding up or down.
4. **Audit independence and question-match.** Before tallying, ask of each pair: *were
   these produced by different processes?* (kills the §2 copy-of-itself trap) and *do they
   answer the same question?* (kills the §6 presence-≠-ownership trap).
5. **Let measurement break ties.** When a deployed/observed value contradicts a plausible
   spec reading, the measurement wins; go find the over-trusted lane (the §5 `0x3C` move).
6. **Cite inline, with line ranges.** A claim a reviewer cannot re-open is unfalsifiable
   and therefore worthless. `file.c:72-92`, not "the decomp shows…".
7. **End with a non-empty Unknowns.** For each open item: confidence verb, the single
   source it rests on, *and* the experiment/source that would close it.

What changes off-target: the **lanes** differ (a malware sample swaps "datasheet" for
"protocol capture" and "vendor advisory"; a game binary swaps it for "asset format spec"
and "live memory dump"), and the **runtime dict** lane may be absent (then you lean harder
on decomp + an independent re-implementation, RE 301 ch.3 §8). The *discipline* — tag,
cite, audit independence, audit the question, keep Unknowns non-empty — is identical on
every target.

---

## 11. Pitfalls

- **Two readings of one source counted as two sources.** Symptom: a CONFIRMED claim where
  both citations point into the same decompiled function (or, as in §2, your own port and
  your own prose). Fix: the two sources must come from two *production processes* that
  could have disagreed. Re-reading is not re-deriving.
- **Presence mistaken for ownership / the wrong-question trap.** Symptom: two independent
  sources agree, so you stamp CONFIRMED — but both answer a *different* question than the
  claim ("is it compiled in?" vs "is it wired here?", `deliverables/prtouch_v3.md:139`).
  Fix: name the question each source answers before tallying; find the lane that answers
  *your* question (here, the host-config pin prefix).
- **Byte-level fact silently promoted to behaviour fact.** Symptom: "the chip waits 5 ms"
  cited only to a decomp file — but the file only proves the constant is `600000`; the
  "5 ms" needs the clock frequency from a *second* lane (`deliverables/prtouch_v3.md:171`).
  Fix: keep the tick count and the millisecond gloss as *separate* claims with separate
  citations.
- **Internal consistency mistaken for confirmation.** Symptom: a layout/encoding "looks
  fine in isolation" (the buggy [6:5]/[4:3] cfg layout — corrected in Ch. 6 §5 and
  `mainline_klipper/docs/cs1237_protocol.md:43-47`) and never gets tested against a real
  value. Fix: find a deployed/observed value that
  *could* contradict it (`0x3C`, `0x2C`, `0x38`) and check all of them at once.
- **All-or-nothing tagging.** Symptom: a claim whose *structure* is solid but whose *exact
  constant* is a guess gets stamped CONFIRMED (or discarded entirely). Fix: use INFERRED
  for the constant while keeping CONFIRMED for the structure
  (`workflow_findings_2026-05-28.md:65-67`).
- **Empty Unknowns section.** Symptom: a writeup that claims to have mapped everything.
  Fix: a genuinely complete subsystem is rare; if Unknowns is empty, you have almost
  certainly promoted a HYPOTHESIS by omission. List the residuals with their single source
  and the experiment that would close each.
- **Citing without a line range.** Symptom: "the decomp shows X" with no `file:line`. Fix:
  always `path:start-end`; a claim a reviewer can't re-open is not a claim.

---

## 12. Exercise

You have the deliverable, the evidence decomp, the protocol doc, and the workflow findings.

1. **Build a triangulation matrix for five claims about prtouch_v3.** Suggested claims:
   (a) "a normal CS1237 read is 27 SCK clocks"; (b) "the load cell (`pres`) runs on the
   nozzle MCU"; (c) "`cfg_regs` bits [5:4] = SPEED"; (d) "a register *write* clocks the
   opcode `0x65` as 7 bits"; (e) "the DRDY timeout is ≈5 ms." For **each**, name **at least
   two** evidence files *with line ranges* from this repo that support it (e.g. (a):
   `evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c:42` for `iVar4=0x1b`
   **and** `mainline_klipper/docs/cs1237_protocol.md:55` for "27 SCK pulses total"). If you
   can find only one lane, mark the claim **HYPOTHESIS** and write the sentence: "would be
   CONFIRMED by ___" naming the missing second source.
2. **Audit one of your CONFIRMED rows for the wrong-question trap.** For claim (b), show
   *why* "the command is in both `[NOZ]` and `[MCU]` dicts" does **not** confirm ownership
   (cite `deliverables/prtouch_v3.md:139`), and name the lane that *does*
   (`deliverables/prtouch_v3.md:144-147`).
3. **Re-run the §5 tie-break by hand.** Take the wrong layout (SPEED@[6:5], PGA@[4:3]) and
   compute what byte it would emit for 1280 SPS / gain 128. Show it is `0x78`, and show
   that `0x78` is inconsistent with the *observed* `0x3C` — i.e. the measurement, not the
   reading, settles the layout (the corrected layout is in `mainline_klipper/docs/cs1237_protocol.md:43-47`,
   walked through in Ch. 6 §5).
4. **Close one Unknown.** Pick an item from `deliverables/prtouch_v3.md:410-471`
   (`CUT_CONT` is a good one — *filed* HYPOTHESIS here, since **RESOLVED** by the
   consumption-site lane in the §8 update above; treat the version below as the
   promotion-experiment design you'd have written *before* that read, and note that the
   transcription lane closed it first) and **propose the bench experiment** that would
   promote it to CONFIRMED: what you'd command, what you'd instrument/observe, and what
   result would confirm vs refute the hypothesis. (For `CUT_CONT`: issue
   `AUTO_APAX RUN_TYPE=1 CUT_CONT=N` for a few `N`, capture the klippy.log per-iteration
   record, and check whether the number of priming passes scales with `N` — the second
   lane the deliverable says is currently missing.)

> **Checkpoint:** you can now grade any static claim as CONFIRMED / INFERRED / HYPOTHESIS,
> cite the file that backs each one, distinguish independent lanes from copies and
> right-question sources from wrong-question ones, let a measured value overrule a plausible
> reading, and end every writeup with a non-empty Unknowns. This is the bridge out of
> RE 201: the *bench experiments* that close those Unknowns are RE PhD (ch.2, designing an
> experiment that isolates one variable), and the *re-implementation that matches
> byte-for-byte* — the strongest second lane of all — is RE Masters.
