# RE 201 · Chapter 9 — State Across Chips: The Swap-Pin Hardware Handshake Between Two MCUs

> **Objective.** After this chapter you can reconstruct a control protocol that spans
> *two cooperating processors* coordinating over a single shared GPIO line — recognizing
> a **hardware handshake that replaces a host round-trip**. You will read both endpoints'
> task loops side by side, prove *who drives whom* from the pin-direction setup code
> (`gpio_out_setup` vs `gpio_in_setup`), locate the trigger condition in the producer and
> the latch-and-halt in the consumer, and explain how the host is removed from the
> timing-critical path and reduced to correlating two timestamp streams *after the fact*.
> You'll do it on the K2 Plus probe: the nozzle MCU's `pres` object and the main MCU's
> `step` object, joined by one GPIO they call `swp_pin`.

---

## 1. Concept

Up to now in this volume every protocol has had **two parties**: a host and one MCU,
talking over a serial framing layer (the data dictionary of Ch. 4, the `args[]` handlers
of Ch. 5). The host asks; the MCU answers. That round-trip costs at least one serial
latency — fine for configuration, fatal for anything that must *react to a physical event
in microseconds*.

So real systems split the time-critical work across **two MCUs** and let them coordinate
over a wire that neither the host nor the serial link sits on: a single **shared GPIO
line**. One MCU is the **producer** — it watches a sensor and, on an event, *drives* the
line. The other is the **consumer** — it *polls* the line in its own task loop and acts
the instant the level changes. The host learns what happened only later, by correlating
the timestamp streams both MCUs report. The wire is faster than any host message could
be, because the host was never in the loop.

To reverse such a thing you cannot read one binary. You must read **both endpoints** and
find four things:

1. **Who configures the line as an output** (`gpio_out_setup` / `gpio_out_write`) — that
   side is the **producer**, the one that *drives* the level. Direction is proof.
2. **Who configures the line as an input** (`gpio_in_setup`, usually *with* a pull-up so
   the line has a defined idle level) and **reads** it (`gpio_in_read`) — that side is the
   **consumer**.
3. **The trigger condition** — buried in the producer's task: the test that, when it
   passes, makes the producer drive the line and stop its own sampling.
4. **The latch-and-halt** — in the consumer's task: the read that detects the level
   change, captures the final state, and stops *its* sampling.

The transferable principle: **pin direction is the arrow of the protocol.** A GPIO is
just a number until the setup code tags it `out` on one chip and `in` on another. Once
you've read both setups you know the data-flow direction with certainty — and then the
two task loops read like the two halves of one state machine. This is exactly the
on-MCU trigger that, in this subsystem, *replaced* an older host-side polling loop; the
deliverable frames the whole point as "removing the host from the timing-critical path"
(`deliverables/prtouch_v3.md:283`).

> **Where this sits.** Ch. 1 gave you the *named* MCU object and taught `gpio_in_setup`,
> `gpio_out_setup`, and friends as `SHN_UNDEF` externals resolved at link
> (`evidence/2026-05-27_ghidra_prtouch_v3/gpio_in_setup@00014018.c` is the empty husk).
> Ch. 5 read the **`pres`** handlers' prologues and *noticed in passing* that
> `command_config_prtouch_pres` sets `swp_in_pin`/`swp_out_pin` and that `start_*` drives
> `swp_out_pin` HIGH (Ch. 5 §8, §5 landmark 6). This chapter takes
> that observation and runs it to ground: it brings in the **other** MCU's object,
> `step`, proves the line direction from *its* config handler, and reads both task loops
> as one protocol.

---

## 2. The two objects, and the one wire between them

The probe is implemented as three MCU command objects (Ch. 5; deliverable §7). Two of
them participate in the handshake, and they live on **different chips**:

- **`pres`** — the **nozzle-board MCU**. It owns the CS1237 load cell, samples force, and
  runs the contact-detection filter. This is the **producer**.
- **`step`** — the **main MCU**. It owns the X/Y/Z stepper position counters and is the
  one that must *stop the steppers* the instant contact is detected. This is the
  **consumer**.

The deliverable states the split and the wire plainly:

```text
**Full hardware-trigger loop:** `pres` (nozzle MCU) detects contact → drives `swp_out_pin` low
(§6); `step` (main MCU) sees `swp_pin` low → records final Z and stops. Host then correlates the
`pres` trigger tick (`resault_prtouch_pres`) with the `step` tick→Z history
(`resault_prtouch_step`) to interpolate contact Z. This is the v3 hardware-synchronized
replacement for v1's host-side `_cal_min_z` (`[PY] prtouch.py:583`), removing the host from the
timing-critical path.
```

*(verbatim, `deliverables/prtouch_v3.md:279-284`)*

The single line that joins the two chips is called `swp_pin` (for "swap pin"). On the
producer it is `pr_pres.swp_out_pin`; on the consumer it is `pr_step.swp_pin`. They are
the **same physical net** — the deliverable identifies it on the K2 Plus as `!PC7`
(`step_swap_pin`, `deliverables/prtouch_v3.md:230`). Our whole job is to prove, from the
binary, that these two names refer to one wire driven one way.

---

## 3. Proving direction — read the config handlers, not the comments

You never trust a *name* like `swp_out_pin` to tell you direction; a name is just an
identifier the author chose. You trust the **setup call**. Klipper's GPIO API (the
`SHN_UNDEF` externals from Ch. 1) has a strict shape:

- `gpio_out_setup(pin, default_value)` → configures `pin` as a push-pull **output**,
  driven to `default_value`. Thereafter `gpio_out_write(pin, value)` changes the level.
- `gpio_in_setup(pin, pull_up)` → configures `pin` as an **input**; the second argument
  is the **pull-up enable**. Thereafter `gpio_in_read(pin)` samples the level.

So the *second argument's meaning differs by call*: on `gpio_out_setup` it's the initial
output level; on `gpio_in_setup` it's the pull-up flag. That distinction is the whole
proof.

### 3a. The producer's end — OUTPUT (`pres`, nozzle MCU)

Here is the relevant slice of the `pres` config handler, the one Ch. 5 read in full as
its second worked example. Lines 14-17 bind the swap line **both ways** — and the
*output* setup is the operative one for the handshake:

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
  /* … CS1237 vs internal-ADC pin binding (Ch.5 §8), elided … */
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c:1-18`)*

The producer binds **the same pin number** (`args[2]`) twice: once as an input
(`gpio_in_setup((char)args[2],0)` → `swp_in_pin`, pull-up *disabled*) and once as an
output (`gpio_out_setup((char)args[2],1)` → `swp_out_pin`, initial level **1/HIGH**). The
output is what it uses for the handshake: it idles HIGH and asserts LOW on contact. (The
companion input lets the producer *read back* the line — useful for the stop handler in
§6 — but the producer is unambiguously the side that can **drive** the level, because
only it called `gpio_out_setup`.)

### 3b. The consumer's end — INPUT WITH PULL-UP (`step`, main MCU)

Now the other chip. The `step` config handler is short — read the whole thing:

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

Apply the Ch. 5 prologue read. `*args` (= `args[0]`) is the `oid`; `args[1..3]` are the
three stepper object ids (`oid_xyzs[0..2]` — X, Y, Z); and **`args[4]`** binds the swap
line:

```c
  pr_step.swp_pin.pin = gpio_in_setup((char)args[4],1);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_step@00011014.c:14`)*

This is the proof the chapter turns on. The main MCU configures `swp_pin` as an **input**
(`gpio_in_setup`, not `gpio_out_setup`) **with the pull-up enabled** (the second argument
is `1`). It calls `gpio_in_setup`, not `gpio_out_setup` — so it *cannot* drive the line;
it can only read it. And the pull-up `1` gives the net a defined idle level (HIGH) when
the producer is not actively pulling it — matching the producer's idle-HIGH from §3a.
There is no comment, no name we have to trust: the *call itself* says "this side is an
input." The deliverable records exactly this reasoning:

```text
- `command_config_prtouch_step@00011014`: binds `oid_xyzs[0..2]` (X/Y/Z stepper oids) and sets
  **`swp_pin = gpio_in_setup(pin,1)`** — on the main MCU the swap line is an INPUT with pull-up
  (the pres/nozzle side drives it as OUTPUT, §6). Confirms the trigger-line direction.
```

*(verbatim, `deliverables/prtouch_v3.md:265-267`)*

### 3c. The second source — the data dictionary agrees on the pin slot

Per the project's golden rule, one source is a hypothesis. The decomp says `swp_pin` is
`args[4]`; the data dictionary (Ch. 4) says the *same* command's fifth parameter is named
`swp_pin`. Where this chapter needs a line number it cites the pretty-printed extraction
`evidence/2026-05-27_noz0_F008_klipper_dict.json`, the same nozzle-MCU dictionary cited in
minified form (no line numbers) as `evidence/2026-05-28_noz_mcu_F008.dict.json` elsewhere:

```text
    "config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u": 45,
```

*(verbatim, `evidence/2026-05-27_noz0_F008_klipper_dict.json:18` — the `: 45` is the command id)*

Lay the dict's parameter order against the prologue's `args[N]` indices, exactly as Ch. 5
did for `pres`:

| index | prologue use | dict param |
|---|---|---|
| 0 (`*args`) | `pr_step.oid` | `oid` |
| 1 | `pr_step.oid_xyzs[0]` | `oid_xstp` |
| 2 | `pr_step.oid_xyzs[1]` | `oid_ystp` |
| 3 | `pr_step.oid_xyzs[2]` | `oid_zstp` |
| 4 | `gpio_in_setup((char)args[4], 1)` → `swp_pin` | `swp_pin` |

Five-for-five. The dict names the parameter `swp_pin`; the binary configures `args[4]` as
an input. Two independent witnesses to the same pin, and the binary adds what the dict
*cannot* express — the **direction** (`%u` says only "an unsigned pin id goes here," never
"and I will treat it as an input"). The binary is authoritative for direction, exactly as
it was authoritative for the `lmt_dead` clamp in Ch. 5.

---

## 4. The producer's trigger — `pres_tri_check`'s staged monotonic-rise gate

Direction proven, we read the **trigger condition**: the test in the producer that, when
it passes, will make it drive the line. On the K2 Plus this is the bit-bang CS1237 path,
and the gate lives in `pres_tri_check`. Here is the back half of that function — from the
arming check through the trigger latch — exactly as Ghidra renders it. Read it once for
bearings; the landmarks follow:

```c
  if (pr_pres.lmt_dead <= pr_pres.buf_pres.buf_indx[ch]) {
    if (pr_pres.use_adcx != 0) {
      /* … internal-ADC path: trigger if last min_hold samples all >= max_hold … */
      if (iVar7 == pr_pres.min_hold) {
        pr_pres.tri_chxs = pr_pres.tri_chxs | 1 << (ch & 0xffU);
      }
LAB_00010d3c:
      return (uint8_t)pr_pres.tri_chxs;
    }
    chk_data[0] = pr_pres.use_adcx;
    chk_data[1] = pr_pres.use_adcx;
    chk_data[2] = pr_pres.use_adcx;
    chk_data[3] = pr_pres.use_adcx;
    chk_data[4] = pr_pres.use_adcx;
    piVar12 = pr_pres.buf_pres.ftr_data[ch] + 0x3a;
    piVar8 = chk_data;
    do {
      piVar12 = piVar12 + 1;
      *piVar8 = *piVar12;
      piVar8 = piVar8 + 1;
    } while (pr_pres.buf_pres.ftr_data[ch] + 0x3f != piVar12);
    pres_hftr_cal(chk_data + 1,3);
    pres_hftr_cal(chk_data + 2,3);
    iVar7 = pr_pres.buf_pres.ftr_data[ch][0];
    if (pr_pres.buf_pres.ftr_data[ch][0x3f] < iVar7) {
      piVar8 = chk_data;
      do {
        piVar16 = piVar8 + 1;
        *piVar8 = -*piVar8;
        piVar8 = piVar16;
      } while (piVar16 != (int *)&stack0xffffffe0);
    }
    if ((((chk_data[3] <= chk_data[4]) && (chk_data[2] <= chk_data[3])) &&
        (pr_pres.min_hold + pr_pres.add_hold * 2 <= chk_data[4])) &&
       ((pr_pres.add_hold + pr_pres.min_hold <= chk_data[3] && (pr_pres.min_hold <= chk_data[2]))))
    {
      while (iVar7 <= chk_data[2]) {
        if ((int32_t (*) [64])(pr_pres.buf_pres.ftr_data[ch] + 0x3c) == paiVar15) {
          pr_pres.tri_chxs = 1 << (ch & 0xffU) | pr_pres.tri_chxs;
          goto LAB_00010d3c;
        }
        paiVar15 = (int32_t (*) [64])(*paiVar15 + 1);
        iVar7 = (*paiVar15)[0];
      }
    }
  }
  uVar4 = (uint8_t)pr_pres.tri_chxs;
  return uVar4;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:81-141`)*

### Landmark walkthrough — the trigger gate

**1. The arming gate: `if (pr_pres.lmt_dead <= pr_pres.buf_pres.buf_indx[ch])` (line 81).**
Nothing triggers until this channel has accumulated at least `lmt_dead` samples
(`buf_indx` is the per-channel sample counter, incremented at the top of the function,
line 40). This is the **dead-zone** — the `lmt_dead` the host sent in `start_prtouch_pres`,
floored to ≥ 64 by the clamp Ch. 5 found. It prevents a contact "detection" during the
settling transient right after sampling starts. *Everything below is unreachable until the
buffer is primed.*

**2. The mode fork: `if (pr_pres.use_adcx != 0)` (line 82).**
`use_adcx` is the `use_adcx = (clk_pin == sdo_pin)` flag established in Ch. 3 §3 (and read
again in Ch. 5 §8) — internal ADC (true) vs bit-bang CS1237 (false). The internal-ADC
branch (lines 82-101)
uses a simpler "last `min_hold` samples all ≥ `max_hold`" test and returns at
`LAB_00010d3c`. **The K2 Plus is the bit-bang path** (`use_adcx == 0`), so we follow the
`else` from line 102 down — the staged monotonic-rise gate.

**3. Copy the last 5 filtered samples (lines 102-113).**
`chk_data` is a 5-element local array. It is first cleared to `use_adcx` (which is 0 on
this path — so the array starts zeroed), then the `do…while` copies the **last five
entries** of the channel's filtered ring `ftr_data[ch]`. The pointer math says it exactly:
`piVar12` starts at `ftr_data[ch] + 0x3a` and the loop runs until it reaches
`ftr_data[ch] + 0x3f` — indices `0x3b, 0x3c, 0x3d, 0x3e, 0x3f`, i.e. the five **most
recent** filtered samples (the ring is 64 deep, `0x3f` = 63 is newest). After the loop,
`chk_data[0..4]` = those five samples, oldest-to-newest.

**4. Extra de-glitch: two overlapping `pres_hftr_cal` passes (lines 114-115).**
`pres_hftr_cal(chk_data + 1, 3)` and `pres_hftr_cal(chk_data + 2, 3)` run the same
high-frequency despike filter (the `pres_hftr_cal` of §5/Ch. 5) over overlapping 3-wide
windows of the just-copied samples. This is the extra smoothing the deliverable notes for
this path — "take last 5 filtered samples, extra `pres_hftr_cal`"
(`deliverables/prtouch_v3.md:204-205`).

**5. Invert-if-decreasing (lines 116-124).**
`iVar7 = ftr_data[ch][0]` is the *oldest* sample in the full ring; the test
`if (ftr_data[ch][0x3f] < iVar7)` asks "is the newest sample *below* the oldest?" — i.e.
is the force trace *decreasing*? If so, the loop negates every element of `chk_data`
(`*piVar8 = -*piVar8`). This normalizes the gate so a downward press and an upward press
are tested by the same monotonic-**rise** condition that follows. (The loop end sentinel
`&stack0xffffffe0` is the address one past `chk_data[4]` on the stack — Ghidra's way of
showing the 5-element walk.)

**6. The staged monotonic-rise condition (lines 125-127) — the heart of the trigger.**
This single `if` is the trigger gate. Unpack the five clauses:

```c
    if ((((chk_data[3] <= chk_data[4]) && (chk_data[2] <= chk_data[3])) &&
        (pr_pres.min_hold + pr_pres.add_hold * 2 <= chk_data[4])) &&
       ((pr_pres.add_hold + pr_pres.min_hold <= chk_data[3] && (pr_pres.min_hold <= chk_data[2]))))
```

Reading the five conjuncts in plain terms:

| clause | meaning |
|---|---|
| `chk_data[2] <= chk_data[3]` | sample 2 ≤ sample 3 (rising) |
| `chk_data[3] <= chk_data[4]` | sample 3 ≤ sample 4 (still rising) |
| `pr_pres.min_hold <= chk_data[2]` | sample 2 ≥ `min_hold` |
| `pr_pres.min_hold + pr_pres.add_hold <= chk_data[3]` | sample 3 ≥ `min_hold + add_hold` |
| `pr_pres.min_hold + pr_pres.add_hold*2 <= chk_data[4]` | sample 4 ≥ `min_hold + 2·add_hold` |

So the gate arms a trigger only when the last three filtered samples form a **staged
monotonic rise**: each is no smaller than the previous (`chk[2] ≤ chk[3] ≤ chk[4]`) **and**
each clears a *progressively higher* threshold — `min_hold`, then `min_hold + add_hold`,
then `min_hold + 2·add_hold`. `min_hold` is the base contact threshold; `add_hold` is the
required per-step rise. This is precisely the deliverable's specification of the gate
(`deliverables/prtouch_v3.md:206-207`): a clean, accelerating climb in force, not a single
noisy spike.

**7. The per-channel trigger flag: `tri_chxs |= 1 << ch` (lines 131, 97).**
When the gate passes, the function sets one **bit** in `pr_pres.tri_chxs`:
`pr_pres.tri_chxs = 1 << (ch & 0xffU) | pr_pres.tri_chxs`. `tri_chxs` is a **bitmask of
which channels triggered** — bit `ch` per sensor channel. This is the producer's record
that "channel `ch` saw contact." The return value `(uint8_t)pr_pres.tri_chxs` hands that
mask back to the task loop, which is where the GPIO actually gets driven (§5). (The inner
`while` loop at lines 129-136 walks back through `ftr_data` to find the exact contact
sample before latching — the fine-grained contact index — but the *decision* is the
line-125 `if`.)

---

## 5. The producer drives the line — `prtouch_pres_task`

`pres_tri_check` only *computes* the trigger bitmask. The actual GPIO assertion is in the
producer's task loop, `prtouch_pres_task`, which the MCU scheduler runs while
`acq_tick != 0`. Here is its tail — the per-channel sample loop's exit and the trigger
action:

```c
        if (uVar4 != 0x80000000) {
          if (pr_pres.min_hold == pr_pres.max_hold) {
            /* … streaming path: prtouch_write_zip + resault_prtouch_pres flush, elided … */
          }
          else {
            bVar2 = pres_tri_check(uVar12,uVar3,uVar4);
            bVar9 = bVar9 | bVar2;
          }
        }
        uVar12 = uVar12 + 1;
        zip = zip + 1;
        ppVar13 = (pres_cfg *)&ppVar13->use_adcx;
      } while (uVar12 < pr_pres.sen_cont);
      if ((pr_pres.min_hold != pr_pres.max_hold) && (bVar9 != 0)) {
        pr_pres.acq_tick = 0;
        gpio_out_write(pr_pres.swp_out_pin.pin);
        return;
      }
    }
  }
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_pres_task@00010e50.c:67-109`)*

### Landmark walkthrough — the producer's drive

**1. Per-channel: feed `pres_tri_check`, OR the result into `bVar9` (lines 92-95).**
For each channel `< sen_cont` the loop reads a sample (`uVar4`, via `pres_get_datas` or
the CS1237 register handshake higher up) and, when `min_hold != max_hold` (trigger mode,
not streaming), calls `pres_tri_check(channel, tick, data)`. The returned per-channel
trigger byte is accumulated into `bVar9` with `bVar9 = bVar9 | bVar2`. So after the loop,
`bVar9 != 0` means **at least one channel triggered**.

**2. The drive condition: `if ((min_hold != max_hold) && (bVar9 != 0))` (line 101).**
This is the moment the protocol crosses the wire. Trigger mode *and* a channel fired. The
producer does exactly two things, in order:

```c
        pr_pres.acq_tick = 0;
        gpio_out_write(pr_pres.swp_out_pin.pin);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_pres_task@00010e50.c:102-103`)*

**3. `acq_tick = 0` — the universal "stop sampling" signal (line 102).**
Setting `acq_tick` to 0 is how *both* MCUs halt their own sampling. At the top of this
very task (`uVar12 = pr_pres.acq_tick; if (pr_pres.acq_tick != 0)`) the loop only runs
while `acq_tick` is nonzero, so zeroing it ends sampling on the next scheduler tick. We
will see the *consumer* use the identical idiom in §6. Recognize `acq_tick = 0` as the
**shared halt convention** of this state machine.

**4. `gpio_out_write(pr_pres.swp_out_pin.pin)` — assert the wire (line 103).**
This is the handshake. The producer drives `swp_out_pin` — the output it set up in §3a —
to signal contact across the chip boundary. (Ghidra shows the call with the value argument
**elided**; the deliverable notes the same — "assert the swap GPIO (value arg elided by
decompiler)", `deliverables/prtouch_v3.md:227`. Since the line idles HIGH from
`gpio_out_setup(...,1)` and the consumer tests for LOW (§6), the asserted value is 0/LOW.)
The deliverable summarizes this exact pair as the "swap-pin hardware trigger":

```text
pr_pres.acq_tick = 0;                       // stop sampling
gpio_out_write(pr_pres.swp_out_pin...);     // assert the swap GPIO  (value arg elided by decompiler)
```

*(verbatim, `deliverables/prtouch_v3.md:226-228`)*

The producer's job is done. It stopped sampling and pulled the wire. It never told the
host. The host will find out — later, by correlation (§7).

---

## 6. The consumer latches and halts — `prtouch_step_task`

Now the other chip. The main MCU's `step` task loop polls the input it set up in §3b and
reacts when the producer pulls it low. Read the whole task — it is short:

```c
/* prtouch_step_task @ 00011280 */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void prtouch_step_task(void)

{
  uint32_t *puVar1;
  syst_dly sVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  step_buf *psVar6;
  
  uVar4 = pr_step.acq_tick;
  if (pr_step.acq_tick != 0) {
    sVar2.last_tick = timer_read_time();
    uVar5 = sVar2.last_tick;
    if (pr_step.dly_step.last_tick < sVar2.last_tick) {
      uVar5 = sVar2.last_tick - pr_step.dly_step.last_tick;
    }
    if ((uVar4 <= uVar5) ||
       (iVar3 = gpio_in_read(pr_step.swp_pin.pin), sVar2 = pr_step.dly_step, iVar3 == 0)) {
      pr_step.dly_step.last_tick = sVar2.last_tick;
      psVar6 = &pr_step.buf_step;
      do {
        puVar1 = psVar6->buf_tick;
        psVar6->buf_tick[0] = psVar6->buf_tick[1];
        psVar6->buf_zpos[0] = psVar6->buf_zpos[1];
        psVar6 = (step_buf *)(puVar1 + 1);
      } while ((step_buf *)(puVar1 + 1) != (step_buf *)(pr_step.buf_step.buf_tick + 0x3f));
      pr_step.buf_step.buf_tick[0x3f] = timer_read_time();
      pr_step.buf_step.buf_zpos[0x3f] = step_prtouch_get_pos_v65(pr_step.oid_xyzs[2]);
      uVar4 = gpio_in_read(pr_step.swp_pin.pin);
      if (uVar4 != 0) {
        uVar4 = pr_step.acq_tick;
      }
      pr_step.acq_tick = uVar4;
      return;
    }
  }
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_step_task@00011280.c:1-43`)*

### Landmark walkthrough — the consumer's latch

**1. Same halt gate: `if (pr_step.acq_tick != 0)` (line 16).**
The consumer runs only while *its own* `acq_tick` is nonzero — the identical convention
the producer uses. `start_prtouch_step` set this interval; `stop`/the trigger will clear
it.

**2. The dual sample trigger (lines 22-23) — the key line.**
The task samples when **either** of two things is true:

```c
    if ((uVar4 <= uVar5) ||
       (iVar3 = gpio_in_read(pr_step.swp_pin.pin), sVar2 = pr_step.dly_step, iVar3 == 0)) {
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_step_task@00011280.c:22-23`)*

The left disjunct, `uVar4 <= uVar5`, is the ordinary periodic case: `acq_tick` (the
sample interval) ≤ elapsed time. The right disjunct is the handshake:
**`gpio_in_read(pr_step.swp_pin.pin) == 0`** — the producer has pulled the wire LOW. So
the consumer captures a Z sample *either* on its normal schedule *or* the instant the
producer signals contact, whichever comes first. The contact read short-circuits the
timer — that is the latency win. The deliverable states it: "samples when
`elapsed >= acq_tick` **OR `gpio_in_read(swp_pin) == 0`** (contact asserted low)"
(`deliverables/prtouch_v3.md:270-271`).

**3. Push `{tick, Z}` into the FIFO (lines 24-33).**
On a sample the task slides the 64-deep ring forward (the `do…while` shifts every entry
down one) and writes the newest slot `[0x3f]` with a fresh `timer_read_time()` and the
**current Z stepper position**, `step_prtouch_get_pos_v65(pr_step.oid_xyzs[2])` —
`oid_xyzs[2]` being the Z stepper oid bound in §3b. `step_prtouch_get_pos_v65` is a
Creality stepper.c addition that reads the live step counter
(`deliverables/prtouch_v3.md:284-285`). This is the **final Z latch** — the position at
the exact moment of contact.

**4. The halt — read the line *again*, and conditionally keep running (lines 34-38).**
After capturing the sample, the consumer reads `swp_pin` a second time:

```c
      uVar4 = gpio_in_read(pr_step.swp_pin.pin);
      if (uVar4 != 0) {
        uVar4 = pr_step.acq_tick;
      }
      pr_step.acq_tick = uVar4;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_step_task@00011280.c:34-38`)*

Read this carefully — it is a compact conditional store. `uVar4` is set from the pin read.
If the pin is **still HIGH** (`uVar4 != 0`, not triggered), `uVar4` is overwritten with the
original `acq_tick`, so the final store `pr_step.acq_tick = uVar4` leaves the interval
*unchanged* — keep sampling. If the pin is **LOW** (`uVar4 == 0`, triggered), the `if` is
skipped, so `uVar4` stays 0 and the store sets **`pr_step.acq_tick = 0`** — the same
"stop sampling" signal. So the consumer's logic is: *take a Z sample, and if the swap line
is asserted, latch that sample as final and halt.* The deliverable: "then if `swp_pin == 0`
sets `acq_tick = 0` → **latches a final Z sample and halts**"
(`deliverables/prtouch_v3.md:271-272`).

**5. The stop handler reads the line back into the ack (the third witness).**
The host can also stop the consumer explicitly, and when it does, the handler reports the
*current* swap-pin level back to the host so it knows whether a trigger fired:

```c
  pr_step.acq_tick = 0;
  uVar2 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  uVar1 = pr_step.oid;
  uVar3 = gpio_in_read(pr_step.swp_pin.pin);
  command_sendf(uVar2,uVar1,0,uVar3,0x47);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_stop_prtouch_step@00011094.c:12-16`)*

`expar0` carries `gpio_in_read(swp_pin)` — a third independent confirmation that, on the
`step` side, `swp_pin` is a thing you *read*, never write. The producer's stop handler is
the mirror image: it *writes* the line — `gpio_out_write(pr_pres.swp_out_pin.pin,(char)args[1])`
(`evidence/2026-05-27_ghidra_prtouch_v3/command_stop_prtouch_pres@0001098c.c:13`), with the
value `args[1]` = the `sta_swap` parameter the dict declares
(`stop_prtouch_pres oid=%c sta_swap=%c`, `evidence/2026-05-27_noz0_F008_klipper_dict.json:70`).
Read vs write, consumer vs producer, confirmed *four* ways now: the two config setups, the
two task loops, and the two stop handlers.

---

## 7. The host's role — correlate two timestamp streams, after the fact

The hardware handshake stopped both MCUs at the moment of contact, with **no host message
in the loop**. So what does the host *do*? It reconstructs *where* contact happened by
correlating the two telemetry streams the MCUs report when polled — and those response
formats are themselves dictionary entries (Ch. 4). From the nozzle-MCU dictionary:

```text
"resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s": -31,
"resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i": -32,
```

*(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, `responses` object)*

`resault_prtouch_step` carries the consumer's FIFO window: a delta-compressed `ticks`
stream (the `timer_read_time()` stamps from §6) paired with a `datas` stream that, on the
step side, is the **Z positions** (`buf_zpos` → `datas`,
`deliverables/prtouch_v3.md:273-274`). `resault_prtouch_step_cnt` reports the raw per-axis
step counts (`cnt_x/y/z` from `step_prtouch_get_cnt`). The producer side has its own
`resault_prtouch_pres` (with the `tri_chxs` mask from §4). The host lines up the producer's
**trigger tick** against the consumer's **tick → Z history** and interpolates the contact
Z (`deliverables/prtouch_v3.md:280-282`). The host is a *post-hoc correlator of
timestamps*, not a participant in the timing-critical event. That is the whole reason the
handshake exists — and the deliverable names exactly what it replaced:

```text
The main MCU's step
object watches `step_swap_pin (!PC7)` and halts the steppers without a host round-trip — the
core latency improvement over v1 (which polled samples on the host, then stopped `dirzctl`).
```

*(verbatim, `deliverables/prtouch_v3.md:229-231`)*

The v1 design polled the force samples *on the host* and then issued a stop — a full
serial round-trip in the path of a physical contact event. v3 moved the trigger onto the
MCUs and the wire between them. **That migration — from host-side polling to an on-MCU GPIO
handshake — is the protocol change this chapter taught you to recognize.**

---

## 8. Diagram — the cross-MCU sequence

```{mermaid}
sequenceDiagram
    autonumber
    participant H as Host (Klipper)
    participant P as Nozzle MCU · pres (PRODUCER)
    participant W as swp_pin (one shared GPIO, idle HIGH)
    participant S as Main MCU · step (CONSUMER)

    Note over H,S: config phase — direction is set here
    H->>P: config_prtouch_pres (args[2]=swp_pin)
    Note right of P: swp_out_pin = gpio_out_setup(pin, 1)  → OUTPUT, idle HIGH
    H->>S: config_prtouch_step (args[4]=swp_pin)
    Note left of S: swp_pin = gpio_in_setup(pin, 1)  → INPUT + pull-up

    H->>P: start_prtouch_pres (acq_tick != 0)
    H->>S: start_prtouch_step (acq_tick != 0)

    loop while pr_pres.acq_tick != 0  (prtouch_pres_task)
        P->>P: sample force; pres_tri_check()
        Note right of P: staged rise chk[2]<=chk[3]<=chk[4]<br/>& >= min_hold / +add_hold / +2*add_hold<br/>⇒ tri_chxs |= 1<<ch
    end

    Note over P,W: CONTACT — bVar9 != 0
    P->>P: pr_pres.acq_tick = 0   (stop sampling)
    P->>W: gpio_out_write(swp_out_pin)  → drive LOW (assert)

    loop while pr_step.acq_tick != 0  (prtouch_step_task)
        S->>W: gpio_in_read(swp_pin)
        alt swp_pin == 0  (asserted)
            S->>S: push {timer_read_time(), step_prtouch_get_pos_v65(Z)}
            S->>S: pr_step.acq_tick = 0   (latch final Z, halt)
        else swp_pin != 0  (idle) or timer elapsed
            S->>S: push periodic {tick, Z}; keep acq_tick
        end
    end

    Note over H,S: AFTER the fact — host correlates the two tick streams
    S-->>H: resault_prtouch_step (ticks, datas=Z history)
    P-->>H: resault_prtouch_pres (tri_chxs, trigger tick)
    Note over H: interpolate contact Z from<br/>pres trigger tick vs step tick→Z<br/>(replaces v1 host-side _cal_min_z)
```

The diagram's spine is the single participant `W` — the one shared GPIO. Notice that no
arrow crosses from `P` to `S` *except through `W`*: the producer and consumer never
exchange a message directly, and the host (`H`) only appears at the top (config/start) and
the bottom (post-hoc correlation). The timing-critical edge — contact → halt — is entirely
`P → W → S`, on hardware.

---

## 9. Recreate-anywhere recipe

The pins, the filter, and the FIFO are target-specific; the *move* — reconstructing a
cross-processor GPIO handshake — is not.

1. **Enumerate the processors and the objects each owns.** A multi-MCU system dispatches
   commands per chip (CLAUDE.md: "Commands may dispatch to specific MCUs by name"). Map
   which object/handler lives on which MCU *before* reading task loops — here, `pres` =
   nozzle MCU, `step` = main MCU. Get this wrong and you'll read two halves of one machine
   as if they were the same chip.
2. **Find the shared line by name collision across objects.** A GPIO that appears in *both*
   objects' config handlers under related names (`swp_out_pin` / `swp_pin`) is your
   candidate handshake wire. Confirm they bind the *same* pin id (here both take it from a
   `swp_pin`/`%u` command parameter).
3. **Prove direction from the setup calls — never from names.** One side calls the
   output-setup primitive (`gpio_out_setup`, or your platform's `pinMode(OUTPUT)` /
   `GPIO_InitTypeDef.Mode = GPIO_MODE_OUTPUT_PP` / DDR-register write); the other calls the
   input-setup primitive (`gpio_in_setup`, with the pull-up/pull-down argument). The output
   side is the **producer**; the input side is the **consumer**. The pull-up argument also
   tells you the idle level — and therefore the asserted level (the opposite).
4. **Find the trigger condition in the producer's task.** Look for where a sensor sample is
   tested and, on pass, a flag is set *and* the output line is driven (`gpio_out_write`,
   `digitalWrite`, a port-register store). The test *is* the trigger spec — transcribe it
   in full (the staged thresholds here).
5. **Find the latch-and-halt in the consumer's task.** Look for a `gpio_in_read` (or port
   read) in the task's run condition or body, a capture of the time-critical state on the
   read, and a self-halt. The "stop sampling" flag (`acq_tick = 0` here) is usually shared
   in spirit across both sides — recognize it on each.
6. **Identify what the host does *instead*.** It will be telemetry correlation, not control:
   two timestamped streams (the producer's trigger time and the consumer's state history)
   reconciled after the event. Find the response/report formats (the dict entries) and the
   host code that lines up their ticks.
7. **State what the handshake replaced.** Compare against the prior version or the naive
   design (here, v1's host-side polling + stop). The hardware handshake is almost always a
   *latency* fix; saying so is the finding.

What changes off-target: a **bare-metal STM32/AVR** has no `gpio_*_setup` wrappers —
direction is the GPIO peripheral's MODER/DDR register and the assert is a BSRR/PORT write,
so you prove direction from the register bit-fields instead of a named call; a **shared
interrupt line** (rather than polled GPIO) means the consumer's "latch" is an ISR, not a
task-loop read — find the NVIC/EXTI setup and the handler; an **active-HIGH** wire flips
the idle/assert sense (read the setup's default-value/pull argument to know which); a
**bidirectional/open-drain** line means *both* sides may drive it and you must read the
arbitration, not assume a single producer; **shared-memory IPC** (two cores, one SRAM)
replaces the GPIO with a mailbox flag — same producer/consumer shape, different medium.

---

## 10. Pitfalls

- **Trusting the name for direction.** `swp_out_pin` *sounds* like an output and
  `swp_pin` *sounds* generic — but a name is whatever the author typed. Symptom: you assume
  the main MCU drives the line and can't explain why nothing on that side ever calls
  `gpio_out_write`. Fix: read the **setup call**. `gpio_in_setup` ⇒ input (consumer);
  `gpio_out_setup` ⇒ output (producer). §3 proves it four ways.
- **Reading only one MCU's binary.** A cross-MCU handshake is *invisible* from one side:
  the producer just "writes a pin and stops"; the consumer just "reads a pin and stops."
  Neither half explains the protocol. Symptom: a `gpio_out_write` with no apparent reader,
  or a `gpio_in_read(swp_pin)` with no apparent driver. Fix: the other endpoint is in
  *another* object/binary — enumerate the MCUs (recipe step 1) and read both.
- **Misreading the producer's `gpio_in_setup` as the handshake input.** The producer *also*
  binds the line as an input (`swp_in_pin`, §3a) so it can read its own line back. That is
  **not** the consumer side. Symptom: you conclude the nozzle MCU is the consumer. Fix: the
  consumer is on the *other* chip (`pr_step`, `command_config_prtouch_step`); the producer's
  `swp_in_pin` is a self-read convenience, and its *output* setup is the one that drives the
  handshake.
- **Decompiler-elided call arguments.** Ghidra renders the assert as
  `gpio_out_write(pr_pres.swp_out_pin.pin)` with the value argument missing (§5). Symptom:
  you can't tell whether it drives HIGH or LOW. Fix: infer the asserted level from the *idle*
  level (`gpio_out_setup(...,1)` ⇒ idle HIGH) and the consumer's test (`swp_pin == 0`) —
  assert is the opposite of idle, here LOW. Cross-check the stop handler, which writes an
  explicit value (`stop_prtouch_pres`'s `args[1]`).
- **Confusing the two `acq_tick`s.** `pr_pres.acq_tick` and `pr_step.acq_tick` are
  *different globals on different chips*, but both use the `acq_tick = 0` ⇒ "stop sampling"
  convention. Symptom: you think one MCU's halt stops the other. Fix: each MCU halts *itself*;
  the wire is what couples them, not a shared `acq_tick`.
- **Missing the dual-disjunct sample condition.** The consumer's `if ((uVar4 <= uVar5) || (… == 0))`
  (§6 line 22-23) blends a periodic timer with the contact read into one `if`. Symptom: you
  read it as a plain periodic sampler and miss the handshake entirely. Fix: a `gpio_in_read`
  inside a task's *run/sample condition* (not just its body) is the tell of a polled hardware
  trigger — read both disjuncts.
- **Address-space confusion (the recurring one).** All these functions are in Ghidra's
  `+0x10000` rebased space — `pres_tri_check@00010be0`, `prtouch_step_task@00011280`. Symptom:
  an address from a decomp filename doesn't match a raw `.o` offset (the deliverable's offset
  table is pre-rebase: `pres_tri_check` at `.o` `0x10be0`, `deliverables/prtouch_v3.md:300`).
  Fix: Ch. 1 §9 / RE 301 ch.3 §7 — always know which space a number is in.

---

## 11. Exercise

You have the two config handlers, the two task loops, and the dict.

1. **Prove the direction from the consumer's config.** Open
   `command_config_prtouch_step@00011014.c`. Cite the exact line that binds the swap line
   and state (a) which primitive it calls, (b) what the call's second argument is, and
   (c) what both facts together prove about who drives the wire. Then find the *producer's*
   matching output setup in `command_config_prtouch_pres@000107dc.c` and give its line.
2. **Write the trigger condition in closed form.** Reading
   `pres_tri_check@00010be0.c:125-137`, transcribe the exact **three-step monotonic-rise**
   condition that arms a channel trigger, expressed in terms of `min_hold` and `add_hold`
   over the three samples `chk[2], chk[3], chk[4]`. (Answer shape:
   `chk[2] ≤ chk[3] ≤ chk[4]` **and** `chk[2] ≥ min_hold`, `chk[3] ≥ min_hold + add_hold`,
   `chk[4] ≥ min_hold + 2·add_hold`.) State which line sets the per-channel trigger bit and
   what `1 << ch` means.
3. **Trace the halt on both sides.** Find the `acq_tick = 0` store in *each* task
   (`prtouch_pres_task@00010e50.c:102`, `prtouch_step_task@00011280.c:38`) and explain, in
   one sentence each, the condition under which each fires. Confirm they are *different*
   globals.
4. **Draw the cross-MCU sequence and name the single shared GPIO.** Reproduce the §8 diagram
   from scratch (producer trigger → drive line → consumer latch → host correlation) and
   identify the one GPIO (`swp_pin` / `!PC7`) that removes the host from the timing-critical
   path. State which v1 host-side function it replaced (`deliverables/prtouch_v3.md:283`).
5. **Generalize.** Take any two-MCU or two-core system you can find source or a datasheet
   for (an STM32 + co-processor reference design, an Arduino "interrupt on pin change"
   sketch, an RP2040 dual-core mailbox). Identify the shared signal, prove its direction
   from the pin/register setup (not the variable name), and locate the producer's assert and
   the consumer's read. Argue why a hardware signal beats a host/round-trip message for that
   system's time-critical event.

> **Checkpoint:** you can now read a control protocol that spans two processors, prove the
> data-flow direction of a shared GPIO purely from the `gpio_out_setup`/`gpio_in_setup`
> calls, locate the trigger gate in the producer and the latch-and-halt in the consumer, and
> explain how the host is reduced to correlating timestamp streams after the event. You've
> reconstructed the on-MCU handshake that replaced a host-side polling loop — the kind of
> latency-driven design split you'll find wherever a system must react faster than its
> control plane can talk. Next chapter (Ch. 10) reads the DSP stages *upstream* of the
> trigger gate you just saw: the fixed-point / soft-float filter chain that produces the
> clean signal `pres_tri_check`'s gate consumes.
