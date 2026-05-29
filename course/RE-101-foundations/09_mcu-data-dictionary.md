# RE 101 · Chapter 9 — The MCU's Own Dictionary: Reading the Baked-In JSON

> **Objective.** After this chapter you can take a firmware binary that bakes a
> *self-describing* table into itself — Klipper's case, a zlib-compressed JSON data
> dictionary — locate that table by recognizing its compressed-stream **magic bytes**,
> inflate it, validate that it really is the dictionary, and read it as the
> **highest-authority machine-confirmed statement** of the device's command set,
> response set, config constants, pin map, and error strings. You'll do it on the K2
> Plus nozzle MCU, then generalize the move to any runtime that ships a self-describing
> table.

---

## 1. Concept — the device tells you its own protocol

The previous chapter recovered the protocol the *host* way: you read the Python that
talks to the chip and harvested command names from its calling pattern (the
`mcu.lookup_command("...")` idiom). That is **feeder class ③** from Chapter 1 — the
host-side calling pattern. It is genuine evidence, but it has a failure mode: the host
names what it *intends* to call. A typo, a stale name kept for backward compatibility, a
command the host references but the firmware doesn't actually implement — the host side
alone can't tell you. You need the chip to *agree*.

Here is the move that gets you the chip's own statement. Some runtimes are built to be
introspectable: at connection time a host asks "who are you and what do you speak?", and
the firmware answers with a **self-describing table** it carries inside itself. That
table has to be present in the shipped binary, because the running firmware serves it on
demand. If it's in the binary, you can extract it — *without disassembly*. This is a
**structure-recognition** exercise, not a code-reading one: you scan for the table's
recognizable shape, lift it out, and read it.

Klipper does exactly this. The build process compiles `out/klipper.dict` — a JSON
"data dictionary" describing every command, response, config constant, pin enumeration,
and error string — **zlib-compresses it**, and embeds the compressed blob in the
firmware image. On connect, the host issues the `identify` command and the MCU streams
this blob back; the host inflates it and uses it to encode/decode the wire protocol. In
the dictionary you're about to read, that handshake is itself the very first command:

```text
"identify offset=%u count=%c":1
```

(`evidence/2026-05-28_noz_mcu_F008.dict.json:1`, the `commands` object). Because the
dictionary is the literal table the firmware uses to *define* its own wire protocol, it
is feeder class ② (strings/structures in the binary) operating at maximum authority — it
is not "what some code seems to do," it is **the device's own declaration**. When the
host idiom names from Chapter 8 match the dictionary's `commands{}` keys, you have two
independent sources agreeing, and the protocol is `CONFIRMED` by the Chapter-1 rule.

The transferable principle: **a runtime that introspects itself must keep a readable
table to introspect *from*.** Find that table — by its compressed-stream magic, by a
section name, by a fixed header — inflate or parse it, and the device hands you the spec.

---

## 2. Why this is the authoritative source (and what it resolves)

Chapter 8 left a real ambiguity that this dictionary closes. The project charter
(`CLAUDE.md`, the "Common Creality patterns to recognize" section) warns about exactly
this:

```text
- **MCU command naming**: Creality often prefixes their custom commands with `prtouch_`,
  `creality_`, or the subsystem name. Mainline Klipper uses bare names like
  `load_cell_query`.
```

So when you see a host call to `start_prtouch_pres`, is that the real MCU command name,
or a host-side alias that the firmware registers under a different name? The host side
*alone* can't settle it — the host could be calling through a wrapper, or the name could
be a leftover. The dictionary is the chip's answer: the firmware's own command table
either contains `start_prtouch_pres` as a key or it doesn't. It does
(`evidence/2026-05-28_noz_mcu_F008.dict.json:1`):

```text
"start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u":48
```

That is the ground truth that resolves the `prtouch_`-prefix question: the prefixed names
are the **actual MCU command identifiers baked into the firmware**, not host fictions.
And it gives you more than the name — it gives the **full parameter list with wire
types** (`%c` = 1-byte, `%u` = 32-bit varuint, `%i` = signed varint, `%hu`/`%hi` =
16-bit, `%*s` = length-prefixed bytes, `%.*s` = a length-prefixed string field), plus the
**command tag** (`48` — the integer the host and MCU agree to put on the wire instead of
the human name). You cannot get the wire tag from the host source at all; only the chip
knows it. That is what "highest-authority readable source" means here.

This chapter's worked example uses the file
`evidence/2026-05-28_noz_mcu_F008.dict.json` — the inflated dictionary from the K2 Plus
**nozzle** MCU. (Recall from Chapter 1's Evidence key that the project tags these
`[NOZ]`/`[MCU]` for the nozzle and main MCUs respectively.) We'll read four tables out
of it — `commands`, `responses`, `config`, `enumerations` — and cross-check two of them
against sources you already trust.

---

## 3. The structure you're recognizing — a zlib stream

You are not looking for code; you are looking for a **compressed blob**, and a zlib
stream is recognizable by its first two bytes. zlib (RFC 1950) wraps a raw DEFLATE
payload in a 2-byte header + a 4-byte trailing Adler-32 checksum. The header's first
byte is the **CMF** (compression method + window size); for the standard 32 KiB window
with DEFLATE it is `0x78`. The second byte is **FLG** (flags + a check that makes the
16-bit header a multiple of 31); the three values you see in the wild are:

| 2nd byte | meaning |
|---|---|
| `0x01` | no compression / fastest, low FLEVEL |
| `0x9C` | default compression (by far the most common) |
| `0xDA` | best compression (high FLEVEL) |

So the recognizable signature is: **byte `0x78` immediately followed by `0x9C`, `0xDA`,
or `0x01`.** That two-byte magic is the entire detector. There is no need to know *where*
in the firmware the blob lives — you scan every byte position for the magic and try to
inflate from there. A real zlib stream will inflate; a coincidental `0x78 0x9C` in
unrelated data will throw a `zlib.error` almost immediately (the Adler-32 and DEFLATE
block structure won't validate), so false positives are cheap to reject.

```{mermaid}
flowchart LR
  subgraph BIN["MCU firmware .bin"]
    B0["… arbitrary bytes …"]
    MAG["0x78 {9C|DA|01}<br/>(zlib header)"]
    DEF["raw DEFLATE payload"]
    AD["adler32 (4 bytes)"]
    B1["… more bytes …"]
    B0 --> MAG --> DEF --> AD --> B1
  end

  MAG -->|"scan: find 0x78 then 9C/DA/01"| TRY{"zlib.decompress<br/>(then raw-DEFLATE<br/>fallback)"}
  TRY -->|"throws zlib.error"| NEXT["advance i, keep scanning"]
  NEXT --> MAG
  TRY -->|"inflates OK"| VAL{">200 bytes AND<br/>starts '{' OR has<br/>'commands' ?"}
  VAL -->|"no"| NEXT
  VAL -->|"yes"| JSON["JSON data dictionary"]

  JSON --> T1["commands{}<br/>host→MCU signatures + tags"]
  JSON --> T2["responses{}<br/>MCU→host signatures + tags"]
  JSON --> T3["config{}<br/>CLOCK_FREQ, MCU, SERIAL_BAUD …"]
  JSON --> T4["enumerations{}<br/>pin map + static_string_id errors"]

  HOST["Ch.8 host idiom names<br/>(mcu.lookup_command 'start_prtouch_pres')"] -. "match against keys" .-> T1
  T1 -. "two-source CONFIRMED" .-> AGREE["host idiom ② ③ + MCU dict ②<br/>agree on the protocol"]
```

The right-hand side is the payoff: one structure-recognition pass turns an opaque
firmware blob into four readable tables, and the side arrow is the Chapter-1 evidence
rule closing — the host names from the previous chapter get *matched* against the chip's
own `commands{}` keys for a two-source confirmation.

---

## 4. Worked example — the extractor, in full

The whole detector is 53 lines of stdlib Python. Here is `scripts/extract_klipper_dict.py`
**verbatim and complete** (`scripts/extract_klipper_dict.py:1-53`) — small enough to read
end to end, which is the point: there is no disassembly anywhere in it.

```python
#!/usr/bin/env python3
# Extract the embedded zlib-compressed Klipper data dictionary from an MCU .bin.
# (Bash/Python port of extract_klipper_dict.ps1.)
#
# Klipper bakes out/klipper.dict (zlib-compressed JSON) into the firmware so it can
# serve it to the host on `identify`. A zlib stream starts with a 2-byte header
# (0x78 followed by 0x9c / 0xda / 0x01) + raw DEFLATE + 4-byte adler32. We scan for
# that header and try to inflate; the dict is the blob that inflates to JSON.
#
# usage: extract_klipper_dict.py <input.bin> [out.json]
import sys
import zlib

if len(sys.argv) < 2:
    sys.exit("usage: extract_klipper_dict.py <input.bin> [out.json]")
in_file = sys.argv[1]
out_file = sys.argv[2] if len(sys.argv) > 2 else None

with open(in_file, "rb") as fh:
    data = fh.read()

best = None
for i in range(len(data) - 2):
    if data[i] != 0x78:
        continue
    if data[i + 1] not in (0x9C, 0xDA, 0x01):
        continue
    try:
        # full zlib stream (header + adler32); zlib.decompress validates it.
        out = zlib.decompress(data[i:])
    except zlib.error:
        try:
            # fall back to raw DEFLATE if the trailing adler32 is truncated.
            out = zlib.decompressobj(-zlib.MAX_WBITS).decompress(data[i + 2:])
        except zlib.error:
            continue
    if len(out) > 200:
        txt = out.decode("ascii", "replace")
        if txt[:1] == "{" or "commands" in txt:
            print("FOUND zlib dict at offset 0x%X -> %d bytes inflated" % (i, len(out)))
            best = txt
            break

if best is None:
    print("No Klipper dictionary found.")
    sys.exit(1)
if out_file:
    with open(out_file, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(best)
    print("wrote " + out_file)
else:
    print(best)
```

### Landmark walkthrough — the four signposts in this script

Read this as a four-step structure-recognition pipeline. Each step is a landmark.

**Landmark 1 — the magic-byte scan** (`scripts/extract_klipper_dict.py:23-27`):

```python
for i in range(len(data) - 2):
    if data[i] != 0x78:
        continue
    if data[i + 1] not in (0x9C, 0xDA, 0x01):
        continue
```

This is §3 made literal. It walks *every* byte offset `i` in the firmware and rejects
all but those where `data[i] == 0x78` **and** the next byte is one of the three valid
FLG values. No knowledge of the blob's location is required — the magic *is* the locator.
The `len(data) - 2` bound is the careful detail: you need at least two bytes to test, so
the loop stops two short of the end and never indexes past the buffer.

**Landmark 2 — inflate, with a raw-DEFLATE fallback** (`scripts/extract_klipper_dict.py:28-36`):

```python
    try:
        # full zlib stream (header + adler32); zlib.decompress validates it.
        out = zlib.decompress(data[i:])
    except zlib.error:
        try:
            # fall back to raw DEFLATE if the trailing adler32 is truncated.
            out = zlib.decompressobj(-zlib.MAX_WBITS).decompress(data[i + 2:])
        except zlib.error:
            continue
```

The first attempt, `zlib.decompress(data[i:])`, treats the bytes from the candidate
header to *end of file* as a complete zlib stream — header, DEFLATE body, and the
trailing 4-byte Adler-32 checksum. `zlib.decompress` validates that checksum, so this is
also a built-in correctness test: a real stream verifies, a coincidental `0x78 0x9C`
raises `zlib.error` and we `continue` to the next offset. The fallback handles the case
where the blob was carved out of a larger image and its trailing Adler-32 got truncated:
`zlib.decompressobj(-zlib.MAX_WBITS)` requests **raw DEFLATE** (negative window bits ⇒ "no
zlib wrapper, no checksum"), and we feed it `data[i + 2:]` — i.e. *skip the 2-byte
header* and decode the bare DEFLATE body. Either path produces the inflated bytes; both
failing means this offset wasn't a dictionary and we move on.

**Landmark 3 — the "looks like JSON / contains commands" validation** (`scripts/extract_klipper_dict.py:37-42`):

```python
    if len(out) > 200:
        txt = out.decode("ascii", "replace")
        if txt[:1] == "{" or "commands" in txt:
            print("FOUND zlib dict at offset 0x%X -> %d bytes inflated" % (i, len(out)))
            best = txt
            break
```

Inflation succeeding isn't enough — *anything* compressible could decompress. So there's
a structural gate: the result must be **longer than 200 bytes** (the dictionary is
multiple KB; a tiny inflate is some other small blob), and it must **either start with
`{`** (it's JSON) **or contain the substring `commands`** (it's *the* dictionary, whose
top-level object always has a `commands` key — see §5). Decoding as ASCII with
`"replace"` keeps any stray high bytes from raising, so the membership test is safe. When
both hold, we print the offset and `break` — first match wins. This is the
"validate it's JSON" half of the structure-recognition principle from §1.

**Landmark 4 — emit** (`scripts/extract_klipper_dict.py:44-52`): if `best` is still
`None`, the firmware had no dictionary and we exit non-zero; otherwise we write the JSON
to the output path (or print it). Nothing clever — but note it writes with
`newline="\n"` so the JSON is byte-stable across platforms, which matters when you later
`diff` two MCUs' dictionaries.

A real run prints the receipt line from Landmark 3 — `FOUND zlib dict at offset 0x… ->
N bytes inflated` — and the file it produced is exactly
`evidence/2026-05-28_noz_mcu_F008.dict.json`, which is what we read next. (The `F008` in
the name is the K2 Plus board/config revision; `noz_mcu` says this is the nozzle board's
GD32, not the main MCU.)

---

## 5. Worked example — reading the four tables

The inflated file is a single line of JSON (`evidence/2026-05-28_noz_mcu_F008.dict.json:1`).
Its top-level keys are `build_versions`, `commands`, `config`, `enumerations`, `output`,
`responses`, and `version`. We'll read the four that define the protocol and the
platform. Excerpts below are pulled **verbatim** from that one line; where I show a
single key/value out of the big object, the surrounding object tells you which table
you're in.

### 5.1 `commands{}` — the authoritative host→MCU signatures

These are the commands the host may *send*. Each key is the command's full wire
signature; each value is its integer tag. The load-cell ("pres") family, verbatim from
the `commands` object:

```text
"config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u":49,
"start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u":48,
"stop_prtouch_pres oid=%c sta_swap=%c":47,
"read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c":46,
```

(All four appear in `evidence/2026-05-28_noz_mcu_F008.dict.json:1`.) Take the first one
as **the** landmark — it is the authoritative host→MCU signature for configuring the load
cell:

```text
config_prtouch_pres  oid=%c  idx=%c  swp_pin=%u  clk_pin=%u  sdo_pin=%u
```

Decode it field by field, which is exactly how the host will encode it on the wire:

- `config_prtouch_pres` — the command name. The `prtouch_` prefix is Creality's, per the
  `CLAUDE.md` naming note in §2; the chip confirms it's the real registered name (tag
  `49`).
- `oid=%c` — the **object id**, 1 byte. Klipper assigns each configured hardware object an
  oid; `%c` is the 1-byte-integer wire type.
- `idx=%c` — a 1-byte channel/instance index (which load cell, when there are several).
- `swp_pin=%u`, `clk_pin=%u`, `sdo_pin=%u` — three GPIO pin identifiers, each a 32-bit
  varuint (`%u`). These are the **swap/standby**, **clock**, and **serial-data-out** pins
  of the CS1237 ADC — the very pins the deliverable's hardware decode reasons about. (We
  cross-check this signature against an independent source in §6.)

The sibling `start_prtouch_pres` (tag `48`) carries the acquisition parameters —
`cfg_regs=%c` (the CS1237 config-register byte you'll meet again in the CS1237 chapter),
`acq_tick=%u` (sample period in MCU ticks), and the hold/dead-band tuning
(`min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u`, signed where the value can go
negative). You don't have to read any code to know the *shape* of the load-cell start
command — the chip just told you.

### 5.2 `responses{}` — the MCU→host signatures (and the 3-stream apax handler)

The mirror image: messages the MCU *sends back*. The "pres"/"apax" result family,
verbatim from the `responses` object:

```text
"resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s":94,
"resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s":-30,
"resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s":-31,
```

(All in `evidence/2026-05-28_noz_mcu_F008.dict.json:1`.) Two things to notice. First, the
spelling: `resault` is Creality's standing misspelling of "result" — and recognizing the
*vendor's own typo* baked into the wire protocol is itself a fingerprint (it appears
identically in the deliverable's protocol table, `deliverables/prtouch_v3.md:130-133`).
Second, the response tags are **negative** (`-30`, `-31`) for some and **positive** (`94`)
for others — Klipper uses the sign to distinguish message families on the wire; you
simply record what the chip declares.

The landmark here is `resault_prtouch_apax` (tag `94`) — the **3-stream apax handler**
the host accumulates:

```text
resault_prtouch_apax  oid=%c  ch=%c  len=%c  ticks=%.*s  datas=%.*s  espds=%.*s
```

- `oid=%c`, `ch=%c`, `len=%c` — object id, channel, and the common length of the three
  payload arrays, each 1 byte.
- `ticks=%.*s`, `datas=%.*s`, `espds=%.*s` — **three parallel length-prefixed streams**
  (`%.*s` = "a string field whose length is given by a preceding count"). These are the
  MCU's time stamps (`ticks`), load-cell samples (`datas`), and extruder speeds
  (`espds`), shipped together so the host can line them up sample-for-sample.

This is the exact response the host's `_handle_resault` consumer from Chapter 8's
exemplar accumulates into `apax_time` / `apax_data` / `apax_espd` — and the project's
thread registry tracks those three streams (`tick_stream`, `data_stream`, `espd_stream`)
as the same logical objects from the MCU wire field all the way to the host attribute.
The dictionary is where the *wire-side* names of those streams are confirmed.

### 5.3 `config{}` — the platform constants

The `config` object is the firmware's statement of its own platform. Verbatim from
`evidence/2026-05-28_noz_mcu_F008.dict.json:1`, the full `config` object:

```text
"config":{"ADC_MAX":4095,"CLOCK_FREQ":120000000,"INITIAL_PINS":"!PB1,!PB3,!PB8,!PB15","MCU":"gd32f303xb","RECEIVE_WINDOW":192,"RESERVE_PINS_serial":"PA2,PA3","SERIAL_BAUD":230400,"STATS_SUMSQ_BASE":256,"STEPPER_BOTH_EDGE":1,"build_machine_uid":"Dec 20 202414:39:27"}
```

The two landmark constants:

- `"CLOCK_FREQ":120000000` — the MCU runs at **120 MHz**. Every `acq_tick`/timeout value
  elsewhere is in units of *this* clock, so you need it to convert ticks to time. (In the
  CS1237 chapter you'll see a "600000 ticks ≈ 5 ms" timeout — that division is by this
  number: 600000 / 120 000 000 s = 5 ms.)
- `"MCU":"gd32f303xb"` — the part is a **GD32F303xb**. That's the chip the dictionary came
  out of, stated by the chip.

Both numbers independently confirm the stack facts asserted in `CLAUDE.md`:

```text
The MCUs are separate **GD32F303** parts (120 MHz), not the T113.
```

`CLOCK_FREQ` = 120 000 000 ↔ "120 MHz"; `MCU` = `gd32f303xb` ↔ "GD32F303 parts". The other
fields are useful context: `ADC_MAX:4095` (12-bit internal ADC, the analog fallback path);
`SERIAL_BAUD:230400` (the host link speed); `INITIAL_PINS` and `RESERVE_PINS_serial` (pins
the firmware drives at boot / reserves for its own UART); and `build_machine_uid` /
`build_versions` / `version` (a build fingerprint — `version` here is
`"1.1.0.48-293-g493f9a0f-dirty-20241220_143931-ubuntu1804"`, a dirty git build from
2024-12-20, which dates the firmware precisely).

### 5.4 `enumerations{}` — the pin map and the error table

The `enumerations` object holds two sub-tables worth knowing. The **pin enumeration**
maps GPIO names to a `[base, count]` form (so the host can resolve `PB13` to a number);
verbatim, the `pin` sub-object:

```text
"pin":{"ADC_TEMPERATURE":254,"PA0":[0,16],"PB0":[16,16],"PC0":[32,16]}
```

`PA0` starts at index 0 with a run of 16 (PA0..PA15), `PB0` at 16, `PC0` at 32 — that's
how `swp_pin`/`clk_pin`/`sdo_pin` numbers from §5.1 get resolved to physical ports.

The **`static_string_id` table** is the firmware's complete error-message dictionary —
the strings the MCU refers to *by integer id* in its `shutdown`/`is_shutdown` responses,
so it never ships the whole string on the wire. A few rows, verbatim from the
`static_string_id` sub-object:

```text
"Can't assign oid":10,
"Invalid command":4,
"noz0 ADC out of range":30,
"The fan number is more than USR_EXTRAS_FAN_MAX":21,
"The stepper number is more than USR_EXTRAS_Z_ALIGN_STEPPER_NUM":19,
"gpio initialize fail":42,
```

The id `30` → `"noz0 ADC out of range"` is the one to flag: it's load-cell-specific
("noz0" = nozzle channel 0, the ADC path), and it ties a *runtime* error you might see in
`klippy.log` straight back to a number the firmware emits — another reason this table is
the authoritative cross-reference. When the host logs `shutdown … static_string_id=30`,
this table is how you decode it.

---

## 6. Closing the loop — two sources now agree

This is the whole point of the chapter, stated as the Chapter-1 evidence rule. We have
two **independent** sources for the load-cell command signatures:

1. **The host idiom (feeder class ③).** Chapter 8 recovered `config_prtouch_pres` /
   `start_prtouch_pres` etc. from the host's calling pattern.
2. **The MCU dictionary (feeder class ②).** This chapter read the *same* signatures out
   of the firmware's own baked-in table —
   `"config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u":49`
   (`evidence/2026-05-28_noz_mcu_F008.dict.json:1`).

The deliverable records exactly this convergence. Its protocol section
(`deliverables/prtouch_v3.md:106-126`) lists the same signatures and states they are
*"Authoritative signatures from `[SRC]:21-32` (identical in `[NOZ]`/`[MCU]` dicts)"* — i.e.
the Creality source shim and **both** MCU dictionaries carry byte-identical command lines:

```text
config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u
start_prtouch_pres  oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u \
                    min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u
stop_prtouch_pres   oid=%c sta_swap=%c
read_prtouch_pres   oid=%c idx=%c len=%c
```

(`deliverables/prtouch_v3.md:113-117` — note that line shows `read_prtouch_pres` trimmed;
the dictionary's full form is `read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c`,
tag 46.) When the host idiom and the chip's own dictionary produce the same signature,
the protocol entry is **CONFIRMED** by the two-source rule — neither a host typo nor a
single misread can have produced both independently. That is the difference between
"the host seems to call a command named `config_prtouch_pres`" (a HYPOTHESIS) and "the
device declares command `config_prtouch_pres` with this exact signature" (a FACT).

> **What the dictionary does *not* tell you.** Authority has limits, and the deliverable
> is careful about one in particular: the dictionary proves a command is *present* in the
> firmware, not which MCU *owns* it. The full prtouch command set is compiled into **both**
> GD32 images, so *"presence ≠ ownership"* (`deliverables/prtouch_v3.md:139`). Ownership
> is settled by a *different* source — the host config's pin bindings (`nozzle_mcu:` vs.
> the unprefixed main MCU). The dictionary confirms the *vocabulary*; the config assigns
> the *speaker*. Keep the two questions separate.

---

## 7. Recreate-anywhere recipe

The Klipper specifics change; the move — *find the runtime's self-describing table and
read it* — does not.

1. **Identify the runtime and ask: does it introspect itself?** If a host ever asks the
   target "what do you support?" and gets a structured answer, that answer is baked in
   somewhere. Klipper → `identify` → zlib JSON dict. Others: USB devices ship **descriptor
   tables**; many RPC servers expose a **reflection/schema** endpoint whose schema is
   embedded; protobuf binaries can carry **`FileDescriptorProto`** self-descriptions;
   SQLite files begin with the literal header **`SQLite format 3\0`**; PNG/ELF/PE all
   start with fixed magic.
2. **Recognize the table by structure, not by code.** Pick the cheapest invariant: a
   compressed-stream magic (`0x78 9C/DA/01` for zlib, `1F 8B` for gzip, `28 B5 2F FD` for
   zstd, `42 5A 68` "BZh" for bzip2), a file/section magic, or a fixed header. Scan every
   offset for it (§4 Landmark 1).
3. **Decode/inflate, then *validate*.** Don't trust that decompression succeeding means
   you found the thing — gate on a structural test (§4 Landmark 3): minimum size **and** a
   content signature (`starts with '{'`, contains a known key). A coincidental magic
   inflates to garbage that fails the gate.
4. **Read the tables and record the wire-level facts** the higher layers can't give you:
   integer tags/opcodes, exact field types and widths, enum bases, error-id maps.
5. **Cross-check against the other feeder classes.** Match the table's names against the
   host idiom (Chapter 8), the disassembly, or upstream source. Agreement → CONFIRMED;
   disagreement → you've found a bug or a stale name, which is *also* a finding.

**What changes off-target.** A *truncated* blob (carved from a larger image) won't have a
valid trailing checksum — use the raw-DEFLATE fallback (§4 Landmark 2) or the format's
streaming decoder. **Endianness/word-size** affects how you read the table's *binary*
forms (USB descriptors, protobuf), though Klipper's dict is text so it's immune. A
**different compressor** means a different 2-byte (or 4-byte) magic in step 2. And some
runtimes store the table *uncompressed* — then there's no inflate step, just the magic
scan and the validation gate.

---

## 8. Pitfalls

- **`zlib.decompress` succeeded → I'm done.** No. Decompression succeeding only means the
  bytes were a valid stream; *anything* could compress to *something*. Without the §4
  Landmark-3 gate (`len > 200` **and** `'{'`/`commands`), you'll "find" the first random
  `0x78 9C` in the image and write out garbage. Symptom: a tiny or non-JSON output file.
  Fix: keep the validation gate; the dictionary is multiple KB and is JSON.
- **Stopping at the first `0x78 9C` that throws.** A coincidental magic raises
  `zlib.error`; if your loop *aborts* on the first exception instead of `continue`-ing,
  you'll never reach the real dictionary later in the file. Symptom: "No dictionary
  found" on a firmware that clearly has one. Fix: `continue` on `zlib.error` (the script
  does), don't `break`/raise.
- **Trusting the host name without the chip.** The `prtouch_` names *look* like MCU
  commands, but per `CLAUDE.md`'s naming note the host may alias or keep stale names.
  Treating a host-only name as confirmed protocol is a single-source claim. Symptom: a
  command in your spec the firmware doesn't actually register. Fix: confirm every command
  against the dictionary's `commands{}` keys (this whole chapter).
- **Confusing presence with ownership.** Because both MCUs compile the full command set
  (`deliverables/prtouch_v3.md:139`), finding `start_prtouch_step` in the *nozzle* dict
  does **not** mean the nozzle MCU drives the steppers. Symptom: you assign hardware to
  the wrong board. Fix: ownership comes from the host config's pin prefixes, not the dict.
- **Reading the wrong MCU's dictionary.** The K2 Plus has at least two GD32 firmwares;
  `[NOZ]` (`gd32f303xb`) and `[MCU]` (`gd32f303xe`) differ in their `config.MCU` string.
  Symptom: a `CLOCK_FREQ`/`MCU` that doesn't match the board you think you're on. Fix:
  read the `config{}` block first and confirm `MCU` before trusting anything else (and
  keep the filename honest, e.g. `noz_mcu_F008`).
- **Misreading the wire-type codes.** `%c` is **one byte**, not a C `char*`; `%u` is a
  *variable-length* varuint, not a fixed 32-bit field; `%.*s`/`%*s` are length-prefixed.
  Symptom: a byte-count for a command that doesn't match the wire. Fix: treat the format
  letters as Klipper's varint encoding, not C `printf` semantics.

---

## 9. Exercise

You have `scripts/extract_klipper_dict.py` and a K2 Plus MCU `.bin` (any of the firmware
binaries pulled into `binaries/`; if you only have the inflated JSON, read it directly as
`evidence/2026-05-28_noz_mcu_F008.dict.json`).

1. **Run the extractor.** `py -3 scripts/extract_klipper_dict.py <mcu>.bin out.json` and
   record the receipt line it prints — the offset (`FOUND zlib dict at offset 0x… ->
   N bytes inflated`). Note the offset is wherever in the image the blob happened to land;
   the magic scan didn't need to know it in advance.
2. **Find the load-cell command family** in `out.json`'s `commands` object and **write
   down `config_prtouch_pres`'s full parameter list** with each field's wire type. (Answer
   to check against: `oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u`, tag `49`.) Then do
   the same for `start_prtouch_pres` and note which fields are signed (`%i`) and why.
3. **Confirm the platform.** Locate the `config{}` block, read `CLOCK_FREQ` and the `MCU`
   part string, and cross-check **both** against `CLAUDE.md`'s stack facts ("separate
   GD32F303 parts (120 MHz)"). State the conversion you'd use to turn an `acq_tick` value
   into milliseconds (divide by `CLOCK_FREQ`).
4. **State the evidence outcome.** Per the Chapter-1 rule: name the **two independent
   sources** that now agree on the load-cell protocol (the host idiom from Chapter 8 =
   feeder class ③, and the MCU dictionary you just read = feeder class ②), and explain in
   one sentence why their agreement makes the signature `CONFIRMED` rather than a
   HYPOTHESIS.
5. **(Stretch.)** Decode one `static_string_id` you might see at runtime: find
   `"noz0 ADC out of range"`'s id (`30`) and explain how a `shutdown … static_string_id=30`
   in `klippy.log` would map back to that string via this table.

> **Checkpoint.** You can now pull a runtime's self-describing table out of a binary by
> recognizing its compressed-stream magic, inflate-and-validate it, and read the device's
> own command/response/config/enumeration tables as the highest-authority readable
> protocol source — and you can state the general procedure for USB descriptors, protobuf
> self-descriptions, or any reflection-bearing runtime. With the host idiom (Ch. 8) and
> the MCU dictionary (this chapter) now agreeing, the prtouch protocol vocabulary is
> CONFIRMED; what remains is reading the *binary* side of it in depth — Volume 201 opens
> the GD32 `.o` and decodes the CS1237 register protocol the dictionary only names.
