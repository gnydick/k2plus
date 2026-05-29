# RE 201 · Chapter 1 — ELF Anatomy: Reading the Container Before the Code

> **Objective.** After this chapter you can parse any ELF's header, section header
> table, and symbol table — *by hand from the raw bytes* and *with tools* — and you can
> tell a **relocatable object** (`.o`) apart from a **linked executable** and a **shared
> object** (`.so`). More importantly, you can explain *why that one field* (`e_type`)
> changes everything you do next: where the code lives, whether addresses are final,
> whether there are symbols, and whether a disassembler can even reach every byte.

---

## 1. Concept

A compiled artifact is a **container** before it is code. The Executable and Linking
Format (ELF) is that container on Linux, on most embedded ARM targets, and on the
Klipper MCU firmware we reverse here. Open it in a disassembler and the tool *silently*
makes a dozen decisions for you — which bytes are code, what the base address is, which
names to show — all driven by a handful of header fields you never saw. When the tool
guesses wrong (and on a relocatable object it routinely does), you are debugging a black
box.

The cure is to read the container yourself. Every ELF answers four questions in a fixed
layout near its start:

1. **Who am I?** — the *ELF header* (`Elf32_Ehdr` / `Elf64_Ehdr`): magic, bitness,
   endianness, machine, and the all-important `e_type`.
2. **How do I run?** — the *program header table* (segments): present in things meant to
   be *loaded* (executables, shared objects), **absent in a `.o`**.
3. **How am I built?** — the *section header table* (`.text`, `.rodata`, `.bss`,
   `.symtab`, `.debug_info`, `.rel.*`): present in things meant to be *linked* or
   *inspected*.
4. **What are my names?** — the *symbol table* (`.symtab` / `.dynsym`) and its string
   table.

The transferable principle: **`e_type` selects the rest of your method.** A relocatable
object (`ET_REL`) has no entry point and pending relocations — its addresses are *not
final*; an executable (`ET_EXEC`) has a fixed load address and an entry point; a shared
object (`ET_DYN`, the PIE case from RE 301 ch.3) loads anywhere and resolves addresses
via relocations at runtime. Same header, three different games.

Our worked example is the K2 Plus nozzle-MCU probe object, `binaries/prtouch_v3.o`. It
is the *easy* end of the spectrum on purpose — it still has named symbols and DWARF
debug info — so we can learn the container layout without also fighting a stripped
binary. (The hard end, a stripped PIE `.so`, is RE 301 ch.3; this chapter is the
foundation it stands on.)

---

## 2. First contact — what `file` already tells you

Before any custom tooling, one command classifies the container. Run it on the object:

```text
$ file binaries/prtouch_v3.o
binaries/prtouch_v3.o: ELF 32-bit LSB relocatable, ARM, EABI5 version 1 (SYSV), with debug_info, not stripped
```

*(verbatim, `file` on `binaries/prtouch_v3.o`)*

Every clause is a header field decoded for you, and the deliverable records the same
classification independently — `prtouch_v3.o: ARM EABI5 relocatable, **not stripped, with
debug_info**` (`deliverables/prtouch_v3.md:289`). Read it clause by clause, because each
clause is a decision you'd otherwise have to make blind:

- **"ELF 32-bit"** → `EI_CLASS = ELFCLASS32`. Pointers and struct fields are 4 bytes.
  (This is why RE 301 ch.3's string-tab records are at `+0/+4/+8`, not `+0/+8/+16`.)
- **"LSB"** → `EI_DATA = ELFDATA2LSB`, little-endian. Your `u32` reader is `<I`, not `>I`.
- **"relocatable"** → `e_type = ET_REL`. **This is the headline.** It is a `.o`, not a
  program. No entry point, no load address, link-time relocations still pending.
- **"ARM, EABI5"** → `e_machine = EM_ARM`, ARM EABI version 5. Pick the ARM disassembler.
- **"with debug_info"** → a `.debug_info` section is present (DWARF). Types and line
  numbers are recoverable.
- **"not stripped"** → a `.symtab` survives. Functions and globals have *real names*.

`file` is fast and almost always right, but it is a *summary*. The rest of the chapter
opens the bytes it summarized, because (a) `file` won't give you offsets and sizes you
need to navigate, and (b) on a malformed or adversarial binary `file` can be fooled — and
then hand-reading the header is the only ground truth.

---

## 3. The ELF header, byte by byte

The `Elf32_Ehdr` is 52 bytes at file offset 0. Here are the **real first 64 bytes** of
`prtouch_v3.o`, dumped straight from disk:

```text
=== first 64 bytes (ELF header) hexdump ===
00000000  7f 45 4c 46 01 01 01 00 00 00 00 00 00 00 00 00  |.ELF............|
00000010  01 00 28 00 01 00 00 00 00 00 00 00 00 00 00 00  |..(.............|
00000020  04 e3 04 00 00 00 00 05 34 00 00 00 00 00 28 00  |........4.....(.|
00000030  34 01 33 01 01 00 00 00 25 00 00 00 26 00 00 00  |4.3.....%...&...|
```

*(verbatim hexdump of `binaries/prtouch_v3.o` offsets 0x00–0x3f, produced by the script in §5)*

Decode it against the `Elf32_Ehdr` layout. **Watch the little-endian byte order** — a
16-bit field `01 00` reads as `0x0001`, and `28 00` reads as `0x0028 = 40`:

| Offset | Bytes | Field | Value | Meaning |
|---|---|---|---|---|
| `0x00` | `7f 45 4c 46` | `e_ident[0..3]` magic | `\x7fELF` | "this is an ELF" |
| `0x04` | `01` | `EI_CLASS` | `1` | **ELFCLASS32** (32-bit) |
| `0x05` | `01` | `EI_DATA` | `1` | **ELFDATA2LSB** (little-endian) |
| `0x06` | `01` | `EI_VERSION` | `1` | ELF version 1 |
| `0x07`–`0x0f` | `00…` | padding | 0 | OS/ABI + pad |
| `0x10` | `01 00` | `e_type` | `1` | **ET_REL** (relocatable object) |
| `0x12` | `28 00` | `e_machine` | `0x28 = 40` | **EM_ARM** |
| `0x14` | `01 00 00 00` | `e_version` | `1` | |
| `0x18` | `00 00 00 00` | `e_entry` | `0x0` | **no entry point** (it's a `.o`) |
| `0x1c` | `00 00 00 00` | `e_phoff` | `0` | **no program header table** |
| `0x20` | `04 e3 04 00` | `e_shoff` | `0x0004e304` | section header table @ 320260 |
| `0x24` | `00 00 00 05` | `e_flags` | `0x05000000` | ARM EABI v5 flags |
| `0x28` | `34 00` | `e_ehsize` | `52` | header size |
| `0x2a` | `00 00` | `e_phentsize` | `0` | (no segments) |
| `0x2c` | `00 00` | `e_phnum` | `0` | **0 program headers** |
| `0x2e` | `28 00` | `e_shentsize` | `40` | each section header is 40 bytes |
| `0x30` | `34 01` | `e_shnum` | `0x0134 = 308` | **308 sections** |
| `0x32` | `33 01` | `e_shstrndx` | `0x0133 = 307` | section-name strtab is section 307 |

Now run the reader — the same fields, parsed and labeled (script in §5):

```text
=== ELF Header ===
  e_ident magic : 7f 45 4c 46 (b'\x7fELF')
  EI_CLASS      : ELFCLASS32
  EI_DATA       : ELFDATA2LSB (little-endian)
  EI_VERSION    : 1
  e_type        : 1 (ET_REL)
  e_machine     : 40 (EM_ARM)
  e_version     : 1
  e_entry       : 0x00000000
  e_phoff       : 0 (program header table file offset)
  e_shoff       : 320260 (section header table file offset)
  e_flags       : 0x05000000
  e_ehsize      : 52
  e_phentsize   : 0   e_phnum: 0
  e_shentsize   : 40   e_shnum: 308
  e_shstrndx    : 307
```

*(verbatim output of `py -3 scripts/elf_anatomy.py binaries/prtouch_v3.o`)*

### Landmark walkthrough — the four fields that decide your method

These are the signposts. Read them in this order on *every* new binary:

1. **`e_ident` magic `7f 45 4c 46` + `EI_CLASS`/`EI_DATA` (`01 01`).** Magic confirms
   ELF; the next two bytes set your *arithmetic*: 32-bit means 4-byte pointers and
   40-byte section headers; LE means least-significant byte first. Get this wrong and
   every offset you compute afterward is garbage. This is the *only* part of the header
   that is **not** byte-swapped — `e_ident` is a raw byte array by design, precisely so a
   loader can read endianness before it knows endianness.

2. **`e_type = 1 (ET_REL)`.** The headline. The three values you must instantly
   recognize:
   - `ET_REL` (1) — a relocatable object. **What we have.** No entry, addresses not
     final, relocations pending. The linker's input.
   - `ET_EXEC` (2) — a fixed-load executable. Has an entry point; addresses are absolute.
   - `ET_DYN` (3) — a shared object / PIE. Loads at an arbitrary base; addresses resolved
     by runtime relocations. (The `prtouch_v3_wrapper.cpython-39.so` of RE 301 ch.3.)

3. **`e_machine = 40 (EM_ARM)`.** Picks the instruction decoder. Get this wrong and the
   disassembler produces fiction. (For AArch64 you'd see `183`; x86-64 is `62`.)

4. **`e_entry = 0` and `e_phoff = 0` / `e_phnum = 0`.** Two corroborating tells of a
   `.o`: there is **no entry point** (nothing to "run to") and **no program header
   table** (nothing describes how to *load* it into memory, because a `.o` is never
   loaded — it's linked). Compare an `ET_EXEC`/`ET_DYN`, where `e_entry` is the first
   instruction and `e_phoff` points at the `PT_LOAD` segments the loader maps. **The
   absence of program headers is the structural fingerprint of "not a program yet."**

> **The payoff already.** From 16 bytes you know: 32-bit little-endian ARM, a *linker
> input* with no fixed addresses, debug info present, symbols present. That is the
> entire strategy for this binary decided before you read a single instruction.

---

## 4. The section header table — where the bytes actually live

`e_shoff = 0x4e304` and `e_shnum = 308`: there are 308 section headers, 40 bytes each, at
the very end of the file. The section header table is the **linker's** view of the world
(the loader ignores it). Each entry names a span of bytes and tags it: code, read-only
data, zero-init data, symbols, debug, or relocations.

Here is the head of the real table for `prtouch_v3.o` — and the very first surprise:

```text
=== Section Header Table (308 sections) ===
  [Nr] Name                   Type       Addr     Off      Size     ES Flg Lk Inf Al
  [ 0]                        NULL       00000000 00000000 00000000  0   0   0   0  0
  [ 1] .group                 0x11       00000000 00000034 00000014  4   0  305 276  4
  /* … sections [2]–[28] are more .group (COMDAT) records, elided … */
  [29] .text                  PROGBITS   00000000 00000264 00000000  0   6   0   0  2
  [30] .data                  PROGBITS   00000000 00000264 00000000  0   3   0   0  1
  [31] .bss                   NOBITS     00000000 00000264 00000000  0   3   0   0  1
  [32] .gnu.debuglto_.debug_i PROGBITS   00000000 00000264 00001942  0  80000000   0   0  1
```

*(verbatim, §5 reader output on `binaries/prtouch_v3.o`, sections 0–32; the long `.group` run elided)*

**The surprise: `.text`, `.data`, and `.bss` all have `Size = 00000000`.** On a normal
`.o`, `.text` holds the machine code. Here it is *empty*, and the bytes that follow are
`.gnu.debuglto_*` and `.gnu.lto_*` sections. This object was compiled with **GCC
link-time optimization (LTO)** in "slim" mode: at compile time GCC emits its internal
GIMPLE representation into `.gnu.lto_*` sections and leaves the real `.text` empty,
expecting the *linker* to regenerate machine code from the GIMPLE during the final link.
This is not an exotic edge case — it is the default for `-flto`, and the object's own
DWARF producer string records the flags that caused it (`§6`).

This single observation explains a warning Ghidra prints while loading the file:

```text
Skipping section [.text] with invalid size 0x0
Skipping section [.data] with invalid size 0x0
Skipping section [.bss]  with invalid size 0x0
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3.log:51-53`, decoded from UTF-16)*

If you only read the tool's summary you'd conclude "this `.o` has no code." It does — but
not in the canonical `.text`. Scroll the table and you find both the GIMNPLE *and*
GCC's per-function fallback `.text.<name>` sections, which **do** carry real ARM code,
plus the `.bss.<name>` globals and `.rodata.<name>` command-format strings:

```text
  [167] .text.prtouch_ck_delay PROGBITS   00000000 00024ad0 00000020  0   6   0   0  4
  [168] .rel.text.prtouch_ck_d REL        00000000 000446fc 00000008  8  40  305 167  4
  /* … */
  [177] .text.pres_csx_w_cfg   PROGBITS   00000000 00024c24 00000294  0   6   0   0  4
  [178] .rel.text.pres_csx_w_c REL        00000000 00044724 000000a8  8  40  305 177  4
  [181] .text.pres_get_datas   PROGBITS   00000000 0002513c 00000140  0   6   0   0  4
  /* … */
  [223] .bss.pr_apax           NOBITS     00000000 0002606c 00000798  0   3   0   0  4
  [224] .bss.pr_pres           NOBITS     00000000 0002606c 00001324  0   3   0   0  4
  [225] .bss.pr_step           NOBITS     00000000 0002606c 0000021c  0   3   0   0  4
```

*(verbatim, §5 reader output, sections 167–225, intervening rows elided)*

This is `-ffunction-sections -fdata-sections` (also in the producer string, §6): every
function gets its own `.text.<fn>` and every global its own `.bss.<var>`, so the linker
can garbage-collect unused ones. Note that section [224] `.bss.pr_pres` has size
`0x1324 = 4900` — and the deliverable independently lists `pr_pres` as a `.bss` state
global (`deliverables/prtouch_v3.md:305-307`); we will see the matching symbol confirm
that size in §6.

### Landmark walkthrough — the section types you must recognize

The `Type` column (`sh_type`) is the load-bearing field. Memorize these five:

1. **PROGBITS** — bytes that exist on disk: `.text` (code), `.rodata` (constants),
   `.data` (initialized globals), and here the per-function `.text.<fn>`. "PROGBITS =
   real bytes you can read."
2. **NOBITS** — `.bss`. Zero-initialized data that occupies *no* file bytes; only a size.
   The `Off` column is meaningless for NOBITS (note `.bss.pr_pres` shares offset
   `0x2606c` with its neighbors — none of them consume file space). **This is the trap
   RE 301 ch.3's `v2f()` translator guards against: never read file bytes for a NOBITS
   section.**
3. **SYMTAB** — `.symtab`, the symbol table (§6). Its `Link` field points at the string
   table that holds the names.
4. **STRTAB** — `.strtab` (symbol names) and `.shstrtab` (section names). Just a blob of
   NUL-terminated strings indexed by offset.
5. **REL / RELA** — `.rel.text.<fn>`, `.rel.debug_info`, etc. **Relocation tables: the
   physical evidence that addresses are not final.** Each `.rel.<x>` entry says "patch a
   slot in section `<x>` once the final address of some symbol is known." Their `Info`
   field is the index of the section they patch (e.g. `.rel.text.prtouch_ck_delay` at
   [168] has `Inf 167`, pointing back at `.text.prtouch_ck_delay`). A `.o` is *full* of
   these precisely because it is `ET_REL`.

The tail of the table holds the metadata that makes this object so readable, and the
self-referential bookkeeping every ELF carries:

```text
  [231] .debug_info            PROGBITS   00000000 00026938 00003caf  0   0   0   0  1
  [232] .rel.debug_info        REL        00000000 00044db4 00002550  8  40  305 231  4
  /* … .debug_abbrev/.debug_loc/.debug_line/.debug_str … */
  [301] .comment               PROGBITS   00000000 0003e169 0000007a  1  30   0   0  1
  [304] .ARM.attributes        ARM_ATTRIBUTES 00000000 0003e5f8 0000002e  0   0   0   0  1
  [305] .symtab                SYMTAB     00000000 0003e628 00001860 10   0  306 334  4
  [306] .strtab                STRTAB     00000000 0003fe88 00000ae3  0   0   0   0  1
  [307] .shstrtab              STRTAB     00000000 0004d154 000011b0  0   0   0   0  1
```

*(verbatim, §5 reader output, sections 231–307, intervening debug rows elided)*

Three things to read off this tail:
- **`.debug_info` (PROGBITS, size `0x3caf`) with a matching `.rel.debug_info`.** This is
  the DWARF that `file` flagged as "with debug_info" — it carries C types and source
  lines. It's why §6's decompile shows `syst_dly *dly` instead of `int param_1`.
- **`.symtab` (SYMTAB) → `Link 306`.** The symbol table's `Link` is the index of *its*
  string table; section [306] `.strtab` holds the name bytes. Section [307] `.shstrtab`
  holds the *section* names — and `e_shstrndx = 307` in the header pointed us here. The
  table is self-describing.
- **`.comment` and `.ARM.attributes`** — the toolchain's fingerprint, decoded in §6.

---

## 5. Doing it with a tool — a dependency-free ELF reader

On a stock Linux box you'd reach for `readelf -h -S -s the.o`. This workstation has no
`readelf` on PATH, so — rather than guess at output — here is the **actual reader used
for every excerpt above** (`scripts/elf_anatomy.py`), pure Python 3 stdlib, no
`pyelftools`. The container is simple enough that parsing it yourself is *the* exercise
that makes the layout stick. The header parse:

```python
ident = blob[:16]
assert ident[:4] == b"\x7fELF", "not an ELF"
ei_class, ei_data = ident[4], ident[5]
(e_type, e_machine, e_version, e_entry, e_phoff, e_shoff, e_flags,
 e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum,
 e_shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", blob, 16)
```

*(verbatim, `scripts/elf_anatomy.py`)* — note `"<…"` hard-codes little-endian (`EI_DATA`
told us we may), and the field widths (`H`=2, `I`=4) are the 32-bit layout (`EI_CLASS`
told us so). On a big-endian or 64-bit target you'd change exactly those two things.

Walk the section header table — 40 bytes (`e_shentsize`) per entry, `e_shnum` of them —
and resolve each section's name through `.shstrtab` (the section at `e_shstrndx`):

```python
for i in range(e_shnum):
    off = e_shoff + i * e_shentsize
    (sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size,
     sh_link, sh_info, sh_addralign, sh_entsize) = \
        struct.unpack_from("<IIIIIIIIII", blob, off)
    secs.append(dict(name=sh_name, type=sh_type, ...))
shstr_off = secs[e_shstrndx]["offset"]
def cstr(base, rel):                 # read a NUL-terminated name out of a strtab
    end = blob.index(b"\x00", base + rel)
    return blob[base + rel:end].decode("latin-1")
```

*(verbatim, `scripts/elf_anatomy.py`)*

And the symbol table — find the `SHT_SYMTAB` section, follow its `sh_link` to the
matching string table, and decode each 16-byte `Elf32_Sym`:

```python
symtab = next((s for s in secs if s["type"] == 2), None)   # SHT_SYMTAB
strtab = secs[symtab["link"]]                              # sh_link -> .strtab
for i in range(symtab["size"] // 16):                      # Elf32_Sym is 16 bytes
    o = symtab["offset"] + i * 16
    st_name, st_value, st_size, st_info, st_other, st_shndx = \
        struct.unpack_from("<IIIBBH", blob, o)
    typ  = STT.get(st_info & 0xf, str(st_info & 0xf))       # low nibble = type
    bind = STB.get(st_info >> 4,  str(st_info >> 4))        # high nibble = bind
    nm = cstr(strtab["offset"], st_name) if st_name else ""
```

*(verbatim, `scripts/elf_anatomy.py`)* — the two facts worth carrying off: an
`Elf32_Sym` packs **type and binding into one byte** (`st_info` — low nibble type, high
nibble bind), and `st_shndx = 0` (`SHN_UNDEF`) marks an **undefined/imported** symbol —
the very thing a `.o` expects the linker to supply.

The complete script is `scripts/elf_anatomy.py`; every hexdump, header, section, and
symbol excerpt in this chapter is its verbatim output on `binaries/prtouch_v3.o`.

---

## 6. The symbol table — free names, and the toolchain's signature

Because the object is **not stripped**, `.symtab` is intact (390 symbols). Filtered to
the `FUNC` and `OBJECT` entries — the functions and globals — it reads like a table of
contents for the subsystem:

```text
=== Symbol Table (.symtab: 390 symbols) ===
   Num    Value     Size Type    Bind   Ndx Name
     0 00000000      0 NOTYPE  LOCAL  UND
     1 00000000      0 FILE    LOCAL  65521 prtouch_v3.c
  /* … 308 SECTION symbols and the LTO _DECLS_* objects, elided … */
   335 00000001     32 FUNC    GLOBAL 167 prtouch_ck_delay
   337 00000001     12 FUNC    GLOBAL 169 prtouch_tick_intv_ms
   338 00000001     38 FUNC    GLOBAL 170 prtouch_delay_us
   339 00000001     22 FUNC    GLOBAL 171 prtouch_reset_zip
   341 00000001    156 FUNC    GLOBAL 173 prtouch_write_zip
   343 00000001     74 FUNC    GLOBAL 175 prtouch_read_zip
   344 00000001    660 FUNC    GLOBAL 177 pres_csx_w_cfg
   349 00000000   4900 OBJECT  GLOBAL 224 pr_pres
   350 00000001    644 FUNC    GLOBAL 179 pres_csx_r_cfg
   351 00000001    320 FUNC    GLOBAL 181 pres_get_datas
   354 00000001    160 FUNC    GLOBAL 184 command_config_prtouch_pres
   360 00000001    272 FUNC    GLOBAL 186 command_start_prtouch_pres
   362 00000001    332 FUNC    GLOBAL 191 command_read_prtouch_pres
   371 00000001    624 FUNC    GLOBAL 194 pres_tri_check
   372 00000001    452 FUNC    GLOBAL 196 prtouch_pres_task
   386 00000001     18 FUNC    GLOBAL 221 prtouch_task
   387 00000000   1944 OBJECT  GLOBAL 223 pr_apax
   388 00000000    540 OBJECT  GLOBAL 225 pr_step
   389 00000001      1 OBJECT  GLOBAL 65522 __gnu_lto_v1
```

*(verbatim, §5 reader output, `FUNC`/`OBJECT`/`FILE` rows; the 308 `SECTION` symbols and `_DECLS_*` LTO objects elided)*

### Landmark walkthrough — reading a symbol table

1. **Symbol 0 is always the null symbol** (`SHN_UNDEF`, empty name). Indexing starts at 1.
2. **`FILE` symbol `prtouch_v3.c`.** The source file name, preserved. This is the same
   `src/prtouch_v3.c` the DWARF compile-unit names (below) — two independent records of
   provenance.
3. **`Ndx` (section index) ties a symbol to its bytes.** `prtouch_ck_delay` has `Ndx
   167` → section [167] `.text.prtouch_ck_delay` from §4. The function's *code* and its
   *name* are joined through this index. `pr_pres` has `Ndx 224` → `.bss.pr_pres`, and
   its **`Size 4900` exactly equals the `0x1324`** we read off that section header in §4
   — and matches the deliverable's `pr_pres` `.bss` global
   (`deliverables/prtouch_v3.md:305`). Three sources, one fact.
4. **`Value 00000001` on every function is the Thumb bit, not an address.** On a `.o`
   each `.text.<fn>` is its own section starting at offset 0, so the symbol's value is 0
   *within its section*; the trailing `1` flags Thumb instruction encoding (ARM EABI
   convention). The absolute address does not exist yet — there is nothing to be relative
   *to* until the linker lays the sections out. **`Value` here is not a place you can go.**
   This is the concrete meaning of `ET_REL`.
5. **`__gnu_lto_v1`** — a one-byte marker object GCC stamps into every LTO object. Its
   presence is the *symbol-table* confirmation of the `.gnu.lto_*` sections we saw in §4:
   this object carries GIMPLE for the linker, not (only) final machine code.
6. **These names are *free intelligence*.** Compare RE 301 ch.3, where the same kind of
   function is `FUN_00041f84` and recovering one identifier took a relocation-scanning
   script over 1,335 entries. Here `pres_csx_w_cfg`, `pres_get_datas`, and
   `command_config_prtouch_pres` are simply *in the table* — Creality shipped the runtime
   `.so` stripped but left this MCU `.o` with full symbols and DWARF. The named functions
   line up one-for-one with the deliverable's function map
   (`deliverables/prtouch_v3.md:293-303`).

These names are exactly what the string table holds; dumping `.strtab` (section [306])
shows the raw bytes the `st_name` offsets point at — including GCC's LTO bookkeeping names
that never existed in source:

```text
'prtouch_v3.c'
'prtouch_ck_delay'
'prtouch_reset_zip'
'pres_csx_w_cfg'
'pr_pres'
'pres_get_datas'
'command_config_prtouch_pres'
'command_sendf'
/* …and LTO-internal entries like 'wm4.config.h.220.6cac6a9685cfce5e83c17784171638d9' … */
```

*(verbatim, names dumped from `.strtab` of `binaries/prtouch_v3.o`)*

### Where the names pay off — the decompile

Because Ghidra read this `.symtab` and `.debug_info`, its output is *named and typed*.
The decompile files are even saved as `<symbol>@<vaddr>` — e.g.
`evidence/2026-05-27_ghidra_prtouch_v3/prtouch_ck_delay@00010000.c`, where `00010000` is
the `.o`'s section offset rebased by Ghidra's `+0x10000` image base (deliverable: "image
base 0x10000, pre-link", `deliverables/prtouch_v3.md:291`). Here is the whole function —
no `FUN_`, no `DAT_`, *typed arguments*:

```c
/* prtouch_ck_delay @ 00010000 */

/* WARNING: Unknown calling convention */

uint8_t prtouch_ck_delay(syst_dly *dly,uint32_t dly_tick)

{
  uint8_t uVar1;
  uint uVar2;
  uint uVar3;

  uVar2 = timer_read_time();
  uVar3 = uVar2;
  if (dly->last_tick < uVar2) {
    uVar3 = uVar2 - dly->last_tick;
  }
  if (dly_tick <= uVar3) {
    dly->last_tick = uVar2;
  }
  else {
    uVar2 = 0;
  }
  uVar1 = (uint8_t)uVar2;
  if (dly_tick <= uVar3) {
    uVar1 = '\x01';
  }
  return uVar1;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/prtouch_ck_delay@00010000.c:1-28`)*

The contrast with the stripped exemplar is the whole point of `e_type` and "not
stripped." There the reader had to *infer* that `*(int *)(param_2 + 8)` was a tuple's
`ob_size`; here the struct field is named: `dly->last_tick`. The argument types
(`syst_dly *`, `uint32_t`) came from DWARF; the names came from `.symtab`. **The "easy
case" is easy because of two sections you can now see in the table.**

### The other side of `ET_REL` — undefined symbols and unreachable bytes

A `.o` references functions it does not contain; the linker resolves them later. Ghidra
parks those at an `EXTERNAL` block it cannot disassemble, and logs it for *every* slot:

```text
Decompiling 00014000, pcode error at 00014000: Unable to disassemble EXTERNAL block location: 00014000
Decompiling 00014004, pcode error at 00014004: Unable to disassemble EXTERNAL block location: 00014004
/* … one line per imported symbol slot, 00014008, 0001400c, … 0001405c … */
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3.log:104-127`, decoded from UTF-16)*

The decompile for one of those slots is an empty husk — the bytes simply are not in this
file:

```c
/* timer_read_time @ 00014000 */

/* WARNING: Control flow encountered bad instruction data */

void timer_read_time(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/timer_read_time@00014000.c:1-10`)*

`timer_read_time` is the very function `prtouch_ck_delay` *calls* in its first line — and
it is `SHN_UNDEF` here, to be supplied by the rest of the GD32 firmware at link time.
**That "bad instruction" is not corruption; it is the definition of a relocatable
object** — some referenced bytes live in *other* objects. (Resolving such imported calls
against the runtime's own source is the subject of RE 301 ch.4, "thunks and helpers.")

### The toolchain's signature — triangulated three ways

The `.comment` section (PROGBITS, [301]) and the DWARF producer string both name the
exact compiler. Raw `.comment` bytes:

```text
=== .comment (file 0x3e169, len 0x7a) ===
b'\x00GCC: (GNU Tools for Arm Embedded Processors 9-2019-q4-major) 9.2.1 20191025 (release) [ARM/arm-9-branch revision 277599]\x00'
```

*(verbatim, bytes at file offset `0x3e169` of `binaries/prtouch_v3.o`)*

Ghidra's DWARF importer pulled the *producer* DIE, which additionally records the exact
compile flags — the source of every quirk in this chapter:

```text
DWARF producers: [GNU C11 9.2.1 20191025 (release) [ARM/arm-9-branch revision 277599]
  -mcpu=cortex-m4 -mthumb -mfloat-abi=soft -march=armv7e-m -ggdb3 -O2 -std=gnu11
  -ffunction-sections -fdata-sections -fno-delete-null-pointer-checks -flto
  -fwhole-program -fno-use-linker-plugin]
DWARF compUnit: src/prtouch_v3.c
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3.log:65,67`, decoded from UTF-16)*

Three flags explain everything we observed: **`-flto`** (the empty `.text`, the
`.gnu.lto_*` sections, the `__gnu_lto_v1` symbol); **`-ffunction-sections
-fdata-sections`** (the per-function `.text.<fn>` and per-variable `.bss.<var>`); and
**`-mcpu=cortex-m4 -mthumb`** (the Thumb bit in every function's `Value`, and the
`ARM.attributes` "7E-M" Cortex-M tag). And the build-metadata dictionary extracted from
the *firmware that embeds this object* records the identical toolchain — an independent
fourth witness:

```text
"build_versions":"gcc: (GNU Tools for Arm Embedded Processors 9-2019-q4-major)
 9.2.1 20191025 (release) [ARM/arm-9-branch revision 277599]
 binutils: (GNU Tools for Arm Embedded Processors 9-2019-q4-major) 2.33.1.20191025"
```

*(verbatim, `evidence/2026-05-28_noz_mcu_F008.dict.json`, `build_versions` field)*

`.comment`, DWARF producer, and the firmware dictionary agree to the revision number
(`277599`). Per the project's evidence rule, that is a solidly multi-sourced fact: this
object was built with **GCC 9.2.1 (Arm Embedded 9-2019-q4-major), binutils 2.33.1**.

> **Provenance footnote (and an honest discrepancy).** Ghidra loaded this object as
> `ARM:LE:32:v8:default` (`evidence/2026-05-27_ghidra_prtouch_v3.log:46`), but the
> producer flags say `-march=armv7e-m` (ARMv7E-M, the Cortex-M4 profile). Ghidra's `v8`
> language pick is a loader default for ARM, not a contradiction of the producer string —
> the Thumb-2 instruction subset decodes correctly either way for this code, which is why
> the named decompiles in §6 are clean. When a loader's auto-pick disagrees with the
> binary's own recorded `-march`, trust the binary's record and note the loader default.

---

## 7. Diagram — the ELF layout and who consumes which fields

```{mermaid}
flowchart TB
  subgraph FILE["prtouch_v3.o — ET_REL (relocatable object), 332,580 bytes"]
    direction TB
    EHDR["ELF header (52 B @ 0x0)<br/>e_ident: 7f454c46 / class32 / LE<br/>e_type = ET_REL · e_machine = EM_ARM<br/>e_entry = 0 · e_phoff = 0 · e_phnum = 0<br/>e_shoff = 0x4e304 · e_shnum = 308"]
    PH["program header table<br/>(segments / PT_LOAD)<br/><b>ABSENT — e_phnum = 0</b>"]
    subgraph SECS["sections (308, named via .shstrtab)"]
      direction TB
      TEXT[".text — PROGBITS, size 0 (LTO)<br/>real code in .text.&lt;fn&gt; +<br/>GIMPLE in .gnu.lto_*"]
      RODATA[".rodata.command_* — PROGBITS<br/>(command-format strings)"]
      BSS[".bss.pr_pres / pr_apax / pr_step<br/>NOBITS — size only, no file bytes"]
      SYM[".symtab — SYMTAB (390 syms)<br/>named FUNC/OBJECT; __gnu_lto_v1<br/>Link -> .strtab"]
      DBG[".debug_info — DWARF<br/>(types + lines: syst_dly*, dly_tick)"]
      REL[".rel.text.&lt;fn&gt; / .rel.debug_info<br/>REL — relocations PENDING"]
    end
    SHT["section header table<br/>(40 B × 308 @ e_shoff)"]
  end

  LINKER["the LINKER (ld)"]
  LOADER["the LOADER (kernel / ld.so)"]
  DISASM["the DISASSEMBLER (Ghidra)"]

  SHT --> SECS
  LINKER -->|"reads sections + relocations"| TEXT
  LINKER -->|"applies"| REL
  LINKER -->|"resolves undefined (SHN_UNDEF) syms<br/>e.g. timer_read_time"| SYM
  LOADER -. "would read e_entry + program headers" .-> PH
  PH -. "but there are none → this file<br/>is NOT loadable; it is linker input" .-> LOADER
  DISASM -->|"names from"| SYM
  DISASM -->|"types/lines from"| DBG

  CALLOUT["ET_REL ⇒ no entry point,<br/>addresses NOT final,<br/>link-time relocations pending"]
  EHDR -.-> CALLOUT
```

The arrows encode the central lesson: the **loader** wants `e_entry` and program headers
(which this file *lacks*), so it cannot run the object; the **linker** consumes the
sections plus `.rel.*` relocations and resolves the `SHN_UNDEF` symbols; the
**disassembler** mines `.symtab` for names and `.debug_info` for types. Three consumers,
each reading a different part of the same container — and `e_type = ET_REL` is the flag
that tells you which consumer is even applicable.

---

## 8. Recreate-anywhere recipe

The container differs per format and arch; the *reading order* does not.

1. **Classify first.** `file the.bin`. Note format (ELF/PE/Mach-O), bitness, endianness,
   and the type word. On non-ELF the names change — PE has a `COFF header` +
   `IMAGE_OPTIONAL_HEADER`; Mach-O has `mach_header` + load commands — but the four
   questions (who/how-run/how-built/names) are identical.
2. **Read the header by hand on anything suspicious.** ELF: 16-byte `e_ident`, then
   `e_type`/`e_machine` decide *everything*. Hard-code your reader's endianness/width
   from `EI_DATA`/`EI_CLASS` (`"<…"` 32-bit here; `">…"` for big-endian; widen the
   pointer fields for 64-bit — `Elf64_Ehdr` puts `e_entry`/`e_phoff`/`e_shoff` at 8 bytes
   and section headers grow to 64 bytes).
3. **Branch on `e_type`** (or the format's equivalent):
   - **`ET_REL` (`.o`, COFF `.obj`)** — no entry, addresses not final, expect `.rel.*`
     and `SHN_UNDEF` symbols. Don't trust any `Value`/address as absolute; the linker
     hasn't run. Load *all* sections individually; the canonical `.text` may be empty
     under LTO — look for `.text.<fn>` and `.gnu.lto_*`.
   - **`ET_EXEC`** — `e_entry` is the start; addresses are absolute; map by program
     headers.
   - **`ET_DYN` (PIE / `.so` / DLL)** — loads at an arbitrary base; absolute references
     are filled by relocations at load (this is the lever RE 301 ch.3 pulls).
4. **Walk the section header table**, resolving names through `.shstrtab` (`e_shstrndx`).
   Classify by `sh_type`: PROGBITS (bytes), NOBITS (`.bss`, size only — never read its
   file offset), SYMTAB/STRTAB (names), REL/RELA (pending fixups).
5. **Walk the symbol table** if present. `.symtab` (full, killed by `strip`) or `.dynsym`
   (exports, survives strip). Decode `st_info` into type+bind; treat `st_shndx == 0` as
   undefined/imported. **Stripped?** → there is no `.symtab`; jump to a name-recovery
   technique (RE 301 ch.3).
6. **Read the toolchain signature** — `.comment`, `.ARM.attributes`/`.note.*`, DWARF
   producer — and triangulate against any out-of-band build metadata. It predicts the
   binary's quirks (LTO, function-sections, target arch) before you read code.

What changes off-target: **PE** → `e_type` analog is the `Characteristics` flags
(`IMAGE_FILE_DLL`, `IMAGE_FILE_EXECUTABLE_IMAGE`), names live in the COFF symbol table or
the export/import directories; **Mach-O** → `filetype` in `mach_header`
(`MH_OBJECT`/`MH_EXECUTE`/`MH_DYLIB`), names in `LC_SYMTAB`; **64-bit** → widen the
pointer-sized fields and grow the structs; **big-endian** → flip every multi-byte read.

---

## 9. Pitfalls

- **Reading `e_type` and stopping.** Knowing it's `ET_REL` is step one; the *consequences*
  (no absolute addresses, `SHN_UNDEF` calls, empty canonical `.text` under LTO) are what
  bite. Symptom: "the disassembler says the function calls into garbage." Fix: it's an
  imported symbol — that target lives in another object; resolve at link or read the
  source (RE 301 ch.4).
- **Trusting an empty `.text`.** Under `-flto -ffunction-sections`, `.text` is size 0 and
  the loader-style tooling reports "no code." Symptom: Ghidra's "Skipping section [.text]
  with invalid size 0x0" (`evidence/2026-05-27_ghidra_prtouch_v3.log:51`). Fix: the code
  is in `.text.<fn>` (and GIMPLE in `.gnu.lto_*`); enumerate *all* sections, not just the
  canonical four.
- **Reading file bytes from a NOBITS section.** `.bss.*` has a `sh_offset` but **no file
  bytes** — that offset aliases the next section. Symptom: garbage where a global's
  initial value should be. Fix: branch on `sh_type == SHT_NOBITS` and refuse to translate
  its vaddr to a file offset (exactly RE 301 ch.3's `v2f()` guard).
- **Address-space confusion.** The `.o`'s section offsets are *not* Ghidra's displayed
  addresses — Ghidra rebases by `+0x10000` (deliverable: "image base 0x10000, pre-link",
  `deliverables/prtouch_v3.md:291`). So `prtouch_ck_delay` at section-relative 0 appears
  as `@00010000`. Symptom: an address from the deliverable's offset column doesn't match a
  Ghidra label. Fix: always know which space a number is in (raw `.o` offset vs `+0x10000`
  Ghidra vaddr vs final linked address). This is the same lesson as RE 301 ch.3 §7.
- **Treating a function's `Value` as an address.** On `ET_REL`, `Value` is
  section-relative (here `0x1` = Thumb bit, section base 0). Symptom: every function
  "starts at address 1." Fix: an absolute address only exists post-link; use `Ndx` to find
  the function's section.
- **Endianness/bitness assumptions.** Hard-coding `<I` is correct *here* only because
  `EI_DATA`/`EI_CLASS` said LE/32. Symptom: nonsense `e_shnum`, a section count in the
  millions. Fix: read `e_ident[4:6]` *first* and choose your struct format from it.

---

## 10. Exercise

You have `binaries/prtouch_v3.o` and `scripts/elf_anatomy.py`.

1. **Run the reader** (`py -3 scripts/elf_anatomy.py binaries/prtouch_v3.o`) and confirm
   from the header alone, *without `file`*, that this is a 32-bit little-endian ARM
   **relocatable** object: cite the exact `e_type`, `e_machine`, `e_entry`, and `e_phnum`
   values that prove each clause.
2. **Hand-verify the LTO claim.** In the section table, find `.text` (section [29]) and
   confirm `Size = 0`. Then find the symbol `__gnu_lto_v1` in `.symtab` and explain, in
   one sentence, why these two facts are the same observation seen from two tables.
3. **Tie a name to its bytes and its size.** Take `pr_pres`: read its `Size` from the
   symbol table, its `Ndx`, and the `Size` of the section that `Ndx` points at. Show the
   two sizes are equal and state what that global is (cross-check
   `deliverables/prtouch_v3.md:305`).
4. **Find an undefined symbol and trace why.** Pick `timer_read_time`
   (`evidence/2026-05-27_ghidra_prtouch_v3/timer_read_time@00014000.c`). Find where it is
   *called* (`prtouch_ck_delay@00010000.c`), then argue from `e_type` why its body is not
   in this file and what artifact (`.rel.text.*` + `SHN_UNDEF`) records the unresolved
   reference.
5. **Generalize.** Take any `.o` you compile locally (`gcc -c -flto -ffunction-sections
   foo.c -o foo.o` if you have GCC, else any object) and run the reader. Predict from the
   producer/flags which sections will be empty, then confirm. State what would change in
   the reader for a 64-bit or big-endian object.

> **Checkpoint:** you can now open any ELF, read its header/sections/symbols by hand and
> with a tool, and — from `e_type` alone — predict whether addresses are final, whether
> there's an entry point, and whether the code is even all present. Next chapter (Ch. 2)
> takes the *named* functions you found here and reads them through the ISA / calling-
> convention lens: how each function's signature maps back to the `r0`–`r3` argument
> registers, and why every Klipper command handler in this object wears the same
> `void command_X(uint32_t *args)` shape. Reading the CS1237 ADC routines themselves —
> and reconstructing the device's command protocol from the bytes — comes later, once you
> can decode that machine contract.
