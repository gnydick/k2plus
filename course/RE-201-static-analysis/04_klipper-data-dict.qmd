# RE 201 · Chapter 4 — The Gift Table: Klipper's Self-Describing Data Dictionary

> **Objective.** After this chapter you can locate and read a runtime's *own*
> machine-readable description of its interface, and from it recover a **complete
> command vocabulary with parameter types** — every command, every response, every
> field — **without disassembling a single instruction**. And you will have internalized
> the discipline that keeps that gift from lying to you: *"this command exists in this
> binary" is not "this hardware owns that command."* Presence proves the module was
> compiled in; **ownership** comes from a *second* source.

---

## 1. Concept

Chapter 1 taught you to read a binary's *container* — the ELF header, sections, and (when
the toolchain is kind) the symbol table — to learn what a binary *is*. This chapter is
about a different kind of generosity: some runtimes ship a **self-describing interface**.
Rather than hard-code the protocol on both ends of a wire, they embed a machine-readable
*description* of that protocol inside the build, so the two ends can agree at runtime.

When a runtime does this, the description is the single most valuable artifact you can
recover, because it hands you the interface *with its types*, already named, with zero
inference. This is the opposite end of the spectrum from the stripped PIE of RE 301:
there you scrape names out of relocation footprints; here the author handed you a JSON
file that names everything itself.

The transferable principle: **before you disassemble, ask whether the runtime keeps a
description of itself.** Many do, and for the same reason — host/device or
client/server version skew. The host must talk to whatever firmware happens to be
flashed, so the firmware *advertises* its command set at connect time:

- **Klipper** (our target) — a zlib-compressed JSON *data dictionary* baked into every
  MCU build; the host downloads it over the `identify` command and learns the protocol.
- **USB / HID** — descriptor tables the host reads at enumeration.
- **gRPC / Protobuf with reflection** — the server serves its own `.proto` schema.
- **D-Bus** — objects expose XML introspection of their methods and signals.
- **SNMP** — the MIB names every readable/writable OID.

Find that description, parse it, and you have the interface for free.

But the gift comes with a sharp edge, and it is the *whole second half* of this chapter.
A self-description tells you **what a build can do**, not **what a particular piece of
hardware is wired to do**. Klipper compiles the *same* firmware source for multiple
chips; the K2 Plus flashes a build to its main board MCU and another to its toolhead
("nozzle") MCU, and **both dictionaries advertise the load-cell command family** — even
though the load cell is physically on only one of them. Presence in a dict proves the
module was *compiled in*. Ownership — which chip actually drives the sensor — is decided
elsewhere, by the **host's pin-to-MCU binding** in `printer.cfg`. Conflate the two and
you will confidently wire your re-implementation to the wrong chip.

Our worked example is the K2 Plus prtouch_v3 load-cell probe. Chapter 1 read its MCU
*object* (`prtouch_v3.o`) container; this chapter reads the two *firmware* dictionaries
that object's code ends up inside — `evidence/2026-05-28_noz_mcu_F008.dict.json` (the
nozzle MCU, a `gd32f303xb`) and `evidence/2026-05-28_main_mcu_F008.dict.json` (the main
MCU, a `gd32f303xe`) — and resolves ownership against the host config.

---

## 2. Where the dictionary lives, and how to get it out

Klipper's data dictionary is `out/klipper.dict` in a build tree: a zlib-compressed JSON
blob the linker bakes into the firmware image so the MCU can serve it to the host in
response to the `identify` command. (You can see the very command that does it in the
dict itself: `"identify offset=%u count=%c":1` and the response
`"identify_response offset=%u data=%.*s":0` — see §3.) That means the dict is recoverable
two ways: from a build tree's `out/`, or **scanned straight out of a firmware `.bin`**.

The scan is mechanical because a zlib stream has a recognizable 2-byte header. Here is the
**actual extractor** used to produce the evidence files in this chapter,
`scripts/extract_klipper_dict.py` — pure stdlib, no dependencies. The scan loop, verbatim:

```python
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
```

*(verbatim, `scripts/extract_klipper_dict.py`)*

Three details make this robust and worth carrying off to other targets:

1. **The magic is a 2-byte zlib header, not a fixed string.** `0x78` is the zlib CMF
   byte (deflate, 32 KB window); the second byte is the FLG, which is `0x9C` for default
   compression, `0xDA` for best, `0x01` for none. The header file-comment records exactly
   this. You scan every offset for that pair — the dict is not at a fixed address.
2. **`zlib.decompress` is its own validator.** A *false* `0x78 0x9c` pair that isn't
   really a stream will raise `zlib.error` on the adler32 check; only a real stream
   inflates. The decompressor doubles as the filter — a recurring trick when you hunt
   compressed blobs by header.
3. **A content sniff disambiguates the survivor.** `txt[:1] == "{"` (or the substring
   `"commands"`) confirms you inflated *the dict* and not some other compressed resource.

Run it against the nozzle firmware image and it reports where it found the blob and how
big the JSON is, then writes the file (the header comment documents the invocation:
`extract_klipper_dict.py <input.bin> [out.json]`). The two `*.dict.json` evidence files
this chapter reads are that script's output, byte-for-byte.

> **The dict isn't only in the firmware.** A *running* Klipper host caches the dict it
> downloaded; on the K2 Plus you can also recover it from the build/`out` tree or from
> the host. The point is that you have several independent routes to the same JSON — which
> is itself a small triangulation: if the `.bin`-scanned dict and the host-served dict
> agree, the protocol you're about to read is the protocol the printer actually speaks.

---

## 3. What you are actually staring at — the dict's anatomy

The inflated dict is a single JSON object. Here is the **head** of the real nozzle-MCU
dict, exactly as the extractor wrote it — the toolchain banner, then the start of the
`commands` map (the file is one long line; this is its opening span, with the elision
marked):

```json
{"build_versions":"gcc: (GNU Tools for Arm Embedded Processors 9-2019-q4-major) 9.2.1 20191025 (release) [ARM/arm-9-branch revision 277599] binutils: (GNU Tools for Arm Embedded Processors 9-2019-q4-major) 2.33.1.20191025","commands":{"allocate_oids count=%c":8,"buttons_ack oid=%c count=%c":68, /* …~70 more generic Klipper commands… */
```

*(verbatim opening of `evidence/2026-05-28_noz_mcu_F008.dict.json`; the full `commands`
map continues for ~80 entries)*

That `build_versions` string is the **same** GCC/binutils banner Chapter 1 read out of
`prtouch_v3.o`'s `.comment` section and DWARF producer (`GNU Tools for Arm Embedded
Processors 9-2019-q4-major … revision 277599`). Two independent artifacts — the MCU
*object* and the firmware *dict* — agree on the toolchain to the revision number. The
dict is a fourth witness to the provenance Chapter 1 triangulated.

The object has six top-level keys; four of them carry the entire protocol:

| key | what it holds | why you care |
|---|---|---|
| `commands` | `"name field=%fmt …": id` for every host→MCU command | **the request vocabulary, with types** |
| `responses` | `"name field=%fmt …": id` for every MCU→host message | **the reply vocabulary, with types** |
| `config` | `MCU`, `CLOCK_FREQ`, `INITIAL_PINS`, … | the build's identity and boot pin state |
| `enumerations` | `pin` map + `static_string_id` table + chip-type enums | symbol→number tables, incl. error strings |
| `output` / `version` | debug `output()` format strings; build version | ancillary |

### Landmark 1 — the `commands{}` map and the `%`-type code alphabet

Each command is a string key `"name p1=%c p2=%u …"` mapped to a small integer message
ID. The format codes after each `=` are the wire types — the same printf-ish alphabet
Klipper uses in `DECL_COMMAND`. Recovering the alphabet is the whole game, because it
turns a name into a *typed signature*. The prtouch family, pulled verbatim from the
nozzle dict's `commands` map:

```json
"config_prtouch_apax oid=%c oid_estp=%c":40,
"config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u":49,
"config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u":45,
"cont_prtouch_step oid=%c":41,
"read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c":46,
"read_prtouch_step oid=%c idx=%c len=%c":42,
"start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u":39,
"start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u":48,
"start_prtouch_step oid=%c aqc_tick=%u":44,
"stop_prtouch_apax oid=%c":38,
"stop_prtouch_pres oid=%c sta_swap=%c":47,
"stop_prtouch_step oid=%c":43,
```

*(verbatim, the twelve `*_prtouch_*` keys of the `commands` object in
`evidence/2026-05-28_noz_mcu_F008.dict.json`; non-prtouch commands between them elided)*

Read the type codes — this is the Rosetta stone:

- **`%c`** — one byte (`uint8`/`int8`). `oid` (object id), `ch` (channel), `len`,
  `cfg_regs`, the `ned_*` filter taps.
- **`%u`** — 32-bit unsigned, **VLQ-encoded** on the wire (Klipper varint). `swp_pin`,
  `clk_pin`, `sdo_pin`, `acq_tick`, `lmt_dead`.
- **`%i`** — 32-bit *signed* VLQ. `min_hold`, `max_hold`, `add_hold` — the trigger
  thresholds, which can be negative.
- **`%hu` / `%hi`** — 16-bit unsigned / signed (seen elsewhere in the dict, e.g.
  `queue_step … count=%hu add=%hi`).
- **`%.*s`** — a length-prefixed byte *blob* (this is the workhorse for bulk sample
  streams; it shows up in the responses below).
- **`%*s`** — a byte blob too, used by the generic `spi_send`/`debug_ping` commands.

So `start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c
ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u` is not a name — it is a
*decoded function prototype*: a 1-byte object id, a 1-byte CS1237 config register, a
32-bit acquisition tick, three filter taps, three signed 32-bit hold thresholds, and an
unsigned dead-time limit. You now know the start-of-acquisition call's exact argument
layout, in types, **without opening Ghidra**. Compare RE 301 ch.3, where recovering even
the *names* `self` and `params` for one function took a relocation-scanning script over
1,335 entries — here the entire 12-command protocol is simply *in the file*, typed.

The deliverable records this same family from the Creality source shim and notes it is
"identical in `[NOZ]`/`[MCU]` dicts" (`deliverables/prtouch_v3.md:108-126`) — a second
source for the signatures, and a flag we will cash in below.

### Landmark 2 — the `responses{}` map (`%.*s` bulk streams)

Responses are the same shape, with IDs that are often negative (Klipper marks
host-registered response handlers distinctly). The prtouch responses, verbatim:

```json
"ack_prtouch oid=%c err=%c expar0=%u expar1=%u":95,
"resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s":94,
"resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s":-30,
"resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s":-31,
"resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i":-32,
```

*(verbatim, the prtouch entries of the `responses` object in
`evidence/2026-05-28_noz_mcu_F008.dict.json`)*

Three things to read off this:

1. **`resault` is Creality's standing misspelling of "result"** — and it is *in the
   firmware*, not a transcription error. The deliverable flags exactly this
   (`deliverables/prtouch_v3.md:135`). When the binary spells something oddly,
   **preserve the spelling**; it is the true symbol and chasing the "correct" spelling
   finds nothing.
2. **The `%.*s` fields are the bulk sample channels.** `resault_prtouch_pres … ticks=%.*s
   datas=%.*s` carries two parallel length-prefixed blobs: MCU clock ticks and load-cell
   sample data (delta-compressed; the decode is a later chapter). `resault_prtouch_apax`
   carries **three** — `ticks`, `datas`, **and `espds`** (extruder speeds). That third
   stream is the entire reason the apax response exists, and the dict tells you so before
   you read any host code.
3. **The dict predicts the host handler.** `PrtouchApax._handle_resault` on the host
   unpacks exactly those three streams — the workflow notes confirm the host RE and the
   MCU dict agree field-for-field: "`resault_prtouch_apax … ticks=%.*s datas=%.*s
   espds=%.*s` → 3 parallel packed streams per channel: ticks, datas (load-cell
   pressure), espds (extruder speeds)"
   (`scratch/transcriptions/workflow_findings_2026-05-28.md:251-253`). Protocol and host
   implementation, two sources, one fact.

### Landmark 3 — the `config{}` block: the build's identity

This is the block that turns a generic protocol into *this specific chip*. The nozzle
dict's `config`, verbatim:

```json
"config":{"ADC_MAX":4095,"CLOCK_FREQ":120000000,"INITIAL_PINS":"!PB1,!PB3,!PB8,!PB15","MCU":"gd32f303xb","RECEIVE_WINDOW":192,"RESERVE_PINS_serial":"PA2,PA3","SERIAL_BAUD":230400,"STATS_SUMSQ_BASE":256,"STEPPER_BOTH_EDGE":1,"build_machine_uid":"Dec 20 202414:39:27"}
```

*(verbatim `config` object, `evidence/2026-05-28_noz_mcu_F008.dict.json`)*

- **`MCU":"gd32f303xb"`** — the chip this build targets. (Chapter 1's `prtouch_v3.o` was
  built `-mcpu=cortex-m4`; the GD32F303 is a Cortex-M4 part — consistent.) This single
  field is what will distinguish the two dicts in §4.
- **`CLOCK_FREQ":120000000`** — 120 MHz. This is the constant the host uses to convert
  the `%.*s` `ticks` blobs to seconds (`clock_to_print_time`), and it is the same 120 MHz
  the deliverable cites for the bit-bang timing of the CS1237 read
  (`deliverables/prtouch_v3.md:171`, "~5 ms @120 MHz"). The dict hands you the time base.
- **`INITIAL_PINS":"!PB1,!PB3,!PB8,!PB15"`** — GPIOs forced to a known state at boot
  (the leading `!` = active-low / inverted). This is a boot-time fingerprint of the
  *board*, and it is where the two dicts will differ even though their command sets do
  not — the first hint that ownership lives below the protocol layer.

### Landmark 4 — the `static_string_id` table, and a CS1237 breadcrumb

The `enumerations` block holds two kinds of table: a `pin` map (`"PA0":[0,16]` = pin port
PA0 is enum value 0, 16 pins in the bank) and a `static_string_id` table that maps every
interned firmware string to the small integer a `shutdown`/`is_shutdown` response carries
instead of the full text. Pulled from the nozzle dict (a representative slice, including
the one that matters):

```json
"static_string_id":{ /* … */ "Not a valid ADC pin":44,"Not an input pin":40, /* … */ "noz0 ADC out of range":30,"oids already allocated":9, /* … */ "watchdog initialize fail":39}
```

*(verbatim slice of `enumerations.static_string_id`, `evidence/2026-05-28_noz_mcu_F008.dict.json`;
the ~40 unrelated strings elided)*

`"noz0 ADC out of range":30` is the tell. The `noz0` prefix names the **nozzle** ADC
channel — a string that only the nozzle build carries — and an "ADC out of range" error
is exactly what a load-cell/ADC front end raises. It corroborates a second CS1237
breadcrumb the deliverable found in the host `.so` strings: `"The GPIO port of the ADC or
CS1237 must be specified."` (`deliverables/prtouch_v3.md:159`). Two independent string
sources, both pointing at an ADC on the nozzle channel. (Note we say *corroborates*, not
*proves ownership* — that distinction is §4. The string proves the nozzle build *knows
about* a nozzle ADC error; it is consistent with, but does not by itself establish, the
sensor being wired there.)

> **The golden-rule catch — what this dict already prevented.** The *previous* draft of
> the source-notes version of this chapter (`course/04_mcu_and_cs1237.md:30-39`) listed
> the commands as `config_cs1237` / `query_cs1237` / `cs1237_data` and called them
> "confirmed from the chip's own self-description." **That was wrong.** Those were the
> names the *mainline re-implementation* invented (modeled on Klipper's `hx71x` sensor),
> mirrored back as if derived from the binary. Pulling the *actual* dict — the twelve
> `*_prtouch_*` keys in Landmark 1 — shows Creality never exposed a generic "cs1237"
> sensor at all: the CS1237 is baked directly into the `prtouch_pres` command family
> (`cfg_regs=%c` *is* the CS1237 config byte). The dict is **ground truth**, and ground
> truth is what caught a single-source claim dressed up as multi-source. This is the same
> anti-fabrication rule from RE 101: never mirror your own re-implementation back as if
> you'd derived it from the target.

---

## 4. The whole point — presence is not ownership

Now the second source. The nozzle dict above advertises all twelve `*_prtouch_*` commands.
So does the **main** MCU dict. Here is the main dict's prtouch command slice, verbatim —
read it next to Landmark 1 and look for a difference:

```json
"config_prtouch_apax oid=%c oid_estp=%c":40,
"config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u":49,
"config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u":45,
"cont_prtouch_step oid=%c":41,
"read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c":46,
"read_prtouch_step oid=%c idx=%c len=%c":42,
"start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u":39,
"start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u":48,
"start_prtouch_step oid=%c aqc_tick=%u":44,
"stop_prtouch_apax oid=%c":38,
"stop_prtouch_pres oid=%c sta_swap=%c":47,
"stop_prtouch_step oid=%c":43,
```

*(verbatim, the twelve `*_prtouch_*` keys of the `commands` object in
`evidence/2026-05-28_main_mcu_F008.dict.json`)*

**They are byte-for-byte identical** to the nozzle dict's twelve commands — same names,
same field orders, same `%`-types, **same message IDs** (`config_prtouch_pres` is `49` in
both; `start_prtouch_pres` is `48` in both). The responses match too: the main dict
carries `"resault_prtouch_apax … ticks=%.*s datas=%.*s espds=%.*s":94` and the rest, with
the same IDs. The same Klipper source was built for both chips, so both firmwares
*contain* the load-cell command handlers.

If you stopped at "the dict has `start_prtouch_pres`, therefore the CS1237 is on this
chip," you'd conclude the load cell is on **both** the nozzle and the main MCU. It is
not. The dict proves the *module was compiled in*, nothing more.

Where the two dicts *do* diverge is exactly in the identity block — and these differences
are the trail to ownership:

```json
/* noz dict config:  */ "INITIAL_PINS":"!PB1,!PB3,!PB8,!PB15","MCU":"gd32f303xb"
/* main dict config: */ "INITIAL_PINS":"!PB1,!PB2,!PB3,!PB4,!PA0,PB0,PA12,!PC8,!PC12","MCU":"gd32f303xe"
```

*(verbatim `config` fragments — left: `evidence/2026-05-28_noz_mcu_F008.dict.json`;
right: `evidence/2026-05-28_main_mcu_F008.dict.json`)*

- **`MCU` differs:** `gd32f303xb` (nozzle) vs `gd32f303xe` (main) — the `xb` and `xe`
  suffixes are different flash sizes of the same GD32F303 family. Two distinct builds for
  two distinct boards.
- **`INITIAL_PINS` differs:** the nozzle board forces four pins at boot; the main board
  forces nine. Different boards, different boot pin state.
- **The `static_string_id` ADC error differs:** the nozzle dict has `"noz0 ADC out of
  range":30`; the main dict has `"mcu0 ADC out of range":30`
  (`evidence/2026-05-28_main_mcu_F008.dict.json`). Same slot, board-specific channel
  name — `noz0` vs `mcu0`.

These distinguish the *boards*, but none of them tells you which board the **load cell**
is wired to. The command set is identical; the chip IDs differ but don't bind a sensor.
**The dict alone cannot resolve ownership.** You need a second source, and it is not in
the firmware at all — it is in the **host config**, where every pin is prefixed with the
*name of the MCU it lives on*.

The K2 Plus `[prtouch_v3]` section binds the pressure (load-cell) pins like this:

```ini
step_swap_pin: !PC7                       # main MCU
pres_swap_pin: nozzle_mcu:PA15            # NOZZLE MCU
pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14   # clk + sdo (2-wire), NOZZLE MCU
```

*(verbatim, the active `[prtouch_v3]` config as transcribed in
`scratch/prtouch_python_notes.md:92-94`, from `rootfs/.../config/F008/printer.cfg`)*

There it is. `pres_cs0_pin` — the CS1237 clock and data lines — is **`nozzle_mcu:PB13,
nozzle_mcu:PB14`**. The `nozzle_mcu:` prefix is the host telling Klipper "these pins are
on the chip I named `nozzle_mcu`." When the host configures the `config_prtouch_pres`
object, it sends that command **to the nozzle MCU**, because that's where the pins are.
The `step` object, by contrast, uses `step_swap_pin: !PC7` with **no** MCU prefix — it
binds to the main MCU. The deliverable states the rule directly: "The full command set is
compiled into BOTH GD32 firmwares (`[NOZ]` ≈ `[MCU]`), so *presence ≠ ownership*. The
host binds each object to an MCU via its config pins"
(`deliverables/prtouch_v3.md:139-143`).

So the resolution is two-source and clean:

| question | source | answer |
|---|---|---|
| Does the firmware *contain* the CS1237 command handlers? | the dict (`commands{}`) | **Yes — in both builds.** Proves *compiled in*, not *owned*. |
| Which chip *drives* the CS1237? | host config pin prefix (`pres_cs0_pin: nozzle_mcu:…`) | **The nozzle MCU.** This is *ownership*. |

The dict gives you the vocabulary; the config gives you the wiring. Mistake the first for
the second and your re-implementation talks to the wrong silicon.

---

## 5. Diagram — presence in two dicts vs ownership from one config line

```{mermaid}
flowchart TB
  subgraph NOZ["noz dict — evidence/2026-05-28_noz_mcu_F008.dict.json"]
    direction TB
    NMCU["config.MCU = gd32f303xb<br/>CLOCK_FREQ 120000000<br/>INITIAL_PINS !PB1,!PB3,!PB8,!PB15<br/>static_string_id 'noz0 ADC out of range':30"]
    NCMD["commands{}: ALL 12 prtouch_*<br/>config/start/stop/read_prtouch_pres (49/48/47/46)<br/>…_step  …_apax"]
    NRSP["responses{}: resault_prtouch_pres (-30)<br/>resault_prtouch_apax ticks/datas/espds (94)"]
  end
  subgraph MAIN["main dict — evidence/2026-05-28_main_mcu_F008.dict.json"]
    direction TB
    MMCU["config.MCU = gd32f303xe<br/>CLOCK_FREQ 120000000<br/>INITIAL_PINS !PB1,!PB2,!PB3,!PB4,!PA0,PB0,PA12,!PC8,!PC12<br/>static_string_id 'mcu0 ADC out of range':30"]
    MCMD["commands{}: ALL 12 prtouch_*<br/>SAME names, SAME ids (49/48/47/46)<br/>…_step  …_apax"]
    MRSP["responses{}: resault_prtouch_pres (-30)<br/>resault_prtouch_apax ticks/datas/espds (94)"]
  end

  NCMD === |"IDENTICAL command set<br/>(presence, not ownership)"| MCMD
  NRSP === MRSP

  CFG["host printer.cfg [prtouch_v3]<br/><b>pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14</b><br/>(CS1237 clk + sdo)<br/>step_swap_pin: !PC7  (no prefix → main MCU)"]

  CFG -->|"'nozzle_mcu:' prefix ⇒ pres object<br/>bound to the nozzle MCU"| NMCU
  CFG -.->|"no prefix ⇒ step object<br/>bound to the main MCU"| MMCU

  VERDICT["OWNERSHIP: CS1237 load cell → nozzle MCU (gd32f303xb)<br/>resolved by the config pin prefix, NOT by dict presence"]
  CFG --> VERDICT
```

The figure encodes the lesson: the two `commands{}`/`responses{}` boxes are *equal* (the
double bars) — the dict cannot tell the chips apart on the prtouch protocol. The single
arrow that *does* assign the load cell is the host config's `nozzle_mcu:` pin prefix.
Presence is symmetric across both dicts; ownership is decided by one config line.

---

## 6. Recreate-anywhere recipe

The table changes per runtime; the *moves* — find it, parse it, then refuse to over-read
it — do not.

1. **Ask whether the runtime self-describes.** Before disassembling, check for a baked-in
   interface description. Klipper → `out/klipper.dict` (zlib JSON). USB/HID → descriptors.
   gRPC → server reflection / embedded `FileDescriptorProto`. D-Bus → introspection XML.
   .NET → metadata streams. SNMP → the MIB. The question "does this thing describe itself?"
   is free and frequently pays the whole protocol.
2. **Recover the blob.** From a build/`out` tree if you have it; otherwise scan the
   firmware image for the container's signature. For zlib it's the `0x78 {0x9c|0xda|0x01}`
   header (§2), and the decompressor doubles as the validator. For other containers, scan
   for *their* magic (gzip `1f 8b`, protobuf has no magic — look for the descriptor's
   field tags, etc.).
3. **Parse it into typed signatures.** Build the type-code legend once (`%c`=byte,
   `%u`/`%i`=32-bit VLQ unsigned/signed, `%hu`/`%hi`=16-bit, `%.*s`/`%*s`=length-prefixed
   blob). Now every command/response name is a prototype.
4. **Diff every build you have.** If the same image ships to multiple targets, pull *each*
   target's description and diff. Identical command sets across builds is the **presence**
   signal — and the trap.
5. **Resolve ownership from a second source.** The description says *can*; ownership says
   *is wired to*. For Klipper that second source is the host's pin-to-MCU binding
   (`name_mcu:PIN` in `printer.cfg`). For other stacks it's the equivalent runtime
   configuration (a USB topology, a service registry, a device tree). **Never let
   presence-in-a-description stand in for ownership.**
6. **Preserve odd spellings and prefixes verbatim** (`resault`, `noz0`/`mcu0`). They are
   the real symbols; "correcting" them loses your grep target.

What changes off-target: a different runtime means a different container in step 2 and a
different type alphabet in step 3; a *single*-target firmware skips step 4 (no diff to
make) but step 5 still applies — even one build can compile in a module for hardware that
isn't populated. Big-endian/64-bit don't matter here because the dict is text, but the
*streams it describes* (`%.*s`) inherit the MCU's endianness when you finally decode them.

---

## 7. Pitfalls

- **Presence read as ownership.** The headline trap. Symptom: "command X is in this
  dict, so chip X owns sensor X" — then your re-implementation sends `start_prtouch_pres`
  to the main MCU and reads nothing. Fix: ownership is the host's pin prefix
  (`pres_cs0_pin: nozzle_mcu:…`), cross-checked on hardware; dict presence only proves
  the module compiled in (`deliverables/prtouch_v3.md:139-143`).
- **Mirroring your own port back as "derived from the binary."** The golden-rule catch
  of §3: the invented `config_cs1237`/`query_cs1237` names were a re-implementation
  artifact, not Creality's; only pulling the real dict (the `*_prtouch_*` keys) exposed
  it (`course/04_mcu_and_cs1237.md:30-39`). Fix: a name is "from the binary" only if you
  can point at the byte offset it came out of — here, the dict's `commands{}` map.
- **"Correcting" the binary's spelling.** `resault` is the firmware's spelling
  (`deliverables/prtouch_v3.md:135`); searching for `result_prtouch_*` finds nothing. Fix:
  grep the symbol the binary actually carries.
- **Trusting message IDs as cross-build stable in general.** Here `config_prtouch_pres`
  is `49` in *both* dicts — but that's because it's the *same source build* for both
  chips. Across *different firmware versions* the IDs are assigned at build time and can
  shift; the host downloads the dict precisely so it never hard-codes them. Fix: treat
  the integer ID as build-local; the *name+signature* is the stable contract.
- **Assuming the `config` clock applies to the streams you'll decode.** `CLOCK_FREQ` is
  the MCU time base for the `ticks` blobs; it does **not** describe the `datas`
  load-cell samples' units. Fix: the dict types a `%.*s` field as "a blob," not as
  "ADC counts in unit U" — that semantics is in the handler, a later chapter.
- **Stopping at the firmware copy of the dict.** If the firmware-scanned dict and the
  host-served dict ever disagree, you have a version-skew bug (or pulled the wrong
  `.bin`). Fix: cross-check the two routes; agreement is a free triangulation, as in §2.

---

## 8. Exercise

You have both dictionaries: `evidence/2026-05-28_main_mcu_F008.dict.json` and
`evidence/2026-05-28_noz_mcu_F008.dict.json`, plus the host config line in
`scratch/prtouch_python_notes.md:92-94`.

1. **Confirm presence is symmetric.** Extract the twelve `*_prtouch_*` keys from each dict
   (e.g. `py -3 -c "import json,sys; d=json.load(open(sys.argv[1]));
   print('\n'.join(sorted(k for k in d['commands'] if 'prtouch' in k)))"` on each file) and
   diff the two lists. Confirm **all twelve match name-for-name and id-for-id**, and that
   the four `resault_prtouch_*`/`ack_prtouch` responses match too. State in one line what
   that symmetry does — and does **not** — prove.
2. **Find the two identity differences.** Print `config.MCU` and `config.INITIAL_PINS`
   from each dict. Confirm `gd32f303xb` vs `gd32f303xe` and the differing `INITIAL_PINS`.
   Then find the one-word difference in `enumerations.static_string_id` (the `…0 ADC out
   of range` entry — `noz0` vs `mcu0`). Note that all three distinguish the *boards* but
   none assigns the *sensor*.
3. **Resolve ownership, and write the two sentences.** Now state, in exactly one sentence
   each:
   - **(a)** what the dicts *alone* prove about CS1237 ownership (answer: that the
     load-cell command family is *compiled into both* builds — i.e. nothing about which
     chip drives the sensor);
   - **(b)** which second source resolves it and from which file (answer: the host config
     line `pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14` in the active
     `[prtouch_v3]` section — transcribed at `scratch/prtouch_python_notes.md:94`, from
     `rootfs/.../config/F008/printer.cfg` — whose `nozzle_mcu:` prefix binds the CS1237 to
     the nozzle MCU).
4. **Type a command from scratch.** Take `start_prtouch_pres` and, using only the `%`-code
   legend from §3, write out its full argument list with each field's wire type and width.
   Check it against the deliverable's signature transcription
   (`deliverables/prtouch_v3.md:114-115`) — confirm you derived the same prototype the
   project did, from the dict alone.
5. **Generalize.** Pick any self-describing runtime on your machine — a `.proto` served by
   a gRPC reflection endpoint, a USB device's descriptors (`lsusb -v`), or a D-Bus
   service's introspection XML — and recover its full method/field list *without
   disassembly*. Then identify the *second* source that would tell you whether a described
   capability is actually wired/populated on *your* device, and argue why the description
   alone can't.

> **Checkpoint:** you can now find a runtime's self-description, scan it out of a firmware
> image, parse its commands and responses into typed prototypes, and — critically —
> resist the trap of reading presence as ownership, resolving the latter from the host's
> pin-to-MCU binding. The next chapter (Ch. 5) bridges a command *name* from this very dict
> through its embedded `.rodata` string and the `DECL_COMMAND`/`ctr` descriptor table to the
> *exact* handler function, then reads that handler's arg-parse prologue as an independent
> second source for the same protocol — recovering the argument layout straight from the
> bytes, dictionary or no dictionary.
