# RE 101 · Chapter 5 — File-Type Triage: The Fork in the Road

> **Objective.** After this chapter you can run `file` (and a header peek) on *every*
> artifact you pulled out of a firmware image, and route each one — with confidence — to
> the correct tool: a **bytecode decompiler** for `.pyc`, a **disassembler/decompiler**
> (Ghidra) for native ELF, or a **custom parser** for a raw `.bin` with no headers. You
> will learn to treat the *type* as the fork in the road, never the *name*, because the
> single most common multi-hour waste in RE is feeding the wrong tool an artifact whose
> extension lied to you.

---

## 1. Concept — classify before you tool

Chapter 3 unpacked the image into a tree of files on your disk: an unpacked rootfs, a
couple of MCU binaries, a pile of Klipper extensions. Chapter 4 oriented you in the rootfs
(OS / interpreter / CPU). This chapter is the gate between "I have a file" and "I have
opened a tool on it." It is one decision, made once per artifact, and it determines
everything after:

> **Identify the *type* of every artifact before choosing a tool.** The type — not the
> name, not the extension, not the directory it lives in — decides whether you reach for a
> bytecode decompiler, a disassembler, or a hand-written parser.

The reason this gets its own chapter is that the type is *not obvious from the name*, and
the failure mode is silent and expensive. There are four shapes you will meet constantly,
and each has a name-trap:

| Shape | What it really is | The trap |
|---|---|---|
| **Bytecode** (`.pyc`) | a serialized code object for a *specific* interpreter version | looks like "compiled Python," and it is — but the *version tag* in the header is load-bearing; the wrong decompiler version fails or silently mis-decodes |
| **Native shared object** (`.so`, often `*.cpython-3x.so`) | an ELF library of machine code | the name contains `cpython` and `39`, so it *looks* like Python — it is **native ARM ELF**, and no bytecode tool will ever touch it |
| **Relocatable object** (`.o`) | one ELF compilation unit, pre-link, often with debug info | looks "the same kind of thing" as the `.so` (both ELF) — but it is *unlinked*, may be *unstripped*, and its symbols are a gift you must not waste |
| **Raw binary** (`.bin`) | a flat image with **no headers at all** | looks like a file you can `file`; `file` shrugs (`data`) because there is no magic, no sections, and no load address — you must supply that yourself |

The discipline is mechanical and cheap: `file` plus a **header peek** (the first 16–20
bytes) tells you which of the four you hold, and that answer routes the artifact. The
project charter states the rule for *this* family of files directly — it is the
"Compiled-only modules" pattern, verbatim from `CLAUDE.md:143`:

```text
- **Compiled-only modules**: Creality ships some modules compiled, in TWO distinct forms — do not confuse them. (a) Python bytecode `.pyc`: decompile with `uncompyle6` (Py2.7) / `decompyle3` (Py3). (b) **Cython native `.cpython-3x.so`** (e.g. `prtouch_v3_wrapper.cpython-39.so`, `box_wrapper`): these are stripped ARM ELF shared objects, NOT bytecode — `uncompyle6`/`decompyle3` do NOT apply; use `strings` + Ghidra, and recover gcode/config/MCU-command names from the embedded literals. The K2 Plus host interpreter is **Python 3.9**. Note the interpreter version and the file type (`file *.so`) before choosing a tool.
```

Read that last sentence as the chapter's marching order: **"Note the interpreter version
and the file type (`file *.so`) before choosing a tool."** Everything below is the
mechanism that makes that one sentence reliable.

Source note 02 (`course/02_getting_artifacts.md`) already showed the fork as a one-liner;
here is the relevant span verbatim from `course/02_getting_artifacts.md:56-79`, because it
sets up the exact decision tree we are going to make rigorous and then generalize:

```text
Identify the *type* of each before choosing a tool:

```bash
file rootfs/.../prtouch_v3_wrapper.cpython-39.so
# ELF 32-bit LSB shared object, ARM  -> a native library, NOT Python bytecode
```

This single `file` command is the fork in the road:
- `.pyc` → Python bytecode → decompile with `decompyle3` (Py3.9) / `uncompyle6` (≤3.8).
- `.cpython-3x.so` → **native ELF** → `decompyle3` does **not** apply; this is a
  Ghidra/`strings` job (Chapters 5+).

## Pull out the MCU firmware too

The MCU binaries (`.bin`/`.o`/`.elf`) go into `binaries/` for Ghidra. Confirm
architecture and whether you got lucky with an ELF (symbols!) vs a raw `.bin`:

```bash
file binaries/*.o binaries/*.bin
arm-none-eabi-readelf -h binaries/<x>.o    # if ELF
```

(Here we have `binaries/prtouch_v3.o` for the MCU side and
`binaries/prtouch_v3_wrapper.cpython-39.so` for the host side.)
```

That excerpt is the *summary*. This chapter is the *proof*: we run `file` on every real
artifact, peek at the bytes that justify each verdict, and build the routing table the
rest of the volume (and 201, 301, 401) depends on.

---

## 2. The nine artifacts on the table

Before we triage, look at what Chapter 3's unpacking actually pulled out of the K2 Plus
rootfs. The prtouch subsystem ships in **three generations** (`v1` — confusingly the file
is just `prtouch`, plus `v2`, `v3`), and **each generation exists in three forms**. That
is a 3×3 grid — nine files — and it is the perfect triage drill because every cell is a
*different type* you must route differently. Here is the directory, real bytes and dates,
from a plain listing (`ls -la`, grepped to the prtouch family):

```text
-rw-r--r-- 1 ...   46664 Dec 10 19:08 prtouch.py
-rw-r--r-- 1 ...   31110 Dec 10 19:08 prtouch.pyc
-rw-r--r-- 1 ... 1097640 Dec 10 19:08 prtouch_v1_wrapper.cpython-39.so
-rw-r--r-- 1 ...    1336 Dec 10 19:08 prtouch_v2.py
-rw-r--r-- 1 ...     581 Dec 10 19:08 prtouch_v2.pyc
-rw-r--r-- 1 ... 1069428 Dec 10 19:08 prtouch_v2_wrapper.cpython-39.so
-rw-r--r-- 1 ...     631 Dec 10 19:08 prtouch_v3.py
-rw-r--r-- 1 ...     466 Dec 10 19:08 prtouch_v3.pyc
-rw-r--r-- 1 ... 1298608 Dec 10 19:08 prtouch_v3_wrapper.cpython-39.so
```

Lay the nine cells out as the grid the task names — `{prtouch, prtouch_v2, prtouch_v3}` ×
`{.py, .pyc, _wrapper.cpython-39.so}`:

| generation | `.py` (loader) | `.pyc` (bytecode) | `_wrapper.cpython-39.so` (logic) |
|---|---|---|---|
| v1 (`prtouch`) | `prtouch.py` 46 664 B | `prtouch.pyc` 31 110 B | `prtouch_v1_wrapper…so` 1 097 640 B |
| v2 | `prtouch_v2.py` 1 336 B | `prtouch_v2.pyc` 581 B | `prtouch_v2_wrapper…so` 1 069 428 B |
| v3 | `prtouch_v3.py` 631 B | `prtouch_v3.pyc` 466 B | `prtouch_v3_wrapper…so` 1 298 608 B |

Two things jump out of the *sizes alone*, and they preview the routing decisions:

- The `.so` files are **~1 MB each** — a thousand times the size of the `.py`/`.pyc` in
  their row (for v2/v3). That mass is the actual implementation: machine code, the Cython
  runtime glue, and the interned-string tables Volume 301 reads. **The logic lives in the
  `.so`.**
- For **v1**, the `.py` is itself large (46 KB) and the `.pyc` is large (31 KB), because
  v1's logic *was* shipped in readable Python (`prtouch.py` is the source-level prior the
  deliverable leans on). For **v2/v3**, the `.py` shrank to a 1 KB / 0.6 KB *shim* — the
  logic moved into the `.so`. Same names, different generations, **different center of
  gravity**. This is exactly why you triage every file rather than assuming "the v3 row
  works like the v1 row."

The deliverable states this generational shift as fact (`deliverables/prtouch_v3.md:616-621`):

```text
   - `prtouch_v2.py` (26 lines) and `prtouch_v3.py` (18 lines) are thin loader shims
     — all v2/v3 logic lives in their `.so` wrappers, which were Cython-compiled from
     similarly-shaped Python source that Creality did NOT ship.
   - `prtouch.pyc` / `prtouch_v2.pyc` / `prtouch_v3.pyc` are bytecode duplicates of
     their `.py` companions (sizes ~match); no extra information would come from
     decompiling them with `decompyle3`.
```

That second sentence is a *triage conclusion you can only reach by typing the files*: the
`.pyc` is a bytecode duplicate of the readable `.py`, so even though `.pyc` is "compiled"
and looks like a prize, it carries **no extra information**. The prize is the `.so`. We'll
prove the type of each before we trust that conclusion.

---

## 3. Worked example — run `file` on all four representative types

We don't need all nine to learn the move; we need one of each *type* plus the two ELF
cousins that are easy to confuse. So the representative set is: the host `.so`, the v3
`.pyc`, the v3 `.py` loader, and the MCU `.o`. Here is `file` on each, verbatim:

```text
$ file rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so
rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so: ELF 32-bit LSB shared object, ARM, EABI5 version 1 (SYSV), dynamically linked, stripped

$ file rootfs/usr/share/klipper/klippy/extras/prtouch_v3.pyc
rootfs/usr/share/klipper/klippy/extras/prtouch_v3.pyc: Byte-compiled Python module for CPython 3.9, hash-based, check-source flag set, hash: 0x298962c3b2bd43bc

$ file rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py
rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py: Python script, ASCII text executable, with CRLF line terminators

$ file binaries/prtouch_v3.o
binaries/prtouch_v3.o: ELF 32-bit LSB relocatable, ARM, EABI5 version 1 (SYSV), with debug_info, not stripped
```

Four files, four completely different verdicts — and **every word matters**. Walk them:

**Artifact 1 — the host `.so` (`ELF 32-bit LSB shared object, ARM … stripped`).** This is
the decisive classification of the whole chapter. The name screams Python:
`prtouch_v3_wrapper`**`.cpython-39`**`.so`. The `file` output answers: it is an **ELF**,
it is **ARM** machine code, it is a **shared object** (a library), and it is **stripped**.
There is not one byte of Python bytecode in it. The `cpython-39` in the name is an **ABI
tag** — it tells the *loader* "this native extension was built against the CPython 3.9 ABI
and only that interpreter may import it." It is *not* a license to use a bytecode tool.
The deliverable records the type as established fact (`deliverables/prtouch_v3.md:40-41`):

```text
- All real host logic is in `prtouch_v3_wrapper.cpython-39.so` (Cython, **stripped** ARM ELF).
- MCU logic is in `prtouch_v3.o` (GD32 firmware object; **not stripped**, has debug_info).
```

> Note the *small* discrepancy with source note 02's quote — it trimmed the verdict to
> `ELF 32-bit LSB shared object, ARM` to make the point; the *full* `file` line on this
> machine is `ELF 32-bit LSB shared object, ARM, EABI5 version 1 (SYSV), dynamically
> linked, stripped`. Always paste the full line in your own notes; the trailing fields
> (`dynamically linked`, `stripped`) are exactly the ones that route you (§4, §5).

**Artifact 2 — the `.pyc` (`Byte-compiled Python module for CPython 3.9 …`).** *This*
file is real bytecode. `file` not only says "byte-compiled," it reads the magic and tells
you the interpreter: **CPython 3.9**. That version is the routing key — it sends you to
`decompyle3` (the Py3 line), not `uncompyle6` (the Py2.7 / ≤3.8 line). It also reports
`hash-based, check-source flag set` — a PEP 552 detail of *how* the `.pyc` was
invalidated, irrelevant to which decompiler you pick but a free confirmation it is a
genuine 3.7+ bytecode file.

**Artifact 3 — the `.py` loader (`Python script, ASCII text executable …`).** No tool at
all. It is **text**. You *read* it. This is the artifact Chapter 6's "read the readable
layer first" is about. `file` even tells you it has `CRLF line terminators` — a tiny tell
that the file touched a Windows toolchain at some point, which is curiosity, not a routing
factor. The whole point of triage is to *not* spend Ghidra time on a 631-byte text file.
And it really is just a loader — the same shim first shown in Ch. 2 §4 / Ch. 3 §4a, kept
in view here because the file-type verdict needs the artifact on the page
(`rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19`):

```python
# prtouch support
#
# Copyright (C) 2018-9999  Creality <wangyulong878@sina.com>
#
# This file may be distributed under the terms of the GNU GPLv3 license.


# PROBE PROBE_SPEED=5 LIFT_SPEED=5 SAMPLES=5 SAMPLE_RETRACT_DIST=3 SAMPLES_RESULT='median'
# SET_KINEMATIC_POSITION X=359 Y=-10

from . import prtouch_v3_wrapper
from . import probe as probes

def load_config(config):
    prtouch = prtouch_v3_wrapper.PRTouchEndstopWrapper(config)
    config.get_printer().add_object('axis_twist_compensation', prtouch)
    config.get_printer().add_object('probe', probes.PrinterProbe(config, prtouch))
    return prtouch
```

That is the *entire* host-side `.py`. The single line `from . import prtouch_v3_wrapper`
is the pointer that says "the logic is next door, in the `.so`." Reading this text file in
30 seconds is what tells you the `.so` is where the work is — triage of the cheap artifact
*directs* you to the expensive one.

**Artifact 4 — the MCU `.o` (`ELF 32-bit LSB relocatable, ARM, … with debug_info, not
stripped`).** Also ELF, also ARM — *same first two words as the `.so`*. But three later
words make it a completely different job: **relocatable** (this is one compilation unit,
not yet linked into a final image — addresses are offsets, not final load addresses),
**with debug_info** (DWARF is present), and **not stripped** (the symbol table survived).
Where the `.so` hid every name behind `FUN_`/`DAT_` (the entire subject of Volume 301),
this `.o` *hands you the names for free*. Two ELF files; the difference between `shared
object … stripped` and `relocatable … not stripped` is the difference between a week of
name-recovery and an afternoon of reading labeled functions.

---

## 4. Worked example — the header peek that *proves* the verdict

`file` is a convenience that reads magic bytes and a few header fields for you. To trust
it — and to handle the cases where `file` is missing, lying, or unsure — peek at the
header yourself. This is the "header peek" in the chapter objective, and it is two
commands. First, dump the first bytes of each ELF:

```text
$ xxd -l 20 rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so
00000000: 7f45 4c46 0101 0100 0000 0000 0000 0000  .ELF............
00000010: 0300 2800                                ..(.

$ xxd -l 20 binaries/prtouch_v3.o
00000000: 7f45 4c46 0101 0100 0000 0000 0000 0000  .ELF............
00000010: 0100 2800                                ..(.
```

Decode by hand — this is the ELF identification (`e_ident`) and the start of the header:

- Bytes `7f 45 4c 46` = `\x7fELF` — the **ELF magic**. Both files are ELF. (If these four
  bytes are *not* `\x7fELF`, it is not ELF, full stop, no matter what the extension says.)
- Byte 4 = `01` = `ELFCLASS32` → **32-bit**. Byte 5 = `01` = `ELFDATA2LSB` → **little-endian**.
  (These match `file`'s `32-bit LSB`.)
- The two bytes at offset **0x10** are `e_type`, little-endian. The `.so` shows `0300` =
  **3** = `ET_DYN` (shared object / PIE). The `.o` shows `0100` = **1** = `ET_REL`
  (relocatable object). **This 2-byte field is the entire `.so`-vs-`.o` distinction.**
- The two bytes at offset **0x12** are `e_machine`. Both show `2800` = **0x28 = 40** =
  `EM_ARM`. **ARM**, confirmed, from the bytes — independent of `file`.

If you have no `readelf` (this workspace doesn't — see §7), you can read those two fields
with three lines of Python, which doubles as a tiny reproducible script:

```text
$ py -3 -c "
import struct
for p in ['rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so','binaries/prtouch_v3.o']:
    b=open(p,'rb').read(20)
    et=struct.unpack_from('<H',b,16)[0]
    em=struct.unpack_from('<H',b,18)[0]
    names={1:'ET_REL (relocatable)',2:'ET_EXEC',3:'ET_DYN (shared object / PIE)'}
    print(p.split('/')[-1], 'magic=%r'%b[:4], 'e_type=%d=%s'%(et,names.get(et,'?')), 'e_machine=%d(%s)'%(em,'EM_ARM' if em==40 else '?'))
"
prtouch_v3_wrapper.cpython-39.so magic=b'\x7fELF' e_type=3=ET_DYN (shared object / PIE) e_machine=40(EM_ARM)
prtouch_v3.o magic=b'\x7fELF' e_type=1=ET_REL (relocatable) e_machine=40(EM_ARM)
```

That is the verdict, derived from raw bytes: the `.cpython-39.so` is `ET_DYN` (a native
shared library — and `ET_DYN` is also why Volume 301 calls it a **PIE**, with all the
relocation machinery that implies), and `prtouch_v3.o` is `ET_REL` (a relocatable object).
The CPython-3.9 ABI tag in the `.so`'s *name* never entered the decision — the **bytes**
decided.

Now the two non-ELF files. The `.pyc`:

```text
$ xxd -l 16 rootfs/usr/share/klipper/klippy/extras/prtouch_v3.pyc
00000000: 610d 0d0a 0300 0000 bc43 bdb2 c362 8929  a........C...b.)
```

The first four bytes `61 0d 0d 0a` are the **CPython magic number**. The two-byte
little-endian value `0x0d61` = **3425** is CPython 3.9's bytecode magic (followed by the
fixed `\r\n` = `0d 0a` every Python magic carries). That is *the* fact `file` reported as
`CPython 3.9`. The next 4 bytes `03 00 00 00` are the PEP 552 bit-field (`03` = hash-based
+ check-source), and the eight bytes after are the source hash `bc 43 bd b2 c3 62 89 29`
— which is the `0x298962c3b2bd43bc` (same bytes, reversed for little-endian) that `file`
printed. Every field `file` claimed is right there in the first 16 bytes.

And the `.py`:

```text
$ xxd -l 8 rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py
00000000: 2320 7072 746f 7563                      # prtouc
```

Bytes `23 20 70 72 74 6f 75 63` = the ASCII text `# prtouc…` — the start of the
`# prtouch support` comment. **No magic, just text.** That is what "ASCII text executable"
means: the file *is* its own content. There is nothing to decompile; you read it.

The header peek is your independence check (Chapter 1's two-source rule applied to triage
itself): `file`'s verdict and the raw magic bytes are two sources that must agree. When
they do — as here — the classification is a **FACT**, not a guess.

---

## 5. The routing table — what each verdict sends you to

Triage exists to produce a *decision*. Here is the table, with the K2 Plus artifact that
lands in each leaf, and the chapter/volume that does the work:

| `file` verdict | Type | Tool you reach for | Real artifact | Where it's worked |
|---|---|---|---|---|
| `Python script, ASCII text` | source text | **read it** (an editor / Chapter 6) | `prtouch_v3.py`, `prtouch_v2.py` | RE 101 ch.6 |
| `Byte-compiled Python module for CPython 3.9` | bytecode | **`decompyle3`** (Py3.9); `uncompyle6` for ≤3.8 / Py2.7 | `prtouch.pyc`, `prtouch_v2.pyc`, `prtouch_v3.pyc` | (routed, but see §6 pitfall) |
| `ELF … shared object … stripped` (`ET_DYN`) | native library | **Ghidra** + `strings`; name-recovery from embedded tables | `prtouch_v3_wrapper.cpython-39.so` (and v1/v2) | RE 301 |
| `ELF … relocatable … with debug_info, not stripped` (`ET_REL`) | object file | **Ghidra** — *use the symbols!* | `binaries/prtouch_v3.o` | RE 201 |
| `data` / no magic | raw binary | **custom parser / Ghidra raw-load** — supply arch + load address yourself | (no prtouch `.bin`; e.g. an MCU flash dump) | RE 201 / 401 |

The two ELF rows route to the *same family of tool* (Ghidra/a disassembler) but the work
is night-and-day different, which is why the type alone is not the end of triage — the
*sub-fields* (`stripped` vs `not stripped`, `ET_DYN` vs `ET_REL`) refine it. The stripped
`ET_DYN` `.so` is the hard case Volume 301 is built around: every name is gone, and you
recover them from the relocation/string tables the runtime was forced to keep. The
unstripped `ET_REL` `.o` is the *easy* case — open it in Ghidra and the function names are
already there, because nobody ran `strip`. Same tool; the type told you which problem you
have *before* you spent an hour finding out the hard way.

The bottom row — **raw binary** — has no prtouch example in this repo (every artifact here
carries a header), but it is the fourth shape you must recognize because firmware images
are full of it: an MCU flash dump, a bootloader blob, a filesystem partition. `file`
returns `data`; there is no magic, no section table, no symbols, and crucially **no load
address**. You cannot disassemble it correctly until you supply the architecture *and* the
base address (from the linker script, a u-boot config, or by finding the reset vector at
offset 0). Misrouting a raw `.bin` to a tool that assumes ELF structure is the cousin of
misrouting the `.so` to a bytecode tool — both are "treated the name/extension as a type."

---

## 6. Landmark walkthrough — the five signposts of a triage pass

A triage pass is short, but it has landmarks just like a function does. Here is the whole
pass over the prtouch family, narrated by the signposts that should make you stop:

1. **The ELF magic `7f 45 4c 46`.** The instant you see it (in `file` output or `xxd`),
   you are out of "scripting/text" territory and into "machine code." It appears on *both*
   the `.so` and the `.o`. Signpost meaning: *bytecode tools are now off the table for
   this file* — `decompyle3` cannot read ELF. This is the landmark that kills the most
   wasted hours, because the file was *named* `cpython-39`.

2. **`e_type` at offset 0x10 — `0300` vs `0100`.** The fork *within* ELF. `ET_DYN` (`.so`)
   → a linked, position-independent library, stripped, the Volume 301 problem. `ET_REL`
   (`.o`) → a pre-link object, addresses are local offsets (the deliverable's Evidence key
   pins this: *"offsets inside the relocatable `.o` … not absolute MCU flash addresses"*,
   `deliverables/prtouch_v3.md:16-18`). Signpost meaning: which *Ghidra workflow* you're in.

3. **The `stripped` / `not stripped` field.** On the `.so`: `stripped` — names are gone,
   prepare to recover them. On the `.o`: `not stripped, with debug_info` — names and DWARF
   are present, a gift. Signpost meaning: *how much name-recovery work is ahead.* This one
   field is the difference between RE 301's hardest chapter and just reading labeled code.

4. **The `.pyc` magic `61 0d 0d 0a` and the version it encodes.** Real bytecode, CPython
   3.9. Signpost meaning: this *is* a `decompyle3` job — **but only if the `.pyc` is worth
   decompiling at all.** Here is the subtle landmark: the deliverable concluded the three
   `.pyc` files are *"bytecode duplicates of their `.py` companions … no extra information
   would come from decompiling them"* (`deliverables/prtouch_v3.md:619-621`). Routing
   `.pyc → decompyle3` is *correct by type*, yet *wrong by value* in this case, because
   triage of its sibling `.py` (which is *text you already read*) showed the bytecode adds
   nothing. Triage routes; the *readable-layer-first* habit from Chapter 6 then tells you
   the high-value target is elsewhere. The `.pyc` here is a decoy; the prize is the `.so`.

5. **The `.py` being a 631-byte shim, not the logic.** The text file is real and readable
   — but it is `from . import prtouch_v3_wrapper` and three `add_object` calls. Signpost
   meaning: *the readable file is a pointer, not the destination.* The center of gravity
   moved into the `.so` (a 1.3 MB native blob) in the v2/v3 generations. If you triage
   only by "is it text?" you would happily read the shim and miss that ~1 MB of stripped
   ARM is where 100% of the algorithm lives.

Stack those five and the prtouch family resolves cleanly: read the two `.py` shims (they
point at the `.so`), *skip* the three `.pyc` decoys (duplicates of the shims), and commit
your Ghidra effort to the **stripped `ET_DYN` `.so`** (host logic, Volume 301) and the
**unstripped `ET_REL` `.o`** (MCU firmware, Volume 201). That routing decision — made in
the five minutes this chapter teaches — is what the next ~9 years of the curriculum spends
on the *right two files*.

---

## 7. Diagram — the triage flowchart, keyed on `file`

```{mermaid}
flowchart TB
  START["An artifact on disk<br/>(ignore its name/extension)"] --> FILE["run: file artifact<br/>+ peek header: xxd -l 20"]

  FILE --> Q1{"first 4 bytes<br/>= 7f 45 4c 46 ?<br/>(\x7fELF)"}

  Q1 -->|"yes — ELF"| Q2{"e_type @ off 0x10"}
  Q1 -->|"no"| Q3{"magic 61 0d 0d 0a ?<br/>(CPython .pyc)"}

  Q2 -->|"0x0003 = ET_DYN<br/>(shared object, stripped)"| SO["→ GHIDRA + strings<br/>recover names from tables<br/>artifact: prtouch_v3_wrapper.cpython-39.so"]
  Q2 -->|"0x0001 = ET_REL<br/>(relocatable, not stripped, debug_info)"| O["→ GHIDRA — use the symbols!<br/>addresses are .o offsets, not flash<br/>artifact: binaries/prtouch_v3.o"]

  Q3 -->|"yes — bytecode"| PYC{"which CPython?<br/>(magic 0x0d61 = 3.9)"}
  Q3 -->|"no"| Q4{"is it ASCII text?"}

  PYC -->|"Py3 (3.9)"| D3["→ decompyle3<br/>artifact: prtouch_v3.pyc<br/>(but: duplicate of .py — low value)"]
  PYC -->|"Py2.7 / ≤3.8"| U6["→ uncompyle6"]

  Q4 -->|"yes"| TXT["→ READ IT (editor)<br/>artifact: prtouch_v3.py (a 631-byte loader shim)"]
  Q4 -->|"no magic at all → file says 'data'"| RAW["→ CUSTOM PARSER / Ghidra raw-load<br/>SUPPLY arch + load address yourself<br/>(e.g. an MCU flash .bin)"]

  SO -.->|"name in file says cpython-39<br/>= ABI TAG, not bytecode"| NOTE["the name is NOT the type"]
  D3 -.-> NOTE
```

Every leaf is labeled with the real artifact it routes, and the dotted `NOTE` is the
chapter's whole thesis: the `.so`'s name (`cpython-39`) and the `.pyc`'s extension both
*suggest* "Python" — the **header**, not the name, decides which leaf you actually land in.

---

## 8. Recreate-anywhere recipe

The four shapes are universal; only the *magic* and the *tool per leaf* change per
ecosystem. Run this on any artifact, any platform:

1. **Ignore the name. Run `file`.** It reads magic bytes and the most-load-bearing header
   fields for you. One command, every artifact: `file *`.
2. **Peek the header yourself** (`xxd -l 20`, or `hexdump -C | head`). Confirm `file`'s
   verdict against the raw magic — this is your two-source check on the *classification*.
   If `file` is unavailable, the header peek alone classifies the common cases (ELF magic,
   PE `MZ`, Mach-O `feedface`/`cffaedfe`, Python `.pyc` magic, ZIP `PK` for `.jar`/`.apk`/
   `.whl`/.NET single-file, ASCII for text).
3. **Branch on the magic:**
   - **No magic / `file` says `data`** → raw binary. You must supply **architecture** and
     **load address** before any disassembler is correct. Get them from a linker script,
     boot config, or the reset vector at offset 0.
   - **Language bytecode magic** (Python `.pyc`, Java `cafebabe`, .NET PE+CLI header,
     Lua, etc.) → a *bytecode* decompiler matched to the **exact runtime version** in the
     header. Version mismatch is a silent failure, so read the version, don't assume it.
   - **Native object/executable magic** (ELF `\x7fELF`, PE `MZ`, Mach-O) → a
     disassembler/decompiler (Ghidra/IDA/Binary Ninja). Then read the *sub-fields*:
     stripped vs not, `ET_DYN`/`ET_REL`/`ET_EXEC` (ELF), to know how much name-recovery is
     ahead.
   - **ASCII/UTF-8 text** → read it.
4. **For ELF specifically, decode `e_type` (offset 0x10) and `e_machine` (0x12).** `ET_DYN`
   (3) = shared lib/PIE; `ET_REL` (1) = object file; `ET_EXEC` (2) = fixed-load executable.
   `readelf -h` does this if you have it; the 3-line `struct` script in §4 does it if you
   don't.
5. **Write the routing table for your set** (§5) before opening a heavy tool. The table is
   the artifact that prevents the multi-hour misroute.

**What changes off-target.** A **Go binary** is `ELF`/`PE`/`Mach-O` native (so it routes to
Ghidra by step 3) — but its name table lives in `.gopclntab`, not a symbol table, so the
"stripped?" sub-field lies (it *looks* stripped but isn't, for functions). A **.NET
assembly** is a PE on disk (`MZ` magic) yet contains CIL bytecode + rich metadata streams,
so it routes like *bytecode* (use ILSpy/dnSpy), not like a native PE — a case where the
container format and the real content disagree and the *header peek must go past the PE
header* into the CLI directory. A **stripped C++ `.so`** routes exactly like our
`prtouch_v3_wrapper.so` (native, `ET_DYN`, stripped) — but the name-bearing table to mine
is RTTI/vtables, not Cython's string tab. A **Java `.jar`** is a ZIP (`PK` magic) of
`.class` files (`cafebabe`) — two layers, two classifications. The *move* — magic decides,
sub-fields refine, name is irrelevant — never changes.

---

## 9. Pitfalls

- **Treating the name as the type (the headline trap).** `prtouch_v3_wrapper.`**`cpython-39`**`.so`
  *looks* like Python and *is* native ARM ELF. Symptom: you point `decompyle3`/`uncompyle6`
  at it and get an error or garbage (they reject non-`.pyc` input). Fix: the `cpython-3x`
  in a `.so` name is an **ABI compatibility tag** (which interpreter may `import` the
  native extension), never a content type. `file`/header peek overrides the name, always.
- **Confusing the two ELF cousins.** The `.so` and the `.o` share the first two `file`
  words (`ELF 32-bit LSB`) and the same `EM_ARM` machine. Symptom: you treat the unstripped
  `.o` like the stripped `.so` and waste effort on name-recovery the toolchain already did
  for you — or worse, you treat the `.o`'s *local offsets* as absolute flash addresses.
  Fix: read past the first two words — `relocatable` vs `shared object`, `not stripped` vs
  `stripped`, `ET_REL`(1) vs `ET_DYN`(3) — and pin the address space (the deliverable's
  Evidence key does this explicitly for the `.o`, `deliverables/prtouch_v3.md:16-18`).
- **Decompiling a `.pyc` that's a duplicate of a `.py` you already have.** Symptom: hours
  in `decompyle3` reconstructing source you could have *read* next door. Fix: triage the
  whole family first; if the readable `.py` exists and the `.pyc` sizes ~match, the `.pyc`
  adds nothing (`deliverables/prtouch_v3.md:619-621`). Route by type *and* value.
- **Assuming `decompyle3` works for any Python version.** Bytecode magic is version-specific;
  the wrong decompiler version fails or mis-decodes silently. Symptom: a decompile that
  *runs* but produces subtly wrong code. Fix: read the version from `file` (it prints
  `CPython 3.9`) or the magic (`0x0d61` = 3425 = 3.9) and match the tool (`decompyle3` for
  Py3, `uncompyle6` for ≤3.8/2.7) before you start.
- **Reaching for `readelf` that isn't installed.** This very workspace has `file` and
  `xxd` but **no `readelf`** in PATH (source note 02's recipe lists `arm-none-eabi-readelf`,
  but it isn't present here). Symptom: `readelf: command not found`, and you stall. Fix: the
  header peek doesn't need `readelf` — `xxd -l 20` + decoding `e_type`/`e_machine` by hand,
  or the 3-line `struct` script in §4, classifies the file with tools you already have.
- **Trusting `file`'s `data` as "I can't analyze this."** A raw `.bin` (no magic) is not
  unanalyzable — it just has no *container* to tell you arch/base. Symptom: you give up, or
  you load it at the wrong base and "confirm" nonsense. Fix: a raw binary routes to a
  *custom-load* workflow — supply architecture and load address from external knowledge
  (linker script, boot config, reset vector), then disassemble.

---

## 10. Exercise

Use only files already in this repo; do not flash or command the device.

1. **Triage the representative four.** Run `file` on
   `rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so`,
   `…/prtouch_v3.pyc`, `…/prtouch_v3.py`, and `binaries/prtouch_v3.o`. For each, write the
   **one-word verdict** (text / bytecode / shared-object / relocatable) and the **tool you
   would reach for**. Confirm each verdict against a header peek: `xxd -l 20 <file>` for the
   ELF files (read `e_type` at offset 0x10), `xxd -l 16` for the `.pyc` (read the magic).
2. **Explain the headline trap in one paragraph.** Why can the `.so` *not* be fed to
   `decompyle3` even though its name contains `cpython`? Name the byte (offset 0, `7f 45 4c
   46`) and the field (`e_type = 3 = ET_DYN`) that prove it is native ELF, and state what
   the `cpython-39` substring in the name actually means (an ABI tag).
3. **Distinguish the two ELF cousins from bytes alone.** Without running `file`, use only
   `xxd -l 20` on the `.so` and the `.o`. Which two bytes differ, at which offset, and what
   do the two values (`0300` vs `0100`) decode to? Which file's symbols survived, and how
   would you know *that* from `file` (which trailing word)?
4. **Find the decoy.** All nine prtouch files exist (`{prtouch, prtouch_v2, prtouch_v3} ×
   {.py, .pyc, .so}`). Argue, from sizes and from `deliverables/prtouch_v3.md:616-621`,
   which three files are *correctly-typed but low-value* and why — i.e. which artifacts you
   would route correctly and *still* choose not to open.
5. **Generalize the routing table.** Build the same §5 table for three off-target shapes:
   a **Go binary** (native ELF/PE — where does its name table live, and why does `stripped`
   lie?), a **.NET assembly** (PE on disk, bytecode inside — which tool, and where does the
   header peek have to look past the PE header?), and a **stripped C++ `.so`** (native
   `ET_DYN`, stripped — same leaf as our `.so`; what name-bearing table replaces Cython's
   string tab?).

> **Checkpoint.** You can now run `file` + a header peek on any artifact, read the magic
> and the load-bearing ELF/`.pyc` fields, and route each file to the right leaf —
> bytecode-decompiler, disassembler, editor, or custom parser — without being fooled by an
> extension or an ABI tag baked into a name. The two heavy targets are now identified: the
> stripped `ET_DYN` host `.so` (Volume 301) and the unstripped `ET_REL` MCU `.o`
> (Volume 201). Next chapter: reading the readable layer first — turning that 631-byte
> loader shim and the rest of the Python host into the map of the public attack surface.
