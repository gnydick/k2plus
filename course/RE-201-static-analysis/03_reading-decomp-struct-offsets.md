# RE 201 · Chapter 3 — Reading Decompiler Output: Pointers-as-Ints and Struct-Offset Reconstruction

> **Objective.** After this chapter you can read *fluent-but-typeless* decompiler
> output — the kind you get even from a **non-stripped, symbol-rich** object — and
> turn it back into a labeled data structure. You will recover a struct's layout from
> raw `*(int *)(base + offset)` reads and `field[ch]` array accesses, follow
> `goto`-laden control flow by finding its loop backbones and convergence labels, and
> tell a *real* array index apart from a *decompiler artifact*. The deliverable is the
> same move every RE eventually lives in: typeless C in, a named struct out.

---

## 1. Concept

Chapter 1 taught you that `prtouch_v3.o` is **not stripped** and ships **DWARF** — so
Ghidra knew the function names (`pres_tri_check`, `command_start_prtouch_pres`) and even
some argument types (`syst_dly *dly`). That is the *easy* end of the spectrum, and it is
where this chapter lives. But "easy" does not mean "typed." A decompiler recovers
**offsets** far more reliably than it recovers **types**, because offsets are *in the
instruction stream* (every load is `LDR Rd, [Rn, #imm]`) while types were only ever in
the source. So even on a non-stripped object you routinely get this:

```c
*(int *)(iVar4 + -0x18) = 0;
```

The compiler knew that `iVar4 + -0x18` was `record.tick_field`. The decompiler sees an
address and a width and prints exactly that: *"store a 4-byte int at base − 0x18."* The
type — and therefore the *name* — is gone.

The transferable skill is **struct-offset reconstruction**: reading a family of
`*(T *)(base + k)` accesses as the fields of one record, and recovering its layout.

- **Each distinct offset `k` from a common base is one field.** Collect every offset
  observed against a base pointer; the set of offsets *is* the field list. The largest
  offset plus its width is a lower bound on `sizeof(record)`.
- **Arrays appear as a base plus a per-element *stride*.** A loop that does
  `base += 0xa0` each iteration is walking an array of 0xa0-byte records. A subscript
  `field[ch]` is the same thing the decompiler *did* manage to type as an array.
- **Ring buffers appear as a shift loop.** A FIFO with no head/tail pointer is
  implemented by *physically* shifting every element down one slot and writing the
  newest at the fixed last index — you'll see `a[i] = a[i+1]` to the top index, then a
  single write to that top index. Recognizing the shape tells you "this is a 64-deep
  FIFO" without reading the datasheet.
- **`goto`-laden control flow is read by its skeleton, not line-by-line.** The
  decompiler emits structured `goto`s where the compiler merged branches. Find the three
  kinds of target: **loop backbones** (`do { … } while`), **dispatch** (`if`-chains on a
  count or tag), and **convergence labels** (`LAB_…` / `code_r0x…` that several paths
  jump to). Classify each label and the spaghetti resolves.

Our two worked examples are both real, named, DWARF-typed functions from
`prtouch_v3.o`: `command_start_prtouch_pres@0001087c` (which *initializes* the struct,
exposing its layout through zero-loops) and `pres_tri_check@00010be0` (which *uses* the
struct's ring buffer, exposing its access pattern). The answer key — the reconstructed
`pr_pres` global — is the one paragraph in the deliverable at
`deliverables/prtouch_v3.md:305-307`. We will rebuild it from the offsets, then check.

> **Why this is the *interesting* half of an easy binary.** Chapter 1 ended on
> `prtouch_ck_delay`, where DWARF handed us `dly->last_tick` for free. That is the
> exception. Most of the *body* of even a fully-symboled object decompiles to the
> typeless form below, because DWARF describes *declared* types but the optimizer's
> intermediate addressing (`iVar4 + 0xa0`, `pauVar9 + 8`) has no declared type at all.
> The skill here is what carries you when DWARF runs out — which is most of the time.

---

## 2. What you are actually staring at

Here is the **initialization** half of the subsystem, `command_start_prtouch_pres`,
exactly as Ghidra renders it from the *non-stripped* `.o` — 65 lines, untouched. Read it
once top to bottom before we dissect it; notice that the *named* parts (the
`pr_pres.<field> = …` assignments at the top) and the *typeless* parts (the two `do`
loops in the middle, full of `iVar4 + -0x18`) sit side by side in the same function:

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

This is the daily reality of "non-stripped but typeless." The top third is legible —
`pr_pres.cfg_regs`, `pr_pres.min_hold` — because those globals had symbols and DWARF
types, so Ghidra resolved the struct member by name. The **middle third is opaque**: two
`do` loops manipulating bare integers `iVar4 + -0x18`, `iVar4 + -0x20`. But it is not
*featureless*. Train your eye on the landmarks:

1. **`pr_pres.<field> = args[n]` — the named header.** Lines 15–26 are a *typed,
   named* assignment block. Ghidra resolved `pr_pres` (a `.bss` `OBJECT` symbol with
   DWARF type) and the `args` parameter (the command's argument array). Each line is one
   config field, and the deliverable's arg-index table
   (`deliverables/prtouch_v3.md:571-582`) was built straight from this block: `args[1]`
   → `cfg_regs`, `args[6]` → `min_hold`, and so on. **When part of a function is already
   named, mine it for the field *names* you'll attach to the typeless part.**

2. **`if (pr_pres.lmt_dead < 0x40) pr_pres.lmt_dead = 0x40;`** — a clamp. `0x40 = 64`.
   This is the first hint of the magic number `64` that will dominate the *other*
   function: the FIFO is 64 deep, and `lmt_dead` (the arming dead-zone) is floored to the
   buffer depth so the ring is full before the trigger arms. One constant, two functions —
   a thread worth pulling.

3. **`iVar4 = 0x12b0c; do { … iVar4 += 0xa0; } while (iVar4 != 0x12d8c);`** — the
   landmark of this chapter. A `do`/`while` over a *raw address range* with a fixed
   **stride `0xa0`**. This is a loop zeroing an **array of 0xa0-byte records**. The body
   writes four fields per record (`-0x18`, `-0x20`, `-0x1c`, `-0x14`) and `memset`s a
   0x50-byte tail to zero. The *stride* (0xa0 = 160) is `sizeof(record)`; the *count* is
   `(0x12d8c − 0x12b0c) / 0xa0` (§4 computes it). **A stride loop over addresses is an
   array initializer with the element size handed to you.**

4. **Two identical stride loops back to back** (lines 31–39 and 41–49), the second
   starting exactly where the first stopped (`0x12d8c`) and ending at `0x1300c`. Two
   runs of the same per-record init over *adjacent* address ranges. Either two arrays of
   the same record type laid out contiguously, or one array split for an unrolled /
   bank-aligned reason. Either way, same `0xa0` stride → same record type.

5. **`*(int *)(iVar4 + -0x14) = iVar4;`** — a record that **stores its own address**.
   Not zero like its neighbors — it writes the *current base pointer* into one of its own
   fields. That is a **self-pointer**, the classic shape of an intrusive linked-list node
   or a "cursor" field initialized to point at itself. A field that gets the loop's
   running address (not 0) is structurally different from the zeroed ones; flag it.

6. **`memset(&pr_pres.buf_pres,0,0xda0);`** — a *named* bulk zero, right after the
   typeless loops. `0xda0 = 3488` bytes. This names the big sub-structure (`buf_pres`,
   the ring-buffer block) **and** gives its exact byte extent. Combined with the per-record
   stride, this pins down how many channels × how deep the ring is (§4).

7. **`ppVar6->dly_tick[0]` / `ppVar6 = (pres_buf *)(ppVar6->dly_tick + 1)`** — here
   Ghidra *did* recover a type: `pres_buf *`, with a member `dly_tick`. So the
   sub-structure has a partial DWARF type even though the init loops above it are
   typeless. **Typed and typeless coexist; harvest the typed members as field names for
   the same memory the typeless loops touched.**

8. **`command_sendf(uVar1, pr_pres.oid, 0, 0x40, 0);`** — the epilogue ACK. The `0x40`
   is `expar0` in the `ack_prtouch` format string, and the deliverable confirms it is
   "the FIFO depth" (`deliverables/prtouch_v3.md:585-586`). **The firmware *tells the
   host* its buffer depth is 64** — a third independent witness to the `0x40` we've now
   seen as the `lmt_dead` clamp and (next section) the ring's top index `0x3f`.

So the goal is not to decode one `iVar4 + -0x18`; it is to turn this whole function from
"opaque init loop" into "zeroes an N-element array of 0xa0-byte per-channel records, then
clears the 0xda0-byte `buf_pres` ring, then seeds each channel's first `dly_tick`." Once
you can do that, the *using* function (§3) reads back as a clean FIFO.

---

## 3. The using side — a ring buffer in typeless C

`command_start` showed the struct being *born*. `pres_tri_check` shows it being *used* —
and it is where the ring buffer's shape is unmistakable. Here is the function head and
the FIFO shift, verbatim. (The full routine is 141 lines; we show the variable
declarations and the first shift loop with a few lines of lead-out, then jump to the
write-the-newest block. The elided middle — the three filter stages and the trigger gate —
is the subject of `deliverables/prtouch_v3.md:187-212`, not this chapter.)

```c
/* pres_tri_check @ 00010be0 */

/* WARNING: Unknown calling convention */

uint8_t pres_tri_check(int32_t ch,uint32_t tick,int32_t data)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  float fVar3;
  uint8_t uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  uint32_t (*pauVar9) [64];
  int32_t (*paiVar10) [21];
  int iVar11;
  int32_t *piVar12;
  int32_t iVar13;
  int32_t (*paiVar14) [64];
  int32_t (*paiVar15) [64];
  int *piVar16;
  int iVar17;
  undefined8 uVar18;
  int32_t chk_data [5];

  pr_pres.tri_chxs = 0;
  pauVar9 = pr_pres.buf_pres.buf_tick + ch;
  do {
    puVar1 = *pauVar9;
    (*pauVar9)[0] = (*pauVar9)[1];
    iVar13 = (*(int32_t (*) [64])(pauVar9 + 8))[1];
    (*(int32_t (*) [64])(pauVar9 + 4))[0] = (*(int32_t (*) [64])(pauVar9 + 4))[1];
    (*(int32_t (*) [64])(pauVar9 + 8))[0] = iVar13;
    uVar2 = pr_pres.ned_hftr;
    pauVar9 = (uint32_t (*) [64])(puVar1 + 1);
  } while ((uint32_t (*) [64])(puVar1 + 1) !=
           (uint32_t (*) [64])(pr_pres.buf_pres.buf_tick[ch] + 0x3f));
  pr_pres.buf_pres.buf_indx[ch] = pr_pres.buf_pres.buf_indx[ch] + 1;
  pr_pres.buf_pres.buf_tick[ch][0x3f] = tick;
  pr_pres.buf_pres.buf_data[ch][0x3f] = data;
  pr_pres.buf_pres.ftr_data[ch][0x3f] = data;
  paiVar15 = pr_pres.buf_pres.ftr_data + ch;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:1-44`)*

Here, unlike the init loops, Ghidra recovered a *lot* of type structure — and that is
itself a lesson: the DWARF for `buf_pres` gave Ghidra named members (`buf_tick`,
`buf_data`, `ftr_data`, `buf_indx`) and even array-of-64 pointer types
(`uint32_t (*) [64]`). But it *also* shows the decompiler's limits, in the form of those
gnarly casts `(*(int32_t (*) [64])(pauVar9 + 8))[1]`. Walk the landmarks:

1. **`pauVar9 = pr_pres.buf_pres.buf_tick + ch;`** — the cursor. `buf_tick` is an array
   of `[64]` rows; `+ ch` selects channel `ch`'s row. The type `uint32_t (*)[64]` is
   Ghidra telling you "pointer to a 64-element row." **`field + ch` / `field[ch]` is
   per-channel array indexing** — the `ch` argument selects one channel's slice of every
   parallel buffer. This is landmark "`field[ch]`" from the objective: a *real* index,
   not an artifact, because `ch` is a function parameter that selects a row.

2. **The `do { (*pauVar9)[0] = (*pauVar9)[1]; … pauVar9 = puVar1 + 1; } while (… !=
   buf_tick[ch] + 0x3f);`** — the **64-deep ring shift**. Read it slowly:
   - `(*pauVar9)[0] = (*pauVar9)[1];` copies slot `i+1` down into slot `i`.
   - the two messy casts at `pauVar9 + 4` and `pauVar9 + 8` do the *same shift* for the
     two **parallel** buffers `buf_data` and `ftr_data` — the `+4` / `+8` (in units of the
     `[64]` row pointer, i.e. 4·64 and 8·64 *bytes*) hop from the `buf_tick` row to the
     `buf_data` row to the `ftr_data` row at the same `[ch]`. Three FIFOs shifted in
     lockstep in one loop.
   - the loop pointer advances `pauVar9 = puVar1 + 1` (one slot) and stops when it reaches
     `buf_tick[ch] + 0x3f` — **index 0x3f = 63, the last slot.** So the loop shifts slots
     0..62 each from its successor, leaving slot 63 to be overwritten.

   This is a textbook FIFO with **no head/tail pointer**: instead of moving an index, the
   code *moves the data*, dropping the oldest (slot 0 is overwritten by slot 1) and freeing
   the top slot for the new sample. The shape — `a[i] = a[i+1]` up to a fixed top index —
   is the landmark; once you see it you don't need to read the math to know "ring buffer,
   depth = top index + 1 = 64."

3. **`pr_pres.buf_pres.buf_indx[ch] = pr_pres.buf_pres.buf_indx[ch] + 1;`** — the FIFO
   **write counter**. After the shift, before the write, it bumps a per-channel counter.
   This is *not* a ring index (the ring has no index — it shifts); it is a monotone
   "how many samples have I ingested on this channel" count. The deliverable uses exactly
   this counter as the arming gate: `buf_indx >= lmt_dead`
   (`deliverables/prtouch_v3.md:201`), and that `lmt_dead` was floored to `0x40` back in
   `command_start`. **The counter ties the two functions together: fill the 64-deep ring,
   *then* arm.**

4. **`buf_tick[ch][0x3f] = tick; buf_data[ch][0x3f] = data; ftr_data[ch][0x3f] = data;`**
   — the **write-the-newest** triple. Index `0x3f` (63) is the fixed "head" the shift
   loop left open. Three parallel buffers each get the new sample at the top slot
   (`ftr_data` starts as a copy of `data` and is then filtered in place by the elided
   middle). This is the other half of the FIFO landmark: shift down, write at top.

So the two functions describe one structure from two sides. `command_start` *zeroes* it
(stride 0xa0 over per-channel records; bulk-clear the 0xda0 `buf_pres`); `pres_tri_check`
*drives* it (shift the 64-deep `{buf_tick, buf_data, ftr_data}` FIFO at `[ch]`, write at
`0x3f`, bump `buf_indx[ch]`). The deliverable's one-line summary —

> Per-channel 64-deep FIFO of `{buf_tick, buf_data, ftr_data}`; new sample at index 0x3f
> after shift. (`deliverables/prtouch_v3.md:189`)

— is *exactly* what we just reconstructed from the typeless C, and it is the answer key
for landmark "the 64-deep ring shift loop."

### A worked field-name recovery from the *named* side

`command_config_prtouch_pres` is the third witness, and it is the one that puts *names*
on the fields the init loops zeroed. It is short — read it whole:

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

Every line here is a **field name** for `pr_pres`, recovered because DWARF typed the
global. Landmark reading:

1. **`pr_pres.oid = *args;` then `pr_pres.sen_cont = args[1] + 1;`** — the object id and
   the *sensor/channel count* (note `+1`: the host sends count−1). `sen_cont` is the loop
   bound we already saw in `command_start` (`while (uVar5 < pr_pres.sen_cont)`) — so it's
   the **number of channels**, i.e. how many of those `[ch]` slices are live.

2. **`pr_pres.clk_pin[uVar5].pin` / `pr_pres.sdi_pin[uVar3].pin` /
   `pr_pres.sdx_pin_val[args[1]]` / `pr_pres.adc_pin[uVar5].chan`** — *named, indexed*
   per-channel arrays: the CS1237 clock pin, data-in pin, data-line value, and the
   alternate-ADC channel, each subscripted by the channel index (`args[1]`/`uVar5`). These
   are the field *names* for the per-channel records the typeless `0xa0`-stride loop in
   `command_start` was zeroing. **The init loop gave us the record *size* (0xa0); this
   function gives us the record's *field names*.** Two functions, one struct.

3. **`pr_pres.use_adcx = (uint32_t)(uVar2 == args[4]);`** — a boolean field set by
   comparing two args (clk vs sdo pin). This is the `use_adcx` flag that `pres_tri_check`
   and `pres_get_datas` branch on (bit-bang CS1237 vs internal ADC,
   `deliverables/prtouch_v3.md:168-174`). A field *born* in one function, *consumed* in
   another — exactly the cross-function tie you want to document.

Stack the three functions and `pr_pres` reads back as a labeled structure: a config
header (`oid`, `sen_cont`, `cfg_regs`, `use_adcx`, the filter enables, the `*_hold`
thresholds, `lmt_dead`), per-channel pin records of stride `0xa0`
(`clk_pin[]`/`sdi_pin[]`/`sdx_pin_val[]`/`adc_pin[]`), and the 0xda0-byte `buf_pres`
block holding the 64-deep `{buf_tick, buf_data, ftr_data}` FIFO plus its `buf_indx[]`
counters. Which is precisely the deliverable's reconstruction
(`deliverables/prtouch_v3.md:305-307`) — the checkpoint for your work.

---

## 4. Worked example — compute the layout from the numbers

The reconstruction above is qualitative; now make it *quantitative* from the bytes, the
way §4 of the exemplar walks one string-tab entry by hand. Everything below is arithmetic
on numbers that appear verbatim in the two decompiles.

**The per-channel record stride and count** (from `command_start`, lines 30–49):

- The first zero-loop starts at `iVar4 = 0x12b0c` and runs `while (iVar4 != 0x12d8c)`,
  incrementing `iVar4 = iVar4 + 0xa0` each pass.
- **Stride** = `0xa0` = **160 bytes** per record. (This is `sizeof` of one per-channel
  pin/config record — the thing `command_config` fills with `clk_pin`/`sdi_pin`/… .)
- **Count, loop 1** = `(0x12d8c − 0x12b0c) / 0xa0` = `0x280 / 0xa0` = `640 / 160` =
  **4 records**.
- The second loop starts at `0x12d8c` (exactly where loop 1 stopped) and runs to
  `0x1300c`: `(0x1300c − 0x12d8c) / 0xa0` = `0x280 / 0xa0` = **4 records**.
- So **8 per-channel records of 160 bytes** are zeroed in two banks of 4, occupying
  `0x12b0c .. 0x1300c` (the address `0x12d8c` named in the exercise is the *boundary*
  between the two banks — and the start address of the second loop).

The body's four per-record stores live at offsets `−0x20, −0x1c, −0x18, −0x14` from the
*post-increment* base `iVar4`, i.e. near the top of each 160-byte record, and the
`memset(iVar4 − 0x10, 0, 0x50)` clears an 0x50 = 80-byte tail. So each record is
`{ … fields …, 80-byte tail }` inside its 160-byte stride — consistent with the named
`clk_pin`/`sdi_pin`/`sdx_pin_val`/`adc_pin` plus padding/sub-arrays.

**The ring-buffer extent** (from `command_start` line 50 and `pres_tri_check`):

- `memset(&pr_pres.buf_pres, 0, 0xda0);` → the `buf_pres` block is `0xda0` = **3488
  bytes**.
- `pres_tri_check` shifts three parallel `[64]` `int32` buffers (`buf_tick`, `buf_data`,
  `ftr_data`) per channel. One `[64]` `int32` row = `64 × 4` = **256 bytes**.
- Three such rows per channel = `3 × 256` = 768 bytes of sample storage per channel,
  plus the `buf_indx[ch]` counters and the other named rows the elided middle touches
  (`buf_hftr[ch]` is `[21]`, `sum_hftr[ch]`, `dly_tick[ch]`). The exact channel count the
  0xda0 implies is left as the exercise's cross-check against `sen_cont`.

**The top index `0x3f`, three ways** — the chapter's recurring constant:

| where | value | meaning |
|---|---|---|
| `pres_tri_check` shift stop | `buf_tick[ch] + 0x3f` | last ring slot = index 63 |
| `pres_tri_check` newest write | `buf_tick[ch][0x3f] = tick` | write head at slot 63 → depth 64 |
| `command_start` clamp | `lmt_dead < 0x40 → 0x40` | arm only after 64 samples |
| `command_start` ACK | `command_sendf(…, 0x40, 0)` | firmware reports depth `expar0 = 64` |

`0x3f = 63` and `0x40 = 64` are the same fact — the FIFO is 64 deep, the top index is 63,
the arming threshold is the full depth, and the firmware advertises 64 to the host. Four
independent appearances of one structural constant is exactly the multi-source
confirmation the project's evidence rule wants
(`CLAUDE.md`, "Triangulate every non-trivial claim").

---

## 5. Diagram — the reconstructed `pr_pres` struct

The figure below is the *output* of this chapter: the typeless C of §2–§4 turned into a
labeled memory layout. The config header and per-channel record fields are named from
`command_config_prtouch_pres@000107dc.c` and the assignment block of
`command_start_prtouch_pres@0001087c.c`; the 64-deep FIFO is drawn as the shift register
that `pres_tri_check@00010be0.c` operates. Cross-checked against the deliverable's
reconstruction (`deliverables/prtouch_v3.md:305-307`).

```{mermaid}
flowchart TB
  subgraph PR["pr_pres  (.bss OBJECT, size 0x1324 = 4900 B — symtab Ndx 224)"]
    direction TB
    subgraph HDR["config header — named in command_config / command_start"]
      direction TB
      H1["oid · sen_cont (= #channels, host sends count-1)<br/>cfg_regs (args[1]) · acq_tick (args[2])<br/>use_adcx (clk_pin == sdo_pin ?)"]
      H2["filter enables: ned_tftr (args[3]) · ned_hftr (args[4]) · ned_lftr (args[5]/1000.0)<br/>thresholds: min_hold (args[6]) · max_hold (args[7]) · add_hold (args[8])<br/>lmt_dead (args[9], clamped &ge; 0x40) · swp_in_pin / swp_out_pin"]
    end
    subgraph REC["per-channel pin records — stride 0xa0 (160 B), 8 records, zeroed in 2 banks"]
      direction LR
      R0["[0] clk_pin · sdi_pin<br/>sdx_pin_val · adc_pin<br/>self-ptr @ -0x14<br/>+ 0x50 tail"]
      R1["[1] …"]
      RD["… (4 + 4)"]
      R7["[7] …"]
      R0 --- R1 --- RD --- R7
    end
    subgraph BUF["buf_pres  — bulk-zeroed, 0xda0 = 3488 B"]
      direction TB
      IDX["buf_indx[ch]  — FIFO write counter (arm when &ge; lmt_dead)"]
      subgraph RING["per-channel 64-deep parallel FIFOs (each row [64] int32 = 256 B)"]
        direction LR
        T["buf_tick[ch][0..0x3f]"]
        D["buf_data[ch][0..0x3f]"]
        F["ftr_data[ch][0..0x3f]"]
      end
    end
  end

  NEW["new sample (tick, data)"] -->|"write at [0x3f]"| RING
  RING -->|"shift: a[i] = a[i+1], i = 0..62<br/>(oldest at [0] dropped)"| RING
  RING -->|"after fill (buf_indx &ge; lmt_dead)"| TRIG["pres_tri_check → trigger gate"]
```

The arrows encode the reconstruction: a new sample is written at the fixed head index
`0x3f`; each call shifts every slot down one (dropping the oldest at index 0); the
per-channel `buf_indx` counter arms the trigger once the ring is full
(`buf_indx >= lmt_dead`, with `lmt_dead` floored to the depth `0x40`). None of those
labels were in the decompiler output — they were *reconstructed* from offsets, strides,
and the one constant `0x3f`/`0x40` seen four ways.

---

## 6. Recreate-anywhere recipe

The struct changes per target; the *reconstruction move* does not.

1. **Find both an initializer and a user of the structure.** The init function exposes
   *sizes* (zero-loops, `memset` extents, strides); the user exposes *access patterns*
   (which offset is read in a hot loop, which is a counter). You need both — sizes alone
   give layout without meaning; accesses alone give meaning without bounds.
2. **Collect every `*(T *)(base + k)` and `base->field` against one base.** Each distinct
   `k` (or named member) is a field. Record its width `T` (`undefined4`/`int` = 4 bytes,
   `char`/`uint8_t` = 1, `undefined8`/`double` = 8). The max `k + width` is a lower bound
   on `sizeof`.
3. **Spot strides → arrays.** A loop that advances `base += S` each iteration is walking
   an `S`-byte-record array; `S` is the element size. Count = `(end − start) / S`. A
   subscript the decompiler *did* type (`field[ch]`) is the same array, already named.
4. **Spot shift loops → ring buffers.** `a[i] = a[i+1]` running up to a fixed top index
   `N−1`, followed by a single write at index `N−1`, is an `N`-deep FIFO with no
   head/tail pointer. The stop bound and the write index both equal `N−1` — read `N` off
   either.
5. **Distinguish a real index from an artifact.** A *real* index is driven by a
   parameter or a counter that selects independent slices (`field[ch]`, `ch` an arg). An
   *artifact* is the decompiler's casting of pointer arithmetic into `[0]`/`[1]` (e.g.
   `(*pauVar9)[0] = (*pauVar9)[1]` — that `[0]`/`[1]` is "this slot / next slot," not a
   2-element array). Tell them apart by asking: *does the index vary over a meaningful
   range, or is it a fixed `0`/`1` the compiler used to express +0/+stride?*
6. **Read goto-laden flow by its skeleton.** Tag each label: **loop-back** (a `do/while`
   or a `goto` to a label *above* it), **dispatch-merge** (the join point of an
   `if`-chain on a count/tag), **early-return** (a `goto LAB_…; … return`). Once tagged,
   the control flow is a few blocks, not a wall of jumps.
7. **Name the typeless from the typed.** When DWARF named *part* of the struct (one
   function resolved `pr_pres.clk_pin`), carry those names onto the same offsets in the
   typeless functions. Cross-check the *size* you computed against any `OBJECT` symbol's
   declared size (chapter 1: `pr_pres` is 4900 B in `.symtab`).

What changes off-target: **64-bit** widens pointer fields and doubles strides you'd
expect (`int *` arrays step by 8, not 4); **big-endian** doesn't change offsets but flips
multi-byte field *values*; a **stripped** target (RE 301) loses even the partial DWARF
names — you reconstruct the layout identically from offsets/strides, but the field
*names* must come from string tables or call-site semantics instead of `.symtab`;
**C++** adds a vtable pointer at offset 0 you must account for before the first real
field. The offset-collection / stride / shift-loop heuristics are language- and
arch-independent.

---

## 7. Pitfalls

- **Reading `(*p)[0] = (*p)[1]` as a 2-element array.** It is *not* — it's "this slot =
  next slot," the decompiler's rendering of `*p = *(p+1)` after it typed `p` as a row
  pointer. Symptom: you "discover" a struct field is a 2-element array everywhere. Fix:
  in a shift loop, `[0]`/`[1]` mean offset 0 / offset +stride of the *moving* cursor, not
  a fixed-size array (contrast the genuine array `chk_data[5]` declared at the top of
  `pres_tri_check`).
- **Trusting an absolute address like `0x12b0c` as final.** This is an `ET_REL` `.o`
  (chapter 1): those addresses are Ghidra's `+0x10000`-rebased *pre-link* offsets, not
  flash addresses. Symptom: you try to look up `0x12b0c` in the linked firmware and find
  nothing. Fix: treat them as offsets *within `pr_pres`'s neighborhood*; the
  deliverable's Unknown #7 (`deliverables/prtouch_v3.md:591-593`) flags absolute flash
  mapping as a separate, deferred task. (Same address-space discipline as RE 301 ch.3 §7
  and RE 201 ch.1's pitfalls.)
- **Assuming a field initialized to a *non-zero* value is "just data."** The
  `*(int *)(iVar4 + -0x14) = iVar4` store writes the record's *own address* into a field
  — a self-pointer, not a value. Symptom: you record offset `−0x14` as "an int" and miss
  that it's a cursor/link. Fix: any store of the loop's running base (vs `0`) is a
  pointer field; mark it.
- **Mistaking the FIFO write counter for a ring index.** `buf_indx[ch]++` looks like
  "advance the head." It is not — this ring has *no* index (it shifts the data). `buf_indx`
  is a monotone *sample count*, used only to gate arming (`>= lmt_dead`). Symptom: you
  look for `buf_indx & 0x3f` masking that never appears. Fix: confirm the data *moves*
  (the shift loop) before assuming an index-based ring.
- **Stopping at the named header and skipping the typeless body.** The legible
  `pr_pres.min_hold = args[6]` lines lull you into thinking the function is understood,
  but the two `0xa0`-stride loops — the actual layout evidence — are the typeless part.
  Symptom: a "complete" struct that's missing the per-channel record array. Fix: read the
  `iVar4 + k` loops too; that's where the array geometry lives.
- **Confusing the two adjacent init loops for two different record types.** Loop 1
  (`0x12b0c..0x12d8c`) and loop 2 (`0x12d8c..0x1300c`) have *identical bodies and the same
  0xa0 stride*. Symptom: inventing two struct types. Fix: same body + same stride + adjacent
  ranges = one record type, initialized in two banks (4 + 4).

---

## 8. Exercise

You have `evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c`,
`…/pres_tri_check@00010be0.c`, `…/command_config_prtouch_pres@000107dc.c`, and the answer
key `deliverables/prtouch_v3.md:305-307`.

1. **Compute the per-channel record stride and count.** From
   `command_start_prtouch_pres@0001087c.c` lines 30–49, confirm the stride is `0xa0`
   (the loop's `iVar4 = iVar4 + 0xa0`) and compute how many 160-byte records are zeroed
   *before* the boundary address `0x12d8c` — show your arithmetic
   `(0x12d8c − 0x12b0c) / 0xa0`. Then do the second loop and state the total.
2. **Reconstruct the field list** of `pr_pres` from the three functions: list every
   field you can name (from the `pr_pres.<field>` assignments and the `clk_pin[]` /
   `sdi_pin[]` / etc. indexed writes), and every field you can only *place by offset*
   (the `iVar4 + −0x14` / `−0x18` / `−0x1c` / `−0x20` stores). Cross-check your named list
   against `deliverables/prtouch_v3.md:305-307` — which fields does the deliverable list
   that you also found? Which (if any) did you find that it summarizes away?
3. **Prove the ring is 64 deep, four independent ways.** Cite the exact line for each:
   the shift-loop stop bound (`+ 0x3f`), the newest-write index (`[0x3f]`), the
   `command_start` clamp (`< 0x40 → 0x40`), and the ACK literal (`command_sendf(…, 0x40,
   0)`). State why four agreeing witnesses make "depth = 64" a *fact* and not a
   HYPOTHESIS under the project's evidence rule.
4. **Classify every jump target in `pres_tri_check`.** Open
   `pres_tri_check@00010be0.c` and find each `goto`, `LAB_…`, and `code_r0x…` target.
   For each, classify it as **loop-back** (target of a `do/while` or a backward `goto`),
   **dispatch-merge** (where an `if`-chain on `iVar3`/the count converges), or
   **early-return** (a `goto` to a label immediately followed by `return`). In this file
   the obvious one is `LAB_00010d3c` at line 99 — is it loop-back, dispatch-merge, or
   early-return? Justify from the two `goto LAB_00010d3c` sites (lines 132 and the
   fall-through at 99) and what follows the label.
5. **Generalize.** Take any struct-heavy C you can compile (`gcc -O2 -c foo.c`, then
   decompile in Ghidra or open in an online decompiler) where a function loops `p += S`
   over an array. Confirm the decompiler shows the stride `S` and not the field names,
   then reconstruct the record size from `S` exactly as in step 1. State what would change
   in your reasoning for a 64-bit build (hint: pointer-field widths and therefore `S`).

> **Checkpoint:** you can now read non-stripped, *typeless* decompiler output as a data
> structure — recover a record's size from a stride loop, identify a ring buffer from its
> shift, name typeless offsets from a sibling typed function, and classify goto targets
> into a readable control skeleton. Next chapter (Ch. 4) shows that you don't have to
> *reverse* the command vocabulary at all: the runtime ships a **self-describing data
> dictionary** that hands you the typed `config/start/stop/read_prtouch_pres` signatures
> for free — and it teaches the discipline that keeps that gift honest, namely that a
> command's *presence* in a dictionary is not proof of *ownership* by that MCU.
