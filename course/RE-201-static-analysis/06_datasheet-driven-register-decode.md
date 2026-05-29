# RE 201 · Chapter 6 — Datasheet-Driven Reconstruction: The CS1237 Opcodes and Config Register

> **Objective.** After this chapter you can reconstruct an undocumented peripheral
> chip's *command protocol* and its *configuration-register layout* by triangulating
> decompiled bit-bang code against a vendor datasheet — and you will have lived the
> case where a single observed hardware value **refutes** a plausible-but-wrong bit
> layout. The binary tells you *how* the MCU talks to the chip (the opcodes it clocks
> out, the clock counts, the bit order, the direction flips); the datasheet tells you
> *what* those bytes mean (which register, which fields). Where the two converge you
> have an **identification**; where the datasheet alone is ambiguous, a real observed
> value is the tiebreaker.

---

## 1. Concept

When the device under analysis is not the whole system but a *peripheral chip* hanging
off an MCU — a sensor, an ADC, a flash part, a fuel-gauge — the reversing problem
splits cleanly in two:

- **The binary is the protocol.** The MCU firmware contains the *exact* byte sequence
  it sends to the chip: which opcodes it clocks out, in what bit order, how many clock
  pulses, when it turns the shared data line from output to input. That is ground truth
  for *how the two parts talk*. It is in the instruction stream, so it survives even a
  total absence of documentation.
- **The datasheet is the meaning.** A chip's datasheet tells you that opcode `0x65` is
  "write configuration register," that the register is one byte, and that bits [5:4]
  are the sample-rate selector. That is ground truth for *what the bytes mean*. It is
  the only place the field *names* ever existed.

Neither source alone identifies the chip. The binary clocks out `0x65` whether you know
what `0x65` means or not. The datasheet describes a register layout whether or not *this*
firmware uses it. **Identification is the point where the two converge:** a 7-bit opcode
`0x65` for *write-register* and `0x56` for *read-register*, plus a one-byte config
register, is the fingerprint of the **Chipsea CS1237** — and it is specifically *not* the
HX711, the obvious decoy in this family, because **the HX711 has no register at all**
(its gain is set by the *number of trailing clock pulses*, not by a written byte). Two
chips, same 2-wire bit-bang shape; the register opcodes are what tell them apart.

The second half of the chapter is subtler and is the one worth internalizing. Once you
know the register is one byte with four packed fields, the datasheet *table* tells you
the fields exist — but a hand-drawn datasheet table is exactly the kind of thing a tired
engineer transcribes off-by-one. The field **positions** are pinned not by reading the
datasheet but by decoding **real observed values**: three live `pres_cfg_regs` settings
(`0x3C`, `0x2C`, `0x38`) admit *exactly one* consistent bit layout, and that single
observation refuted an earlier, plausible-looking encoder that had every field shifted
one bit too high. This is the golden rule of the whole series — *a claim is solid when
two independent sources agree; a single real measurement outweighs any amount of
careful-looking inference* — paying rent in a place you would not expect.

> **Where this sits in 201.** Chapter 1 read the *container* (`prtouch_v3.o` is a
> not-stripped ARM `ET_REL` with DWARF). Chapter 3 taught you to read the
> *typeless-but-named* decompiler output and reconstruct the `pr_pres` struct from its
> offsets. This chapter takes two of those named functions — `pres_csx_w_cfg` and
> `pres_csx_r_cfg` — and reads the *protocol they implement*, then closes the loop with
> a datasheet and a hardware observation. You already know these are clean, named,
> DWARF-typed functions on a 32-bit LE ARM object; we will not re-derive that.

---

## 2. The two functions, and why they are the protocol

Two functions in `prtouch_v3.o` carry the chip's *register* protocol. Their names came
free from `.symtab` (Chapter 1, §6: `pres_csx_w_cfg` and `pres_csx_r_cfg` are both
`FUNC GLOBAL`), and the names already pre-announce the finding: `csx` = the chip, `w_cfg`
= *write config register*, `r_cfg` = *read config register*. **A chip that has a config
register to write and read is not an HX711.** But a name is one source; the bytes are the
second. Here is the write-register function, whole, exactly as Ghidra renders it from the
object — `pres_csx_w_cfg`, taking a channel and the `cfg_regs` byte to program:

```c
/* pres_csx_w_cfg @ 00010154 */

/* WARNING: Unknown calling convention */

uint32_t pres_csx_w_cfg(int32_t ch,uint32_t cfg_regs)

{
  uint8_t uVar1;
  int iVar2;
  uint uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint uVar6;
  uint32_t j;
  /* … 12 more `j_NN` loop-counter temporaries declared, elided … */

  gpio_out_write(pr_pres.clk_pin[ch].pin,0);
  j = 10;
  do {
    j = j - 1;
  } while (j != 0);
  iVar2 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
  if (iVar2 != 0) {
    uVar6 = pr_pres.buf_pres.dly_tick[ch];
    uVar3 = timer_read_time();
    if (uVar6 < uVar3) {
      uVar3 = uVar3 - uVar6;
    }
    if (uVar3 < 14400000) {
      return 0x80000000;
    }
  }
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c:1-44`; the
13 `j_NN` temporaries between lines 14 and 29 elided — each is one of the busy-wait
counters you see used below)*

That prologue is the **DRDY handshake** shared with the normal read path: drive `clk_pin`
low, spin ~10 iterations (`j`), and if the data line `sdi_pin` is still high *and* it has
been high too long (`< 14400000` ticks since the last activity), bail out with the busy
sentinel `0x80000000`. We met that exact sentinel and tick budget in the read-path notes
(`deliverables/prtouch_v3.md:171`). Hold that thought; the *register* protocol proper
starts after the chip's pending 24-bit sample is clocked through.

The next span clocks out the chip's current conversion (24+3 bits, discarded here), then
does the thing this chapter is about — it flips the shared data line to **output** and
clocks out a literal opcode:

```c
  uVar4 = uVar3 >> 5;
  if ((int)(uVar3 * 8) < 0) {
    uVar4 = uVar4 | 0xff000000;
  }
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
  gpio_out_write(pr_pres.clk_pin[ch].pin,1);
  j_7 = 10;
  do {
    j_7 = j_7 - 1;
  } while (j_7 != 0);
  gpio_out_write(pr_pres.clk_pin[ch].pin,0);
  j_8 = 10;
  do {
    j_8 = j_8 - 1;
  } while (j_8 != 0);
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    j_9 = 10;
    do {
      j_9 = j_9 - 1;
    } while (j_9 != 0);
    gpio_out_write(pr_pres.sdo_pin[ch].pin,((cfg_regs << (uVar3 & 0xff)) << 0x18) >> 0x1f);
    j_10 = 10;
    do {
      j_10 = j_10 - 1;
    } while (j_10 != 0);
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_11 = 10;
    do {
      j_11 = j_11 - 1;
    } while (j_11 != 0);
    uVar3 = uVar3 + 1;
  } while (uVar3 != 8);
  uVar1 = gpio_in_setup((char)pr_pres.sdx_pin_val[ch],1);
  pr_pres.sdi_pin[ch].pin = uVar1;
  gpio_out_write(pr_pres.clk_pin[ch].pin,1);
  j_12 = 10;
  do {
    j_12 = j_12 - 1;
  } while (j_12 != 0);
  gpio_out_write(pr_pres.clk_pin[ch].pin,0);
  j_13 = 10;
  do {
    j_13 = j_13 - 1;
  } while (j_13 != 0);
  uVar5 = timer_read_time();
  pr_pres.buf_pres.dly_tick[ch] = uVar5;
  return uVar4;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c:68-137` —
the entire body from the end of the 24-bit sample read to the function's return)*

This is the whole register-write transaction. Before reading a datasheet, notice that
*everything you need to identify the chip is already on the page*: an opcode `0x65`
clocked out 7 times, a one-clock gap, an 8-bit `cfg_regs` clocked out, and a direction
flip on the data line. Now the landmarks.

---

## 3. Landmark walkthrough — reading a bit-bang transaction

A bit-bang routine looks like noise — `gpio_out_write`, a spin loop, `gpio_out_write`,
a spin loop — until you learn its five signposts. Each one is a *protocol fact*.

**Landmark 1 — the literal opcode `0x65`, clocked out MSB-first, 7 bits.** The single
most important line in the function is:

```c
gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x65 << (uVar3 & 0xff)) << 0x19) >> 0x1f);
```

*(verbatim, `pres_csx_w_cfg@00010154.c:81`)*

Decode the shift arithmetic, because it tells you *bit order* — and bit order is half of
a protocol. `uVar3` is the loop counter, running `0, 1, … 6` (the loop exits on
`uVar3 != 7`, Landmark 4). For each `uVar3`:

- `0x65 << uVar3` shifts the opcode left by the bit index.
- `<< 0x19` (= `<< 25`) shifts the result left another 25 bits into a 32-bit word, so
  that the bit we want lands in **bit 31** (the sign bit).
- `>> 0x1f` (= `>> 31`, *unsigned* — note the `(uint)` cast) pulls that one bit down to
  bit 0, producing `0` or `1`.

Combined, on iteration `uVar3` the expression evaluates bit `(7 - 1 - uVar3)` of `0x65` —
i.e. it walks the opcode from its **most-significant of 7 bits down to the least**. So
`0x65 = 0b1100101` goes out as `1, 1, 0, 0, 1, 0, 1` — **MSB-first, 7 bits.** That is the
protocol's bit order, read straight off the shift constants. `0x65` is the CS1237's
*write-register* command opcode `[DS]` (`deliverables/prtouch_v3.md:153-154`).

**Landmark 2 — the data-line direction flip `gpio_out_setup` ↔ `gpio_in_setup`.** A 2-wire
chip shares one line for data-in and data-out (SDO/SDI are the same physical pin); the
host must *turn it around* to drive it. Immediately before the opcode loop:

```c
uVar5 = gpio_out_setup((char)pr_pres.sdx_pin_val[ch],0);
pr_pres.sdo_pin[ch].pin = uVar5;
```

*(verbatim, `pres_csx_w_cfg@00010154.c:72-73`)*

`gpio_out_setup` reconfigures the GPIO behind `sdx_pin_val[ch]` as an **output** (initial
level `0`) and stashes the handle in `sdo_pin[ch]` — *now the host drives the line*. After
the `cfg_regs` byte is sent, the mirror call hands it back:

```c
uVar1 = gpio_in_setup((char)pr_pres.sdx_pin_val[ch],1);
pr_pres.sdi_pin[ch].pin = uVar1;
```

*(verbatim, `pres_csx_w_cfg@00010154.c:122-123`)*

`gpio_in_setup` reconfigures the *same* underlying pin (`sdx_pin_val[ch]`) as an **input**
and stores the handle in `sdi_pin[ch]`. **The single physical pin is `sdo_pin` while the
host writes and `sdi_pin` while the chip drives.** Recognizing this turnaround is what lets
you say "shared data line" — a hallmark of these 2-wire Chipsea/AVIA parts — rather than
"separate MOSI/MISO."

**Landmark 3 — the 8-bit `cfg_regs` shift-out loop (`uVar3 != 8`).** After the gap clock,
the *configuration byte itself* goes out:

```c
gpio_out_write(pr_pres.sdo_pin[ch].pin,((cfg_regs << (uVar3 & 0xff)) << 0x18) >> 0x1f);
```

*(verbatim, `pres_csx_w_cfg@00010154.c:110`)*

Same MSB-first machinery, but two differences pin its width and meaning:

- The pre-shift is `<< 0x18` (= `<< 24`), not `<< 25`. Landing bit 31 from an
  `(cfg_regs << uVar3) << 24` means the selected bit is `(8 - 1 - uVar3)` — an **8-bit**
  field walked MSB-first. (Opcode used `<< 25` because it was a *7*-bit field; the extra
  shift count is exactly the difference between a 7-bit and an 8-bit quantity.)
- The loop exits on `uVar3 != 8` (Landmark 4), confirming **8 clocks → 8 bits.**

So the transaction is: 7-bit opcode `0x65`, then a 1-clock gap, then the **8-bit
`cfg_regs`**. A one-byte register written by an opcode — *exactly* a CS1237 register
write; *nothing* an HX711 can do.

**Landmark 4 — the loop terminators `uVar3 != 7` and `uVar3 != 8` (and the gap clock
between them).** The two `do { … } while (uVar3 != N)` counters are how you read *clock
counts* off a bit-bang loop without counting `gpio_out_write` calls by hand. Between the
two loops sits a lone clock pulse with **no `sdo_pin` write**:

```c
gpio_out_write(pr_pres.clk_pin[ch].pin,1);   /* SCK high  */
j_7 = 10; do { j_7 = j_7 - 1; } while (j_7 != 0);
gpio_out_write(pr_pres.clk_pin[ch].pin,0);   /* SCK low   */
j_8 = 10; do { j_8 = j_8 - 1; } while (j_8 != 0);
```

*(verbatim, `pres_csx_w_cfg@00010154.c:93-102`)*

That is the **gap clock**: one SCK pulse with the data line untouched, which the CS1237
uses to latch the opcode and switch into register-access mode before the byte arrives
(`mainline_klipper/docs/cs1237_protocol.md:78-79`). A bare clock pulse with no data write,
sitting between two data loops, is a protocol *phase boundary* — always note it.

**Landmark 5 — the half-period spin `j = 10; do { j = j - 1; } while (j != 0);`.** Every
SCK edge is followed by the same ten-iteration countdown. This is the software clock
half-period — `prtouch_delay_us` inlined — *not* a real microsecond delay
(`deliverables/prtouch_v3.md:178`: "a fixed ~10-iteration busy loop … not a true µs").
You do not decode its value; you *recognize* it so it stops being visual clutter. Once you
mentally collapse every `j_NN` spin to "SCK half-period," the function reads as a clean
sequence: *handshake → read 24+3 → flip to output → 7×opcode → gap → 8×cfg → flip to
input → finish*.

### The read-register counterpart confirms the opcode pair

`pres_csx_r_cfg` is the same skeleton with two surgical differences — and those
differences are the rest of the identification. First, the opcode literal is `0x56`, not
`0x65`:

```c
gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x56 << (uVar3 & 0xff)) << 0x19) >> 0x1f);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_r_cfg@000103e8.c:82`)*

Identical `<< 0x19` / `>> 0x1f` MSB-first machinery, identical `uVar3 != 7` loop — a
**7-bit opcode `0x56`**, the CS1237 *read-register* command `[DS]`
(`deliverables/prtouch_v3.md:154`). Second, where the write function *drove* the byte out,
the read function flips the line back to input *first* and then **samples** 8 bits, MSB
down to LSB:

```c
  uVar1 = gpio_in_setup((char)pr_pres.sdx_pin_val[ch],1);
  pr_pres.sdi_pin[ch].pin = uVar1;
  uVar3 = 7;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    j_9 = 10;
    do {
      j_9 = j_9 - 1;
    } while (j_9 != 0);
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_10 = 10;
    do {
      j_10 = j_10 - 1;
    } while (j_10 != 0);
    iVar2 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
    *r_reg = *r_reg | iVar2 << (uVar3 & 0xff);
    bVar7 = uVar3 != 0;
    uVar3 = uVar3 - 1;
  } while (bVar7);
```

*(verbatim, `pres_csx_r_cfg@000103e8.c:104-122`)*

Read this against the write loop and the symmetry is the proof:

- The loop counter runs **`uVar3 = 7` down to `0`** (`bVar7 = uVar3 != 0` is the exit
  test), and each bit is OR'd in at position `uVar3` via `iVar2 << uVar3`. Counting *down*
  while shifting *up* is the read-side way to assemble an **MSB-first** byte — the mirror
  of the write side's count-up-shift-down.
- `gpio_in_read(pr_pres.sdi_pin[ch].pin)` *samples* the line; the write loop *drove*
  `sdo_pin`. Same physical pin (`sdx_pin_val[ch]`), opposite direction — Landmark 2 again.
- The result accumulates into `*r_reg`, the caller's out-parameter. This is the readback
  the state machine compares against the value it wrote, to confirm the write took
  (`mainline_klipper/docs/cs1237_protocol.md:95-98`).

**Two opcodes (`0x65` write, `0x56` read) operating on a one-byte register, both
MSB-first over a shared, turned-around data line.** The binary has now told us the entire
register protocol. That is the *how*. For the *what*, open the datasheet.

---

## 4. Triangulating against the datasheet — identification

We have, from the binary alone:

| Observation (from decomp) | Evidence |
|---|---|
| 7-bit opcode `0x65` clocked MSB-first, then writes an 8-bit byte | `pres_csx_w_cfg@00010154.c:81,110` |
| 7-bit opcode `0x56` clocked MSB-first, then reads back 8 bits | `pres_csx_r_cfg@000103e8.c:82,118-119` |
| The register is exactly **one byte** | both loops exit at `uVar3 != 8` / `uVar3 = 7..0` |
| Shared, turned-around data line (SDO/SDI on one pin) | `gpio_out_setup`/`gpio_in_setup` on `sdx_pin_val[ch]` |
| Normal sample read is **27 clocks** (24 data + 3) | `deliverables/prtouch_v3.md:170-171` |

The CS1237 datasheet `[DS]` supplies the meaning: write-register opcode `0x65`,
read-register opcode `0x56`, a single 8-bit configuration register selecting reference
output, sample rate, PGA gain, and channel. **Every binary observation has a datasheet
counterpart, and the opcodes match to the byte.** That convergence is the identification.
The deliverable records it as a six-source agreement — worth reading in full because it is
a model of the evidence rule:

```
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

*(verbatim, `deliverables/prtouch_v3.md:151-161`)*

And the correction that this finding overturned — the decoy this chapter warned about:

```
> Correction to prior work: `[PRIOR]`'s `ALGORITHMS.md` calls this "HX711-style." That is
> wrong for the K2 Plus active path — the `pres_csx_*` register opcodes are CS1237. HX711 is
> retained only as the `pres_use_hx711` build/config fallback.
```

*(verbatim, `deliverables/prtouch_v3.md:163-165`)*

This is exactly why you read the opcodes rather than the *shape*. An HX711 and a CS1237
both look like "2-wire, MSB-first, 24-bit, bit-banged." The prior RE saw that shape and
called it HX711. The shape is a false friend; the **register opcodes** (`0x65`/`0x56`) and
the **`cfg_regs` byte** are the discriminator, because the HX711 has neither — its gain is
selected by the *count of trailing clock pulses* with no byte written at all
(`course/04_mcu_and_cs1237.md:80-82`: HX711 register opcodes "none," config byte "n/a").

---

## 5. Pinning the field layout with a real value — the off-by-one-bit refutation

Identification told us the byte exists and selects rate/gain. It did **not** tell us
*which bits are which field*, and this is where a datasheet reading can quietly betray
you. The mainline driver doc states the layout we will *justify*, MSB→LSB:

```
| Bit | Field | Values |
|---|---|---|
| 6 | REFO  | 0 = REFO pin tri-stated; 1 = chip drives REFO with internal reference |
| 5–4 | SPEED | 00=10 Hz, 01=40 Hz, 10=640 Hz, 11=1280 Hz |
| 3–2 | PGA  | 00=gain 1, 01=gain 2, 10=gain 64, 11=gain 128 |
| 1–0 | CH    | 00=ChA (the only meaningful value on the single-channel CS1237) |
```

*(verbatim, `mainline_klipper/docs/cs1237_protocol.md:33-38`)*

Here is the trap. The *first* re-implementation of the encoder read the datasheet and
placed the fields one bit too high — SPEED at [6:5], PGA at [4:3]. That layout is not
absurd; it is the sort of off-by-one a hurried transcription produces, and **in isolation
it looks fine** — encode/decode round-trips against itself perfectly, every unit test you
write against your own encoder passes. What killed it was *hardware*. The published
record of this fix lives in `mainline_klipper/docs/cs1237_protocol.md` (the corrected
layout, line 43-47 below) and in the live encoder `mainline_klipper/klippy/extras/cs1237.py`;
the source-notes excerpt quoted next is the contemporaneous account of the moment it broke:

```
My first re-implementation shifted everything one bit too high (SPEED at [6:5], PGA
at [4:3]). It *looked* fine in isolation. Then we read three real `pres_cfg_regs`
values off the live printer: **60 (0x3C), 44 (0x2C), 56 (0x38)** for 1280/128,
640/128, 1280/64. Decode with the *correct* layout:
```

*(verbatim, `course/04_mcu_and_cs1237.md:99-103`)*

```
0x3C = 0011 1100 → SPEED=11(1280) PGA=11(128) ✓
0x2C = 0010 1100 → SPEED=10(640)  PGA=11(128) ✓
0x38 = 0011 1000 → SPEED=11(1280) PGA=10(64)  ✓
```

*(verbatim, `course/04_mcu_and_cs1237.md:104-108`)*

Walk why three values are *exactly* enough to pin the layout — neither one nor two would
do:

- **`0x3C` vs `0x2C`** differ only in bit 5 (`...11...` vs `...10...`), and the *label*
  changes from `1280` to `640` — the same rate column. So **bit 5 is part of SPEED**, and
  the SPEED field must include bits ≤ 5. This already *contradicts* the buggy [6:5]
  layout, in which bit 5 would be the *low* SPEED bit but bit 6 (a SPEED bit there) is `0`
  in all three observed values — leaving SPEED unable to reach `1280` at all.
- **`0x3C` vs `0x38`** differ only in bit 2 (`...1100` vs `...1000`), and the label
  changes from gain `128` to gain `64`. So **bit 2 is part of PGA**. The buggy [4:3]
  layout puts PGA's low bit at bit 3, which never changes across these three values —
  so that layout cannot explain the `128 → 64` transition either.
- Both transitions land where the **correct** layout predicts: SPEED at [5:4], PGA at
  [3:2]. The mainline doc states this is the *only* layout consistent with all three:

```
Bit layout **verified against three live `pres_cfg_regs` values** (2026-05-28):
`60`=1280/128, `44`=640/128, `56`=1280/64 — the only layout consistent with all
three is SPEED at bits[5:4] and PGA at bits[3:2]. (An earlier draft placed them at
[6:5]/[4:3], which would have encoded 1280/128 as `0x78` and mis-configured the
chip; corrected in `klippy/extras/cs1237.py`.)
```

*(verbatim, `mainline_klipper/docs/cs1237_protocol.md:43-47`)*

And the punchline — what the buggy encoder would have *shipped*:

```
My buggy encoder would have produced `0x78` for 1280/128 — wrong rate *and* gain.
```

*(verbatim, `course/04_mcu_and_cs1237.md:110`)*

Confirm `0x78` by hand under the buggy [6:5]/[4:3] layout: SPEED `11 << 5 = 0b0110_0000 =
0x60`, PGA `11 << 3 = 0b0001_1000 = 0x18`; OR them → `0b0111_1000 = 0x78`. A working chip
wants `0x3C` for 1280/128; the buggy encoder emits `0x78`. That single divergence — *not a
test failure, a hardware observation* — is what refuted the layout. The corrected encoder,
which ships in `mainline_klipper/klippy/extras/cs1237.py`, is small enough to read whole
(quoted here from the source-notes transcription, but the published copy is authoritative):

```python
_RATE_BITS = {10: 0, 40: 1, 640: 2, 1280: 3}
_GAIN_BITS = {1: 0,  2: 1, 64: 2, 128: 3}

def _encode_cfg(sample_rate, gain, refo_enabled=False):
    cfg = (_RATE_BITS[sample_rate] << 4) | (_GAIN_BITS[gain] << 2)
    if refo_enabled:
        cfg |= 0x40
    return cfg
```

*(verbatim, `course/04_mcu_and_cs1237.md:113-121`; the live fix in
`mainline_klipper/klippy/extras/cs1237.py`)*

Note `<< 4` (SPEED at [5:4]), `<< 2` (PGA at [3:2]), and `0x40` (REFO at bit 6) — the
positions the three observed values *forced*. Encode 1280/128 with it: `3 << 4 = 0x30`,
`3 << 2 = 0x0C`, OR → `0x3C`. The encoder now agrees with the chip.

> **The transferable lesson.** A datasheet field table is a *secondary* source — it is
> someone's transcription, and transcriptions drift by a bit. A real register value read
> off the running part is a *primary* source. When the two conflict, the measurement
> wins. One correct observed value (`0x3C`) was worth more than a confident reading of the
> datasheet table; three of them eliminated every competing layout. That is the project's
> golden rule (a claim is solid only with two agreeing sources) applied to bit-fields:
> here the two sources are *the datasheet's field set* and *the hardware's actual bytes*,
> and only their intersection is trustworthy.

---

## 6. Diagram — the config byte and the write-register wire sequence

```{mermaid}
flowchart TB
  subgraph BYTE["CS1237 config register — one byte, MSB→LSB"]
    direction LR
    B7["bit7<br/>(reserved)"]
    B6["bit6<br/>REFO"]
    B54["bits5:4<br/>SPEED"]
    B32["bits3:2<br/>PGA"]
    B10["bits1:0<br/>CH"]
  end

  subgraph VALS["the three live pres_cfg_regs that pinned the layout"]
    direction TB
    V3C["0x3C = 0011 1100<br/>REFO=0 · SPEED=11→1280 · PGA=11→128 · CH=00"]
    V2C["0x2C = 0010 1100<br/>REFO=0 · SPEED=10→640 · PGA=11→128 · CH=00"]
    V38["0x38 = 0011 1000<br/>REFO=0 · SPEED=11→1280 · PGA=10→64 · CH=00"]
  end
  B54 -. "bit5 flips 0x3C↔0x2C: 1280↔640" .-> VALS
  B32 -. "bit2 flips 0x3C↔0x38: 128↔64" .-> VALS

  REFUTE["BUGGY layout SPEED[6:5]/PGA[4:3]<br/>encodes 1280/128 as 0x78 — refuted by 0x3C"]
  VALS -. "observed 0x3C ⇒ wrong" .-> REFUTE

  subgraph WIRE["pres_csx_w_cfg wire sequence (SCK = clk_pin)"]
    direction TB
    W1["24+3 sample clocks<br/>(pending conversion, discarded)"]
    W2["gpio_out_setup(sdx_pin_val[ch]) → SDO drives line<br/>(sdo_pin)"]
    W3["7 clocks: opcode 0x65, MSB-first<br/>((0x65 &lt;&lt; uVar3) &lt;&lt; 0x19) &gt;&gt; 0x1f, uVar3≠7"]
    W4["1 GAP clock (SDO untouched)<br/>latch opcode → register mode"]
    W5["8 clocks: cfg_regs byte, MSB-first<br/>((cfg_regs &lt;&lt; uVar3) &lt;&lt; 0x18) &gt;&gt; 0x1f, uVar3≠8"]
    W6["gpio_in_setup(sdx_pin_val[ch]) → release line<br/>(sdi_pin)"]
    W7["1 finishing clock → commit"]
    W1 --> W2 --> W3 --> W4 --> W5 --> W6 --> W7
  end
  W5 -. "the byte clocked out here is one of" .-> BYTE
```

The figure ties the three artifacts together: the **byte layout** (top) is *pinned* by
the **three live values** (middle), which simultaneously *refute* the off-by-one encoder;
and that byte is what the **wire sequence** (bottom, read straight from `pres_csx_w_cfg`)
clocks out in step W5, after opcode `0x65` and the gap clock.

---

## 7. Recreate-anywhere recipe

The chip changes; the method does not. To reconstruct any peripheral's command protocol
and register layout:

1. **Find the talk-to-the-chip functions.** Names help when present
   (`pres_csx_w_cfg`); when stripped, find them by their *shape* — a routine that
   toggles two GPIOs in a tight loop with no other side effects is a bit-bang transfer.
   Cross-reference from the higher-level driver that sets sample rate / reads samples.
2. **Read the bit order off the shift constants, not by guessing.** `((v << i) << K)
   >> 31` with the loop counting *up* is MSB-first of a `(32-K)`-bit field; counting the
   loop *down* while shifting the read bit *up* (`acc |= bit << i`) is the read-side
   MSB-first. SPI/I²C HALs hide this; bit-bang exposes it.
3. **Count clocks by the loop terminators, not by eye.** `while (i != N)` is `N` clocks.
   A lone clock pulse *between* two data loops, with no data write, is a phase boundary
   (gap/ack/turnaround) — note it; it is usually in the datasheet's timing diagram.
4. **Spot the data-line turnaround.** A reconfigure-as-output before transmit and
   reconfigure-as-input before receive, on the *same* pin handle, means a shared
   bidirectional line — and is itself a chip-family fingerprint.
5. **Match opcodes/clock-counts to a candidate datasheet to identify the part.** Two
   independent matches (e.g. an opcode pair *and* a register-bit-count) beat one. Beware
   decoys with the same bus *shape* but different protocols (CS1237 vs HX711; SPI flash
   parts that share `0x9F`/`0x03` but differ on status-register bits).
6. **Pin register-field positions with observed values, never the datasheet table
   alone.** Collect real register settings (from config files, a logic-analyzer capture,
   or `i2cget`/register-dump tooling), pair each with its known human meaning
   (rate/gain), and find the *single* bit layout consistent with all of them. One value
   that differs from another in exactly one bit, with a one-field change in meaning,
   localizes that field. Three well-chosen values typically eliminate every off-by-one
   competitor.

**What changes off-target.** A genuine SPI/I²C peripheral (not bit-banged) hides the bit
order inside the HAL — you read the *register address byte* and the HAL's bit-order config
instead of shift constants, and you confirm clock counts from the peripheral's FIFO
width. Big-endian register layouts flip MSB/LSB-first reasoning. A chip with a *multi*-byte
register file (vs CS1237's single byte) needs the *address* decoded too — find the
register-pointer write that precedes the data. The "observed value pins the layout" step is
universal: it applies equally to a packed status word, a flags field, or a fixed-point
format.

---

## 8. Pitfalls

- **Identifying by bus shape instead of opcodes.** "2-wire, 24-bit, MSB-first" matches
  *both* CS1237 and HX711. Symptom: you confidently label it HX711 and write a driver
  that sets gain by trailing-clock-count — then the real chip ignores you because it
  wanted a *written register*. Fix: the register opcodes (`0x65`/`0x56`) and the
  `cfg_regs` byte are the discriminator; HX711 has neither
  (`deliverables/prtouch_v3.md:163-165`).
- **Trusting a datasheet field table over a measured value.** Datasheet tables are
  transcriptions and drift by a bit. Symptom: an encoder that round-trips perfectly
  against itself yet mis-configures the chip (the `0x78`-for-1280/128 bug). Fix: decode
  at least one — ideally three — *real* register values and demand the layout explain
  all of them (`course/04_mcu_and_cs1237.md:99-110`).
- **Reading bit order backwards.** `<< 0x19` (25) for a 7-bit field vs `<< 0x18` (24)
  for an 8-bit field is the *only* difference between the opcode and the cfg loop in
  `pres_csx_w_cfg` — miss it and you transmit the byte LSB-first. Fix: the pre-shift
  constant equals `32 - field_width`; verify against the loop's bit width
  (`pres_csx_w_cfg@00010154.c:81,110`).
- **Counting the spin loop as protocol.** The `j = 10; do { … } while (j != 0)` after
  every edge is the SCK half-period, not a data bit. Symptom: you "count" 80 clocks in a
  function that sends 8. Fix: collapse every `j_NN` spin to "half-period" before counting
  edges (`deliverables/prtouch_v3.md:178`).
- **Forgetting the gap/finishing clocks when counting.** The write transaction is not
  `7 + 8 = 15` clocks; it is `7 + 1(gap) + 8 + 1(finish)`. Symptom: your logic-analyzer
  capture has "two extra clocks" you can't explain. Fix: the bare-clock-pulse landmarks
  (`pres_csx_w_cfg@00010154.c:93-102`, and the closing pulse at `124-129`) are real
  protocol phases.

---

## 9. Exercise

You have the two decomp files
(`evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c` and
`pres_csx_r_cfg@000103e8.c`), the protocol doc, and the bit-field table from §5.

1. **Decode the remaining two live values by hand.** Using the *correct* layout (REFO
   bit6, SPEED [5:4], PGA [3:2], CH [1:0]), expand `0x2C` and `0x38` to binary and read
   off each field. Confirm they are **640/128** and **1280/64** respectively, matching the
   labels in `course/04_mcu_and_cs1237.md:106-107`. (Check: `0x2C = 0010 1100`,
   `0x38 = 0011 1000`.)
2. **Implement and refute the buggy layout.** Write the off-by-one encoder the first draft
   used — SPEED at [6:5], PGA at [4:3] (`cfg = (rate << 5) | (gain << 3) | refo<<6`) — and
   encode 1280/128. Show you get **`0x78`**, not `0x3C`. Then state, in one sentence, why
   the single observed value `0x3C` is sufficient to reject your encoder even though it
   passes every test you could write against *itself*.
3. **Cite the opcode line.** Point to the *exact file and line* where the literal `0x65`
   is clocked out, and decode its shift expression to prove the bit order is MSB-first.
   (Answer: `pres_csx_w_cfg@00010154.c:81`,
   `gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x65 << (uVar3 & 0xff)) << 0x19) >> 0x1f);`
   — `<< 0x19` then `>> 0x1f` selects bit `(7-1-uVar3)` of `0x65`, walking MSB→LSB.)
4. **Map write to read.** In `pres_csx_r_cfg`, identify (a) the opcode literal and its
   line, (b) the line that switches the shared pin from output back to input, and (c) the
   line that *samples* a readback bit and OR's it into `*r_reg`. State how the read loop's
   `uVar3 = 7 … 0` (count-down) assembles the *same* MSB-first byte the write loop sent
   count-up.
5. **Generalize.** Pick any peripheral you can read a register off (an I²C sensor with
   `i2cget`, an SPI flash status register, a PMIC). Collect three register values whose
   human meaning you know, and pin one field's bit position from a single one-bit-different
   pair — exactly the move that pinned SPEED's bit 5 here.

> **Checkpoint:** you can take a bit-bang transfer routine and read its *opcodes, bit
> order, clock counts, and data-line turnarounds* straight off the shift constants and
> loop terminators; match those to a datasheet to *identify* the part (and reject a
> same-shape decoy); and pin its register-field layout with observed hardware values,
> knowing that one real measurement outranks a datasheet table. Next chapter (Ch. 7) stays
> in the same bit-bang routines but follows the *sample-acquisition* path: the exact clock
> count, the sign-extension, the data-ready handshake — and the busy-loop timing trap where
> a "delay" is really a fixed iteration count, not a calibrated microsecond. The discipline
> carries over: the binary is the *how*, a second source is the *what*, and a measurement
> settles the tie.
