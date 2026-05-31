> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 4 — The MCU side: the Klipper dictionary and the CS1237 protocol

The host Python gave you command *names*. Now you go to the microcontroller side to
see what those commands actually do, and to pin down the hardware. Two tools matter
here: the **Klipper data dictionary** (a gift — Klipper ships its own protocol
description) and the **CS1237 datasheet** (the second source you triangulate against).

## The Klipper data dictionary: the protocol, handed to you

Klipper's host learns the MCU's command set at runtime from a compressed JSON
"data dictionary" baked into the MCU build. If you can get it (from the build output,
or dumped from the running printer), you get the *entire* command vocabulary with
parameter types — for free, no disassembly. The dict is stored **zlib-compressed**
inside the MCU firmware; `scripts/extract_klipper_dict.py` scans for the zlib header,
inflates it, and prints the JSON. On the K2 Plus nozzle MCU
(`noz0_…`, a `gd32f303xb`) the subsystem's real commands are:

```
config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u
start_prtouch_pres  oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c \
                    ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u
resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c \
                     ticks=%.*s datas=%.*s        # the bulk sample stream (res" + "ault [sic])
stop_prtouch_pres   oid=%c sta_swap=%c
# ...and an apax family for pressure-advance tuning:
start_prtouch_apax   oid=%c cfg_regs=%c acq_tick=%u
resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s
```

> **CORRECTION (the golden rule biting back).** An earlier draft of this chapter
> listed the commands as `config_cs1237` / `query_cs1237` / `cs1237_data` and called
> them "confirmed from the chip's own self-description." **That was wrong** — those
> are the names *my mainline port* invented (modeled on Klipper's `hx71x` sensor),
> not Creality's. Pulling the *actual* dict (above) shows Creality never exposed a
> generic "cs1237" sensor at all; the CS1237 is baked directly into the
> `prtouch_pres` command family. This is precisely the anti-pattern from Chapter 0:
> *mirroring your own re-implementation back as if you'd derived it from the binary.*
> Ground truth — the dict — is what caught it.

Two things this real dict *does* confirm, each now multi-sourced:

- **`cfg_regs=%c`** in `start_prtouch_pres`/`start_prtouch_apax` is the CS1237 config
  byte whose bit layout we corrected below. The bench value `pres_cfg_regs=60` is
  literally this parameter. (Decompiled host + bench log + MCU command signature = 3
  sources.)
- **`resault_prtouch_apax … ticks=… datas=… espds=…`** is a *three*-stream result:
  MCU ticks, load-cell samples, and **extruder speeds**. That is exactly what
  `PrtouchApax._handle_resault` unpacks on the host (Ch. 13) — host RE and MCU
  protocol agree.

A subtle gotcha: the prtouch command family is present in *both* the nozzle
(`gd32f303xb`) and main (`gd32f303xe`) dicts — same Klipper build flashed to both.
A command existing in a dict means the *firmware was built with that module*, not
that the sensor is wired to that chip. What actually binds the load cell to the
nozzle MCU is the **pin's MCU prefix in the host config** (`nozzle_mcu:…`),
cross-checked on hardware (Ch. 12).

## Finding the command handlers in the firmware

On the MCU, each command is registered with a `DECL_COMMAND(handler, "name ...")`
macro that, after compilation, leaves the command-name string in the binary next to
a pointer to its handler. So:

1. `strings` / Ghidra string search for `"start_prtouch_pres"`.
2. Find the xref to that string (it's in a command-descriptor table).
3. The adjacent function pointer is the handler. Decompile it.

That handler is where the **bit-bang protocol** lives — the actual clock/data
toggling that talks to the ADC.

## The CS1237 protocol (and how we know it's a CS1237, not an HX711)

Earlier Creality probes used the **HX711** ADC. The K2 Plus uses the **CS1237**.
They share the same 2-wire interface (one host clock, one bidirectional data line),
so it's easy to misidentify. Tell them apart by **how they're configured**:

| ADC trait | HX711 | CS1237 |
|---|---|---|
| Gain/rate config | gain set by *number of trailing clock pulses* | a **config register** written/read with opcodes |
| Register opcodes | none | write `0x65`, read `0x56` |
| Read length | 24 data + 1–3 gain clocks | **27 clocks** (24 data + status/config) |
| Config byte | n/a | `cfg_regs` byte (rate/gain/refo) |

The decompiled handler showing register opcodes `0x65`/`0x56` and a `cfg_regs` byte
is what confirms CS1237. The host config (`pres_use_hx711`) also reveals HX711 is
kept as a **build-time fallback** — both code paths exist.

## The config register — the byte we got wrong (and how hardware caught it)

The CS1237 config register packs four fields into one byte. The datasheet layout:

```
bit 6   : REFO    1 = enable internal reference output
bit 5:4 : SPEED   00=10Hz  01=40Hz  10=640Hz  11=1280Hz
bit 3:2 : PGA     00=1     01=2     10=64     11=128
bit 1:0 : CH      00=ChA
```

My first re-implementation shifted everything one bit too high (SPEED at [6:5], PGA
at [4:3]). It *looked* fine in isolation. Then we read three real `pres_cfg_regs`
values off the live printer: **60 (0x3C), 44 (0x2C), 56 (0x38)** for 1280/128,
640/128, 1280/64. Decode with the *correct* layout:

```
0x3C = 0011 1100 → SPEED=11(1280) PGA=11(128) ✓
0x2C = 0010 1100 → SPEED=10(640)  PGA=11(128) ✓
0x38 = 0011 1000 → SPEED=11(1280) PGA=10(64)  ✓
```

My buggy encoder would have produced `0x78` for 1280/128 — wrong rate *and* gain.
The fix is in `mainline_klipper/klippy/extras/cs1237.py`:

```python
_RATE_BITS = {10: 0, 40: 1, 640: 2, 1280: 3}
_GAIN_BITS = {1: 0,  2: 1, 64: 2, 128: 3}

def _encode_cfg(sample_rate, gain, refo_enabled=False):
    cfg = (_RATE_BITS[sample_rate] << 4) | (_GAIN_BITS[gain] << 2)
    if refo_enabled:
        cfg |= 0x40
    return cfg
```

**The lesson:** a single observed hardware value is worth more than any amount of
careful-looking code. Three of them turned a silent bug into a corrected, verified
encoder. This is the golden rule (Ch. 0) paying rent.

## Which MCU owns it?

The K2 Plus has a main-board MCU and a toolhead ("nozzle") MCU. The load cell is on
the **nozzle** board. In the host config the sensor pins are prefixed with the MCU
name (`nozzle_mcu:PB13`). Map command→MCU early, because the same command name can be
registered on more than one chip. (We confirm the UART device nodes on hardware in
Chapter 12.)

Next: [Chapter 5 — The wall: Cython `.so` and why you can't just decompile it](05_cython_so.md)
