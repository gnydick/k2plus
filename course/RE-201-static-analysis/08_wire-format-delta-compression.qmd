# RE 201 · Chapter 8 — Reconstructing a Wire Format: Multi-Stream Responses and Delta Compression

> **Objective.** After this chapter you can reverse a device's *on-wire data encoding* —
> parse a multi-stream response packet and decode a **custom variable-length
> delta-compression scheme** — working from the **writer** code alone, and write a
> matching decoder you can validate against the device's own self-description. You'll do it
> on the K2 Plus load-cell telemetry path (the `resault_prtouch_*` responses), then
> generalize the move to any packed-telemetry protocol.

---

## 1. Concept

Chapter 4 handed you the *grammar* of the prtouch protocol for free: the data dictionary
typed every command and response, and you read `resault_prtouch_apax oid=%c ch=%c len=%c
ticks=%.*s datas=%.*s espds=%.*s` as "three length-prefixed blobs." But a `%.*s` is the
dict admitting defeat: it says *"a blob of bytes, length given separately"* and stops. The
dict tells you the **frame** — which fields, in which order, with which top-level types —
but it is silent on what is *inside* those `ticks`/`datas`/`espds` blobs. That interior
encoding is where the real reverse-engineering lives, and the dict cannot help you with
it.

Devices that stream telemetry almost never send raw arrays. A load cell sampled at >1 kHz
across multiple channels would saturate a 230400-baud serial link in milliseconds if it
shipped 4-byte samples uncompressed. So firmware **packs**. The recurring trick — and the
one this chapter teaches — is **delta compression**: don't send the value, send how much
it changed since the last value, in the *fewest bytes that change needs*. A load cell
sitting still emits a flat signal; consecutive samples differ by ±1 or ±2 counts; a delta
fits in one byte where the absolute value needs four. The decompressor replays the deltas
to rebuild the originals.

The transferable principle that makes this tractable: **to reverse a wire format, find the
writer.** There are two ends to any encoding — the serializer (writer) on the device and
the deserializer (reader) on the host. Either one *defines* the grammar, but they are not
equally legible:

- The **reader** is full of defensive code, error handling, and host-framework glue
  (in our target it lives in a stripped Cython `.so`, behind the name-recovery machinery of
  RE 301). It tells you the format *obscured by everything that consumes it*.
- The **writer** is the format with nothing else attached. It is the code that *decides*
  how many bytes a value takes and *emits* the type tags. Every branch in the writer is a
  rule of the grammar. Read the writer and you have the encoding *unambiguously* — there is
  nothing left to infer, because the writer is the thing that made the bytes.

Here the writer is one 38-line MCU function, `prtouch_write_zip`, fully symbolized and
typed (Chapter 1 showed why this `.o` keeps its names). It is the entire compressor. And we
get a free second source: the dict's `ticks=%.*s datas=%.*s espds=%.*s` fields name the
streams the writer fills, so "what the writer emits" and "what the frame declares" can be
cross-checked — exactly the two-source discipline the course demands.

Our worked example: the prtouch load-cell telemetry path. Two response shapes share one
compressor. `resault_prtouch_pres` carries **two** parallel packed streams (`ticks`,
`datas`); `resault_prtouch_apax` carries **three** (`ticks`, `datas`, and `espds` =
extruder speeds). One function, `prtouch_write_zip`, produces each stream; the caller runs
it once per stream per sample and flushes the whole frame when any buffer crosses a size
threshold.

---

## 2. The writer is the whole grammar — read it once, whole

A compressor small enough to read in one screen is a gift: there is no inference, only
decoding. Here is `prtouch_write_zip` **in its entirety**, exactly as Ghidra renders it
from the symbolized `.o` — 38 lines, untouched, with its DWARF-typed argument
(`syst_zip *zip, int32_t data`) and named struct fields:

```c
/* prtouch_write_zip @ 0001006c */

/* WARNING: Unknown calling convention */

uint32_t prtouch_write_zip(syst_zip *zip,int32_t data)

{
  uint32_t uVar1;
  uint uVar2;
  size_t __n;
  int iVar3;
  int32_t oft;

  uVar2 = zip->idx_tile >> 2;
  if (data != -0x80000000) {
    oft = data - zip->lst_data;
    if (oft + 0x80U < 0x100) {
      iVar3 = 0;
      __n = 1;
    }
    else if (oft + 0x8000U < 0x10000) {
      iVar3 = 1;
      __n = 2;
    }
    else if (oft + 0x800000U < 0x1000000) {
      iVar3 = 2;
      __n = 3;
    }
    else {
      iVar3 = 3;
      __n = 4;
    }
    memcpy(zip->buf_data + zip->idx_data,&oft,__n);
    zip->buf_data[~uVar2] = (byte)(iVar3 << ((zip->idx_tile & 3) << 1)) | zip->buf_data[~uVar2];
    uVar1 = zip->idx_data + __n;
    zip->idx_data = uVar1;
    zip->lst_data = data;
    zip->idx_tile = zip->idx_tile + 1;
    return uVar1 + uVar2 + 2;
  }
  return zip->idx_data + 2 + uVar2;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_write_zip@0001006c.c:1-42`)*

That is the complete specification of the encoding. Everything below is reading it. Note up
front what makes this *the* authoritative source: there are no calls out to other format
logic, no hidden helpers — `memcpy` is the only callee, and it just copies raw bytes. The
function takes one signed sample and a small persistent struct (`syst_zip`), and mutates the
struct. Read the struct's four named fields and the encoding falls out:

- `zip->lst_data` — the **last value written** (the delta baseline).
- `zip->idx_data` — the write cursor into `buf_data` (how many delta bytes emitted so far).
- `zip->idx_tile` — a **count of samples emitted**, used to address the 2-bit type codes.
- `zip->buf_data` — the output buffer the deltas and type codes share.

### Landmark walkthrough — five signposts in 38 lines

**1. The `-0x80000000` sentinel and the early return (lines 15, 41).** The very first
decision is `if (data != -0x80000000)`. The constant `-0x80000000` is `INT32_MIN` — the
"impossible" extreme of a signed 32-bit value, reserved as a **sentinel meaning "no sample
this round."** When a sample is the sentinel, the function takes neither a delta nor a type
code: it returns `zip->idx_data + 2 + uVar2` (the *current* total size) **without advancing
any cursor or touching `lst_data`/`idx_tile`**. So a sentinel sample is simply *skipped* —
not encoded, not counted. This matters enormously for a decoder (§7): the writer guarantees
a sentinel never appears in the stream, so the decoder never has to represent it; but it
also means the *number of encoded values can be fewer than the number of samples the loop
visited*. We'll see in §4 where the sentinel comes from (`pres_get_datas` returns
`0x80000000` for a busy/invalid read).

**2. `oft = data - lst_data` — the delta itself (line 16).** This is the heart of the
compressor and the answer-key line: the value stored is **not** `data`, it is `oft`, the
*offset* (delta) from the previously written value. After encoding, `lst_data = data` (line
37) advances the baseline. The first call of a fresh buffer has `lst_data == 0` (set by
`prtouch_reset_zip`/`prtouch_read_zip`, §3), so the first delta is the absolute first value
— the decoder must start its accumulator at **0** to match.

**3. The four magnitude buckets — width selection (lines 17–32).** This is the
variable-length core. The delta `oft` is bucketed by how many bytes it needs, using a
classic signed-range test:

| test | `iVar3` (type code) | `__n` (bytes) | signed range it admits |
|---|---|---|---|
| `oft + 0x80U < 0x100` | `0` | `1` | −128 … +127 (`int8`) |
| `oft + 0x8000U < 0x10000` | `1` | `2` | −32768 … +32767 (`int16`) |
| `oft + 0x800000U < 0x1000000` | `2` | `3` | −2²³ … +2²³−1 (24-bit) |
| else | `3` | `4` | full `int32` |

The idiom `oft + 0x80U < 0x100` is the standard "does this signed value fit in one byte?"
test: bias by half the range (`+0x80`) and compare *unsigned* against the full range
(`0x100`). A delta in −128…+127 maps, after `+0x80`, to 0…255, which is `< 0x100`; anything
outside fails. The 24-bit bucket (`__n = 3`) is the unusual one — most formats jump 1→2→4 —
and it exists because the CS1237 is a **24-bit ADC** (Chapter 4 / `deliverables/prtouch_v3.md`),
so a full-scale sample swing is exactly a 3-byte value. The writer's bucket boundaries are a
fingerprint of the sensor's word size.

**4. The delta bytes go out little-endian via `memcpy(__n)` (line 33).**
`memcpy(zip->buf_data + zip->idx_data, &oft, __n)` copies the **low `__n` bytes of `oft`**
into the buffer at the current cursor. Because the MCU is little-endian (Chapter 1:
`ELFDATA2LSB`), `&oft` points at the least-significant byte, so this writes the delta
LSB-first, truncated to `__n` bytes. A decoder reads `__n` bytes LSB-first and
**sign-extends** from bit `8·__n − 1` (the writer chose `__n` precisely so the signed value
survives that truncation). Then `idx_data` advances by `__n` (line 35).

**5. The 2-bit "tile" type code, packed 4-per-byte (line 34).** This is the cleverest line
and the one a decoder must mirror exactly:

```c
zip->buf_data[~uVar2] = (byte)(iVar3 << ((zip->idx_tile & 3) << 1)) | zip->buf_data[~uVar2];
```

Decompose it. `iVar3` is the 2-bit width code (0–3) from the bucket table. `zip->idx_tile`
is the running sample index. `(zip->idx_tile & 3)` is that index mod 4 — which of **four
slots** in a header byte this code occupies — and `<< 1` turns a slot number 0/1/2/3 into a
bit-shift 0/2/4/6. So `iVar3 << ((idx_tile & 3) << 1)` places this sample's 2-bit code into
its 2-bit lane, and `| ...buf_data[~uVar2]` ORs it into the existing header byte without
disturbing the other three lanes. **Four 2-bit codes pack into one header byte.**

Where does that header byte live? `uVar2 = zip->idx_tile >> 2` (line 14) is the sample index
divided by 4 — i.e. *which header byte* this group of four belongs to. And the index is
`~uVar2` (bitwise NOT). On a buffer, `buf_data[~n]` is `buf_data[-(n+1)]` — it indexes
**backward from `buf_data`**. So the design is: **delta bytes grow forward** from
`buf_data[0]`, and **header (tile-code) bytes grow backward** from `buf_data[-1]`, into the
0x10-byte prefix that `buf_data = out_data + 0x10` reserves (§3). One contiguous allocation,
two stacks growing toward each other — the headers in front, the payload behind. (The
deliverable's one-line summary is the answer key for this whole walk: "Per-sample delta vs
last value, variable 1–4 byte field + 2-bit 'tile' type codes (4/byte); buffer flushed at
>0x29 bytes" — `deliverables/prtouch_v3.md:236-238`.)

> **The return value is the live frame size.** Every path returns a size:
> `uVar1 + uVar2 + 2` (= `idx_data` after this write `+` header-bytes-so-far `+ 2`). The
> caller uses this return to decide *when the buffer is full enough to flush*. That `+2` and
> the `uVar2` header count are why the threshold is checked against the sum of the writers'
> return values, not against `idx_data` alone — the header stack costs bytes too.

---

## 3. The buffer's layout — reset and read confirm the two-stacks design

The forward/backward claim from Landmark 5 is a hypothesis from one line; two sibling
functions confirm it. `prtouch_reset_zip` initializes a fresh buffer:

```c
/* prtouch_reset_zip @ 00010054 */
void prtouch_reset_zip(syst_zip *zip)
{
  zip->idx_data = 0;
  zip->buf_data = zip->out_data + 0x10;
  zip->lst_data = 0;
  zip->idx_tile = 0;
  memset(zip->out_data,0,0x50);
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_reset_zip@00010054.c:1-14`)*

Read it against the writer:

- **`buf_data = out_data + 0x10`** — `buf_data` is *not* the start of the allocation; it sits
  16 bytes in. Those 16 bytes are the **header region the backward `buf_data[~n]` writes grow
  into** (16 bytes × 4 codes/byte = room for 64 tile codes). The payload grows *forward* from
  `buf_data`. Confirmed: two stacks, header in the reserved prefix, payload after.
- **`lst_data = 0`** — the baseline starts at 0, so the first delta is the first absolute
  value. A decoder *must* initialize its accumulator to 0.
- **`memset(out_data, 0, 0x50)`** — the whole 0x50-byte (80-byte) buffer is zeroed. The
  header bytes *must* start zero because the writer **ORs** codes into them (Landmark 5); an
  un-zeroed header would corrupt every code. `0x50` also tells you the buffer's total size.
- **`idx_tile = 0`, `idx_data = 0`** — both stacks empty.

And `prtouch_read_zip` is the flush — it finalizes the frame and resets:

```c
/* prtouch_read_zip @ 00010108 */
uint8_t * prtouch_read_zip(syst_zip *zip)
{
  uint8_t *puVar1;
  uint32_t uVar2;
  uint uVar3;

  uVar2 = zip->idx_tile;
  uVar3 = ~((uint)(uVar2 == 0) + (uVar2 + 3 >> 2));
  puVar1 = zip->buf_data;
  puVar1[uVar3] = (uint8_t)uVar2;
  memcpy(zip->tmp_data,puVar1 + uVar3,zip->idx_data + 2 + (zip->idx_tile >> 2));
  zip->idx_data = 0;
  zip->buf_data = zip->out_data + 0x10;
  zip->lst_data = 0;
  zip->idx_tile = 0;
  memset(zip->out_data,0,0x50);
  return zip->tmp_data;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_read_zip@00010108.c:1-23`)*

Three things to read off the flush:

1. **`puVar1[uVar3] = (uint8_t)uVar2`** writes the **sample count** (`idx_tile`) as one byte,
   *one slot beyond the last header byte* (`uVar3 = ~((idx_tile==0) + (idx_tile+3 >> 2))` is
   the negative index just past the header stack). So the *first byte the reader sees* in the
   serialized blob is the count of encoded samples. The decoder reads it first.
2. **`memcpy(tmp_data, buf_data + uVar3, idx_data + 2 + (idx_tile >> 2))`** copies one
   contiguous run: from the *start of the header stack* (`buf_data + uVar3`, the lowest
   backward index) through the forward payload. The length `idx_data + 2 + (idx_tile >> 2)`
   is header-bytes + payload-bytes + the count byte — exactly the frame the writer's return
   value tracked. **The serialized stream is: [count byte][header bytes, packed 4 codes
   each][delta payload bytes].**
3. **The tail re-initializes the buffer** identically to `reset_zip` (cursor 0, `buf_data =
   out_data + 0x10`, `lst_data = 0`, `idx_tile = 0`, zero the 0x50 bytes). So *reading* a zip
   buffer also *empties* it — the flush is destructive, which is why the caller calls
   `read_zip` exactly at flush time and ships the result immediately.

Now the encoding is fully pinned from three mutually-consistent functions: **reset** sets the
baseline and reserves the header prefix, **write** appends one delta + one packed tile code,
**read** stamps the count and serializes `[count][headers][payload]`.

---

## 4. The caller — three parallel streams and the flush threshold

`prtouch_write_zip` compresses *one* value into *one* stream. The wire frame carries
*several* streams in parallel, each its own `syst_zip`. The apax task is where you see all
three at once. Here is the inner sampling loop of `prtouch_apax_task`, verbatim — the span
from the per-channel sample through the flush (the function's setup/timing prologue, lines
1–65, elided; this is the load-bearing middle):

```c
        else {
          uVar3 = pres_get_datas(uVar13);
        }
        r_reg = r_reg + 1;
        if (uVar3 != 0x80000000) {
          uVar10 = prtouch_write_zip(zip,iVar2);
          uVar3 = prtouch_write_zip(zip + 4,uVar3);
          iVar2 = step_prtouch_get_ivt(pr_apax.oid_estp);
          uVar4 = prtouch_write_zip(zip + 8,iVar2);
          if (0x29 < (int)(uVar10 + uVar3 + uVar4)) {
            uVar5 = ctr_lookup_encoder(
                                      "resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s"
                                      );
            uVar1 = pr_pres.oid;
            uVar11 = zip->idx_tile;
            puVar6 = prtouch_read_zip(zip);
            puVar7 = prtouch_read_zip(zip + 4);
            puVar8 = prtouch_read_zip(zip + 8);
            command_sendf(uVar5,uVar1,uVar13,uVar11,uVar10,puVar6,uVar3,puVar7,uVar4,puVar8);
          }
        }
        uVar13 = uVar13 + 1;
        zip = zip + 1;
      } while (uVar13 < pr_pres.sen_cont);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_apax_task@00011428.c:62-85`;
the function's timing/guard prologue at lines 1–61 elided)*

### Landmark walkthrough — the multi-stream framer

**1. The sentinel guard wraps the whole encode (line 66).** `if (uVar3 != 0x80000000)` —
`uVar3` is the load-cell sample just read by `pres_get_datas(uVar13)` (line 63). `0x80000000`
is the same `INT32_MIN` sentinel the writer skips in §2's Landmark 1; here the *caller* also
gates on it, declining to encode *any* of the three streams for a sample where the data read
returned "busy/invalid." So a sentinel sample advances no stream — the three streams stay
**length-aligned by sample index**, which is what lets the decoder zip them back together.
(This is the source of the sentinel: `pres_get_datas` returns `0x80000000`, and *both* the
caller and `prtouch_write_zip` defend against it.)

**2. Three `prtouch_write_zip` calls into `zip`, `zip + 4`, `zip + 8` (lines 67–70).** This is
the three-stream core named in the objective. `zip` is a `syst_zip *`; `zip + 4` and `zip +
8` are *four and eight `syst_zip` structures further on* (C pointer arithmetic scales by
`sizeof(syst_zip)`). So the apax buffer is an array of `syst_zip`, and three of its entries —
indices 0, 4, 8 — are the three parallel compressors:

| call | stream | what's compressed |
|---|---|---|
| `prtouch_write_zip(zip, iVar2)` | **ticks** | `iVar2 = timer_read_time()` (MCU clock, set earlier in the loop) |
| `prtouch_write_zip(zip + 4, uVar3)` | **datas** | `uVar3 = pres_get_datas(ch)` (load-cell force sample) |
| `prtouch_write_zip(zip + 8, iVar2)` | **espds** | `iVar2 = step_prtouch_get_ivt(pr_apax.oid_estp)` (extruder step interval ⇒ velocity) |

These map one-for-one onto the dict's three `%.*s` fields, in order: `ticks`, `datas`,
`espds`. The deliverable confirms the same three streams and their meaning independently:
"per sample, captures and delta-compresses **three** synchronized streams — `ticks`
(`timer_read_time`), `datas` (load-cell force), **`espds`**
(`step_prtouch_get_ivt(oid_estp)` = extruder step interval ⇒ velocity)"
(`deliverables/prtouch_v3.md:251-254`). **Writer + deliverable = the three streams, two
sources, named.**

**3. The `> 0x29` flush threshold (line 71).** `if (0x29 < (int)(uVar10 + uVar3 + uVar4))` —
each `prtouch_write_zip` call *returns the current size of its stream* (§2's return value),
and the caller sums the three and flushes when the total exceeds **`0x29` = 41 bytes**. The
threshold is on the *combined* size, so a frame ships as soon as any stream's growth pushes
the trio past 41 bytes. (`command_read_prtouch_pres` and `prtouch_pres_task` use the same
`0x29` constant on their *two*-stream sums — see §5 and `deliverables/prtouch_v3.md:221-222`,
"when the two compressed sizes exceed `0x29` (41 B) flush.") This is the size-triggered
flush the concept seed names: the compressor buffers until it's worth a packet, then sends.

**4. `ctr_lookup_encoder("resault_prtouch_apax …")` + `command_sendf` (lines 72–80).** On
flush, the caller looks up the response *by its format string* — the literal
`"resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s"` is right there
in the binary — to get an encoder handle, then `command_sendf` serializes the frame. Read the
`command_sendf` argument order against the format string and the frame layout falls out:

```
command_sendf(uVar5,           uVar1,  uVar13, uVar11,  uVar10, puVar6, uVar3,  puVar7, uVar4,  puVar8)
              encoder          oid     ch      len      |ticks| ticks  |datas| datas  |espds| espds
              resault_..apax   pr_pres ch idx  idx_tile  (len,blob pairs: each %.*s = length then bytes)
```

Each `%.*s` consumes **two** args: a length (the stream's returned size, `uVar10`/`uVar3`/
`uVar4`) and a pointer to the serialized bytes (`puVar6`/`puVar7`/`puVar8` from
`prtouch_read_zip`). `len = uVar11 = zip->idx_tile` is the **sample count** of the first
(ticks) stream — the host uses it to know how many values to expect after unzipping. This is
the literal definition of the `%.*s` "length-prefixed blob" the dict only named: the length
arg *is* the `*` and the pointer *is* the `s`.

> **Why the writer, not the dict, is authoritative.** The dict gave you
> `ticks=%.*s datas=%.*s espds=%.*s` — three blobs, lengths separate. That is *true* but
> *insufficient*: it does not tell you the blob is `[count][packed 2-bit headers][1–4 byte
> LE deltas]`, that deltas are relative to a zero-initialized running baseline, that the
> width buckets are 1/2/3/4 bytes, or that a sentinel sample is dropped from all three
> streams at once. **Only the writer encodes the grammar.** The dict is the second source
> that *confirms the frame* (three streams, this order, length-prefixed); the writer is the
> first source that *defines the contents*. Reverse the contents from the writer; validate
> the frame against the dict.

---

## 5. The two-stream counterpart — same compressor, different frame

The apax path is the three-stream case; the `pres` read path is the two-stream case, and
seeing both proves the compressor is **format-agnostic** — the same `prtouch_write_zip`
serves any number of parallel streams. Here is the relevant span of
`command_read_prtouch_pres`, verbatim — the two-stream sampling loop and its
`resault_prtouch_pres` emit (the handler's argument-parse prologue, lines 1–39, elided):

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
  else {
    uVar1 = 0;
    iVar8 = 1;
  }
  uVar2 = ctr_lookup_encoder(
                            "resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s"
                            );
  uVar12 = pr_pres.tri_chxs;
  uVar10 = pr_pres.oid;
  puVar3 = prtouch_read_zip(&command_read_prtouch_pres::zip_tick);
  puVar4 = prtouch_read_zip(&command_read_prtouch_pres::zip_data);
  command_sendf(uVar2,uVar10,uVar12,0x40,uVar5,uVar6,iVar8,uVar1,puVar3,uVar7,puVar4);
  return;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_read_prtouch_pres@00010a2c.c:53-79`;
the arg-parse prologue at lines 1–52 elided)*

Read it next to §4 and the symmetry is exact:

- **Two `syst_zip`s, not three.** `command_read_prtouch_pres::zip_tick` and `::zip_data` are
  two function-local zip buffers (the `::` is Ghidra's notation for a function-static
  global). `*puVar11` is a buffered MCU tick, `*piVar9` a buffered load-cell sample — the
  loop pulls them from the per-channel FIFO (`buf_pres`) rather than sampling live, because
  this is the *read-back* path (`read_prtouch_pres`), but the compression is identical.
- **Same `> 0x29` flush.** `if (0x29 < (int)(uVar1 + uVar7)) break;` — the *sum of the two*
  streams' returned sizes against 41, breaking the fill loop when the frame is full. Same
  constant, two-stream sum.
- **Same flush mechanics.** `ctr_lookup_encoder("resault_prtouch_pres … ticks=%.*s
  datas=%.*s")`, then `prtouch_read_zip` each buffer, then `command_sendf` with the
  length+pointer pairs for the two `%.*s` fields (`uVar1, puVar3` for ticks; `uVar7, puVar4`
  for datas). The leading `command_sendf` args (`uVar10` oid, `uVar12` tri_chxs, `0x40`
  buf_len, `uVar5` ch, `uVar6` idx, `iVar8` len) fill the six scalar fields the dict declares
  before the two blobs.

So the compressor is a reusable primitive and the *frame* (how many streams, what scalar
header precedes them) is the only thing that varies between `resault_prtouch_pres` (2
streams) and `resault_prtouch_apax` (3 streams). A decoder written for one stream decodes all
of them; the frame parser just runs it N times.

---

## 6. Diagram — the frame, and a zoom into the compressor

```{mermaid}
flowchart TB
  subgraph FRAME["resault_prtouch_apax frame (command_sendf, apax_task@11428:80)"]
    direction LR
    HDR["oid=%c · ch=%c · len=%c<br/>(len = idx_tile = sample count)"]
    T["ticks=%.*s<br/>(len=uVar10, ptr=puVar6)"]
    D["datas=%.*s<br/>(len=uVar3, ptr=puVar7)"]
    E["espds=%.*s<br/>(len=uVar4, ptr=puVar8)"]
    HDR --> T --> D --> E
  end

  subgraph STREAMS["three parallel syst_zip compressors (one per stream)"]
    direction LR
    Z0["zip   (idx 0)<br/>ticks ← timer_read_time()"]
    Z4["zip+4 (idx 4)<br/>datas ← pres_get_datas(ch)"]
    Z8["zip+8 (idx 8)<br/>espds ← step_prtouch_get_ivt(oid_estp)"]
  end

  T -. "prtouch_read_zip(zip)" .-> Z0
  D -. "prtouch_read_zip(zip+4)" .-> Z4
  E -. "prtouch_read_zip(zip+8)" .-> Z8

  FLUSH["flush test: 0x29 < (uVar10+uVar3+uVar4)<br/>i.e. combined size > 41 bytes"]
  Z0 --> FLUSH
  Z4 --> FLUSH
  Z8 --> FLUSH
  FLUSH -->|"on overflow"| FRAME

  subgraph ZIP["zoom: prtouch_write_zip(zip, data)  — one sample into one stream"]
    direction TB
    SENT{"data == -0x80000000<br/>(INT32_MIN sentinel)?"}
    SENT -->|"yes"| SKIP["return current size<br/>(NO encode, NO cursor advance)"]
    SENT -->|"no"| DELTA["oft = data − lst_data"]
    DELTA --> WID{"width by magnitude"}
    WID -->|"oft+0x80 < 0x100"| W1["code 0 · 1 byte"]
    WID -->|"oft+0x8000 < 0x10000"| W2["code 1 · 2 bytes"]
    WID -->|"oft+0x800000 < 0x1000000"| W3["code 2 · 3 bytes"]
    WID -->|"else"| W4["code 3 · 4 bytes"]
    W1 --> EMIT
    W2 --> EMIT
    W3 --> EMIT
    W4 --> EMIT
    EMIT["memcpy __n LE bytes of oft → buf_data[idx_data++] (forward)<br/>buf_data[~(idx_tile>>2)] |= code << ((idx_tile&3)<<1)  (header, backward)<br/>lst_data = data; idx_tile++"]
  end

  Z0 -.-> ZIP
```

The figure encodes the two layers you reversed: the **frame** (top) is the dict's grammar —
scalar header then N length-prefixed blobs, one `prtouch_read_zip` output each, flushed when
the combined size crosses 41; the **compressor** (bottom) is the writer's grammar — sentinel
skip, delta, width bucket, LE payload forward + packed 2-bit header backward. The dotted
`read_zip` arrows are the only link between layers: the frame's `%.*s` bytes *are* a flushed
zip buffer.

---

## 7. Worked example — write the decoder from the writer alone

You now have the complete grammar from one function. Here is a decoder for one stream,
derived line-for-line from `prtouch_write_zip` + `prtouch_read_zip` — pure-stdlib Python, no
guessing. Every step cites the writer fact it mirrors:

```python
def unzip_stream(blob):
    """Decode one prtouch zip stream -> list[int].
    Mirrors prtouch_write_zip@0001006c + prtouch_read_zip@00010108."""
    # read_zip serializes:  [count][header bytes ...][delta payload ...]
    #   count byte = idx_tile (number of encoded samples)   [read_zip:15]
    n = blob[0]
    n_hdr = (n + 3) // 4            # 4 two-bit codes per header byte  [write_zip:14, ~uVar2]
    headers = blob[1:1 + n_hdr]
    payload = blob[1 + n_hdr:]

    out, lst, p = [], 0, 0          # lst_data starts at 0           [reset_zip:11]
    WIDTH = (1, 2, 3, 4)            # __n by 2-bit code 0..3          [write_zip:17-32]
    for i in range(n):
        code = (headers[i >> 2] >> ((i & 3) << 1)) & 3   # unpack tile [write_zip:34]
        w = WIDTH[code]
        oft = int.from_bytes(payload[p:p + w], "little", signed=True)  # LE, sign-extended [write_zip:33]
        p += w
        lst += oft                  # accumulate delta: data = lst_data + oft  [write_zip:16,37]
        out.append(lst)
    return out
```

Walk the correspondence, because each line is a writer fact, not a choice:

1. **`n = blob[0]`** — `prtouch_read_zip:15` stamps `idx_tile` (the sample count) as the
   first byte. The decoder reads it first.
2. **`n_hdr = (n + 3) // 4`** — the writer addressed header byte `idx_tile >> 2`
   (`write_zip:14`), so `n` samples need `ceil(n/4)` header bytes. The serialized order is
   `[count][headers][payload]` (`read_zip:16` copies the header stack then the payload as one
   run).
3. **`code = (headers[i >> 2] >> ((i & 3) << 1)) & 3`** — the *exact inverse* of
   `write_zip:34`: byte index `i >> 2`, lane shift `(i & 3) << 1`, mask the low 2 bits.
4. **`w = WIDTH[code]`** — the width table is `write_zip:17-32`'s buckets read backward (code
   0→1 byte, 1→2, 2→3, 3→4).
5. **`oft = int.from_bytes(payload[p:p+w], "little", signed=True)`** — `write_zip:33`'s
   `memcpy(&oft, __n)` copied the low `__n` bytes LE; the reader reads `w` bytes LE and
   **sign-extends** (the writer guaranteed the signed delta fits in `w` bytes).
6. **`lst += oft; out.append(lst)`** — the writer stored `oft = data − lst_data`
   (`write_zip:16`) and advanced `lst_data = data` (`write_zip:37`); the decoder accumulates
   `data = lst_data + oft`, starting from `lst = 0` (`reset_zip:11`).

**What the `-0x80000000` sentinel means for the decoder.** It means **nothing appears in the
stream for a sentinel sample** — the writer's early return (`write_zip:15,41`) skips encoding
*and* skips advancing `idx_tile`, and the caller's `if (uVar3 != 0x80000000)`
(`apax_task:66`) skips the whole sample across *all* streams. So the decoder never sees a
sentinel and must not invent one. The consequence the decoder *must respect*: the number of
decoded values is `idx_tile` (the count byte), which can be **fewer than the number of raw
samples the MCU loop iterated** — sentinel samples are simply absent. A decoder that assumed
"one value per sample period" would mis-time every sample after the first dropped read. The
count byte, not the elapsed time, is ground truth for how many values a flush contains.

**To decode a full `resault_prtouch_apax` frame**, run `unzip_stream` three times — once each
on the `ticks`, `datas`, and `espds` `%.*s` blobs — and the three result lists are
sample-aligned (the sentinel guard kept them so). This is exactly what the host does: the
workflow notes record `PrtouchApax._handle_resault` calling `self.unzip_data(params['ticks'])`,
`unzip_data(params['datas'])`, and `unzip_data(params['espds'])` — three calls, one per
stream (`scratch/transcriptions/workflow_findings_2026-05-28.md:259-261`), and the
`pres`-path `unzip_data(ticks, signed=False)` / `unzip_data(datas, signed=True)`
(`workflow_findings_2026-05-28.md:106-107`) confirms the host treats the *payload* as
**signed** deltas — matching the writer's signed `oft` and our `signed=True` read. The host's
own decoder, recovered independently from the stripped `.so`, agrees with the one we derived
from the MCU writer. **That agreement is the validation** (the golden rule: two independent
sources, the MCU writer and the host reader, produce the same grammar).

> **Validation you can run without hardware.** You don't need the printer to check the
> decoder: feed `unzip_stream` the output of a *re-implemented writer* (port the 38 lines of
> `prtouch_write_zip` to Python, run it over a synthetic ramp, serialize as `read_zip` does,
> decode, and assert you get the ramp back). Writer↔your-decoder round-trip is the
> self-consistency check; writer-grammar vs host `unzip_data` is the independent-source
> check. Two greens and the format is solid.

---

## 8. Recreate-anywhere recipe

The streams and bit-packing differ per device; the *moves* do not.

1. **Get the frame from the self-description first** (Chapter 4). The dict/descriptor/`.proto`
   tells you *how many* blobs and their order (`ticks`/`datas`/`espds`). It will *not* tell
   you the blob interior — expect a `%.*s`-style "opaque bytes" type. That's your cue to find
   the writer.
2. **Find the writer, not the reader.** Search for the function that *emits* the response
   (here: the `command_sendf` / `ctr_lookup_encoder("resault_…")` call site) and the
   serializer it feeds (`prtouch_read_zip`) and the per-value packer (`prtouch_write_zip`).
   The writer is on the simpler end (MCU, symbolized) and has no consumer-side noise.
3. **Read the per-value packer whole.** It is usually small. Identify: the **baseline**
   (`lst_data`), the **delta** (`data − lst_data`), the **width selector** (the magnitude
   buckets — note the bucket boundaries; they fingerprint the sample word size, e.g. the
   24-bit bucket = a 24-bit ADC), and the **type-tag packing** (how many tags per byte, which
   bit lane).
4. **Read reset/flush to pin the buffer layout.** `reset` gives the baseline init (start your
   accumulator there — usually 0) and any reserved prefix; `flush` gives the **serialized byte
   order** (here `[count][headers][payload]`) and whether reading is destructive.
5. **Read the framer.** How many parallel streams, what scalar header precedes them, what
   triggers a flush (a size threshold like `0x29`, a sample count, or a timeout), and whether
   a **sentinel** value is dropped (and from one stream or all of them).
6. **Write the decoder as the literal inverse**, citing each writer line. Initialize the
   accumulator to the writer's baseline; unpack tags exactly as packed; read the payload in
   the writer's endianness with the writer's signedness; accumulate.
7. **Validate two ways:** round-trip against a re-implemented writer (self-consistency), and
   against the *device's own reader* if you can recover it (independent source). Agreement to
   the byte is your proof.

What changes off-target: **big-endian MCUs** flip the `memcpy`/`int.from_bytes` byte order
(the writer copying `&oft` would put the MSB first). **Unsigned streams** drop the
sign-extension (the host's `unzip_data(ticks, signed=False)` is exactly this case — ticks are
monotonic, so the deltas are non-negative). **Different tag widths** (1-bit, 3-bit, nibble)
change the pack/unpack shift and the codes-per-byte. **Zig-zag deltas** (LEB128/protobuf-style
`(n<<1)^(n>>31)`) replace the bias-and-bucket test with a varint loop. **A timeout flush**
instead of a size flush means frames vary in length — read the count byte, never assume a
fixed sample count.

---

## 9. Pitfalls

- **Reversing the reader instead of the writer.** The reader is buried in host glue and (for
  us) a stripped `.so`. Symptom: you spend a week on name recovery just to find the format.
  Fix: the *writer* is the grammar with nothing attached — start there
  (`prtouch_write_zip@0001006c`, 38 lines, fully symbolized).
- **Trusting the dict's `%.*s` as the whole story.** The dict types the blob as "opaque
  bytes." Symptom: you think `ticks=%.*s` means "raw tick array" and read 4-byte values —
  garbage. Fix: `%.*s` is a *length-prefixed blob*; its interior is the delta-compressed
  `[count][headers][payload]` only the writer defines (§4 callout).
- **Forgetting the zero baseline.** The first delta *is* the first absolute value because
  `lst_data` starts at 0 (`reset_zip:11`). Symptom: every decoded value is off by the true
  first sample, or you "lose" the first value trying to treat it specially. Fix: initialize
  the accumulator to 0 and treat sample 0 like any other delta.
- **Mis-packing the 2-bit tile codes.** The lane is `(idx_tile & 3) << 1` and the byte is
  `idx_tile >> 2`, and the header stack grows *backward* from `buf_data` (`buf_data[~n]`).
  Symptom: codes 1/2/3 swap or you read codes from the payload region. Fix: in the
  *serialized* stream the order is `[count][headers forward][payload]` — `read_zip:16` copies
  header-stack-start (`buf_data + uVar3`) forward, so headers are simply the `ceil(n/4)` bytes
  after the count byte, read low-lane-first within each.
- **Reading payload bytes in the wrong endianness/signedness.** `memcpy(&oft, __n)` on a
  little-endian MCU writes LE, and `oft` is signed. Symptom: large positive garbage where a
  small negative delta belongs. Fix: read `w` bytes LE with `signed=True` (`payload` deltas);
  the host's `unzip_data(..., signed=True)` for `datas` confirms it
  (`workflow_findings_2026-05-28.md:107`).
- **Ignoring the sentinel ⇒ mis-counting samples.** A `0x80000000` read is dropped from all
  streams (`apax_task:66`) and encodes nothing (`write_zip:15`). Symptom: your decoded
  streams have *more* values than the count byte, or three streams of unequal length. Fix:
  the count byte (`idx_tile`) is authoritative; never derive sample count from time or loop
  iterations.
- **Decoding a stream you didn't flush at a boundary.** `read_zip` is destructive and is
  called *exactly at flush*; a frame on the wire is one complete flush. Symptom: trying to
  concatenate two `%.*s` blobs across frames and continuing the accumulator. Fix: each frame's
  stream is self-contained — its first delta is again relative to `lst_data = 0`
  (`read_zip:19` re-zeros it). Restart the accumulator per frame.

---

## 10. Exercise

You have the writer and its siblings
(`evidence/2026-05-27_ghidra_prtouch_v3/prtouch_write_zip@0001006c.c`,
`prtouch_read_zip@00010108.c`, `prtouch_reset_zip@00010054.c`), the two callers
(`prtouch_apax_task@00011428.c`, `command_read_prtouch_pres@00010a2c.c`), and the dict
(`evidence/2026-05-28_noz_mcu_F008.dict.json`).

1. **Write the decoder from the writer alone.** Implement `unzip_stream(blob)` (§7) without
   looking at any reader: read the 2-bit tile codes (4 per header byte) to get each delta's
   width, read that many bytes as a *signed little-endian* delta, accumulate from
   `lst_data = 0`, and stop after `count` values. Cite, next to each line, the
   `prtouch_write_zip`/`prtouch_read_zip` line it inverts.
2. **Round-trip it.** Port the 38 lines of `prtouch_write_zip` (+ `read_zip`'s
   `[count][headers][payload]` serialization) to Python, run it over a ramp
   `[0, 1, -3, 1000, -40000, 5_000_000]`, decode with your `unzip_stream`, and assert you get
   the ramp back. Confirm the ramp exercises **all four** width buckets (which value forces
   the 3-byte bucket, and why is that bucket here at all? — answer: the CS1237 is 24-bit,
   `deliverables/prtouch_v3.md`).
3. **Explain authority.** In two sentences: why is the *writer* the authoritative grammar
   source and not the dict's `ticks=%.*s datas=%.*s espds=%.*s`? (Answer shape: the dict
   declares the *frame* — three length-prefixed blobs in order — but is silent on the blob
   *interior*; the writer is the code that produced the bytes, so its delta/width/tag rules
   *are* the encoding, with nothing left to infer.)
4. **State the sentinel rule.** What does `-0x80000000` mean a decoder must do, and what does
   it imply about the relationship between "samples the MCU visited" and "values in a flush"?
   (Answer: a sentinel never appears in the stream — `write_zip:15` skips it and
   `apax_task:66` drops the sample from all streams — so the decoder represents nothing for
   it; therefore the count byte, not elapsed time or loop count, is the only valid sample
   count.)
5. **Confirm three streams and name them.** From `prtouch_apax_task@00011428.c:73`, confirm
   the apax response carries **three** packed streams and name each from its writer call site
   (lines 67–70): `zip` ← `timer_read_time()` = **ticks**, `zip + 4` ← `pres_get_datas` =
   **datas**, `zip + 8` ← `step_prtouch_get_ivt(oid_estp)` = **espds**. Then show the
   `resault_prtouch_pres` path (`command_read_prtouch_pres@00010a2c.c:59,61`) uses the *same*
   compressor for only **two** streams, and state in one line what that proves about the
   compressor (answer: it's a format-agnostic per-stream primitive; the frame, not the
   compressor, sets the stream count).
6. **Generalize.** Pick any delta-compressed telemetry you can get (a fitness-tracker
   `.fit` file's developer fields, a logic-analyzer capture's RLE, a game replay's input
   deltas, or a protobuf with packed `sint32`). Find its *writer* (or spec), identify the
   baseline / delta / width-or-tag scheme / flush trigger, and write a decoder. State which
   of §8's "what changes off-target" axes applied (endianness, signedness, tag width,
   zig-zag, flush type).

> **Checkpoint:** you can now take a response the dict only typed as "blobs," find the MCU
> *writer* that fills them, read a 38-line delta-compressor into a complete grammar (sentinel
> skip, zero baseline, four magnitude buckets, 2-bit tile codes packed 4-per-byte, size-`0x29`
> flush), and write a decoder you validate against the device's own reader. Next chapter (Ch. 9)
> stays on the MCU and reads the *same* objects' task loops from a different angle: how the
> nozzle MCU's `pres` and the main MCU's `step` coordinate over a single shared GPIO — a
> cross-MCU hardware handshake that takes the host out of the timing-critical path. (The hand-
> off to the *stripped host side* that consumes these streams — and RE 301's name-recovery
> discipline — comes at the close of the volume, in Ch. 12.)
