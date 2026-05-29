# RE 201 · Chapter 12 (Capstone) — Specify a Device Command Protocol from Binary + Datasheet, Then Validate It

> **Objective.** After this chapter you can take a device subsystem you have only ever
> seen as a binary plus a chip datasheet, and produce a **complete, evidence-cited
> protocol-and-hardware specification** of it — every host→MCU command and its
> parameters, the wire format of every response, the bit-level chip protocol (opcodes,
> clock counts, register layout), and the cross-MCU state machine that ties them
> together — such that a second engineer could *implement* the subsystem from your spec
> alone. And you can do the one thing that separates a spec from a guess: **validate it**
> against an independent re-implementation, line by line, documenting every place the two
> agree and every place they diverge. This is the volume capstone: it spends every
> technique RE 201 taught, on one subsystem, end to end.

---

## 1. Concept

A protocol specification is the deliverable that proves you understood a binary. Anyone
can narrate a decompiled function; a spec is harder, because it must be **complete**
(no command silently omitted), **typed** (every parameter has a width and a meaning),
**bit-exact** (the chip protocol is right down to the clock count), and **falsifiable**
(every claim points at the evidence that backs it, so a reviewer can check you). The
capstone integrates the whole volume into that one artifact:

- **Read the container** (Ch. 1) — `e_type`, sections, the symbol table — so you know
  what kind of binary you have and whether it kept its names.
- **Read the code through the ISA / calling-convention lens** (Ch. 2–3) — recognize the
  `uint32_t *args` flat array, decode struct-offset accesses into named fields.
- **Harvest the free metadata** (Ch. 4) — the self-describing data dictionary hands you
  the command vocabulary *with types*, named, for free.
- **Find and read the handlers** (Ch. 5) — bridge each dictionary line to the exact
  function that consumes its arguments, so the dictionary becomes a thing you *confirm
  against*, not a thing you *trust*.
- **Decode the chip protocol against the datasheet** — the opcodes, the clock counts,
  the register layout, the sign-extension.
- **Reverse the wire format** — how samples are packed into the response blobs.
- **Reconstruct the cross-MCU state machine** — the hardware handshake that no single
  function shows you.
- **Grade every claim by triangulation** (the golden rule from Vol 101) — and where a
  claim has only one source, *say so*.

Then the proof: an **independent re-implementation** that reproduces the same opcodes,
the same 27-clock read, the same `>>3` sign-extension, and the same config-byte
encoding is a *second source* confirming the spec. Where it diverges and you can explain
why, that divergence is documented, not hidden. The deliverable for this chapter is
exactly that: §3 is the command table, §4 the chip protocol, §5 the wire format, §6 the
cross-MCU trigger, §7 the validation table, and §9 the Unknowns — the spec the
[`deliverables/prtouch_v3.md`](../../deliverables/prtouch_v3.md) §3–7 records and that
this chapter teaches you to build.

> **The target.** The K2 Plus `prtouch_v3` **pres** subsystem: the load-cell bed probe.
> It is implemented in the nozzle-MCU object `binaries/prtouch_v3.o` (Ch. 1: ARM EABI5
> relocatable, *not stripped, with debug_info* — so the functions are named), it speaks
> a Klipper command family advertised in the nozzle-MCU data dictionary (Ch. 4), and its
> sensor is a Chipsea **CS1237** 24-bit ADC. We have an independent re-implementation to
> validate against — `mainline_klipper/src/sensor_cs1237.c` — written from the same
> datasheet by the same project, so byte-for-byte agreement on the opcodes is meaningful.

---

## 2. The five evidence streams the capstone fuses

Before writing a line of spec, name your sources. Per the project's evidence rule
([`CLAUDE.md`](../../CLAUDE.md), §"Triangulate every non-trivial claim"), a claim is a
*fact* when two independent streams agree and a `HYPOTHESIS` when only one does. The pres
subsystem gives us five:

| # | Stream | Concrete artifact | What it proves |
|---|---|---|---|
| 1 | **Decompiled MCU code** | `evidence/2026-05-27_ghidra_prtouch_v3/*.c` (named, typed — Ch. 1) | the actual behaviour: opcodes, clock counts, field assignments |
| 2 | **Self-describing dictionary** | `evidence/2026-05-28_noz_mcu_F008.dict.json` (Ch. 4) | the command vocabulary *with parameter types*, named |
| 3 | **Inline `.rodata` strings** | command-format literals in the `.o` (Ch. 5) | the handler↔command binding, recovered from the binary |
| 4 | **Chip datasheet** | CS1237 register/opcode spec (`mainline_klipper/docs/cs1237_protocol.md`) | the *meaning* of the bytes the code clocks out |
| 5 | **Independent re-implementation** | `mainline_klipper/src/sensor_cs1237.c` | a second author reproducing the protocol = confirmation |

The capstone's structure mirrors the deliverable's: the function→offset→role table in
[`deliverables/prtouch_v3.md:293-303`](../../deliverables/prtouch_v3.md) is the skeleton
the spec hangs on, and the RE cross-reference table in
[`mainline_klipper/docs/cs1237_protocol.md:118-126`](../../mainline_klipper/docs/cs1237_protocol.md)
is the model for the §7 validation table.

---

## 3. The command lifecycle — every command, every parameter, every handler

The pres subsystem has four host→MCU commands, all in the data dictionary
(`evidence/2026-05-28_noz_mcu_F008.dict.json`, `commands` object — verbatim, the four
`*_prtouch_pres` lines with their assigned message IDs):

```text
"config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u":49,
"start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u":48,
"stop_prtouch_pres oid=%c sta_swap=%c":47,
"read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c":46,
```

*(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, `commands` object)*

The Klipper `%c`/`%u`/`%i` types are the Ch. 4 vocabulary: `%c` = byte (VLQ-encoded
small int), `%u` = 32-bit unsigned, `%i` = 32-bit signed. The dictionary names every
parameter — but Ch. 5's discipline says **confirm it against the handler**, because the
dictionary tells you *names*, not *what each one does*. The handlers are named in the
`.o` (Ch. 1 left `.symtab` intact), at the offsets the deliverable records
([`deliverables/prtouch_v3.md:295`](../../deliverables/prtouch_v3.md)):
`command_config/start/stop/read_prtouch_pres` at `0x107dc / 0x1087c / 0x1098c / 0x10a2c`.

The lifecycle is **config → start → (stream | trigger) → read → stop**. Walk each
handler and read the parameters back out of the code.

### 3.1 `config_prtouch_pres` — pin setup and the bit-bang-vs-ADC fork

The whole handler, verbatim — this is the entire function, short enough to show whole:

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

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c`)*

Read the dictionary signature `oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u` straight
off the `args[]` accesses — this is Ch. 5's "reconstruct the signature from the prologue,
independently of the dictionary":

- `args[0]` → `pr_pres.oid` — the object id (matches `oid=%c`).
- `args[1]` → `pr_pres.sen_cont = args[1] + 1` *and* indexes `clk_pin[args[1]]`,
  `sdi_pin[args[1]]`, `sdx_pin_val[args[1]]`. So `idx` is the **channel index**, and
  `sen_cont` (sensor count) is derived as `idx + 1` — the handler is told which channel
  to wire and infers "channels seen so far" from it.
- `args[2]` → both `swp_in_pin` (`gpio_in_setup`) and `swp_out_pin` (`gpio_out_setup`) —
  the **swap pin** is configured *both directions* on the nozzle side (it will be driven
  as output on trigger, §6). Matches `swp_pin=%u`.
- `args[3]` and `args[4]` → `clk_pin` and `sdo_pin`. **And here is the landmark the
  dictionary cannot give you:** the `use_adcx = (clk_pin == sdo_pin)` fork established in
  Ch. 3 §3. If `clk_pin == sdo_pin`, `use_adcx` is set and the pin is configured as a GD32
  internal ADC channel (`gpio_adc_setup`); otherwise the two distinct pins are configured
  as the CS1237 **clock output** and **data input** of a bit-banged 2-wire bus. *The
  protocol forks on whether two parameters are equal* — a fact recoverable only from the
  code (Stream 1), corroborated by the deliverable's read-path note that `use_adcx` selects
  the ADC vs CS1237 path
  ([`deliverables/prtouch_v3.md:172-174`](../../deliverables/prtouch_v3.md)).
- The tail emits `ack_prtouch oid=%c err=%c expar0=%u expar1=%u` with `err=0` — every
  pres command acks through this one response (dictionary id `95`).

### 3.2 `start_prtouch_pres` — load the tunables, zero the buffers, arm the bus

`start` is where the ten tunables land. The head of the handler (the parameter loads;
the buffer-zeroing loops follow and are summarized after):

```c
/* command_start_prtouch_pres @ 0001087c */
/* … */
void command_start_prtouch_pres(uint32_t *args)
{
  /* … locals … */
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
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:5-29`)*

Map each `args[i]` to the dictionary parameter `oid cfg_regs acq_tick ned_tftr ned_hftr
ned_lftr min_hold max_hold add_hold lmt_dead` — the offsets line up one-for-one with the
declared order (Ch. 5):

- `args[1]` → `cfg_regs` — **the CS1237 configuration-register byte** (§4). The protocol's
  most important single parameter; a `%c` byte.
- `args[2]` → `acq_tick` — sample interval in MCU ticks; while non-zero, the task samples.
- `args[3]`/`args[4]` → `ned_tftr`/`ned_hftr` — despike / high-pass filter enables.
- `args[5]` → `ned_lftr`, but **note the float conversion**:
  `__aeabi_ui2f(args[5])` then `__aeabi_fdiv(…, 0x447a0000)`. `0x447a0000` is the IEEE-754
  bit pattern for `1000.0f`, so the wire value (an integer, `%u`) is divided by 1000 to
  recover a low-pass EMA coefficient in `[0,1]`. *The wire carries a scaled integer; the
  MCU reconstitutes the float* — a parameter-encoding detail no dictionary states, but
  the deliverable's filter notes confirm `ned_lftr` is the EMA coefficient
  ([`deliverables/prtouch_v3.md:196`](../../deliverables/prtouch_v3.md)).
- `args[6]`/`args[7]`/`args[8]` → `min_hold`/`max_hold`/`add_hold` — the trigger
  thresholds (`%i`, signed). `min_hold` = base contact threshold; `add_hold` = required
  per-step rise; `min_hold == max_hold` selects raw streaming instead of triggering
  ([`deliverables/prtouch_v3.md:208-211`](../../deliverables/prtouch_v3.md)).
- `args[9]` → `lmt_dead`, with **a clamp the dictionary never mentions**:
  `if (pr_pres.lmt_dead < 0x40) pr_pres.lmt_dead = 0x40;`. The arming dead-zone is forced
  to a minimum of `0x40 = 64` samples. This is exactly the kind of binary-only invariant
  Ch. 5 §5 derived in full (why the dict's `%u` cannot express the floor); we take that
  result here rather than re-deriving it.

After the loads, the handler zeroes its ring buffers (summary of `:30-60`): two
`do/while` loops stride a per-channel structure in `0xa0`-byte steps from `0x12b0c` to
`0x12d8c` and from `0x12d8c` to `0x1300c`, `memset`-ing `0x50` bytes each (the
`buf_tick`/`buf_data`/`ftr_data` FIFOs), then a single `memset(&pr_pres.buf_pres, 0,
0xda0)` clears the aggregate. Then the **arm**:

```c
  gpio_out_write(pr_pres.swp_out_pin.pin,1);
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_pres.oid,0,0x40,0);
  return;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:61-64`)*

`gpio_out_write(swp_out_pin, 1)` raises the swap line to its idle (de-asserted) level —
contact will *drop* it (§6). The ack reports `expar0 = 0x40 = 64` (the channel FIFO depth).

### 3.3 `read_prtouch_pres` — drain the compressed buffers into a response

`read` is the host pulling a window of samples back. Its parameters are
`oid is_src ch idx len`. The relevant spans, verbatim:

```c
/* command_read_prtouch_pres @ 00010a2c */
/* … */
  if (1 < args[1]) {
    uVar2 = ctr_lookup_encoder(
                              "resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s"
                              );
    command_sendf(uVar2,pr_pres.oid,pr_pres.tri_chxs,0x40,0,0,0,0,0,0,0);
    return;
  }
  uVar6 = args[3];
  uVar5 = args[2];
  uVar10 = uVar6 + args[4];
  if (0x3f < uVar10) {
    uVar10 = 0x40;
  }
  if (args[1] == 0) {
    iVar8 = uVar5 * 0x100 + 0x12598;
  }
  else {
    iVar8 = uVar5 * 0x100 + 0x12198;
  }
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_read_prtouch_pres@00010a2c.c:21-39`)*

- `args[1]` = `is_src` — the **source selector**. `args[1] == 0` reads from base
  `0x12598`, else from `0x12198`; `1 < args[1]` is the out-of-range guard that returns an
  empty `resault`. So `is_src` chooses **which buffer** (raw source vs filtered) to drain.
- `args[2]` = `ch` (`uVar5`) — channel; scales the base address by `* 0x100` (256-byte
  per-channel stride).
- `args[3]` = `idx` (`uVar6`) — start index into that channel's FIFO.
- `args[4]` = `len` — count; `idx + len` is clamped to the FIFO depth `0x40 = 64`.

The body then delta-compresses `[idx, idx+len)` of both the tick buffer and the data
buffer into two zip streams and emits them as `ticks=%.*s datas=%.*s` (the wire format,
§5). The handler is the read endpoint; the response is `resault_prtouch_pres`
(dictionary id `-30`).

### 3.4 `stop_prtouch_pres` — halt sampling and hand the swap line back

The whole handler, verbatim:

```c
/* command_stop_prtouch_pres @ 0001098c */

/* WARNING: Unknown calling convention */

void command_stop_prtouch_pres(uint32_t *args)

{
  undefined4 uVar1;

  pr_pres.acq_tick = 0;
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_pres.oid,0,0,0x47);
  gpio_out_write(pr_pres.swp_out_pin.pin,(char)args[1]);
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_stop_prtouch_pres@0001098c.c`)*

`acq_tick = 0` halts the sampler. The dictionary parameter is `sta_swap=%c` — and
`args[1]` is written straight to the swap pin: `gpio_out_write(swp_out_pin, args[1])`. So
**`sta_swap` is the level to leave the swap line at on stop** — the host decides whether
to leave the line asserted or released. Confirmed by the deliverable's note "ack carries
the swap-pin state" and the §6 trigger description
([`deliverables/prtouch_v3.md:277`](../../deliverables/prtouch_v3.md)). The ack's
`expar1 = 0x47` is a stop sentinel.

---

## 4. The CS1237 chip protocol — opcodes, clock counts, register byte

The four command handlers move data; the *meaning* of that data lives in the CS1237
bit-bang routines. This is where the **datasheet** (Stream 4) turns Stream-1 bytes into a
spec. Two routines do register access — `pres_csx_w_cfg` (write) and `pres_csx_r_cfg`
(read) — and one does the sample read, `pres_get_datas`. All are named in the `.o`
([`deliverables/prtouch_v3.md:298-299`](../../deliverables/prtouch_v3.md)).

### 4.1 Write the config register — opcode `0x65`

`pres_csx_w_cfg` is a textbook bit-bang. The decompiler renders every half-clock as a
`j = 10; do { j = j - 1; } while (j != 0);` busy-spin (the ~µs SCK half-period); the
*structure* is what matters. The two landmark spans, verbatim:

```c
/* pres_csx_w_cfg @ 00010154 */
/* … 24-bit read + DRDY guard at :29-71 (same shape as pres_get_datas, §4.3) … */
  uVar5 = gpio_out_setup((char)pr_pres.sdx_pin_val[ch],0);
  pr_pres.sdo_pin[ch].pin = uVar5;
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    /* j_4 spin */
    gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x65 << (uVar3 & 0xff)) << 0x19) >> 0x1f);
    /* j_5 spin */
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    /* j_6 spin */
    uVar3 = uVar3 + 1;
  } while (uVar3 != 7);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c:72-92`; inner busy-spins elided)*

Decode the bit extraction `(uint)((0x65 << (uVar3 & 0xff)) << 0x19) >> 0x1f`:

- `0x65 << uVar3` walks the opcode left as the bit index `uVar3` runs `0..6`.
- `<< 0x19` (=25) then `>> 0x1f` (=31) isolates **bit (6 − uVar3)** of `0x65` into bit 31,
  then shifts it to the LSB — i.e. it clocks out `0x65` **MSB-first, 7 bits** (the loop
  exits at `uVar3 != 7`). The data line was switched to **output** first
  (`gpio_out_setup(sdx_pin_val[ch], 0)`).
- `0x65` is the **CS1237 WRITE-config opcode** per the datasheet
  ([`mainline_klipper/docs/cs1237_protocol.md:120`](../../mainline_klipper/docs/cs1237_protocol.md)).

The second span clocks the 8-bit `cfg_regs` byte:

```c
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    /* j_9 spin */
    gpio_out_write(pr_pres.sdo_pin[ch].pin,((cfg_regs << (uVar3 & 0xff)) << 0x18) >> 0x1f);
    /* j_10 spin */
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    /* j_11 spin */
    uVar3 = uVar3 + 1;
  } while (uVar3 != 8);
  uVar1 = gpio_in_setup((char)pr_pres.sdx_pin_val[ch],1);
  pr_pres.sdi_pin[ch].pin = uVar1;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c:103-123`; busy-spins elided)*

`<< 0x18` (=24) then `>> 0x1f` isolates **bit (7 − uVar3)** of `cfg_regs` — 8 bits,
MSB-first (`uVar3 != 8`). Then the data line is switched **back to input**
(`gpio_in_setup`). Between the 7-bit opcode loop and this 8-bit loop sits a single extra
clock pulse (`:93-102`, one `clk` high/low pair with no data write) — the datasheet's
**gap clock**. So the write transaction is: *24-bit sample read → switch SDO to output →
7-bit `0x65` MSB-first → 1 gap clock → 8-bit cfg MSB-first → switch SDO to input → finish
clock.* That is exactly the datasheet sequence in
[`mainline_klipper/docs/cs1237_protocol.md:68-82`](../../mainline_klipper/docs/cs1237_protocol.md).

### 4.2 Read the config register — opcode `0x56`

`pres_csx_r_cfg` is the mirror: identical preamble, but the opcode loop clocks `0x56`,
and instead of a second *output* loop it reads 8 bits **back in**:

```c
/* pres_csx_r_cfg @ 000103e8 */
/* … */
    gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x56 << (uVar3 & 0xff)) << 0x19) >> 0x1f);
/* … switch SDO to input … then: */
  uVar3 = 7;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    /* j_9 spin */
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    /* j_10 spin */
    iVar2 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
    *r_reg = *r_reg | iVar2 << (uVar3 & 0xff);
    bVar7 = uVar3 != 0;
    uVar3 = uVar3 - 1;
  } while (bVar7);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_r_cfg@000103e8.c:82,106-122`; busy-spins elided)*

`uVar3` counts **down from 7**, OR-ing each read bit into position `uVar3` — i.e. it
assembles the readback byte **MSB-first**. `0x56` is the **CS1237 READ-config opcode**
([`mainline_klipper/docs/cs1237_protocol.md:121`](../../mainline_klipper/docs/cs1237_protocol.md)).
The write/read pair is the chip's *verify* mechanism: the task alternates them until the
readback equals the requested `cfg_regs` (§6).

### 4.3 The sample read — 27 clocks, `>>3`, sign-extend, DRDY timeout

The hot path is `pres_get_datas`. The CS1237 branch (`use_adcx == 0`), verbatim:

```c
/* pres_get_datas @ 0001066c */
/* … */
  if (pr_pres.use_adcx == 0) {
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    /* j_1 spin */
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
    /* j_2 spin; record dly_tick[ch] = uVar2 */
    iVar4 = 0x1b;
    uVar3 = 0;
    do {
      gpio_out_write(pr_pres.clk_pin[ch].pin,1);
      /* j_3 spin */
      uVar5 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
      uVar3 = uVar3 * 2 + (uVar5 & 1);
      gpio_out_write(pr_pres.clk_pin[ch].pin,0);
      /* j_4 spin */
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
      /* j spin */
      iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);
    }
    uVar2 = gpio_adc_read(pr_pres.adc_pin[ch].chan);
  }
  return uVar2;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c:19-76`; busy-spins elided)*

Ch. 7 §2 read this loop's geometry in full — the 24 + 3 clock split, the `>> 3`, and the
bit-23 sign-extend; the capstone's job is only to *record* the four resulting spec points:

1. **DRDY wait with timeout.** Drive `clk` low, then `gpio_in_read(sdi_pin)`. If the data
   line is *not yet low* (`iVar4 != 0` → still high → no conversion ready), compare elapsed
   ticks against `600000`; if less than that, **return `0x80000000`** (a busy/error
   sentinel). `600000` ticks at the GD32's 120 MHz is **~5 ms** — the
   datasheet-driven timeout in
   [`mainline_klipper/docs/cs1237_protocol.md:59`](../../mainline_klipper/docs/cs1237_protocol.md).
2. **27-clock read.** `iVar4 = 0x1b` = **27**; the `do/while` runs 27 iterations, shifting
   `uVar3 = uVar3*2 + bit` MSB-first. 24 data bits + 3 trailing "keep config" clocks = 27.
3. **`>>3` to drop the 3 trailing clocks.** `uVar2 = uVar3 >> 3` discards the 3 extra LSBs,
   leaving the 24-bit value.
4. **Sign-extend bit 23.** `if ((int)(uVar3 * 0x20) < 0)` — multiplying by `0x20` (=32,
   = `<<5`) puts the 24-bit value's bit-26-of-the-27 (which is data bit 23 after the
   `<<5`… actually bit 23 of the 27-bit field is at position 26-3=23; `*0x20` shifts the
   27-bit `uVar3` so that the data sign bit lands in bit 31) into the sign position; if
   negative, `uVar2 | 0xff000000` extends the sign into the upper 8 bits.

The `else` branch is the GD32 internal-ADC path (`use_adcx != 0`): poll
`gpio_adc_sample` up to `0x1f6` times, then `gpio_adc_read`. Same function, two physical
sensors — the fork §3.1 set up.

### 4.4 The config-register byte layout (datasheet decode)

`cfg_regs` is one byte; the K2 Plus ships `60` decimal = `0x3C`. The datasheet layout,
and the *triangulated* decode (three live values pin the field positions):

| Bit | Field | `0x3C` |
|---|---|---|
| 6 | REFO (internal reference output) | 0 |
| 5–4 | SPEED (00=10, 01=40, 10=640, 11=1280 Hz) | 11 → 1280 Hz |
| 3–2 | PGA (00=1, 01=2, 10=64, 11=128) | 11 → gain 128 |
| 1–0 | CH (00=ChA, single-channel) | 00 |

The field positions are **not** taken on faith from one source: three live `pres_cfg_regs`
values — `60`=1280/128, `44`=640/128, `56`=1280/64 — are jointly consistent with *only*
SPEED at bits[5:4] and PGA at bits[3:2]
([`mainline_klipper/docs/cs1237_protocol.md:40-51`](../../mainline_klipper/docs/cs1237_protocol.md)).
An earlier draft placed them at [6:5]/[4:3], which would have encoded 1280/128 as `0x78`
and mis-configured the chip — caught and corrected. This is the golden rule earning its
keep at the bit level: the datasheet *shape* plus three observed values = a confirmed
layout.

---

## 5. The response wire format — delta-compressed tick/data streams

The sample buffers come back to the host inside `resault_prtouch_pres`
(`evidence/2026-05-28_noz_mcu_F008.dict.json`, `responses`, id `-30`):

```text
"resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s":-30,
```

*(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, `responses` object)*

The two `%.*s` fields — `ticks` and `datas` — are **not** raw arrays; they are
delta-compressed blobs built by `prtouch_write_zip`. `command_read_prtouch_pres` shows
the encode loop, verbatim:

```c
  if ((int)uVar6 < (int)uVar10) {
    puVar11 = pr_pres.buf_pres.buf_tick[uVar5 - 1] + uVar6 + 0x3f;
    piVar9 = (int32_t *)(iVar8 + (uVar6 + 0x3fffffff) * 4);
    uVar12 = uVar6;
    do {
      puVar11 = puVar11 + 1;
      uVar1 = prtouch_write_zip(&command_read_prtouch_pres::zip_tick,*puVar11);
      piVar9 = piVar9 + 1;
      uVar7 = prtouch_write_zip(&command_read_prtouch_pres::zip_data,*piVar9);
      if (0x29 < (int)(uVar1 + uVar7)) break;
      uVar12 = uVar12 + 1;
    } while (uVar12 != uVar10);
    iVar8 = (uVar12 - uVar6) + 1;
  }
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_read_prtouch_pres@00010a2c.c:53-66`)*

The wire-format spec falls out:

- Each sample's **tick** goes through `prtouch_write_zip(&zip_tick, …)` and each sample's
  **datum** through `prtouch_write_zip(&zip_data, …)`. The two run **in lockstep** — one
  tick and one datum per loop iteration.
- `prtouch_write_zip` returns the **running compressed size**; the loop breaks when
  `zip_tick_size + zip_data_size > 0x29` (=41 bytes) — i.e. the response is **size-bounded,
  not count-bounded**. The host gets however many samples fit in 41 compressed bytes,
  and `len` (returned as `iVar8 = (uVar12 - uVar6) + 1`) tells it how many that was.
- The compression itself (`prtouch_write_zip` at `0x1006c`,
  [`deliverables/prtouch_v3.md:236-238`](../../deliverables/prtouch_v3.md)) is a per-sample
  delta vs the previous value, a variable 1–4-byte field with 2-bit "tile" type codes
  packed 4-per-byte. The host's `unzip_data` mirror reverses it
  ([`scratch/transcriptions/workflow_findings_2026-05-28.md:106-110`](../../scratch/transcriptions/workflow_findings_2026-05-28.md)).

So the wire format is: a header (`oid tri_chxs buf_len ch idx len`) plus two
parallel delta-compressed byte blobs, jointly capped at 41 bytes, where `len` states how
many samples decoded. The `tri_chxs` field carries the per-channel **trigger bitmask** —
the bridge to §6.

---

## 6. The cross-MCU trigger — the swap-pin handshake

No single function shows the trigger; it is a **two-MCU state machine** you reconstruct by
stitching the pres handler (nozzle MCU) to the step handler (main MCU). The pieces:

- **Arm (nozzle MCU).** `command_start_prtouch_pres` raises `swp_out_pin` to its idle
  level (`gpio_out_write(swp_out_pin, 1)`, §3.2).
- **Detect (nozzle MCU).** `prtouch_pres_task` feeds each filtered sample to the trigger
  check; on a confirmed staged rise it sets `tri_chxs |= 1<<ch`, then (when
  `min_hold != max_hold` and any channel fired) executes
  `pr_pres.acq_tick = 0; gpio_out_write(pr_pres.swp_out_pin…)` — **stop sampling and
  assert the swap GPIO** ([`deliverables/prtouch_v3.md:224-231`](../../deliverables/prtouch_v3.md)).
- **Halt (main MCU).** The `step` object configures the *same physical line* as an input
  with pull-up (`step_swap_pin: !PC7`,
  [`deliverables/prtouch_v3.md:143,265-267`](../../deliverables/prtouch_v3.md)); its
  `prtouch_step_task` samples Z and, on `gpio_in_read(swp_pin) == 0` (line asserted low),
  latches a final Z sample and sets `acq_tick = 0`
  ([`deliverables/prtouch_v3.md:270-272`](../../deliverables/prtouch_v3.md)).
- **Correlate (host).** The host reads `resault_prtouch_pres` (the trigger tick) and
  `resault_prtouch_step` (the tick→Z history) and interpolates contact Z
  ([`deliverables/prtouch_v3.md:279-285`](../../deliverables/prtouch_v3.md)).

The point of the spec: contact detection and the motion halt happen **MCU-to-MCU over a
GPIO**, with the host *out of the timing-critical path* — the core latency win over v1's
host-polled trigger. That is a system-level claim no decompiled function states alone; it
is assembled from the config handler's dual `swp` setup (§3.1), the stop handler's
`sta_swap` write-back (§3.4), the pres task's assert, and the step task's watch.

---

## 7. Validation — the spec vs the independent re-implementation

A spec is a hypothesis until a *second, independent* construction reproduces it. The
`mainline_klipper` CS1237 driver was written from the same datasheet to drive the same
hardware, so where it reproduces the spec's bytes, it is a true second source (Stream 5).
Below, each spec claim is graded against the driver — the model for this table is
[`mainline_klipper/docs/cs1237_protocol.md:118-126`](../../mainline_klipper/docs/cs1237_protocol.md).

| # | Spec claim (this chapter) | Evidence (binary/datasheet) | Independent re-implementation | Verdict |
|---|---|---|---|---|
| 1 | Write-config opcode = `0x65`, 7 bits MSB-first | `pres_csx_w_cfg@00010154.c:81` (`0x65`) | `sensor_cs1237.c:54` `#define CS1237_CMD_WRITE_CFG 0x65`; `:175-177` 7-bit MSB-first loop | **CONFIRMED** |
| 2 | Read-config opcode = `0x56`, 7 bits MSB-first | `pres_csx_r_cfg@000103e8.c:82` (`0x56`) | `sensor_cs1237.c:55` `#define CS1237_CMD_READ_CFG 0x56`; `:202` `send_opcode(…READ_CFG)` | **CONFIRMED** |
| 3 | Sample read = 27 SCK pulses (24 data + 3 trailing) | `pres_get_datas@0001066c.c:42` `iVar4 = 0x1b` (=27) | `sensor_cs1237.c:166` `for(i<24)` raw read **+** `:238` `for(i<3) cs1237_pulse_blank` (3 trailing) | **CONFIRMED** (24+3 split explicit) |
| 4 | Value = read `>>3` then sign-extend bit 23 | `pres_get_datas@0001066c.c:59-61` `uVar3>>3; if(uVar3*0x20<0) … \| 0xff000000` | `sensor_cs1237.c:242-244` `if (counts & 0x00800000UL) counts \|= 0xFF000000UL` | **CONFIRMED** (the `>>3` is implicit: mainline reads 24 then 3 *separately*, see note) |
| 5 | DRDY wait with ~5 ms timeout | `pres_get_datas@0001066c.c:32` `if (uVar3 < 600000) return 0x80000000` (600000 tk / 120 MHz ≈ 5 ms) | `cs1237_protocol.md:59` "driver uses 5 ms"; `sensor_cs1237.c:58` `SAMPLE_ERROR_DESYNC (1L<<31)` = `0x80000000` | **CONFIRMED** (same sentinel value) |
| 6 | Cfg byte: SPEED@[5:4], PGA@[3:2]; `0x3C` = 1280/128 | three live values 60/44/56 + datasheet (`cs1237_protocol.md:40-51`) | `cs1237.py:72` `cfg = (_RATE_BITS[..]<<4) \| (_GAIN_BITS[..]<<2)` reproduces 60/44/56 | **CONFIRMED** |
| 7 | Write transaction has a single gap clock between opcode and cfg byte | `pres_csx_w_cfg@00010154.c:93-102` (1 clk pair, no data write) | `sensor_cs1237.c:177` `cs1237_pulse_blank` inside `send_opcode` | **CONFIRMED** |

**Divergences, documented (not hidden):**

- **Claim 3/4 — the 27-clock split.** The binary reads **27 bits into one register** then
  does `>>3`; the mainline driver reads **24 bits** (`cs1237_raw_read24`) and *then* emits
  3 separate `pulse_blank` clocks (`sensor_cs1237.c:236-239`). The *bus behaviour is
  identical* (27 SCK pulses, sample first 24); only the bookkeeping differs (the driver
  never shifts the 3 trailing bits in, so it needs no `>>3`). This is a faithful
  re-expression, not a behavioural difference — exactly the kind of divergence a
  validation table must explain rather than paper over.
- **Cfg verify handshake.** The binary verifies the write by alternating
  `pres_csx_w_cfg`/`pres_csx_r_cfg` inside `prtouch_pres_task` until readback matches
  ([`deliverables/prtouch_v3.md:217-218`](../../deliverables/prtouch_v3.md)); the driver
  implements the same write-then-verify with an explicit state machine
  (`CS_CFG_DIRTY`/`CS_CFG_PHASE`, `sensor_cs1237.c:83-84`, surfacing
  `SAMPLE_ERROR_CFG_MISMATCH` on failure). Same intent, different structure (a flag-driven
  state machine vs an inline alternation) — documented, not a defect.
- **Out of scope for the C driver.** The cross-MCU swap-pin trigger (§6) and the
  delta-compressed wire format (§5) are Creality-MCU-internal; the mainline port replaces
  them wholesale (it triggers via mainline's `trigger_analog` and streams via
  `sensor_bulk`, `sensor_cs1237.c:51,229`). These spec sections are therefore validated by
  the *binary + datasheet* only (Streams 1–4), and the port is **not** a second source for
  them — a limitation the table states rather than overstates.

Five claims (1, 2, 5, 6, 7) reach the project's "two independent sources agree" bar
cleanly; claims 3 and 4 agree on *bus behaviour* with an explained bookkeeping
divergence. That is what a graded validation table looks like.

---

## 8. Diagram — the end-to-end capstone system map

Each block is tagged with the evidence file that backs it — the spec *is* the diagram
made rigorous.

```{mermaid}
flowchart TB
  subgraph HOST["HOST (Klipper, Python 3.9)"]
    PIN["printer.cfg pin→MCU binding<br/>pres_cs0_pin: nozzle_mcu:PB13/PB14<br/><i>deliverables/prtouch_v3.md:144</i>"]
    DICT["data dictionary (command vocabulary)<br/>config/start/stop/read_prtouch_pres + resault_prtouch_pres<br/><i>noz_mcu_F008.dict.json</i>"]
    CORR["correlate trigger tick ↔ Z history<br/><i>deliverables/prtouch_v3.md:279-285</i>"]
  end

  subgraph NOZ["NOZZLE MCU (gd32f303xb) — prtouch_v3.o"]
    CFG["command_config_prtouch_pres<br/>pins; use_adcx = (clk==sdo)<br/><i>…@000107dc.c</i>"]
    STA["command_start_prtouch_pres<br/>load cfg_regs/holds; zero FIFOs; raise swp<br/><i>…@0001087c.c</i>"]
    PROTO["CS1237 protocol<br/>w_cfg 0x65 / r_cfg 0x56 + gap clock<br/><i>pres_csx_w_cfg@00010154 / _r_cfg@000103e8</i>"]
    SAMP["pres_get_datas: 27 SCK, &gt;&gt;3, sign-ext,<br/>DRDY 5 ms timeout<br/><i>…@0001066c.c</i>"]
    FILT["filter + pres_tri_check<br/>min/max/add_hold, lmt_dead<br/><i>deliverables/prtouch_v3.md:187-211</i>"]
    TRIG["prtouch_pres_task: on trigger<br/>acq_tick=0; assert swp_out_pin<br/><i>deliverables/prtouch_v3.md:224-231</i>"]
    RD["command_read_prtouch_pres<br/>delta-zip tick+data → 41B cap<br/><i>…@00010a2c.c:53-66</i>"]
    STP["command_stop_prtouch_pres<br/>acq_tick=0; swp = sta_swap<br/><i>…@0001098c.c</i>"]
  end

  subgraph MAIN["MAIN MCU (gd32f303xe)"]
    STEP["prtouch_step_task: swp_pin==0 →<br/>latch final Z, acq_tick=0<br/><i>deliverables/prtouch_v3.md:270-272</i>"]
  end

  CS1237["CS1237 24-bit ADC<br/>cfg 0x3C = 1280Hz/gain128<br/><i>cs1237_protocol.md:40-51</i>"]

  PIN --> CFG
  DICT --> CFG --> STA --> PROTO --> CS1237
  CS1237 --> SAMP --> FILT --> TRIG
  TRIG -- "swap GPIO low" --> STEP
  STA --> RD
  FILT --> RD
  RD -- "resault_prtouch_pres (zip ticks/datas + tri_chxs)" --> CORR
  STEP -- "resault_prtouch_step (tick→Z)" --> CORR
  STP -. "end of probe" .-> CS1237

  VAL["VALIDATION (independent re-impl)<br/>sensor_cs1237.c reproduces 0x65/0x56,<br/>27 clk, sign-extend, cfg-byte → §7 table"]
  PROTO -. "validated by" .-> VAL
  SAMP -. "validated by" .-> VAL
```

---

## 9. Recreate-anywhere recipe

The chip and the command names change; the *sequence* of moves is the capstone, and it
is the same on any device-plus-datasheet target.

1. **Classify the container and find your names** (Ch. 1). `file` the binary; read
   `e_type`, the sections, the symbol table. If symbols survive (an unstripped `.o`, a
   `.dynsym`), your handlers are named for free; if not, recover them first (RE 301 ch.3).
2. **Harvest the self-description if one exists** (Ch. 4). USB/HID descriptors, a Klipper
   data dict, a Protobuf reflection schema, an SNMP MIB. It hands you the command
   vocabulary with types. *But never confuse presence with ownership* — bind each command
   to the actual hardware via a second source (the host config's pin→chip map here).
3. **Bridge each command to its handler** (Ch. 5). The command name is an embedded literal;
   follow it (or the registration table) to the function; read the arg-parse prologue to
   recover the signature *independently of the dict* — that is your second witness, and it
   will surface invariants the dict omits (the `lmt_dead >= 0x40` clamp, the `is_src`
   buffer selector, the `clk==sdo` ADC fork).
4. **Decode the chip protocol against its datasheet.** Find the bit-bang routines (named, or
   recognizable by tight clock-toggle loops). Read the *opcodes* (look for a constant
   clocked out MSB-first), the *clock counts* (the loop bound — `0x1b` = 27 here), the
   *register layout* (cross three observed values against the datasheet's field table), and
   the *sign-extension/scaling*. The datasheet turns bytes into meaning.
5. **Reverse the wire format.** Are the response payloads raw arrays or compressed? Find the
   pack routine; read whether the bound is by *count* or by *size* (41 bytes here); confirm
   the host has the inverse.
6. **Reconstruct any cross-component state machine.** Stitch the pieces no single function
   shows — here a GPIO handshake spanning two MCUs — from the config (who owns the pin and
   in which direction), the producer (who asserts), and the consumer (who watches).
7. **Grade every claim, then validate.** Mark single-source claims `HYPOTHESIS`. Then build
   or find an *independent re-implementation* and tabulate spec-claim vs re-impl, line-cited
   both ways; explain every divergence. Two independent constructions that agree to the byte
   are the proof of understanding.

What changes off-target: a chip with a real SPI/I²C peripheral (not bit-bang) puts the
opcodes in peripheral-register writes, not GPIO toggle loops — find the `SPI_DR` stores
instead. A non-Klipper runtime has a different self-description (or none — then you lean
harder on Ch. 5). A single-MCU device collapses §6 to one function. The seven steps stand.

---

## 10. Pitfalls

- **Trusting the dictionary's parameter *meanings*.** The dict names `idx`, `is_src`,
  `sta_swap` — it does not tell you `idx` is a *channel* that doubles as `sen_cont = idx+1`,
  that `is_src` selects between buffers at `0x12598` vs `0x12198`, or that `sta_swap` is a
  *pin level*. Symptom: a re-impl that passes plausible-looking values and gets wrong
  behaviour. Fix: read the handler (§3); the dict is a thing you confirm, not trust (Ch. 4–5).
- **Missing the binary-only invariant.** `lmt_dead` is clamped to `>= 0x40` in the handler;
  nothing on the wire says so. Symptom: a host that sets `lmt_dead = 10` and is baffled when
  the firmware arms after 64 samples. Fix: always read the prologue past the assignments.
- **Mis-counting the clocks.** `iVar4 = 0x1b` is **27**, not 24 — the 3 trailing
  "keep-config" clocks are part of the read, and the `>>3` is how the value is recovered.
  Symptom: an off-by-a-factor-of-8 sample value, or a chip that silently resets its rate.
  Fix: read the *loop bound* and the post-loop shift together.
- **Getting the register field positions backwards.** A single config value can fit several
  field layouts. Symptom: `0x78` instead of `0x3C` for 1280/128, a mis-configured chip.
  Fix: triangulate — three observed values pin the positions (§4.4); one value does not.
- **Reading "presence in the dict" as "this chip owns it."** Both MCUs' dicts advertise the
  whole `*_prtouch_pres` family; only the nozzle MCU has the CS1237. Symptom: wiring the
  re-impl to the main board. Fix: ownership comes from the host pin→MCU binding (Ch. 4 §half-two).
- **Calling a re-expression a divergence (or vice-versa).** The mainline driver's
  24-read-then-3-blank is *behaviourally identical* to the binary's 27-read-then-`>>3`;
  the cfg state machine is a *structural* divergence with identical intent. Symptom: a
  validation table that flags noise and misses substance. Fix: validate on *bus/observable
  behaviour*, and say explicitly which it is.

---

## 11. Exercise — write the spec, then grade it

You have `binaries/prtouch_v3.o`, its decompiles in
`evidence/2026-05-27_ghidra_prtouch_v3/`, the dictionary
`evidence/2026-05-28_noz_mcu_F008.dict.json`, and the re-implementation in
`mainline_klipper/`. Produce a **4–6 page protocol + hardware specification** for the
`prtouch_v3` **pres** subsystem:

1. **Command table.** Every command from the dict, with every parameter — and for each
   parameter, cite *both* the dict line and the handler line that consumes it (e.g.
   `lmt_dead` → dict `start_prtouch_pres` + `command_start_prtouch_pres@0001087c.c:24-27`).
   Flag any invariant the handler enforces that the dict omits.
2. **CS1237 register protocol.** Opcodes (cite the `0x65`/`0x56` decomp lines), clock
   counts (cite `iVar4 = 0x1b`), and the cfg-byte layout (cite the datasheet decode *and*
   the three observed values).
3. **Sample path.** 27 clocks, `>>3`, sign-extend, DRDY timeout — cite the
   `pres_get_datas` lines for each.
4. **Response wire format.** The delta-compressed `ticks`/`datas`, the 41-byte size cap —
   cite the `command_read_prtouch_pres` encode loop.
5. **Cross-MCU trigger.** The swap-pin handshake — cite the config dual-setup, the pres-task
   assert, and the step-task watch.
6. **Validation table.** Pick **at least five** spec claims and cite the
   `mainline_klipper` file/line that independently reproduces each. Document every
   divergence with *why* it is a re-expression or a real difference.
7. **Unknowns.** A non-empty section. Start from §12 below; add anything your transcription
   could not close.

**Checkable result:** hand your spec to a peer who has *not* read the binary, and have them
re-derive one CS1237 transaction (e.g. "write `cfg_regs = 0x2C`") as a sequence of SCK/SDO
edges. If their edge sequence matches the datasheet — opcode `0x65`, 7 bits MSB-first, gap
clock, `0x2C` 8 bits MSB-first — your spec is implementable. That is the bar a spec must
clear.

---

## 12. Unknowns

Per the project rule ([`CLAUDE.md`](../../CLAUDE.md)), the spec is honest about its edges.

- **`expar0`/`expar1` semantics on `ack_prtouch`.** The handlers emit fixed constants
  (`config` → `0,0,0`; `start` → `0,0x40,0`; `stop` → `0,0,0x47`); `0x40` is the FIFO depth
  and `0x47` reads as a stop sentinel, but the *general* meaning of these two ack fields
  across the whole command family is not transcribed. **HYPOTHESIS:** they are
  error-code/extra-parameter channels reused per-command. Confirm: enumerate every
  `command_sendf("ack_prtouch …")` call site and tabulate the constants.
- **`prtouch_write_zip` exact tile encoding.** §5 establishes delta + 2-bit tile codes
  packed 4/byte and a 41-byte cap (the *behaviour* that matters for the wire format), but
  the precise field-width-vs-tile-code table is summarized from the deliverable, not
  byte-transcribed here. Confirm: read `prtouch_write_zip@0001006c` against the host
  `unzip_data` and check the round-trip on a captured `resault_prtouch_pres`.
- **The exact `acq_tick` units and default.** Loaded verbatim from `args[2]` into
  `pr_pres.acq_tick`; it is an MCU-tick interval, but the host-side default and the
  effective sample rate when combined with the busy-spin SCK period are not nailed here.
  Confirm: read the host `prtouch_v3.py` start call (RE 301/401 territory) or a runtime
  trace.
- **`tri_chxs` width vs. channel count.** Treated as a per-channel bitmask (`|= 1<<ch`);
  the maximum channel count `sen_cont` and therefore the used width of `tri_chxs` for the
  K2 Plus's single load cell is **HYPOTHESIS: 1 channel** (`idx` observed only as 0 in the
  active config). Confirm: the host `pres_cs*_pin` count in `printer.cfg`.
- **The internal-ADC (`use_adcx`) path is unexercised on the K2 Plus.** §3.1/§4.3 fully
  spec it from the code, but the active hardware uses the CS1237 bit-bang branch; the ADC
  branch's real-world parameters (which board, which `pres_use_hx711`/ADC config) are not
  observed. It is specified-from-binary, not validated-on-hardware.

> **Checkpoint.** You can now take a binary plus a datasheet and produce a complete,
> evidence-graded protocol-and-hardware spec — command table, chip protocol, wire format,
> cross-component state machine — and *prove* you understood it by validating against an
> independent re-implementation, claim by claim, divergence by divergence. That is the
> whole of RE 201 spent on one subsystem. The next volume (RE 301) takes the *other* binary
> in this system — the stripped Cython host `.so` — and recovers the names the toolchain
> tried to throw away, so the host half of this protocol becomes as legible as the MCU half
> you just specified.
