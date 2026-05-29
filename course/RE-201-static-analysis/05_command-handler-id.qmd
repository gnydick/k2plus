# RE 201 · Chapter 5 — Finding the Handler: Command Strings, Xrefs, and the Arg-Parse Prologue

> **Objective.** After this chapter you can go from a command *name* in a protocol
> description (a Klipper data-dictionary line, a syscall table, an opcode list) to the
> *exact function* that implements it on the device — by following the embedded
> command-name string into the descriptor table that references it, and reading off the
> adjacent handler pointer. Then you can read that handler's **prologue** to recover its
> argument count and field assignments **independently of the dictionary**, giving you a
> *second source* for the same protocol. You'll do it on the K2 Plus nozzle-MCU
> `start_prtouch_pres` handler, and discover a clamp the binary enforces that the
> dictionary never states.

---

## 1. Concept

A dispatcher that routes commands by name has a problem the compiler cannot optimize
away: **it must compare the incoming name against something.** That "something" is a
literal string the toolchain was *forced* to embed — you cannot match `"start_prtouch_pres"`
at runtime without the bytes `start_prtouch_pres\0` existing somewhere readable. The
string is therefore a **free symbol**, exactly like the inlined `.rodata` literals of
RE 301 ch.3 — present even when every function is `FUN_xxxxxxxx`.

That gives you a three-step bridge from *name* to *implementation*:

1. **Search for the literal.** The command name is in `.rodata` (here, in a per-command
   `.rodata.command_*` section — RE 201 ch.1 §4 saw `-fdata-sections` give every datum
   its own section).
2. **Follow its xref into the descriptor table.** The dispatcher needs a table mapping
   *name → handler*. The name pointer and the handler function pointer sit in the same
   record. One cross-reference from the string lands you in that record; the neighbouring
   pointer is the function.
3. **Read the handler's prologue.** Once you have the function, its first few lines parse
   arguments out of a *known layout*. On Klipper MCU code that layout is a flat
   `uint32_t *args` array: `args[0]`, `args[1]`, `args[2]`, … in declared order. The
   offsets the prologue reads (`args[1]`, `args[5]`, `args[9]`) **reconstruct the call
   signature even if you'd never seen the dictionary** — so you now have two independent
   witnesses to the same protocol, and the project's golden rule (Ch. 0) is satisfied
   without leaving the binary.

This generalizes to *any* string-keyed dispatch: a Linux syscall name table, a
bytecode interpreter's opcode-name array, a gRPC method registry, a `dlsym`-style plugin
loader. The names change; the move — *literal → table xref → adjacent pointer →
prologue* — does not.

> **Where this sits.** Chapter 4 read the data dictionary and *told* you the protocol;
> Chapter 1 read the ELF container and gave you the *named* MCU object. This chapter
> closes the loop: it shows you how to find the same handlers **from the binary** so the
> dictionary becomes a thing you *confirm against*, not a thing you *trust*. The handler
> we open here, `command_start_prtouch_pres`, is the one whose arg-map the deliverable
> records at `deliverables/prtouch_v3.md:568-590`.

---

## 2. The registration mechanism — `DECL_COMMAND`

Klipper does not hand-write a `switch` over command names. Each MCU command is declared
with a macro at its handler:

```c
DECL_COMMAND(command_start_prtouch_pres,
             "start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ...");
```

The macro expands to a static record placed in a dedicated linker section (Klipper's
`ctr` / "compile-time request" machinery): the **format string pointer** plus the
**handler function pointer**, side by side. At build time a host-side tool walks that
section and assigns each command a small integer id; that id-table *is* the data
dictionary you decompressed in Chapter 4. So the dictionary line and the descriptor
record are **two projections of the same `DECL_COMMAND`** — which is *why* the prologue
and the dict must agree, and why a disagreement (we find one in §6) is a real finding,
not a transcription slip.

The scratch notes record the first-party confirmation of this mechanism: Creality's
partial GPL drop ships

```text
- `src/prtouch_v3_compile.c` [SRC] defines `#define PRTOUCH_V3_VERSION 71` and all 12
  `DECL_COMMAND`s verbatim (identical to [DICT]). The proprietary logic is in the
  redacted `src/prtouch_v3.o` (Creality ships .o, not .c — partial GPL source).
```

*(verbatim, `scratch/prtouch_v3_mcu_notes.md:20-22`)*

So we have the *declarations* in readable source, the *id-table* in the dict, and the
*compiled handlers* in `prtouch_v3.o`. The string → xref → handler procedure is how you
join the last of those to the first two when you don't have the `.c` — which is the
normal case. Chapter 4 stated the procedure in three lines:

```text
1. `strings` / Ghidra string search for `"start_prtouch_pres"`.
2. Find the xref to that string (it's in a command-descriptor table).
3. The adjacent function pointer is the handler. Decompile it.
```

*(verbatim, `course/04_mcu_and_cs1237.md:64-67`)*

This chapter executes that procedure and then keeps going *into* the handler.

---

## 3. The descriptor table, drawn

The bridge from a name in `.rodata` to a function in `.text.<fn>` is one indirection
through a record that holds both pointers:

```{mermaid}
flowchart LR
  subgraph RO[".rodata.command_start_prtouch_pres"]
    STR["C string bytes:<br/>'start_prtouch_pres oid=%c cfg_regs=%c<br/>acq_tick=%u ned_tftr=%c ned_hftr=%c<br/>ned_lftr=%u min_hold=%i max_hold=%i<br/>add_hold=%i lmt_dead=%u'"]
  end
  subgraph CTR["ctr command-descriptor table (one DECL_COMMAND record)"]
    NP["name ptr  ───────────────┐"]
    HP["handler ptr"]
  end
  subgraph TX[".text.command_start_prtouch_pres"]
    FN["command_start_prtouch_pres @ 0001087c<br/>void f(uint32_t *args)"]
  end
  STR -. "xref FROM the table TO the string" .- NP
  NP --> STR
  HP --> FN

  subgraph PRO["prologue parses args[] in DECL order"]
    A1["pr_pres.cfg_regs = args[1]"]
    A2["pr_pres.acq_tick = args[2]"]
    A3["pr_pres.ned_tftr = args[3]"]
    A9["pr_pres.lmt_dead = args[9]  (clamped ≥ 0x40)"]
  end
  FN --> PRO

  subgraph DICT["data dictionary line (Ch.4) — the OTHER projection"]
    D["start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u<br/>ned_tftr=%c ned_hftr=%c ned_lftr=%u<br/>min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u"]
  end
  PRO -. "args[N] map == declared params (independent confirmation)" .- D
  STR -. "same DECL_COMMAND, different projection" .- D
```

The two dashed links on the right are the whole point: the **prologue's `args[N]`
assignments** and the **dictionary's parameter list** are two independent records of the
same `DECL_COMMAND`. Reconstruct either one and you can check it against the other.

---

## 4. Worked example — the string and the table

The literal is genuinely in the binary. RE 301 ch.3 §5 ran a relocation-scanning
extractor over the *host* `.so` and recovered, among 1,335 rows, the command format
string itself — note it lives at a real `.rodata` address with a real length:

```text
0x0015cd10	0x0014cd10	0x0012c407	134	start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u
```

*(verbatim, `evidence/2026-05-27_prtouch_v3_so_strtab.tsv:1195` — `slot_ghidra slot_elf string_addr len string`)*

That row is from the host wrapper, but the *same literal* is compiled into the MCU
object, because the MCU is the side that registers and matches it. On the MCU object the
descriptor table is the `DECL_COMMAND` record from §2: the table entry's name pointer
points *at* those bytes, and the entry's handler pointer points at the function. Ghidra,
having loaded `prtouch_v3.o` *with symbols* (Ch. 1 §6 — "not stripped, with
debug_info"), already followed that handler pointer and named the target, so the
decompile is saved under the resolved symbol:

```text
evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c
```

The `@0001087c` is the handler's address in Ghidra's `+0x10000`-rebased space (Ch. 1 §6,
§9 pitfall — image base `0x10000`, pre-link). On a *stripped* target you would not get
the name for free: you'd search for the literal, take its single xref into the `ctr`
section, and read the pointer that sits next to the name pointer in that record — landing
on exactly `0001087c`. The named-symbol case here is a luxury of Creality shipping the
`.o` unstripped; the *method* is what transfers to the stripped case.

> **Two address spaces, again.** The TSV row above carries both `slot_ghidra`
> (`0x0015cd10`) and `slot_elf` (`0x0014cd10`) for the host `.so` — the same `+0x10000`
> gotcha as the MCU object's `@0001087c`. RE 301 ch.3 §7's rule applies verbatim: always
> know which space a number is in before you act on it.

---

## 5. Worked example — reading the prologue

Here is the **entire** handler exactly as Ghidra renders it from `prtouch_v3.o` — all 65
lines, untouched. Read the whole thing once for bearings, then we walk the landmarks:

```c
/* command_start_prtouch_pres @ 0001087c */

/* WARNING: Unknown calling convention */

void command_start_prtouch_pres(uint32_t *args)

{
  undefined4 uVar1;
  void *pvVar2;
  uint32_t uVar3;
  int iVar4;
  uint uVar5;
  pres_buf *ppVar6;
  
  pr_pres.cfg_regs = args[1];
  pr_pres.acq_tick = args[2];
  pr_pres.ned_tftr = args[3];
  pr_pres.ned_hftr = args[4];
  uVar1 = __aeabi_ui2f(args[5]);
  pr_pres.ned_lftr = (float)__aeabi_fdiv(uVar1,0x447a0000);
  pr_pres.min_hold = args[6];
  pr_pres.max_hold = args[7];
  pr_pres.add_hold = args[8];
  pr_pres.lmt_dead = args[9];
  if (pr_pres.lmt_dead < 0x40) {
    pr_pres.lmt_dead = 0x40;
  }
  pr_pres.tri_chxs = 0;
  pr_pres.dly_pres.last_tick = timer_read_time();
  iVar4 = 0x12b0c;
  do {
    *(undefined4 *)(iVar4 + -0x18) = 0;
    *(undefined4 *)(iVar4 + -0x20) = 0;
    *(undefined4 *)(iVar4 + -0x1c) = 0;
    *(int *)(iVar4 + -0x14) = iVar4;
    pvVar2 = (void *)(iVar4 + -0x10);
    iVar4 = iVar4 + 0xa0;
    memset(pvVar2,0,0x50);
  } while (iVar4 != 0x12d8c);
  iVar4 = 0x12d8c;
  do {
    *(undefined4 *)(iVar4 + -0x18) = 0;
    *(undefined4 *)(iVar4 + -0x20) = 0;
    *(undefined4 *)(iVar4 + -0x1c) = 0;
    *(int *)(iVar4 + -0x14) = iVar4;
    pvVar2 = (void *)(iVar4 + -0x10);
    iVar4 = iVar4 + 0xa0;
    memset(pvVar2,0,0x50);
  } while (iVar4 != 0x1300c);
  memset(&pr_pres.buf_pres,0,0xda0);
  if (pr_pres.sen_cont != 0) {
    uVar5 = 0;
    ppVar6 = &pr_pres.buf_pres;
    do {
      uVar3 = timer_read_time();
      ppVar6->dly_tick[0] = uVar3;
      uVar5 = uVar5 + 1;
      ppVar6 = (pres_buf *)(ppVar6->dly_tick + 1);
    } while (uVar5 < pr_pres.sen_cont);
  }
  gpio_out_write(pr_pres.swp_out_pin.pin,1);
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_pres.oid,0,0x40,0);
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:1-65`)*

### Landmark walkthrough

**1. The signature is the parse contract: `void f(uint32_t *args)`.**
This is the Klipper MCU command-handler convention. Every handler takes one argument: a
flat array of decoded parameters in *declared order*. There is no per-handler argument
list to recover (contrast RE 301 ch.3's CPython wrappers, where `*(int*)(param_2+8)` was
a tuple's `ob_size` and you had to *infer* the count). Here the count and types are
whatever indices the body reads. **The prologue is the signature.**

**2. The prologue assignments ARE the declared parameters (lines 14-24).**
Read straight down the `args[N]` indices and you reconstruct the parameter list:

| line | code | field | index |
|---|---|---|---|
| 14 | `pr_pres.cfg_regs = args[1];` | `cfg_regs` | 1 |
| 15 | `pr_pres.acq_tick = args[2];` | `acq_tick` | 2 |
| 16 | `pr_pres.ned_tftr = args[3];` | `ned_tftr` | 3 |
| 17 | `pr_pres.ned_hftr = args[4];` | `ned_hftr` | 4 |
| 19-20 | `pr_pres.ned_lftr = ui2f(args[5]) / 0x447a0000;` | `ned_lftr` | 5 |
| 21 | `pr_pres.min_hold = args[6];` | `min_hold` | 6 |
| 22 | `pr_pres.max_hold = args[7];` | `max_hold` | 7 |
| 23 | `pr_pres.add_hold = args[8];` | `add_hold` | 8 |
| 24 | `pr_pres.lmt_dead = args[9];` | `lmt_dead` | 9 |

`args[0]` is consumed implicitly as the `oid` (object id) — the `config_*` handler in §8
shows it explicitly as `pr_pres.oid = *args;`. So the signature falls out as
`(oid, cfg_regs, acq_tick, ned_tftr, ned_hftr, ned_lftr, min_hold, max_hold, add_hold,
lmt_dead)` — **ten parameters, reconstructed from offsets alone, with no dictionary in
hand.** (We hold this against the dict in §6, where it matches to the field name.)

**3. The `args[5] → float / 0x447a0000` idiom (lines 19-20) — a fixed-point unpack.**
`__aeabi_ui2f` converts the unsigned integer `args[5]` to float; `__aeabi_fdiv` divides
by the constant `0x447a0000`. That constant is **not** an address — it's an IEEE-754
single-precision literal. Decode it:

```text
PS> $b = [BitConverter]::GetBytes([uint32]0x447a0000); [BitConverter]::ToSingle($b,0)
1000
```

*(verbatim, PowerShell on this workstation; `0x447a0000` = `1000.0f`)*

So line 20 is `ned_lftr = (float)args[5] / 1000.0`. The wire carries an *integer*
(`ned_lftr=%u` in the dict), and the firmware reconstitutes a float with three decimal
places of resolution. The host must therefore pack `int(coef * 1000)` — exactly what the
deliverable records, including the bug it caught:

```text
| args[5] | `pr_pres.ned_lftr` | uint32 | **divided by 1000.0 on MCU** → host packs `int(coef * 1000)` |
```

*(verbatim, `deliverables/prtouch_v3.md:578`)*

```text
   **Bug it caught:** my earlier transcription packed `ned_lftr` as
   `coef * 100`. Corrected in `scratch/transcriptions/prtouch_v3_wrapper.py`
   (`probe_prepare`).
```

*(verbatim, `deliverables/prtouch_v3.md:588-590`)*

Recognizing a float constant in a divide is a transferable idiom: a "magic" 32-bit value
fed to `__aeabi_fdiv`/`fmul` (or `vmov`/`vdiv` on hard-float) is almost always a decoded
`float`, and decoding it tells you the wire-to-engineering-units scale.

**4. The `lmt_dead < 0x40` floor (lines 25-27) — the binary out-votes the dict.**
Right after `lmt_dead = args[9]`, the firmware *clamps*:

```c
  pr_pres.lmt_dead = args[9];
  if (pr_pres.lmt_dead < 0x40) {
    pr_pres.lmt_dead = 0x40;
  }
```

`0x40 = 64`. Whatever the host sends, the MCU enforces a **minimum dead-zone of 64**.
The dictionary line says only `lmt_dead=%u` — an unsigned int, no range, no floor. This
clamp exists *nowhere* in the protocol description; it lives only in the compiled
handler. The deliverable records it as a resolved fact, multi-sourced to this exact decomp:

```text
   | args[9] | `pr_pres.lmt_dead` | uint32 | dead-zone count; MCU clamps to `≥ 64` |
```

*(verbatim, `deliverables/prtouch_v3.md:582`)*

This is the chapter's headline lesson, expanded in §6: **the binary is authoritative over
the dictionary for behavior the dictionary cannot express.** A `%u` says "an unsigned
integer goes here"; it cannot say "and if it's under 64 I'll silently raise it."

**5. The body is state init, not parsing — and the `0x40` recurs as FIFO depth.**
Lines 28-60 zero `pr_pres.tri_chxs`, stamp `dly_pres.last_tick` with `timer_read_time()`,
and run two `do…while` loops with stride `0xa0` plus a `memset(&pr_pres.buf_pres,0,0xda0)`
— clearing the per-channel sample ring buffers (the `pr_pres` `.bss` global from Ch. 1 §6,
`Size 4900 = 0x1324`). You don't need to fully decode these to harvest the protocol; they
are *after* the prologue. Note though that `command_sendf(...,0x40,0)` on line 63 sends
`0x40 = 64` back as `expar0` — the FIFO depth, the same constant as the dead-zone floor.

**6. The response-emit epilogue (lines 61-63) — `ctr_lookup_encoder` + `command_sendf`.**
Every handler's *output* side is a recognizable pair:

```c
  gpio_out_write(pr_pres.swp_out_pin.pin,1);
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_pres.oid,0,0x40,0);
```

`ctr_lookup_encoder(<format string>)` resolves the *response* command's encoder by its
format literal — and that literal is itself a free symbol you can search for. Then
`command_sendf(encoder, <args…>)` emits the message. So the handler answers with
`ack_prtouch oid=<oid> err=0 expar0=64 expar1=0`. The first line, `gpio_out_write(swp_out_pin,1)`,
drives the hardware swap pin HIGH (armed, ready to assert LOW on contact — the v3
inter-MCU trigger; `scratch/prtouch_v3_mcu_notes.md:74-81`). The deliverable states the
same response semantics:

```text
   Post-init the MCU drives `swp_out_pin` HIGH (ready to assert LOW on trigger),
   zeroes `pr_pres.{tri_chxs, buf_pres}`, then `ack_prtouch` returns
   `expar0=64` (the FIFO depth) and `expar1=0`.
```

*(verbatim, `deliverables/prtouch_v3.md:584-586`)*

The `ack_prtouch` *format string* — the response's "name" — is the third dashed link you
can chase: searching for `"ack_prtouch oid=%c err=%c expar0=%u expar1=%u"` lands you in
the dict (§6) and at every handler that emits it. The encoder-lookup + send pair is the
output analog of the descriptor-table dispatch on the input side.

---

## 6. The independent confirmation — the dict line

The prologue gave us a ten-parameter signature *from offsets alone*. Now bring in the
second source: the data dictionary (Ch. 4). This chapter cites the dictionary by its
pretty-printed extraction `evidence/2026-05-27_noz0_F008_klipper_dict.json`, so that the
line numbers below land on a specific entry; it is the same nozzle-MCU dictionary the rest
of the volume cites in minified form as `evidence/2026-05-28_noz_mcu_F008.dict.json`. The
decompressed nozzle-MCU dict line is:

```text
    "start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u": 48,
```

*(verbatim, `evidence/2026-05-27_noz0_F008_klipper_dict.json:65` — the `: 48` is the command id)*

Lay the dict's parameter order against the prologue's `args[N]` indices:

| dict param | dict type | prologue line | prologue field | index |
|---|---|---|---|---|
| `oid` | `%c` | (implicit `*args`) | `pr_pres.oid` | 0 |
| `cfg_regs` | `%c` | 14 | `pr_pres.cfg_regs` | 1 |
| `acq_tick` | `%u` | 15 | `pr_pres.acq_tick` | 2 |
| `ned_tftr` | `%c` | 16 | `pr_pres.ned_tftr` | 3 |
| `ned_hftr` | `%c` | 17 | `pr_pres.ned_hftr` | 4 |
| `ned_lftr` | `%u` | 19-20 | `pr_pres.ned_lftr` (÷1000) | 5 |
| `min_hold` | `%i` | 21 | `pr_pres.min_hold` | 6 |
| `max_hold` | `%i` | 22 | `pr_pres.max_hold` | 7 |
| `add_hold` | `%i` | 23 | `pr_pres.add_hold` | 8 |
| `lmt_dead` | `%u` | 24-27 | `pr_pres.lmt_dead` (clamp ≥0x40) | 9 |

Every index matches its declared parameter, position for position. Two independent
sources — the compiled prologue and the runtime dict — agree on the signature. **That is
the golden rule satisfied entirely within static analysis.** And note where they *don't*
agree: the dict says `lmt_dead=%u` and stops; the prologue adds `if (< 0x40) = 0x40`. The
dict describes the *wire encoding* (`%u` = how the value is serialized); the binary
describes the *behavior* (what the value is forced to become). When a behavioral
constraint cannot be expressed in the dict's type grammar, **only the binary records it**,
and the binary wins. The `%i` vs `%u` split is itself a second confirmation of intent:
`min/max/add_hold` are signed (`%i`) and indeed used as signed thresholds; `lmt_dead`,
`acq_tick`, `ned_lftr` are unsigned (`%u`).

The response side confirms identically. The `ack_prtouch` format literal the epilogue
hands to `ctr_lookup_encoder` is a dict entry too:

```text
    "ack_prtouch oid=%c err=%c expar0=%u expar1=%u": 95,
```

*(verbatim, `evidence/2026-05-27_noz0_F008_klipper_dict.json:165`)*

So `command_sendf(encoder, pr_pres.oid, 0, 0x40, 0)` maps to
`ack_prtouch oid=<oid> err=0 expar0=64 expar1=0` — the response name, its format, and its
field values, all triangulated between the handler's epilogue and the dictionary.

---

## 7. Recreate-anywhere recipe

The table layout and the prologue idiom differ per target; the *move* does not.

1. **Get the command name as a literal.** From a protocol description, a `strings` dump,
   or a recovered string table (RE 301 ch.3). On `-fdata-sections` builds it may have its
   own `.rodata.<name>` section; on others it's an offset into a pooled `.rodata`.
2. **Find the xref into the dispatch table.** A string referenced by a *data* record
   (not by code) is the tell of a descriptor/registration table. In Ghidra: "References →
   Show References to" the string; the reference *from* a data section is the table entry.
3. **Read the adjacent pointer = the handler.** In a `{name, handler}` record the
   function pointer sits next to the name pointer (mind the field order and pointer size —
   8 bytes on 64-bit). Follow it to the function. If symbols survive (Ch. 1 §6), the tool
   already named it; if stripped, you've now reached it anyway.
4. **Identify the argument layout from the calling convention.** Klipper MCU: a single
   `uint32_t *args` in declared order — `args[N]` *is* parameter N. Other dispatchers
   differ: a CPython C-method takes `(self, *args tuple, **kwargs dict)` (RE 301 ch.3); a
   syscall handler reads a `pt_regs *`; a netlink/ioctl handler casts a `void *` payload
   to a struct. Recover the layout once, per dispatcher family.
5. **Read the prologue to reconstruct the signature.** The sequence of `args[N]` (or
   struct-offset) reads, in order, *is* the parameter list — independent of any external
   description. Watch for type tells: float-constant divides/mults (fixed-point unpack),
   `& 0xff` (a byte param), sign of the comparison.
6. **Cross-check against the protocol description and capture divergences.** Where the
   prologue does something the description can't express — a clamp, a default, a derived
   field — the **binary is authoritative**. Record it as a finding.
7. **Find the response epilogue the same way.** A `lookup_encoder(<format>)` /
   `send(encoder, …)` pair (or your platform's reply path) emits the answer; its format
   literal is another searchable name that ties back to the description.

What changes off-target: **64-bit** doubles the table's pointer fields and the per-arg
width; **a `switch`-based dispatcher** has no table — you find the handler by the
`case` value instead, but the prologue read is identical; **register-passed args** (most
non-Klipper C) means the prologue reads incoming registers/stack slots, not an array, so
you lean on the ABI (AAPCS: r0–r3 then stack) to map them; **packed structs** mean the
"prologue" is field offsets into a cast pointer, decoded against the struct layout
(exactly Ch. 1's DWARF-typed `dly->last_tick`).

---

## 8. A second handler, to make the prologue idiom stick

The same `args[N]` read recovers `config_prtouch_pres` — the command that *binds the
pins* before `start_*` configures the sampling. The whole handler:

```c
/* command_config_prtouch_pres @ 000107dc */

/* WARNING: Unknown calling convention */

void command_config_prtouch_pres(uint32_t *args)

{
  uint8_t uVar1;
  uint uVar2;
  uint32_t uVar3;
  undefined4 uVar4;
  uint32_t uVar5;
  
  pr_pres.oid = *args;
  pr_pres.sen_cont = args[1] + 1;
  pr_pres.swp_in_pin.pin = gpio_in_setup((char)args[2],0);
  pr_pres.swp_out_pin.pin = gpio_out_setup((char)args[2],1);
  uVar2 = args[3];
  pr_pres.use_adcx = (uint32_t)(uVar2 == args[4]);
  if (uVar2 != args[4]) {
    uVar5 = args[1];
    uVar3 = gpio_out_setup(uVar2 & 0xff,1);
    pr_pres.clk_pin[uVar5].pin = uVar3;
    uVar2 = args[4];
    pr_pres.sdx_pin_val[args[1]] = uVar2;
    uVar3 = args[1];
    uVar1 = gpio_in_setup(uVar2 & 0xff,1);
    pr_pres.sdi_pin[uVar3].pin = uVar1;
  }
  else {
    uVar5 = args[1];
    uVar3 = gpio_adc_setup(uVar2 & 0xff);
    pr_pres.adc_pin[uVar5].chan = uVar3;
  }
  uVar4 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar4,pr_pres.oid,0,0,0);
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c:1-40`)*

Run the same read. The prologue here is `*args` (= `args[0]`), `args[1]`, `args[2]`,
`args[3]`, `args[4]` — five parameters. Against the dict line:

```text
    "config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u": 49,
```

*(verbatim, `evidence/2026-05-27_noz0_F008_klipper_dict.json:17`)*

| index | prologue use | dict param |
|---|---|---|
| 0 (`*args`) | `pr_pres.oid` | `oid` |
| 1 | `sen_cont = args[1] + 1` | `idx` |
| 2 | `gpio_{in,out}_setup((char)args[2], …)` | `swp_pin` |
| 3 | compared to args[4]; `gpio_out_setup`/`gpio_adc_setup` | `clk_pin` |
| 4 | compared to args[3]; `gpio_in_setup`/(adc) | `sdo_pin` |

Five-for-five — and the binary again says more than the dict: `idx` becomes `sen_cont =
idx + 1` (an off-by-one the dict can't show), and the `args[3] == args[4]` test selects
**bit-bang CS1237** (clk ≠ sdo) vs **internal ADC** (clk == sdo) — the `use_adcx` branch
Ch. 4 mentioned as the `pres_use_hx711`/internal-ADC alternative. Same idiom, same
"binary is authoritative" lesson, second time. The epilogue is the identical
`ctr_lookup_encoder("ack_prtouch …")` / `command_sendf` pair — but note `expar0` is `0`
here, not `0x40`: config returns no FIFO depth, start does. The response *name* is shared;
the response *values* are handler-specific, and only the prologue/epilogue tell you which.

---

## 9. Pitfalls

- **Trusting the dict over the binary for behavior.** The dict is the *wire* contract
  (names, serialization types). It cannot express clamps, defaults, derived fields, or
  branches. Symptom: your re-implementation sends `lmt_dead=10`, the printer behaves as if
  it were 64, and you can't see why in the protocol. Fix: read the prologue — the floor
  `if (lmt_dead < 0x40) lmt_dead = 0x40` is only there. The binary is authoritative for
  anything the `%c/%u/%i` grammar can't say.
- **Mistaking a float constant for an address.** `__aeabi_fdiv(x, 0x447a0000)` looks like
  a pointer if you skim. It's `1000.0f`. Symptom: you "find a global at 0x447a0000" that
  doesn't exist. Fix: when a 32-bit constant feeds a float op (`__aeabi_*`, `vdiv`,
  `vmul`), decode it as IEEE-754 first (§5 landmark 3).
- **Reading past the prologue.** The `args[N]` reads cluster at the top; the rest is the
  body. Don't try to harvest the signature from a `memset` loop 30 lines down. Symptom:
  you "find" an 11th parameter that's really a buffer stride (`0xa0`). Fix: stop at the
  first non-`args[]` statement after the assignments.
- **Off-by-one between index and declared position.** `args[0]` is usually the implicit
  `oid` (object id), so `cfg_regs` is `args[1]`, *not* `args[0]`. Symptom: every field is
  shifted by one against the dict. Fix: account for `oid` as `*args`/`args[0]` (the
  `config_*` handler shows it explicitly).
- **Assuming the handler pointer comes *before* the name in the record.** Field order in
  a `{name, handler}` descriptor is target-specific. Symptom: your "handler" address lands
  in `.rodata`. Fix: confirm which neighbour is the code pointer (it points into
  `.text`/`.text.<fn>`; the name points into `.rodata`).
- **Address-space confusion (the recurring one).** The handler is `@0001087c` in Ghidra's
  `+0x10000` space, not at `0x87c` in the raw `.o`. Symptom: an address from the decomp
  filename doesn't match a raw-ELF offset. Fix: RE 301 ch.3 §7 / Ch. 1 §9 — always know
  the space.

---

## 10. Exercise

You have `evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c`,
the dict `evidence/2026-05-27_noz0_F008_klipper_dict.json`, and the deliverable.

1. **Match every `args[N]`.** Go through the handler lines 14-27 and pair each `args[N]`
   with its dict parameter from line 65, reproducing the §6 table *from scratch*. Confirm
   `args[9] = lmt_dead`.
2. **Find the floor the dict omits.** Locate `if (pr_pres.lmt_dead < 0x40) ... = 0x40`
   (lines 25-27) and state, in one sentence, why the binary — not the dict — is the
   authority for the minimum dead-zone of 64. Then explain why a `%u` in the dict *cannot*
   encode that constraint.
3. **Decode the scale constant.** Confirm `0x447a0000` is `1000.0f`
   (`[BitConverter]::ToSingle([BitConverter]::GetBytes([uint32]0x447a0000),0)`), then state
   what integer the *host* must put on the wire to make `ned_lftr` equal `0.250` on the MCU
   (answer: `250`), and cite the deliverable line that records the host packing rule.
4. **Name the response and find its format string.** From the epilogue (lines 61-63), name
   the command the handler emits, give its four field values
   (`oid`, `err`, `expar0`, `expar1`), and locate the matching format literal in the dict
   (`evidence/2026-05-27_noz0_F008_klipper_dict.json:165`).
5. **Generalize to the second handler.** Repeat steps 1-2 on
   `command_config_prtouch_pres@000107dc.c` against dict line 17. Find the *two* things the
   binary says that the dict cannot: the `sen_cont = idx + 1` off-by-one, and the
   `args[3] == args[4]` branch selecting bit-bang vs internal-ADC. State which one would
   silently break a re-implementation that trusted only the dict.

> **Checkpoint:** you can now start from a command name, follow its embedded string through
> the descriptor table to the exact handler, and read that handler's prologue to recover
> its argument count and types *independently* of any protocol description — then cross-
> check the two and trust the binary where they diverge. Next chapter takes these handlers'
> *bodies* — the CS1237 bit-bang and the trigger filter — and reads the device protocol off
> the clock/data toggling itself.
