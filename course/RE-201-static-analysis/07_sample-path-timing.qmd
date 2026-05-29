# RE 201 · Chapter 7 — Reading the Sample Path: Clock Counts, Sign-Extension, and the Busy-Loop Timing Trap

> **Objective.** After this chapter you can read a bit-bang serial-ADC acquisition
> routine *end to end* — recover the exact clock-pulse count, the bit order, the
> post-shift, the sign-extension, and the data-ready/timeout handshake — straight from
> the decompiled toggling of two GPIOs. And you will recognize the chapter's central
> trap: a "delay" in firmware is very often a **fixed iteration count**, not a calibrated
> microsecond value, so the symbol `delay_us` is a *misnomer* and porting that loop
> requires recomputing it for the target's clock. You will see what the busy-loop becomes
> on a clock-correct re-implementation.

---

## 1. Concept

Chapter 5 took you from a command *name* in the Klipper data dictionary
(`start_prtouch_pres`, `read_prtouch_pres`) to the exact handler function, and read its
*prologue* to recover argument counts. Chapter 6 stayed in the bit-bang routines to decode
the CS1237's *opcodes and config-register* layout against the datasheet. This chapter reads
the same routines' remaining half — the handler **body** that touches silicon: the routine
that clocks a sample out of the load-cell ADC by wiggling two pins.

A serial-ADC read in firmware has a near-universal shape, regardless of which ADC or MCU:

1. **Select the device / lower the clock** so the data line can be observed.
2. **Wait for data-ready (DRDY).** Many ADCs signal "a conversion is ready" by pulling
   the shared data line low. The read loop spins until it sees that — *with a timeout*,
   because a missing or mis-wired device would otherwise hang the MCU forever. The
   timeout path returns a **sentinel value** the caller recognizes as "no data."
3. **Clock N pulses, sampling the data line each pulse**, assembling an integer
   **MSB-first**: `acc = acc*2 + bit`.
4. **Post-process the raw word.** The clock count `N` is rarely the sample width: serial
   ADCs append *trailing* clocks that carry no data but select the *next* conversion's
   rate/gain. So the real value is `raw >> (N − width)`, and then you **sign-extend** the
   top data bit because the sample is two's-complement.

The transferable principle: **the clock count and the post-shift tell you the sample
geometry.** Count the loop iterations → that is `N`. Read the shift amount → `N − width`
gives the number of trailing config/status clocks. Read the sign-extend test → it names
the sign bit, which confirms the width again. Three numbers (`N`, the shift, the
sign-bit), all visible in the decompile, fully specify the wire format. For our target —
the Chipsea **CS1237** — those numbers are `N = 27`, shift `= 3`, sign bit `= 23`
(27 = 24 data bits + 3 trailing config clocks).

And then the trap. The half-period of each clock pulse — the thing that sets the SCK
*frequency* — is almost never a real time value in hand-rolled firmware. It is a
**busy-loop**: `j = 10; do j--; while (j);`. Ten loop iterations is *some* number of CPU
cycles on *this* MCU at *this* clock; it is **not** a microsecond, and it is **not**
portable. A function literally named `prtouch_delay_us` in this firmware does exactly
this — and the deliverable warns, in plain words, that it is "not a true µs"
(`deliverables/prtouch_v3.md:178`). Treating it as a calibrated delay is how a port ends
up clocking the chip at the wrong rate. §7 shows what a clock-correct port writes instead.

Our worked example is the CS1237 read routine `pres_get_datas@0001066c` from the K2 Plus
nozzle-MCU object — the same `prtouch_v3.o` Chapters 1–5 dissected. It is short enough to
show *whole*, which is the right way to learn a sample-path routine: every landmark is on
one screen.

---

## 2. What you are actually staring at — the whole routine

Here is `pres_get_datas` **exactly** as Ghidra renders it, all 77 lines, untouched. It is
named and lightly typed because (Chapter 1) this object is *not stripped* and ships DWARF
— so unlike the RE 301 exemplar there are no `FUN_`/`DAT_` to recover here; the work is
reading the *logic*. Two paths share the function: a `use_adcx == 0` bit-bang path (the
K2 Plus path, lines 19–63) and a `use_adcx != 0` internal-ADC path (lines 64–75).

```c
/* pres_get_datas @ 0001066c */

/* WARNING: Unknown calling convention */

uint32_t pres_get_datas(int32_t ch)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint32_t j;
  uint32_t j_2;
  uint32_t j_1;
  uint32_t j_3;
  uint32_t j_4;
  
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
  else {
    iVar4 = 0x1f6;
    iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);
    while ((iVar1 != 0 && (iVar4 = iVar4 + -1, iVar4 != 0))) {
      j = 10;
      do {
        j = j - 1;
      } while (j != 0);
      iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);
    }
    uVar2 = gpio_adc_read(pr_pres.adc_pin[ch].chan);
  }
  return uVar2;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c:1-77`)*

This is dense, but it is not opaque — every construct is one of the four concept pieces
from §1, plus the busy-loop trap repeated five times. Train your eye on the landmarks.

### Landmark walkthrough

The five `j = 10; do { j = j - 1; } while (j != 0);` blocks (`j_1`, `j_2`, `j_3`, `j_4`,
and `j` on the ADC side) are the **busy-loop half-periods** — the trap. Ignore their
*bodies* on a first read; they do nothing but burn cycles. Reading *around* them, the
skeleton is clean:

1. **The `use_adcx` branch selector (line 19): `if (pr_pres.use_adcx == 0)`.** A single
   config flag picks between two completely different acquisition methods. `use_adcx == 0`
   is the bit-bang CS1237 path (the K2 Plus production path); `!= 0` is the GD32 internal
   analog-ADC path. The deliverable confirms the selector: the internal-ADC path is
   "selected when `clk_pin == adc_pin` in `config_prtouch_pres`"
   (`deliverables/prtouch_v3.md:172-174`). **Always find the path selector first** —
   reading the wrong branch wastes hours.

2. **Lower the clock, then settle (lines 20–24).** `gpio_out_write(pr_pres.clk_pin[ch].pin, 0)`
   drives SCK low; the first busy-loop (`j_1`) is the settle delay before sampling DRDY.
   `pr_pres.clk_pin[ch]` / `pr_pres.sdi_pin[ch]` are per-channel pin descriptors — the
   `[ch]` index is the function's only argument, the channel selector.

3. **The DRDY wait with a timeout → sentinel (lines 25–35).** This is the heart of the
   handshake:
   ```c
   iVar4 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
   if (iVar4 != 0) {                                  // SDO still HIGH ⇒ not ready
     uVar5 = pr_pres.buf_pres.dly_tick[ch];           // when we last saw data
     uVar3 = timer_read_time();
     if (uVar5 < uVar3) { uVar3 = uVar3 - uVar5; }    // elapsed = now - last
     if (uVar3 < 600000) {                            // within the 600000-tick window?
       return 0x80000000;                             // ⇒ "busy / no data" sentinel
     }
   }
   ```
   CS1237 asserts DRDY by pulling SDO **low**. So `gpio_in_read(...) != 0` means *not
   ready*. When it is not ready, the code measures how long it has been since the last
   successful read (`dly_tick[ch]`, stamped at line 38) and, **if that is under 600000
   ticks**, bails out returning **`0x80000000`** — the high bit set, an impossible sample
   value, recognizable to the caller as "busy." The deliverable matches: "wait DRDY
   (`sdi_pin` low) with a timeout of **600000 ticks (~5 ms @120 MHz)** else return
   `0x80000000` (busy)" (`deliverables/prtouch_v3.md:168-169`). The re-implementation
   gives the same sentinel a *name*: `#define SAMPLE_ERROR_DESYNC (1L << 31)`
   (`mainline_klipper/src/sensor_cs1237.c:58`) — and `1L << 31` *is* `0x80000000`.

4. **Stamp the read time, settle again (lines 36–41).** `timer_read_time()` is recorded
   into `dly_tick[ch]` (this is the value step 3 reads next time), then another busy-loop.

5. **The 27-clock assemble loop — `iVar4 = 0x1b` (lines 42–58).** This is the payload.
   `0x1b = 27`. The loop runs `iVar4` from `0x1b` down to `0` (`iVar4 = iVar4 + -1; while
   (iVar4 != 0)`), so it executes **27 times**. Each iteration is one SCK pulse:
   ```c
   gpio_out_write(pr_pres.clk_pin[ch].pin,1);   // SCK high
   /* busy-loop j_3 — high half-period */
   uVar5 = gpio_in_read(pr_pres.sdi_pin[ch].pin);   // sample SDO on the high phase
   uVar3 = uVar3 * 2 + (uVar5 & 1);                 // MSB-first assemble
   gpio_out_write(pr_pres.clk_pin[ch].pin,0);   // SCK low
   /* busy-loop j_4 — low half-period */
   ```
   The **MSB-first assemble** is the idiom `uVar3 = uVar3 * 2 + (uVar5 & 1)` — shift the
   accumulator left one bit (`*2`) and OR in the freshly sampled bit (`& 1` masks
   `gpio_in_read` to a single bit). After 27 pulses `uVar3` holds 27 bits, MSB first.

6. **Post-shift and sign-extend (lines 59–62).**
   ```c
   uVar2 = uVar3 >> 3;                       // drop the 3 trailing config clocks
   if ((int)(uVar3 * 0x20) < 0) {            // test bit 23 of uVar3 (see below)
     return uVar2 | 0xff000000;              // sign-extend negative
   }
   ```
   The `>> 3` discards the **3 trailing clocks** (27 − 24 = 3), leaving the 24-bit sample
   in `uVar2`. The sign test `(int)(uVar3 * 0x20) < 0` is the cleverest line in the
   function: `uVar3 * 0x20` is `uVar3 << 5`, which slides **bit 23 into bit 28**… but more
   importantly slides what *was* bit 26 of the 27-bit word — wait, read it carefully
   against the shift. `uVar3` is the *un-shifted* 27-bit word; bit 23 of the *sample* is
   bit `23 + 3 = 26` of `uVar3`. `uVar3 * 0x20` shifts left by 5, moving `uVar3` bit 26
   into bit 31 — the C `int` sign bit. So `(int)(uVar3*0x20) < 0` is true exactly when the
   sample's top bit (bit 23 of the 24-bit value) is set, i.e. when the sample is negative.
   On that branch it ORs in `0xff000000` to fill bits 31..24, completing two's-complement
   **sign extension** of a 24-bit value into 32 bits. The deliverable states the same
   geometry: "value = `data >> 3` (24-bit + 3 trailing config clocks), sign-extend bit23
   (`data*0x20 < 0 → | 0xff000000`)" (`deliverables/prtouch_v3.md:170-171`).

7. **The `use_adcx != 0` alternate path (lines 64–75).** A different ADC entirely — the
   GD32's *internal* analog-to-digital converter. There is no bit-banging: it kicks a
   conversion and polls for completion with its own, much shorter timeout:
   ```c
   iVar4 = 0x1f6;                                       // poll budget = 502 tries
   iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);   // start / check conversion
   while ((iVar1 != 0 && (iVar4 = iVar4 + -1, iVar4 != 0))) {
     /* busy-loop j */
     iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);
   }
   uVar2 = gpio_adc_read(pr_pres.adc_pin[ch].chan);     // read the converted value
   ```
   `gpio_adc_sample` returns the number of ticks until the conversion is ready (0 = ready);
   the loop spins up to `0x1f6 = 502` times waiting for it, then `gpio_adc_read` returns
   the result. The deliverable: "read via GD32 internal ADC
   (`gpio_adc_sample`/`gpio_adc_read`, timeout `0x1f6`)"
   (`deliverables/prtouch_v3.md:172-173`). Note this path does **no** sign-extension and
   has **no** trailing-clock shift — different ADC, different geometry. Recognizing that a
   single function hosts two unrelated acquisition methods, gated by one flag, is itself a
   landmark: you must report *both* and say which one the hardware uses.

So the whole routine reads back as: *select method; on the bit-bang path, lower SCK, wait
for DRDY with a 600000-tick timeout (sentinel `0x80000000`), clock 27 bits MSB-first,
right-shift 3, sign-extend bit 23; on the internal-ADC path, poll `gpio_adc_sample` up to
502 times then `gpio_adc_read`.* Every claim in that sentence has a line number above.

---

## 3. The busy-loop, in its own function — `prtouch_delay_us`

The five inline `j = 10` loops are the bit-bang half-periods. But the firmware also has a
*named* function that is literally the same loop, and reading it nails the trap. Here is
`prtouch_delay_us` whole:

```c
/* prtouch_delay_us @ 0001002c */

/* WARNING: Unknown calling convention */

void prtouch_delay_us(uint32_t us)

{
  uint32_t uVar1;
  uint32_t j;
  
  if (us == 0) {
    return;
  }
  uVar1 = 0;
  do {
    j = 10;
    do {
      j = j - 1;
    } while (j != 0);
    uVar1 = uVar1 + 1;
  } while (uVar1 != us);
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_delay_us@0001002c.c:1-23`)*

Read what this function *actually does*: for each unit of its `us` argument, it spins an
inner loop **ten times** (`j = 10; do j--; while (j != 0)`). That is the *entire* "delay."
There is **no `timer_read_time()`, no clock divisor, no `us`-to-ticks conversion** — the
"microsecond" is defined as "ten decrements of a register." The name promises calibrated
time; the body delivers a hard-coded iteration count.

This is why the `pres_get_datas` half-periods are written inline as `j = 10; do j--;` —
they are this function manually unrolled with `us = 1`. The deliverable names this exactly:
"The SCK half-period is a fixed ~10-iteration busy loop (`prtouch_delay_us`), not a true
µs" (`deliverables/prtouch_v3.md:178`). **The symbol is a misnomer, and the binary proves
it.** How long ten decrements actually take depends on: the MCU's clock (120 MHz here, per
the dict, §6), how the compiler scheduled the `do/while` (one `SUBS`+`BNE` per iteration on
Cortex-M, but pipeline/flash-wait states vary), and whether interrupts preempt it. It is
*some* fraction of a microsecond on *this* part and an entirely different value on any
other. **You cannot port this loop by copying the `10`.**

---

## 4. Diagram — the two paths of `pres_get_datas`

```{mermaid}
stateDiagram-v2
  [*] --> SelectMethod
  SelectMethod --> BitBang : pr_pres.use_adcx == 0
  SelectMethod --> InternalADC : pr_pres.use_adcx != 0

  state "Bit-bang CS1237 path" as BitBang {
    [*] --> SCKLow
    SCKLow : gpio_out_write(clk_pin, 0)\n+ busy-loop j_1 (settle)
    SCKLow --> DRDYwait
    DRDYwait : read sdi_pin\nSDO low ⇒ ready
    DRDYwait --> Sentinel : SDO high AND\nelapsed < 600000 ticks
    DRDYwait --> Clock27 : SDO low (data ready)
    Sentinel : return 0x80000000\n(busy / no data)
    Sentinel --> [*]
    Clock27 : iVar4 = 0x1b (27 pulses)\nper pulse: SCK↑, sample SDO,\nuVar3 = uVar3*2 + bit, SCK↓\n(busy-loops j_3 / j_4 = half-periods)
    Clock27 --> PostShift
    PostShift : uVar2 = uVar3 >> 3  (drop 3 cfg clocks)\nif ((int)(uVar3*0x20) < 0):\n  uVar2 |= 0xff000000  (sign-extend bit23)
    PostShift --> [*]
  }

  state "GD32 internal-ADC path" as InternalADC {
    [*] --> Poll
    Poll : iVar4 = 0x1f6 (502 tries)\npoll gpio_adc_sample(chan)\nbusy-loop j between tries
    Poll --> ReadADC : sample ready (==0)\nOR budget exhausted
    ReadADC : uVar2 = gpio_adc_read(chan)
    ReadADC --> [*]
  }

  BitBang --> [*]
  InternalADC --> [*]
```

The figure encodes the §2 walkthrough: one selector, two paths; the bit-bang path's only
*early* exit is the `0x80000000` sentinel on a DRDY timeout; its payload is the 27-pulse
loop whose output is right-shifted 3 and sign-extended at bit 23; the internal-ADC path is
a poll-then-read with its own 502-try budget and *no* shift/sign-extend.

---

## 5. The half-period, recomputed — what the busy-loop becomes on a correct port

The whole point of recognizing the trap is that a faithful re-implementation **cannot**
copy the `10`. The mainline-Klipper port (`mainline_klipper/src/sensor_cs1237.c`) throws
the iteration count away and computes a *real* half-period from the target's timer. Here is
the replacement, verbatim:

```c
// SCK half-cycle delay. CS1237 t_SCK_min is ~100 ns; we hold each half
// for at least ~200ns via a short timer-spin (mirrors hx71x_delay_noirq).
#define CS_MIN_PULSE_TIME       nsecs_to_ticks(200)
```

```c
static uint32_t
nsecs_to_ticks(uint32_t ns)
{
    return timer_from_us(ns * 1000) / 1000000;
}
```

```c
static void
cs1237_delay_noirq(void)
{
    if (CONFIG_MACH_AVR) {
        asm("nop\n    nop");
        return;
    }
    uint32_t end = timer_read_time() + CS_MIN_PULSE_TIME;
    while (timer_is_before(timer_read_time(), end))
        ;
}

static void
cs1237_delay(void)
{
    if (CONFIG_MACH_AVR)
        return;
    uint32_t end = timer_read_time() + CS_MIN_PULSE_TIME;
    while (timer_is_before(timer_read_time(), end))
        irq_poll();
}
```

*(verbatim, `mainline_klipper/src/sensor_cs1237.c:61-118`, the three runs of interest;
`cs1237_pulse_in`/`pulse_out` between the delay definitions and here are elided)*

Contrast this with §3 line by line:

| Creality firmware (`prtouch_delay_us`) | Mainline port (`cs1237_delay*`) |
|---|---|
| Half-period = `j = 10; do j--; while(j)` — a raw count | Half-period = spin until `timer_read_time()` advances `CS_MIN_PULSE_TIME` ticks |
| "How long?" = unknowable without the exact MCU/clock | "How long?" = **≥ 200 ns**, *by construction*, derived from the timer |
| Same `10` on every target ⇒ wrong frequency off-target | `nsecs_to_ticks(200)` re-derives ticks from *this* build's clock |
| One loop, used everywhere | Two variants: `_noirq` for the tight read loop, plain (with `irq_poll()`) for waits |

The decisive line is `CS_MIN_PULSE_TIME = nsecs_to_ticks(200)`. `nsecs_to_ticks` routes
through Klipper's `timer_from_us`, which on every MCU is defined in terms of *that MCU's*
`CONFIG_CLOCK_FREQ`. So the *same source* yields the *right* half-period on a 120 MHz
GD32, a 72 MHz STM32, or a 16 MHz AVR — whereas the literal `10` would clock all three at
different, mostly-wrong rates. The protocol doc records the chosen target: "a small
NOP-spin (24 NOPs at 120 MHz ≈ 200 ns per SCK half-cycle = 400 ns SCK period = 2.5 MHz
clock rate)" — "Generous; well under the chip's max" of ~10 MHz
(`mainline_klipper/docs/cs1237_protocol.md:103,108-110`). The port did not *measure*
Creality's busy-loop and copy its frequency; it picked a half-period (200 ns) that
comfortably satisfies the datasheet's `t_SCK_min ≈ 100 ns`
(`mainline_klipper/docs/cs1237_protocol.md:103`) and let `nsecs_to_ticks` make it
clock-correct everywhere. **That is the right way to port a busy-loop: discard the count,
re-derive the time.**

---

## 6. Putting a number on the timeout (and why you can't on the loop)

You *can* convert the DRDY timeout, because it is expressed in **timer ticks** and the dict
gives you the tick rate. The nozzle MCU dict (Chapter 4) records:

```json
"CLOCK_FREQ":120000000
```

*(verbatim substring of the `config` object, `evidence/2026-05-28_noz_mcu_F008.dict.json`)*

`timer_read_time()` on this MCU advances at `CLOCK_FREQ = 120000000` ticks per second, so
the `600000`-tick DRDY window from §2 is:

```
600000 ticks ÷ 120000000 ticks/s = 0.005 s = 5 ms
```

— which is exactly the deliverable's "(~5 ms @120 MHz)" (`deliverables/prtouch_v3.md:169`),
and comfortably longer than one CS1237 conversion period (at 1280 Hz, ~0.78 ms). The
timeout is a *real* time because it is built from a *clocked* counter.

Now the contrast that is the whole lesson: the `j = 10` busy-loop has **no such anchor**.
It is not `600000 / CLOCK_FREQ`; it is "ten decrements," and ten decrements is a number of
*CPU instructions*, not a number of *timer ticks*. To turn it into seconds you would need
the exact cycles-per-iteration of the compiled `SUBS`/`BNE` on this specific core, the core
frequency, and the flash wait-state behaviour — none of which is in the binary's data, and
all of which **change on a different MCU**. That is why §5's port refuses to reuse the `10`
and instead spins against `timer_read_time()`: the timer is the one clock both the timeout
*and* a correct half-period can be measured against. **Ticks are portable arithmetic;
iteration counts are not.**

---

## 7. Recreate-anywhere recipe

The ADC and MCU change; the reading procedure does not.

1. **Find the path selector first.** A sample routine often hosts more than one
   acquisition method behind a config flag (`use_adcx` here). Identify it (`if (flag ==
   0)`), and determine from the host config/datasheet *which branch the real hardware
   uses*, before reading either body. Report both.
2. **Locate the DRDY handshake and its timeout.** Look for a read of the data line in a
   condition, a comparison against a constant (`< 600000`), and an early `return` of an
   out-of-range **sentinel** (`0x80000000`, `-1`, `0xFFFFFFFF`). The sentinel is the
   caller's "no data" signal — name it.
3. **Count the clock loop.** Find the down-counter initialized to a constant (`iVar4 =
   0x1b`) and decremented to zero. Convert the constant to decimal: that is `N`, the total
   pulse count. The per-pulse body has SCK high → sample → SCK low.
4. **Read the assemble idiom for bit order.** `acc = acc*2 + bit` (or `(acc << 1) | bit`)
   is **MSB-first**; `acc |= bit << i` with increasing `i` is **LSB-first**. Get this
   wrong and every sample is bit-reversed garbage.
5. **Read the post-shift → trailing clocks; read the sign test → width.** `raw >> k` means
   `k` trailing non-data clocks, so sample width `= N − k`. The sign-extend test
   (`(int)(raw << s) < 0` then `| 0xMM000000`) names the sign bit; cross-check that it
   equals `width − 1`. Here: `N=27`, `k=3`, width `=24`, sign bit `=23`. Three numbers,
   self-consistent.
6. **Treat every `delay`/`*_us` as suspect.** Open the delay function. If its body is a
   fixed-count loop with no timer read, it is **not** a calibrated time — it is cycles. To
   port it, *discard the count* and re-derive from the target's clock (§5:
   `nsecs_to_ticks(200)` against `timer_from_us`/`CLOCK_FREQ`).
7. **Convert the tick-based numbers with the build's clock.** The timeout in ticks ÷
   `CLOCK_FREQ` (from the data dictionary, Chapter 4) is a real duration. The busy-loop
   count cannot be converted this way — that is the difference between a timer-anchored
   value and an instruction-count.

What changes off-target: a **different ADC** changes `N`, `k`, and the sign bit (an HX711
clocks 24 + 1..3 *gain-select* pulses with **no** register and is LSB-vs-MSB the same idiom
but different geometry; a 16-bit ADC shifts/sign-extends at bit 15). A **different MCU**
changes the busy-loop's real duration entirely and changes `CLOCK_FREQ` (so re-run §6's
division with the *new* dict). A **big-endian** host doesn't affect the bit-bang assemble
(it is done in registers, MSB-first by arithmetic) but will affect how the `%.*s` sample
*stream* is later unpacked. The **sentinel** value is a convention — confirm it against the
caller, since some firmwares use `-1` or set a separate error field instead of a magic
sample.

---

## 8. Pitfalls

- **Mistaking the busy-loop for a real delay (the headline trap).** Symptom: you port the
  driver, hard-code the `10` (or read it as "10 µs"), and the chip clocks at the wrong
  frequency on the new MCU — samples are garbage or DRDY never settles. Fix: the loop is an
  *instruction count*, not time; `prtouch_delay_us`'s body proves it has no timer
  (`evidence/2026-05-27_ghidra_prtouch_v3/prtouch_delay_us@0001002c.c:14-21`). Re-derive
  from the target clock as in §5; the deliverable's "not a true µs" is the warning
  (`deliverables/prtouch_v3.md:178`).
- **Reading the wrong branch.** Symptom: you describe `gpio_adc_sample`/`gpio_adc_read`
  (the `use_adcx != 0` path) as "the CS1237 read," but the K2 Plus uses the bit-bang path
  (`use_adcx == 0`). Fix: resolve the selector against the host config — the internal-ADC
  path is taken only when `clk_pin == adc_pin` (`deliverables/prtouch_v3.md:172-174`).
- **Off-by-three on the width.** Symptom: you treat all 27 clocked bits as the sample and
  get values 8× too large with a corrupted sign. Fix: the `>> 3` is the tell — 3 of the 27
  clocks are trailing config clocks; the sample is 24 bits
  (`deliverables/prtouch_v3.md:170-171`; protocol doc `cs1237_protocol.md:60-66`).
- **Bit-order inversion.** Symptom: occasional plausible-looking but wrong magnitudes; the
  sign flips unpredictably. Fix: `uVar3 = uVar3*2 + (bit&1)` is unambiguously MSB-first
  (`pres_get_datas@0001066c.c:51`). If you re-implement as LSB-first you bit-reverse the
  word.
- **Forgetting to sign-extend (or extending the wrong bit).** Symptom: negative loads read
  as huge positive numbers near `0xFFFFFF`. Fix: test bit 23 of the *sample* — in the raw
  27-bit word that is bit 26, which `(int)(uVar3 * 0x20) < 0` (shift left 5 into bit 31)
  tests exactly (`pres_get_datas@0001066c.c:60-61`).
- **Treating `0x80000000` as a valid sample.** Symptom: a "busy" return is averaged into
  the data as an enormous negative number, wrecking the trigger. Fix: `0x80000000` is the
  DRDY-timeout **sentinel** (`pres_get_datas@0001066c.c:33`); the port names it
  `SAMPLE_ERROR_DESYNC (1L << 31)` (`mainline_klipper/src/sensor_cs1237.c:58`). Filter it
  before any arithmetic.
- **Assuming the two timeouts are the same units.** The bit-bang DRDY timeout is `600000`
  *timer ticks* (→ 5 ms, §6); the internal-ADC timeout is `0x1f6` *poll iterations* (502
  tries through a busy-loop), **not** ticks. Fix: read each timeout's loop to see what it
  counts before converting.

---

## 9. Exercise

You have `evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c`,
`evidence/2026-05-27_ghidra_prtouch_v3/prtouch_delay_us@0001002c.c`, the dict
`evidence/2026-05-28_noz_mcu_F008.dict.json`, and `mainline_klipper/src/sensor_cs1237.c`.

1. **Confirm the clock count.** Show that `iVar4 = 0x1b` initializes the assemble loop to
   **27** and that the loop body runs 27 times (`iVar4 = iVar4 + -1; while (iVar4 != 0)`).
   State which 24 of those are data and which 3 are trailing config clocks, and tie the
   `uVar2 = uVar3 >> 3` to "drop 3 trailing clocks."
2. **Explain the sign-extension.** Argue, bit by bit, why `(int)(uVar3 * 0x20) < 0` tests
   the sample's sign bit (bit 23). Hint: `uVar3` still holds all 27 bits; the sample's bit
   23 is `uVar3` bit 26; `* 0x20` is `<< 5`; where does bit 26 land, and why does
   `(int)... < 0` then mean "negative"? Confirm `| 0xff000000` fills exactly bits 31..24.
3. **Convert the timeout.** Read `CLOCK_FREQ` from the dict (`120000000`). Compute the
   `600000`-tick DRDY timeout in milliseconds. Check your answer against
   `deliverables/prtouch_v3.md:169`. Then state, in one sentence, why this conversion is
   *valid for the timeout but invalid for the `j = 10` busy-loop*.
4. **Defend "not a true µs."** Open `prtouch_delay_us@0001002c.c`. Identify every reason its
   `us` argument is **not** a microsecond (no `timer_read_time`, hard-coded inner count
   `10`, no clock divisor). Then explain what `mainline_klipper/src/sensor_cs1237.c:61-118`
   does instead, and why `nsecs_to_ticks(200)` yields a correct half-period on a 120 MHz
   *and* a 72 MHz part while the literal `10` would not.
5. **Generalize.** Find any serial-ADC / serial-EEPROM bit-bang read in another firmware
   you can disassemble (or in mainline Klipper's `src/sensor_hx71x.c`). Recover its `N`,
   trailing-clock count, bit order, and sign/width, and locate its delay routine. State
   whether that delay is timer-anchored or a fixed count — and, if fixed, what you would
   compute to port it to a 48 MHz target.

> **Checkpoint:** you can now read a bit-bang sample-acquisition routine end to end —
> path selector, DRDY/timeout handshake with its sentinel, clock count, MSB-first
> assemble, post-shift, and sign-extension — and you can tell a timer-anchored timeout
> (`600000` ticks → 5 ms, convertible via `CLOCK_FREQ`) from a non-portable busy-loop
> (`j = 10`, a misnamed "µs") and recompute the latter for any target clock. Next, the
> trigger filter that consumes these samples — the running-sum/EMA stages — read the same
> way: idiom by idiom, off the bytes.
