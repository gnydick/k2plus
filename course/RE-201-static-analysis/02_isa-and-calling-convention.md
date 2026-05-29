# RE 201 · Chapter 2 — The ISA Lens: ARM/Thumb and the Cortex-M Calling Convention

> **Objective.** After this chapter you can read ARM/Thumb disassembly *against* the
> AAPCS calling convention — knowing that the first four arguments arrive in `r0`–`r3`
> and that the return value comes back in `r0` (`r0:r1` for 64-bit) — so that a
> decompiler's `param_1 .. param_N` and its `return uVarX` map back to the real machine
> registers. The payoff is that you can recognize a function's *role* from the **shape**
> of its signature before you read a single line of its body. We do it on the named GD32
> MCU object from chapter 1, where the universal Klipper command handler
> `void command_X(uint32_t *args)` is the shape that, once you see it, you can never
> un-see.

---

## 1. Concept

A decompiler hands you C. But that C is a *translation* of machine code, and like any
translation it loses the grammar of the source. When Ghidra writes

```c
void command_config_prtouch_step(uint32_t *args)
```

it did not read a C prototype anywhere — there is no C in a stripped (or even a
debug-info) binary, only instructions. It *inferred* that prototype by watching which
registers the function reads before it writes them, and which register it leaves a value
in on the way out. That inference is governed by one thing: the target's **calling
convention** — the ABI contract that pins *where arguments arrive*, *where the return
value goes*, *who must preserve which registers across a call*, and *how the stack frame
is built*.

Reading decompiler output without knowing that convention is reading a translation
without knowing the source grammar. You will misread which `param_` is which, you will
mistake a caller-saved scratch register for a meaningful variable, and you will not
notice when a function returns a 64-bit value in a *pair* of registers. Conversely, once
you internalize the convention, the decompiler's `param_1, param_2, …` stop being
arbitrary names and become *register coordinates* you can reason about — and certain
register/stack patterns become **signatures of a role** (an arg-parsing prologue, a
varargs forwarder, a method dispatcher) that you can identify on sight.

The transferable principle: **every architecture has exactly one (dominant) calling
convention, and it is written down.** ARM has the *Procedure Call Standard for the Arm
Architecture* (AAPCS); x86-64 SysV has its own; Windows x64, MIPS o32, RISC-V — each
pins the same four questions to different registers. Learn your target's answers once and
they apply to *every* function in *every* binary for that arch. This chapter learns
ARM's.

There is a second, target-specific payoff that recurs throughout RE work on Klipper-style
firmware: a host process hands every MCU command handler the *same* thing — a single
pointer to a decoded argument array. So every handler on the wire has the **same
signature shape**, `void command_X(uint32_t *args)`, regardless of how many parameters
the command actually declares. Recognizing that shape identifies a function as a command
handler instantly, and the index pattern `args[0], args[1], …` then maps one-to-one onto
the command's declared parameters. We will read four real handlers and watch the shape
hold.

---

## 2. The ARM/Thumb answers to the four questions (AAPCS)

The architecture is fixed by chapter 1's evidence. The firmware build dictionary records
the MCU part directly:

```text
"config":{ … "MCU":"gd32f303xb", … "CLOCK_FREQ":120000000, … }
```

*(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, `config` object)*

and chapter 1's DWARF producer string records the exact target flags the compiler was
given:

```text
DWARF producers: [GNU C11 9.2.1 20191025 (release) …
  -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -march=armv7e-m …]
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3.log:65`, decoded from UTF-16; quoted in
`course/RE-201-static-analysis/01_elf-anatomy.md:546-549`)*

So: a **GD32F303** is an **ARM Cortex-M4** core, and the code is **Thumb-2** (`-mthumb`,
and the Thumb bit chapter 1 saw in every function's `Value` field). That fixes the ISA;
the ISA fixes the calling convention. AAPCS, the standard the Arm toolchain implements,
answers the four questions like this:

| Question | AAPCS answer (32-bit ARM/Thumb) |
|---|---|
| **Where do arguments arrive?** | First four word-sized args in **`r0, r1, r2, r3`**, in order. Further args (and arguments larger than the registers can hold) spill onto the **stack**. |
| **Where does the return value go?** | In **`r0`**. A 64-bit return (e.g. `double`, `long long`) goes in the **pair `r0:r1`** (`r0` low word, `r1` high word). |
| **Who preserves what?** | `r0`–`r3` (and `r12`) are **caller-saved** (scratch). `r4`–`r11` are **callee-saved**: a function that uses them must push them in its prologue and pop them in its epilogue. |
| **How is the frame built?** | `sp` (`r13`) is the stack pointer, `lr` (`r14`) holds the return address, `pc` (`r15`) is the program counter. A non-leaf function typically `push {…, lr}` on entry and `pop {…, pc}` to return. |

A few ARM-specific notes that matter when you read the code:

- **`-mfloat-abi=soft`.** This MCU has no hardware FPU register file in the ABI: floating
  point is passed and returned in the *integer* registers (`r0`–`r3`), and float
  arithmetic is done by **library helper calls** (`__aeabi_fadd`, `__aeabi_f2d`, …). We
  will meet those helpers in §6 — they are exactly where the "64-bit return in `r0:r1`"
  rule becomes visible.
- **Thumb bit.** Function addresses have bit 0 set to mark Thumb encoding (chapter 1's
  `Value 00000001`). This is an address-encoding detail, not part of the argument
  convention, but it is why you see odd-looking function pointers.

The decompiler's renaming follows mechanically from the top two rows:

```
r0  →  param_1        r0 (out)  →  return value (the single uVarX on the return path)
r1  →  param_2        r0:r1     →  a 64-bit return value
r2  →  param_3
r3  →  param_4
[sp+0], [sp+4], …  →  param_5, param_6, …   (stack-passed args)
```

> **The lever this chapter pulls.** When Ghidra prints `param_1`, read "`r0`." When it
> prints `return uVar2;`, read "the value left in `r0`." That single substitution turns
> decompiler output back into the machine-level contract, and it is the foundation for
> everything in Volume 401, where you will read 30k-line functions whose only anchors are
> these register coordinates.

---

## 3. The universal Klipper handler shape — why every command looks the same

Klipper's MCU firmware does not give each command its own hand-written C signature on the
wire. The host sends a compact binary message; an MCU-side **command dispatcher** decodes
that message into an array of 32-bit words — one per declared parameter — and then calls
the registered handler with a **single pointer to that array**. So at the C level *every*
handler has the identical prototype:

```c
void command_<name>(uint32_t *args);
```

One argument. It arrives — by §2 — in **`r0`**. Inside the body, the individual command
parameters are read as `args[0]`, `args[1]`, … . And there is a convention on top of the
convention: in Klipper, **`args[0]` is always the object id (`oid`)**, because virtually
every command targets a configured object. The remaining `args[N]` line up, in order,
with the parameters the command declares in the **data dictionary** — the JSON manifest
the host and firmware share (chapter 1 met it; we read it again here).

This is the single most useful pattern-recognition move in Klipper RE:

1. See `void something(uint32_t *args)` → it is a **command handler**.
2. `*args` (i.e. `args[0]`) → the **oid**.
3. `args[1], args[2], …` → the **declared parameters, in dictionary order**.

You can verify the mapping without reading the body at all, by lining up the `args[N]`
indices against the command's dictionary string. We'll do exactly that in §4–§5.

---

## 4. Worked example — the canonical handler, read whole

Here is the entire handler for the `config_prtouch_step` command, exactly as Ghidra
renders it from the *named* `.o` of chapter 1 — no `FUN_`, no `DAT_`, because this object
kept its symbols and DWARF:

```c
/* command_config_prtouch_step @ 00011014 */

/* WARNING: Unknown calling convention */

void command_config_prtouch_step(uint32_t *args)

{
  undefined4 uVar1;

  pr_step.oid = *args;
  pr_step.oid_xyzs[0] = args[1];
  pr_step.oid_xyzs[1] = args[2];
  pr_step.oid_xyzs[2] = args[3];
  pr_step.swp_pin.pin = gpio_in_setup((char)args[4],1);
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_step.oid,0,0,0);
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_step@00011014.c:1-18`)*

It is fifteen lines of body. Read it through the ISA lens.

### Landmark walkthrough

1. **The signature `void command_config_prtouch_step(uint32_t *args)`.** This is the
   shape. One pointer argument, void return. By §2 the pointer is in `r0`; by §3 this is
   a Klipper command handler and `args` is the decoded argument array. You know the
   function's *role* from this line alone, before reading the body.

2. **`/* WARNING: Unknown calling convention */`.** Ghidra prints this on *every* handler
   in this object — it appears verbatim atop `command_config_prtouch_pres`,
   `command_config_prtouch_apax`, and the rest. It is **not** a problem; it is a tell. The
   handlers are reached only through a function-pointer table the dispatcher walks at
   runtime, so Ghidra never saw a *direct* call site from which to confirm how arguments
   are passed, and it hedges. The DWARF gave Ghidra the *prototype* (`uint32_t *args`) but
   not a witnessed call, hence "unknown convention." When you see this banner over a
   `(uint32_t *args)` signature, read it as "indirectly-dispatched handler" and move on.

3. **`pr_step.oid = *args;`** — `*args` is `args[0]`, and per §3 that is the **oid**. The
   handler stows it in the module-global state struct `pr_step` (chapter 1 saw `pr_step`
   in `.bss`, size 540, symbol #388). This first line is the universal "remember which
   object I'm configuring" move.

4. **`args[1]`, `args[2]`, `args[3]` → `pr_step.oid_xyzs[0..2]`.** Three consecutive
   array reads stored into a three-element array. These are the X/Y/Z stepper oids.

5. **`gpio_in_setup((char)args[4],1)`** — `args[4]` is the fifth and last parameter, a
   pin number, narrowed to a byte (`(char)`) and handed to the GPIO setup helper. The cast
   tells you the wire-format word is wider than the value (the dictionary declares it
   `%u`, but a pin fits in a byte).

6. **The ack epilogue.** `ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u
   expar1=%u")` looks up the response-message encoder by its format string, and
   `command_sendf(uVar1, pr_step.oid, 0, 0, 0)` sends the acknowledgement back to the
   host. This "look up encoder, send ack" pair is the handler's exit ritual; spotting it
   tells you the function is *done configuring* and is reporting success. (Note
   `command_sendf` is itself an imported symbol — chapter 1's EXTERNAL block — which is why
   the call is here but its body is not in this `.o`.)

### Tie the `args[N]` to the dictionary

The handler reads `args[0]` through `args[4]`. The data dictionary declares this exact
command:

```text
"config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u":45
```

*(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, `commands` object — command id 45)*

Line the two up and the mapping is exact, with no ambiguity:

| decomp | dict parameter | dict type | handler use |
|---|---|---|---|
| `*args` / `args[0]` | `oid` | `%c` | `pr_step.oid` |
| `args[1]` | `oid_xstp` | `%u` | `pr_step.oid_xyzs[0]` |
| `args[2]` | `oid_ystp` | `%u` | `pr_step.oid_xyzs[1]` |
| `args[3]` | `oid_zstp` | `%u` | `pr_step.oid_xyzs[2]` |
| `args[4]` | `swp_pin` | `%u` | `gpio_in_setup((char)args[4], 1)` |

Five declared parameters, five array indices, in order — and `args[0]` is the oid, exactly
as §3 promised. **This is two independent sources agreeing** (the decompiled body and the
data dictionary), which is the project's bar for a fact rather than a hypothesis. The
`%c`/`%u` mismatch on `swp_pin` (declared `%u`, used as a byte) is also explained: the
wire word is a full `uint32_t`, the GPIO API wants a byte, hence the `(char)` cast in the
decomp.

---

## 5. Worked example — the same shape under more argument traffic

A skeptic might say the previous handler is suspiciously tidy. Here is a busier one —
`config_prtouch_pres` — which *branches* on its arguments and calls multiple GPIO helpers,
yet wears the identical signature:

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

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c:1-38`)*

### Landmark walkthrough

1. **Same signature, same banner.** `void command_config_prtouch_pres(uint32_t *args)`
   with the "Unknown calling convention" warning. Already, with zero body reading, you
   know: command handler, `args` in `r0`, `args[0]` = oid.

2. **`pr_pres.oid = *args;`** — the obligatory oid stow, into a *different* state global
   (`pr_pres`, chapter 1 symbol #349, size 4900). Two handlers, two state structs, one
   convention.

3. **Dense `args[N]` indexing is the dispatcher's contract in action.** Count the indices
   actually consumed: `*args` (0), `args[1]`, `args[2]` (twice), `args[3]`, `args[4]`.
   That is `args[0..4]` — five words. Match against the dictionary:

   ```text
   "config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u":49
   ```

   *(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, command id 49)*

   so `args[1]=idx`, `args[2]=swp_pin`, `args[3]=clk_pin`, `args[4]=sdo_pin`. The
   array-index → declared-parameter mapping is the whole point: the dispatcher decoded the
   message into `args[]` in dictionary order, and the handler reads it back in that same
   order. (The fact that one logical pin — `swp_pin` in `args[2]` — drives *both* an input
   and an output GPIO setup is a hardware detail of the bidirectional CS1237 data line, not
   a violation of the convention.)

4. **The `args[3] != args[4]` branch is a hardware-mode select, not an argument quirk.**
   `pr_pres.use_adcx = (uint32_t)(uVar2 == args[4])` sets a mode flag, then the two arms
   wire up either a bit-banged 2-wire ADC (`clk_pin`/`sdi_pin`, the CS1237 path) or an
   on-chip ADC channel (`gpio_adc_setup`). For *this* chapter the lesson is narrower: even
   with branching, every value the function uses traces back to an `args[N]` read or a
   helper return — there are no surprise inputs, because `r0` (the `args` pointer) is the
   *only* argument register this function consumes.

5. **Identical ack epilogue.** Same `ctr_lookup_encoder("ack_prtouch …")` +
   `command_sendf` pair as §4. Two handlers, byte-for-byte the same exit ritual — once you
   recognize it, you can scroll straight past it in any handler.

> **Triangulation, for the record.** The deliverable independently reconstructs the
> `args[N]` → field map for the *sibling* command `command_start_prtouch_pres` from this
> same `.o`, and tabulates `args[0] = oid`, `args[1] = cfg_regs`, … `args[9] = lmt_dead`
> (`deliverables/prtouch_v3.md:568-586`). That ten-argument handler is the proof that the
> `args[N]`-in-dictionary-order convention scales past the four registers `r0`–`r3`: the
> dispatcher decoded all ten words into the array, so the handler reads `args[6]`,
> `args[9]`, etc. with no special stack handling — the convention for the *handler* is one
> pointer in `r0`; the multiplicity lives in the array, not in the register file.

---

## 6. Worked example — when the return value is 64 bits: the float helpers

`-mfloat-abi=soft` means floating-point math is done by library calls. Those helpers are
where AAPCS's *return* rules become concrete — and one family of them, the float→double
conversions, returns a **64-bit** value, which by §2 lives in the **register pair
`r0:r1`**.

Here is what one of those helpers looks like *in this object's decomp* — and the first
lesson is an honest one about what you're allowed to claim:

```c
/* __aeabi_f2d @ 00014038 */

/* WARNING: Control flow encountered bad instruction data */

void __aeabi_f2d(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_f2d@00014038.c:1-10`)*

This is **not** the helper's real body. `__aeabi_f2d` sits at `0x00014038`, inside the
`0x14000`–`0x1405c` **EXTERNAL** block chapter 1 dissected: a relocatable `.o` references
functions it does not contain, the linker supplies them later, and Ghidra renders each
unresolved slot as a `halt_baddata()` husk. The whole `__aeabi_*` family in this object is
the same husk — the float runtime lives in libgcc/the rest of the firmware, not here.
Compare its neighbors:

```text
evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_fdiv@00014034.c
evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_ui2f@00014030.c
evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_f2d@00014038.c
evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_i2f@00014040.c
evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_fadd@0001404c.c
evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_f2iz@00014050.c
```

*(verbatim filenames, `evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_*.c`)*

and `__aeabi_i2f` is byte-identical husk to `__aeabi_f2d`:

```c
/* __aeabi_i2f @ 00014040 */

/* WARNING: Control flow encountered bad instruction data */

void __aeabi_i2f(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_i2f@00014040.c:1-10`)*

So what *can* we say about the calling convention from this evidence?

- **CONFIRMED (from the binary):** `__aeabi_f2d`, `__aeabi_i2f`, `__aeabi_fadd`, … are
  *imported* symbols this object calls but does not define (they are in the EXTERNAL block;
  chapter 1, `evidence/2026-05-27_ghidra_prtouch_v3.log:104-127`). Their presence is
  itself evidence of the soft-float ABI: a hardware-FPU build would have used VFP
  instructions inline and emitted no such calls. This corroborates the `-mfloat-abi=soft`
  flag from the producer string.
- **INFERRED (from the documented ABI, not this binary's body):** the `__aeabi_*` helper
  names *are* the Run-time ABI for the Arm Architecture (the "RTABI" half of AAPCS). The
  name encodes the signature: `f2d` = `float`→`double`, i.e. it takes a 32-bit `float`
  argument in `r0` and returns a 64-bit `double` in `r0:r1`. That return-register *pair* is
  the AAPCS rule for any 64-bit return — it is the reason a decompiler shows a `double` (or
  `long long`) return as filling two registers, and the reason a careless reader who tracks
  only `r0` will lose the high word of a 64-bit result.

> **Anti-fabrication note.** We do *not* have the disassembly of `__aeabi_f2d`'s body in
> this repo — it is an unresolved import here. The `r0:r1` claim is therefore framed as
> what the **documented AAPCS/RTABI standard** specifies for a 64-bit return, *triangulated
> against* the binary fact that the symbol is an imported soft-float helper. That is the
> honest division: the binary tells us *which* helper is called; the ABI tells us *how* the
> 64-bit result comes back. If you needed to confirm the register pair empirically you
> would have to disassemble the linked `noz0` image where the helper is actually defined —
> which the deliverable flags as off the critical path
> (`deliverables/prtouch_v3.md:591-593`).

---

## 7. Diagram — register coordinates ↔ decompiler names ↔ the handler shape

```{mermaid}
flowchart TB
  subgraph ABI["AAPCS on Cortex-M4 / Thumb-2 (GD32F303, -mfloat-abi=soft)"]
    direction TB
    R0["r0 — arg1 / RETURN (low word)"]
    R1["r1 — arg2 / return high word (64-bit)"]
    R2["r2 — arg3"]
    R3["r3 — arg4"]
    STK["[sp+0], [sp+4], … — arg5, arg6, …"]
    CS["r4–r11 — callee-saved (push/pop)"]
    SP["sp/lr/pc — frame, return addr, counter"]
  end

  R0 -->|decompiler renames| P1["param_1  /  return uVarX"]
  R1 --> P2["param_2"]
  R2 --> P3["param_3"]
  R3 --> P4["param_4"]
  STK --> PN["param_5 .. param_N"]
  R0 -. "r0:r1 pair" .-> D64["64-bit return\n(e.g. __aeabi_f2d → double)"]
  R1 -. "r0:r1 pair" .-> D64

  subgraph HANDLER["Universal Klipper command handler"]
    direction TB
    SIG["void command_X(uint32_t *args)\n— ONE pointer arg, in r0"]
    A0["args[0]  ==  oid   (always)"]
    A1["args[1] = first declared param"]
    AN["args[N] = Nth declared param\n(dictionary order)"]
    SIG --> A0 --> A1 --> AN
  end

  P1 -. "the single pointer\nthat IS args" .-> SIG
  AN -. "matched against" .-> DICT["data dictionary line\ne.g. 'config_prtouch_step\noid=%c oid_xstp=%u …'"]

  NOTE["NOTE: 'args' is a single r0 pointer.\nMany params live in the ARRAY,\nnot across r0–r3 — so a 10-arg\nhandler still takes ONE register."]
  SIG -.-> NOTE
```

The figure encodes the chapter's two mappings. **Left:** AAPCS register coordinates →
decompiler names (`r0`→`param_1`/return; `r0:r1`→a 64-bit return). **Right:** the universal
handler shape, where the *one* pointer in `r0` (`param_1`) *is* `args`, `args[0]` is always
the oid, and `args[1..N]` line up with the dictionary's declared parameters in order. The
dashed `NOTE` is the subtlety that trips people: a handler with ten parameters is *not* a
ten-register function — it is a one-register function whose pointer leads to a ten-element
array.

---

## 8. Recreate-anywhere recipe

The registers change per architecture; the *method* does not.

1. **Fix the ISA first** (chapter 1's job). From `file`, the DWARF producer flags, and any
   build manifest, pin: architecture, bitness, endianness, and the float ABI. Here:
   ARM Cortex-M4, 32-bit LE, Thumb-2, `-mfloat-abi=soft`
   (`evidence/2026-05-27_ghidra_prtouch_v3.log:65`; `evidence/2026-05-28_noz_mcu_F008.dict.json`).
2. **Look up the convention for that ISA** (do not guess it from one function). ARM →
   AAPCS: args `r0`–`r3` then stack, return `r0` (`r0:r1` for 64-bit), `r4`–`r11`
   callee-saved. Write the table for your target *once*.
3. **Translate decompiler names back to registers as you read.** `param_1` = first arg
   register, … ; `return uVarX` = the return register. Keep the mapping in your head so a
   "variable" that is really a scratch register doesn't mislead you.
4. **Recognize role by signature shape.** A single-pointer-arg `void f(T *args)` reached
   only indirectly (Ghidra: "Unknown calling convention") is the fingerprint of a
   table-dispatched handler. A function that returns into a register *pair* is returning a
   64-bit value. A function whose body never touches its declared later args is varargs or
   over-declared.
5. **Cross-check the argument layout against an independent manifest** when one exists.
   For Klipper that is the data dictionary; for an RPC system it might be an IDL/`.proto`;
   for a syscall it is the kernel's ABI table. Agreement between the decompiled `args[N]`
   and the manifest's parameter order promotes "I think arg 3 is X" to a fact.

**What changes off-target:**

- **x86-64 SysV:** integer args in `rdi, rsi, rdx, rcx, r8, r9` then stack; return in
  `rax` (`rax:rdx` for 128-bit); `rbx, rbp, r12–r15` callee-saved; floats in `xmm0–xmm7`.
- **Windows x64:** args in `rcx, rdx, r8, r9` (+ 32-byte shadow space); return `rax`.
- **AArch64 (ARM64):** args `x0–x7`, return `x0` (`x0:x1` for 128-bit), `x19–x28`
  callee-saved, floats in `v0–v7` — *no* soft-float helper calls, so the `__aeabi_*` tell
  of §6 disappears.
- **Hardware-float ARM (`-mfloat-abi=hard`):** float args/returns move to `s0–s15`/`d0–d7`
  and the `__aeabi_f*` helper calls vanish; you'd see VFP instructions inline instead.
- **Big-endian:** flips nothing about *which* register holds what, but flips the *word
  order* of a 64-bit `r0:r1` pair — know which half is which before you reassemble it.

---

## 9. Pitfalls

- **Trusting `param_N` as a stable variable instead of a register.** `param_1` is just
  "`r0` on entry." If the function overwrites `r0` early (very common — it's scratch), the
  decompiler may *reuse* the name or invent `uVarX`; don't assume `param_1` still holds the
  first argument three lines down. Symptom: an argument seems to "change value." Fix: track
  the register, not the name.
- **Losing the high word of a 64-bit return.** Tracking only `r0` on an `__aeabi_f2d`/
  `long long` return drops the `r1` half. Symptom: a `double` result that's mysteriously
  truncated or garbage. Fix: 64-bit returns are `r0:r1` (low:high) — account for both.
- **Reading "Unknown calling convention" as an error.** On the table-dispatched handlers
  it appears on *every* one (§4, §5) and means "no direct call site witnessed," not
  "broken." Symptom: you distrust a perfectly good handler. Fix: treat the banner over a
  `(uint32_t *args)` signature as confirmation it's an indirectly-dispatched handler.
- **Counting parameters by registers instead of array indices.** A Klipper handler takes
  *one* register (`r0` = the `args` pointer); its parameter *count* is the number of
  `args[N]` it reads, which can far exceed four (the 10-arg `start_prtouch_pres`,
  `deliverables/prtouch_v3.md:568-586`). Symptom: "but AAPCS only has four arg registers —
  where do args 5–10 go?" Fix: they're array elements behind one pointer, not separate
  register/stack args.
- **Mistaking an EXTERNAL husk for the real body.** `__aeabi_f2d`'s `halt_baddata()` body
  is an *unresolved import* in this `.o`, not the helper's logic (§6, chapter 1's EXTERNAL
  block). Symptom: "the float-convert function does nothing." Fix: it's defined elsewhere;
  to read its body, disassemble the linked image where the symbol resolves.
- **Forgetting the Thumb bit.** A function pointer with bit 0 set isn't a misaligned
  address; it's the Thumb-state marker (chapter 1's `Value 00000001`). Symptom: an
  "off-by-one" address in a function table. Fix: clear bit 0 to get the byte address.

---

## 10. Exercise

You have the named decomp files under `evidence/2026-05-27_ghidra_prtouch_v3/` and the
data dictionary `evidence/2026-05-28_noz_mcu_F008.dict.json`.

1. **Label every `args[N]` from the dictionary alone.** Open
   `command_config_prtouch_step@00011014.c`. Using *only* the dictionary line
   `config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u`, annotate
   each of `*args`, `args[1]`, `args[2]`, `args[3]`, `args[4]` with its parameter name.
   Confirm `args[0]` is the oid and that exactly five parameters map to five indices.

2. **Predict, then verify, the handler shape.** *Before* opening it, predict that
   `command_config_prtouch_apax` must have the `void command_X(uint32_t *args)` shape and
   that `args[0]` is the oid. Then open
   `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_apax@000112f4.c` and check.
   You will find:

   ```c
   void command_config_prtouch_apax(uint32_t *args)
   {
     pr_apax.oid = *args;
     pr_apax.oid_estp = args[1];
     return;
   }
   ```

   Two parameters used (`args[0]`, `args[1]`). Match them against the dictionary line
   `config_prtouch_apax oid=%c oid_estp=%c` and confirm `args[0]=oid`, `args[1]=oid_estp` —
   the shortest possible instance of the pattern, and proof the shape holds even for a
   two-line body.

3. **Find a handler that exceeds four parameters.** Read the deliverable's `args[N]` table
   for `command_start_prtouch_pres` (`deliverables/prtouch_v3.md:568-586`). It runs to
   `args[9]`. In one sentence, explain why this does *not* violate AAPCS's "four argument
   registers" rule (hint: how many registers does the *handler* take?).

4. **Spot the 64-bit-return tell.** List the `__aeabi_*` files under
   `evidence/2026-05-27_ghidra_prtouch_v3/`. Identify which ones convert *to* a 64-bit type
   by name (e.g. `__aeabi_f2d` = float→double) and state, from AAPCS, which register pair
   carries their result. Then explain why every one of these files shows a
   `halt_baddata()` body instead of real arithmetic (hint: chapter 1's EXTERNAL block).

5. **Generalize.** Take any small C function you can compile (`gcc -O2 -c -S foo.c` for the
   asm, or load the `.o` in a decompiler) on your own machine's architecture. Identify, in
   the disassembly, where the first argument arrives and where the return value is placed,
   and confirm it matches *your* arch's calling-convention table from §8. State what would
   change if the function returned a 64-bit value.

> **Checkpoint:** you can now read decompiler output as a thin skin over the machine
> contract — `param_1` is `r0`, `return uVarX` is `r0`, a 64-bit return is `r0:r1` — and you
> can identify a Klipper command handler by its `void command_X(uint32_t *args)` shape,
> with `args[0]` the oid and `args[1..N]` the dictionary's parameters in order. Next chapter
> (Ch. 3) takes these *named*, ISA-decoded handlers and reads their **typeless** bodies — the
> `*(int *)(base + k)` field accesses, the `p += S` stride loops, the ring-buffer shifts —
> to rebuild the `pr_pres` record those `args[]` unpack into, without any debug types.
