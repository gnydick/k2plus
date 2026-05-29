# RE 301 · Chapter 11 — Transfer: The Same Move on Go, C++, .NET, and Swift/ObjC

> **Objective.** After this chapter you can walk up to a stripped binary produced by a
> toolchain you have *never reversed before* — Go, C++, .NET, Swift, ObjC — and, in
> minutes, name the table its runtime is **forced** to keep, recover that table's record
> layout, read it structurally (no disassembly), re-attach the names, and verify. You
> learned the move once on a Cython `.so` (Chapter 3). This chapter proves the move is the
> *constant* and the table is the *variable*, and hands you the toolchain-to-table map plus
> the three deltas (bitness, endianness, PIE-ness) that change your reader code.

---

## 1. Concept

Chapter 3 stated the principle that makes name recovery possible at all:

> **compilers and runtimes leave tables.** Symbol tables, relocation tables, string
> tables, vtables, RTTI, import descriptors, language-runtime type info. The skill is
> recognizing *which* table your target's toolchain emits and reading it programmatically.

That chapter then spent itself on *one* table — Cython's `__pyx_string_tab` — and proved
the move end to end: recover the record layout (§3), read it by its relocation footprint
with no disassembly (§4–5), re-attach the names to the decompilation (§6), verify by a
second independent implementation (§8). It closed (§9) by asserting that the move
generalizes, and listed the off-target tables in two terse sentences.

This chapter is that closing paragraph, **expanded to its own chapter** — because the
assertion "the move generalizes" is worthless until you have actually *done* the
toolchain-to-table mapping for targets that look nothing like a Cython `.so`. The
transferable skill is not "read `__pyx_string_tab`." It is:

> **The runtime must keep a name-bearing table, or it cannot run. Find that table, read
> its layout, read it structurally, re-attach, verify.** The *table* changes per toolchain.
> The *five-step move* does not.

Why is a name-bearing table *forced* to exist? Because stripping removes the symbol table
the **debugger/disassembler** wanted (`.symtab`), but it cannot remove the metadata the
**loader or language runtime** consumes at run time — that metadata is *load-bearing for
execution*, not for tooling. Cython makes this unusually clean, and the reason it does is
exactly the reason the principle ports. From the source notes on why Cython output is
uniquely tractable (`course/05_cython_so.md:43-55`, verbatim):

```text
Cython doesn't emit clever code — it emits **mechanical, repetitive** C that calls
the CPython C-API for nearly everything. That repetition is leverage:

1. **The CPython API is public and documented.** Every `Py_INCREF`, `PyList_GET_ITEM`,
   `PyNumber_Add`, `__Pyx_GetItemInt` is a known function with known semantics. Once
   you identify the helper (Ch. 8), you know what that line of "C" *means* in Python
   terms. You're effectively decompiling back toward Python, one API call at a time.
2. **Cython leaves a string table.** To build Python objects (attribute names,
   string literals, format strings) at runtime, Cython emits a
   `__pyx_string_tab[]` full of every identifier in the original `.pyx`: method
   names, attribute names, gcode command strings. Even though the ELF is *stripped*
   of symbols, these literals survive — and they're how we recover the real names
   (Ch. 7).
```

The "(Ch. 8)" and "(Ch. 7)" in that quote are the source-note (`course/0X`) numbering: in
published RE 301, identifying the helper is **Chapters 4–5** (the call side / `__Pyx_*`
helpers) and recovering the real names from `__pyx_string_tab` is **Chapter 3**.

Generalize the two bullets and you have the whole chapter:

1. **"The runtime's API is public and documented."** Every runtime — the Go runtime, the
   C++ ABI, the CLR, the Swift/ObjC runtime — has a *documented* contract for how it
   stores names, because *its own loader/reflection/unwinder* must read them. Public
   contract = readable by you.
2. **"The toolchain leaves a name table"** to build run-time entities (Go stack traces,
   C++ `typeid`, .NET reflection, ObjC `[obj respondsToSelector:]`). The names survive
   stripping because the *running* program needs them — exactly as `__pyx_string_tab`
   survived because the running module needs to intern its identifiers.

So before you ever open a decompiler on an unfamiliar target, you ask the Chapter-3
question — *what name-bearing table must this runtime keep?* — and you already know where
to look.

---

## 2. The toolchain-to-table map

Here is the map, stated as the recipe step it came from (`course/RE-301-compiled-protections/03_name-recovery.md:374-380`, verbatim):

```text
2. **Ask: what name-bearing table must this runtime keep?** Examples:
   - **Cython / CPython C-API** → `__pyx_string_tab` (this chapter).
   - **Go** (stripped) → the `pclntab` / moduledata holds function names; `.gopclntab`.
   - **C++** → RTTI (`type_info` names) and vtables recover class names.
   - **.NET** → the metadata streams (`#Strings`, `#US`) are full identifier tables.
   - **Swift/ObjC** → `__swift5_*` / `__objc_*` sections carry demangleable names.
   - **Any dynamic lib** → `.dynsym` survives stripping (exported names are free).
```

Read that list as a lookup table you key by `file` output (the triage from Chapter 1).
Each row is a *different table*, but each is consumed the *same way*: recover its layout,
read it structurally, re-attach, verify. The rest of §2 expands each row to the depth you
need to *find* the table — not to fully decode it (that is the exercise and a 401-grade
task), but to know it is there and what shape it has.

### 2.1 The always-free baseline — `.dynsym`

Before any toolchain-specific work, one table is free on **every** dynamically-linked
target regardless of language: the dynamic symbol table. A dynamically-linked binary
*cannot* discard `.dynsym` — it needs those names to bind imports and exports at load
time. Chapter 1 §4 (Landmark C) already harvested this for our `.so` without opening
Ghidra, and established *why* it survives stripping; here it is the same head, read as the
universal baseline case of the chapter's principle
(`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:1-12`, verbatim):

```text
__gmon_start__
_ITM_deregisterTMCloneTable
_ITM_registerTMCloneTable
__cxa_finalize
librt.so.1
libpthread.so.0
libpython3.9.so.1.0
PyBaseObject_Type
PyErr_SetString
PyExc_TypeError
PyObject_SetAttr
PyErr_Format
```

`librt.so.1`, `libpthread.so.0`, `libpython3.9.so.1.0` are the `DT_NEEDED` dependencies;
`PyBaseObject_Type`, `PyErr_SetString`, … are imported C-API functions. As Chapter 1 §4
established, these survive stripping because **the loader must read them to run the
program** — the same structural reason `__pyx_string_tab` survives and the same reason
every toolchain-specific table below survives. `.dynsym` is the degenerate, universal case
of "the runtime must keep a table." It is also, deliberately, the easy 20%
you should always take first — Chapter 3's exercise §10.4 frames exactly this as "the
'free' version of this chapter," with the static internal names being what still needs the
table-reading you learned.

The catch — and the reason `.dynsym` is a *baseline*, not a *solution* — is that it only
contains **imported and exported** names. The module's *own internal* functions and
globals (the `FUN_…` and `DAT_…` of Chapter 3) are not in `.dynsym`; recovering *those* is
what the toolchain-specific table is for. So: take `.dynsym` first (free), then reach for
the toolchain table for the rest.

### 2.2 Cython / CPython — `__pyx_string_tab` + `PyMethodDef` (the home target)

This is the table you already mastered. `__pyx_string_tab` is an array of records, each of
which interns one identifier or string literal from the original `.pyx`. The layout, on
our 32-bit target, from the extractor's own header comment
(`scripts/extract_strtab_relocs.py:6-14`, verbatim):

```text
# Why this works: each __pyx_string_tab[] entry has
#     { PyObject **target;  // slot in .bss/.data/.got  (needs a reloc)
#       const char  *s;     // ptr in .rodata           (needs a reloc)
#       Py_ssize_t   n;     // static length, no reloc
#       const char  *enc;   // NULL, no reloc
#       ...flags... }
# So an entry shows up as TWO adjacent relocations at vaddr V and V+4 whose
# addends point into .bss/.data/.got and .rodata respectively, with a static
# 4-byte length at V+8 that equals strlen(s) (Cython 0.29.x) or strlen(s)+1.
```

The companion table — the one that maps *names to entry points* — is `PyMethodDef`: an
array of `{ const char *ml_name; PyCFunction ml_meth; int ml_flags; const char *ml_doc; }`
records that registers each method's name against its C wrapper. Recovering
`__pyx_string_tab` gives you the *identifiers*; `PyMethodDef` gives you the *binding from
identifier to code address* (it is the table CPython reads when you write
`obj.cmd_NOZZLE_CLEAR(...)`). The two together are the Cython row of the map. (Reading
`PyMethodDef → __pyx_pw → __pyx_pf` to reach the implementation body is the Volume-401
spine; here it suffices to know it is the second name-bearing table this toolchain keeps.)

### 2.3 Go — `.gopclntab` / `pclntab` + `moduledata`

A stripped Go binary keeps a remarkably rich table because the Go *runtime itself* needs
function names to print stack traces (`panic`, `runtime.Caller`). That table is the
**`pclntab`** (program-counter-to-line table), reachable two ways: as a section named
`.gopclntab` (older/ELF layouts), or via the `runtime.firstmoduledata` structure
(`moduledata`) that the runtime walks at start-up. The map names both
(`course/RE-301-compiled-protections/03_name-recovery.md:376`, verbatim):

```text
   - **Go** (stripped) → the `pclntab` / moduledata holds function names; `.gopclntab`.
```

Structurally the `pclntab` begins with a **magic word** that pins its version
(`0xFFFFFFF0`/`0xFFFFFFF1`/`0xFFFFFFFB` across Go releases) followed by a header that
points at a function-name string blob and a function table of `{ entry_pc, name_offset }`
records. That magic is your "find each record cheaply" hook (step 4 of the move): you do
not disassemble — you scan for the magic, parse the header, and walk the name table. This
is the *same* shape of work as the Cython relocation triad, with a different "find" hook
(a magic word instead of an adjacent-reloc pair).

### 2.4 C++ — RTTI `type_info` names + vtables

A stripped C++ binary with RTTI enabled keeps the demangleable class names because the
runtime needs them for `typeid`, `dynamic_cast`, and exception matching. The map
(`course/RE-301-compiled-protections/03_name-recovery.md:377`, verbatim):

```text
   - **C++** → RTTI (`type_info` names) and vtables recover class names.
```

The find-hook here is the **vtable layout**: each polymorphic class's vtable stores, just
*above* its first virtual-function pointer, a pointer to its `type_info` object, which in
turn points at a mangled-name C string (`_ZTS…` on the Itanium ABI). So you scan `.rodata`
for the mangled-name prefix (`_ZTS`/`_ZTI`/`_ZTV` triads), follow the `type_info` ⇄ vtable
back-pointers, and `c++filt` (or `__cxa_demangle`) the names back to
`Namespace::Class`. The records are pointer-linked rather than reloc-flagged, but the
move — recover layout, read structurally, re-attach — is unchanged.

### 2.5 .NET — `#Strings` and `#US` metadata streams

A .NET assembly is the *easiest* of all: it is barely "compiled" in the binary-RE sense.
The CLR keeps **complete** identifier tables because reflection (`Type.GetMethods()`)
demands them. The map (`course/RE-301-compiled-protections/03_name-recovery.md:378`,
verbatim):

```text
   - **.NET** → the metadata streams (`#Strings`, `#US`) are full identifier tables.
```

Inside the PE you find the CLI header → metadata root → a set of named *streams*: `#~`
(the compressed metadata tables), **`#Strings`** (every type/method/field/namespace
*identifier*, NUL-separated), and **`#US`** (user strings — the program's string
literals, UTF-16). The find-hook is the metadata-root signature `BSJB` (`0x424A5342`); you
parse the stream directory, then `#Strings` *is* your name table directly. Tools like
ILSpy/dnSpy do this for you, but knowing the table is `#Strings`/`#US` means you can read
it by hand when a tool refuses an obfuscated assembly.

### 2.6 Swift / ObjC — `__swift5_*` / `__objc_*` sections

A Mach-O from Swift or ObjC keeps name-bearing sections because the ObjC/Swift runtime
needs them for message dispatch (`objc_msgSend` selectors) and Swift reflection/metadata.
The map (`course/RE-301-compiled-protections/03_name-recovery.md:379`, verbatim):

```text
   - **Swift/ObjC** → `__swift5_*` / `__objc_*` sections carry demangleable names.
```

The find-hook is the **section name** itself (Mach-O carries named sections in
`__TEXT`/`__DATA`): `__objc_classname`, `__objc_methname`, `__objc_selrefs` give you ObjC
class and selector names as plain C strings; `__swift5_types`, `__swift5_fieldmd`, … give
you Swift type descriptors whose names are *mangled* (`$s…`) and demangle with
`swift-demangle`. You enumerate the section by name, walk its records, demangle. Same move.

---

## 3. The structural deltas — what changes in your *reader code*

The move is constant; the table is variable; and there is a *third* axis — the **machine
shape** of the target — that changes the arithmetic inside your reader, independent of
which table you read. Chapter 3 stated all three deltas in one sentence
(`course/RE-301-compiled-protections/03_name-recovery.md:392-395`, verbatim):

```text
What changes off-target: 64-bit doubles the pointer fields (records at `+0,+8,+16`);
big-endian flips your `u32`; non-PIE binaries store absolute pointers *directly* (no
relocations to follow — read the pointer fields straight); a different runtime means a
different table from step 2.
```

These map one-to-one onto lines of the Cython extractor you already have, so you can see
*exactly* what to change. The extractor's header states the machine assumptions it bakes
in (`scripts/extract_strtab_relocs.py:1-4,15-18`, verbatim):

```text
#!/usr/bin/env python3
# Extract a Cython __pyx_string_tab from a PIE 32-bit-LE ARM shared object by
# walking .rel.dyn dynamic relocations. (Bash/Python port of the original
# PowerShell implementation — same algorithm, same output format.)
```
```text
# Image is PIE -> R_ARM_RELATIVE (type 23) / R_ARM_ABS32 (type 2, sym 0)
# addends ARE the target vaddrs. Ghidra rebases the image by +0x10000 on
# display, so we emit both the raw ELF vaddr and the Ghidra address.
```

Three assumptions — *PIE*, *32-bit*, *LE* — are stated right there. Each is a delta you
flip for a different machine. Walk them against the real code.

### Delta A — bitness: 64-bit doubles every pointer-field offset

On the 32-bit target a string-tab record is `target` at `+0`, `s` at `+4`, `n` at `+8`.
The extractor encodes that triad literally in its scan (`scripts/extract_strtab_relocs.py:145-149`,
verbatim head of the loop):

```python
v = start_v
while v < end_v:
    this_v = v
    v += 4
    add_a = rel_addend.get(this_v)
```

`this_v`, `this_v + 4`, `this_v + 8` are the `+0/+4/+8` of the 32-bit record (the `+4`/`+8`
indexing is exactly the §3 layout `target/s/n`). On a **64-bit** target every pointer is 8
bytes, so the *same record* is `target` at `+0`, `s` at `+8`, `n` at `+16`, and your reads
become `this_v`, `this_v + 8`, `this_v + 16`, your stride `v += 8`, and your `u32`
pointer-reads become `u64`. The doubling is mechanical, but it is the single most common
porting bug: leave the offsets at `+4/+8` on a 64-bit binary and every record is misread.

### Delta B — endianness: big-endian flips your integer reads

The extractor reads every multi-byte field little-endian — its primitives hard-code `<`
(`scripts/extract_strtab_relocs.py:32-37`, verbatim):

```python
def u32(off):
    return struct.unpack_from("<I", data, off)[0]


def u16(off):
    return struct.unpack_from("<H", data, off)[0]
```

The `<` in `"<I"`/`"<H"` is the LE assumption. On a **big-endian** target (some MIPS,
PowerPC, certain network appliances, and *any* multi-byte field inside a format defined as
BE — e.g. some on-disk metadata) you flip those to `">I"`/`">H"`. Get this wrong and your
section offsets, your reloc types, your length field `n` are all byte-swapped garbage —
and the *symptom* is subtle: the parser runs, finds zero plausible entries, and you waste
an hour suspecting the table layout when the bug is one character.

### Delta C — PIE-ness: non-PIE stores absolute pointers, with no relocation to walk

This is the deepest delta, and it changes the *find-hook* itself. The whole Cython
extractor is built on a property of **PIE** binaries, stated in its header
(`scripts/extract_strtab_relocs.py:6-18`, the reasoning) and executed in its reloc loop
(`scripts/extract_strtab_relocs.py:111-121`, verbatim):

```python
for i in range(rel_count):
    h = reldyn["fileoff"] + i * 8
    r_off  = u32(h)
    r_info = u32(h + 4)
    r_type = r_info & 0xFF
    if r_type in (23, 2):   # R_ARM_RELATIVE / R_ARM_ABS32(sym 0)
        f = v2f(r_off)
        if f is not None:
            rel_addend[r_off] = u32(f)
            kept += 1
print("relocations of interest: %d / %d" % (kept, rel_count))
```

The logic here is: *because the image is position-independent, the linker could not bake
absolute addresses into the record's pointer fields* — it left a **relocation** at each
pointer field, and "the addend is the target vaddr." So the extractor finds records by
their *relocation footprint* (`add_a`/`add_b`, the two adjacent relocs of Chapter 3 §3)
rather than by reading the pointer fields directly.

On a **non-PIE** binary none of this applies. The linker *did* bake absolute addresses
into the pointer fields, so there are **no relocations to walk** — and you read the pointer
fields straight: `target = u32(field+0)`, `s = u32(field+4)`, no `.rel.dyn`, no addend
indirection. This is *simpler*, not harder, but it is structurally a *different reader*:
the entire `rel_addend` machinery above evaporates and is replaced by direct pointer reads.
This is also the structural difference the chapter exercise asks you to articulate — a Go
`pclntab` walker, for instance, finds records by a *magic word and offset table*, with no
relocation walk at all, which is why its reader code looks nothing like this PIE
relocation-walker.

> **Why these three and not more?** Because bitness, endianness, and PIE-ness are the only
> properties of the *machine/format* that change how you *read bytes*. Everything else that
> differs across targets (which section, which magic, which field order) is captured by
> "step 2 picks a different table." Separating the *machine* deltas from the *table* delta
> is what lets you reuse 90% of a reader across wildly different targets.

---

## 4. Worked example — the move, table-agnostic, on the real extractor

The cleanest way to *see* that the move is constant is to factor the real Cython extractor
into the five generic steps and label each with the line that performs it — then note, for
each, the one thing a different toolchain changes. This is the same script you ran in
Chapter 3; here we read it as a *template*.

**Step 1 — identify toolchain & format.** Done by `file` in Chapter 1; the script simply
assumes the result in its header (`scripts/extract_strtab_relocs.py:2`): "a PIE
32-bit-LE ARM shared object." *Off-target:* this is where the toolchain-to-table map (§2)
and the three deltas (§3) are selected.

**Step 2 — pick the name-bearing table.** Encoded as the section lookups
(`scripts/extract_strtab_relocs.py:81-85`, verbatim):

```python
rodata = find_sec(".rodata")
reldyn = find_sec(".rel.dyn")
bss    = find_sec(".bss")
dat    = find_sec(".data")
got    = find_sec(".got")
```

For Cython the table lives across `.rodata` (the bytes), `.rel.dyn` (the footprint), and
`.bss/.data/.got` (the interned-pointer slots). *Off-target:* Go replaces these five
lookups with `find_sec(".gopclntab")` (or a `moduledata` walk); .NET replaces them with
"parse the PE → metadata root → `#Strings` stream"; Swift/ObjC with `find_sec("__objc_methname")`.

**Step 3 — recover the record layout.** The §3 struct, hard-coded as the offsets `+0/+4/+8`
(seen in Delta A). *Off-target:* a Go function record is `{ entry_pc, name_offset }`; a
.NET `#Strings` entry is just a NUL-terminated run; an ObjC selector is a bare C string.

**Step 4 — find each record cheaply (structure, not disassembly).** The reloc-footprint
test (`scripts/extract_strtab_relocs.py:111-121`, shown in Delta C) plus the triad test
that follows in the scan loop (`scripts/extract_strtab_relocs.py:146-149` lead-in, then
the section-membership and length checks below it). *Off-target:* magic word (Go, .NET),
section enumeration (Swift/ObjC), or pointer-linked back-references (C++ RTTI ⇄ vtable).

**Step 5 — emit `address → name`, in *every* address space.** From the header
(`scripts/extract_strtab_relocs.py:17-18`, verbatim): *"Ghidra rebases the image by
+0x10000 on display, so we emit both the raw ELF vaddr and the Ghidra address."* This is
the address-space discipline of Chapter 3 §7 — emit the raw and the tool-rebased column so
you never "lose" a finding by pasting the wrong one. *Off-target:* the rebase constant
changes (IDA's base, dnSpy's RVA→token, Mach-O's preferred VM address), but the *rule*
("emit every address space you might paste into") is invariant.

Run on the home target it produced **1,335** identifiers from a zero-symbol binary
(Chapter 3 §5). Re-skinned per §2 for a different table, steps 3–5 change; steps 1–2 are a
lookup; the *shape* of the work is identical. That is the transfer.

---

## 5. Diagram — toolchain fan-out to the same five-step loop

```{mermaid}
flowchart TD
  T["stripped target binary"] --> FT["<b>file</b> / triage<br/>(Ch.1): arch, bitness,<br/>endianness, PIE?, toolchain"]

  FT --> MAP{"which name-bearing<br/>table must the<br/>runtime keep?"}

  MAP -->|"Cython / CPython"| CY["__pyx_string_tab<br/>+ PyMethodDef"]
  MAP -->|"Go (stripped)"| GO[".gopclntab /<br/>moduledata pclntab"]
  MAP -->|"C++ (RTTI on)"| CPP["RTTI type_info<br/>+ vtables (_ZTS…)"]
  MAP -->|".NET / CLR"| NET["#Strings / #US<br/>metadata streams"]
  MAP -->|"Swift / ObjC"| SW["__swift5_* /<br/>__objc_* sections"]
  MAP -->|"any dynamic lib"| DYN[".dynsym<br/>(imports/exports — FREE)"]

  CY --> LOOP
  GO --> LOOP
  CPP --> LOOP
  NET --> LOOP
  SW --> LOOP
  DYN --> LOOP

  subgraph LOOP["the constant five-step move (Ch.3 §9)"]
    direction TB
    L3["3. recover record layout"] --> L4["4. find records cheaply<br/>(structure, not disasm)"]
    L4 --> L5["5. read → address → name<br/>(emit EVERY address space)"]
    L5 --> L6["6. re-attach to decomp"]
    L6 --> L7["7. verify (2nd method:<br/>self-consistency + re-impl)"]
  end

  subgraph DELTAS["machine deltas → your READER code (§3)"]
    direction TB
    DA["A · 64-bit ⇒ fields at +0/+8/+16<br/>(double every pointer offset)"]
    DB["B · big-endian ⇒ flip u32/u16<br/>('<I' → '>I')"]
    DC["C · non-PIE ⇒ read pointers DIRECT<br/>(no .rel.dyn to walk)"]
  end

  DELTAS -. "change arithmetic inside step 4–5,<br/>independent of which table" .-> LOOP

  classDef free fill:#dfd,stroke:#393
  classDef delta fill:#fde,stroke:#b36
  class DYN free
  class DA,DB,DC delta
```

The figure is the chapter in one picture: triage funnels into a *table choice* (the
fan-out), every table feeds the **same** five-step loop, and the three machine deltas are a
sidebar that edits the arithmetic *inside* the loop without touching its shape. `.dynsym`
is colored as the free baseline you take on every target before committing to a
toolchain-specific table.

---

## 6. Recreate-anywhere recipe

This is Chapter 3 §9 with the per-toolchain step (2) and the deltas turned into the *spine*
rather than a closing aside. The numbered move is unchanged; what this chapter adds is the
*lookup* at step 2 and the *machine-shape edit* alongside step 4–5.

1. **Triage the artifact (Chapter 1).** `file the.bin`; record **arch, bitness,
   endianness, PIE-vs-fixed, and the toolchain** (Cython `.so`, Go, C++/RTTI, .NET PE,
   Swift/ObjC Mach-O, …). These five facts drive both the table choice and the reader
   deltas. From the file-triage step that begins this for any unknown artifact
   (`course/02_getting_artifacts.md:56-66`, verbatim):
   ```bash
   ## Find the subsystem's files
   ...
   Identify the *type* of each before choosing a tool:

   file rootfs/.../prtouch_v3_wrapper.cpython-39.so
   # ELF 32-bit LSB shared object, ARM  -> a native library, NOT Python bytecode
   ```
   ```text
   This single `file` command is the fork in the road:
   - `.pyc` → Python bytecode → decompile with `decompyle3` (Py3.9) / `uncompyle6` (≤3.8).
   - `.cpython-3x.so` → **native ELF** → `decompyle3` does **not** apply; this is a
     Ghidra/`strings` job (Chapters 5+).
   ```
   (As in Chapter 1, the quoted note's "(Chapters 5+)" is the source-note numbering; in
   published RE 301 the Ghidra/`strings` work begins at **Chapter 2** and the name/thunk
   recovery runs through **Chapters 3–5**.)
2. **Take the free baseline first: `.dynsym`.** `readelf --dyn-syms` / `nm -D` /
   `objdump -T` / `strings | grep -i lib`. You get imports/exports for nothing. Note what
   it *cannot* give you (internal names) — that gap is what step 3 fills.
3. **Look up the toolchain's name-bearing table (§2 map):**
   | toolchain | table | find-hook |
   |---|---|---|
   | Cython/CPython | `__pyx_string_tab` + `PyMethodDef` | adjacent-reloc triad |
   | Go (stripped) | `.gopclntab` / `moduledata` | magic `0xFFFFFFFx` + header |
   | C++ (RTTI) | `type_info` names + vtables | `_ZTS`/`_ZTI`/`_ZTV`, vtable back-ptr |
   | .NET | `#Strings` / `#US` streams | metadata-root magic `BSJB` |
   | Swift/ObjC | `__swift5_*` / `__objc_*` | Mach-O section name |
   | any dyn lib | `.dynsym` | always present |
4. **Recover that table's record layout** — from the runtime's source/headers (best) or by
   reversing one record by hand. Write down field sizes *for the target's bitness*.
5. **Read it structurally**, emitting `address → name`, and **apply the machine deltas to
   your reader**: 64-bit ⇒ pointer fields at `+0/+8/+16` and `u64` reads (Delta A);
   big-endian ⇒ flip `"<I"`→`">I"` (Delta B); non-PIE ⇒ read pointer fields directly with
   no relocation walk (Delta C). Emit *every* address space you might paste into (raw vs
   tool-rebased).
6. **Re-attach** names to the decompilation (rename in the tool's API, or annotate the C
   dump as in Chapter 3 §6).
7. **Verify by a second method** — self-consistency (every record passed an internal
   check) *and* an independent re-implementation that agrees to the byte (Chapter 3 §8),
   or cross-check a handful against `.dynsym`/known strings.

What still changes after all this: a *different runtime means a different table at step 3*
— but steps 1, 2, 6, 7 and the delta-set in 5 are invariant across every target you will
meet.

---

## 7. Pitfalls

- **Skipping the free `.dynsym` pass and going straight to the hard table.** You can burn
  an hour recovering an internal name that was an *exported* symbol all along. Symptom: a
  name you "recovered" turns out to also appear in `readelf --dyn-syms`. Fix: always do
  §2.1 first; only the names *absent* from `.dynsym` need the toolchain table.
- **Porting the Cython offsets to a 64-bit target unchanged.** Leaving fields at `+4/+8`
  on a 64-bit binary misreads every record. Symptom: zero entries, or entries whose
  "string pointer" lands outside `.rodata`. Fix: Delta A — fields at `+0/+8/+16`, `u64`
  reads, stride `+= 8`.
- **Forgetting endianness on a BE target (or a BE *field* in an LE file).** Symptom: the
  parser runs cleanly and finds *nothing*, because section offsets and the length field
  are byte-swapped. Fix: Delta B — flip `"<I"`→`">I"`; and remember some *formats* (network
  metadata, certain on-disk tables) are BE even inside an LE binary.
- **Walking relocations on a non-PIE binary that has none.** You will find an empty
  `rel_addend` and conclude "no string table" when the table is right there with absolute
  pointers baked in. Symptom: `relocations of interest: 0 / N`. Fix: Delta C — read the
  pointer fields *directly*; the relocation-footprint find-hook simply does not apply to
  fixed-address images.
- **Treating the wrong address space as canonical (the Chapter-3 §7 trap, generalized).**
  Every tool rebases differently (Ghidra `+0x10000`, IDA's base, dnSpy RVA↔token, Mach-O
  preferred VM address). Symptom: you "lose" a name that is right in front of the
  decompiler. Fix: emit *both* raw and tool-rebased columns and always know which space a
  number is in before acting on it.
- **Assuming the table is full when the toolchain stripped *it* too.** A non-RTTI C++
  build has *no* class names; a Go binary built with `-ldflags="-s -w"` *keeps* `pclntab`
  (the runtime needs it) but a *trimmed* one can lose the file/line detail; an obfuscated
  .NET assembly can have `#Strings` rewritten to gibberish. Symptom: the table is present
  but its contents are meaningless. Fix: confirm the table is *intact* before trusting it —
  the runtime-must-keep-a-table principle guarantees the table *exists*, not that it is
  un-obfuscated.

---

## 8. Exercise

Pick a toolchain you have **not** studied in this volume — **Go** or **.NET** — and run the
whole move on it.

1. **Acquire a stripped sample.** Go: build a trivial program with several named functions
   and strip it (`go build && strip ./prog`, or grab any stripped Go CLI). .NET: compile a
   small C# library (`dotnet build -c Release`) and take the resulting managed DLL.
2. **Triage it (step 1).** `file ./prog` (Go: `ELF 64-bit … statically linked, stripped`;
   .NET: `PE32 … Mono/.Net assembly`). Write down arch, bitness, endianness, PIE-ness.
3. **Take the free baseline (step 2).** Run `readelf --dyn-syms` (Go) — note how little it
   gives you for a static binary, which *motivates* the toolchain table.
4. **Find the name-bearing table from this chapter's map (§2).** Go: locate `.gopclntab`
   (`readelf -S | grep gopclntab`) or scan for the `pclntab` magic `0xFFFFFFFx`. .NET:
   parse to the metadata root (`BSJB` signature) and find the `#Strings` stream (or open in
   ILSpy/dnSpy and view the `#Strings`/`#US` heaps).
5. **Recover at least ten symbol names** from that table — function names from the Go
   `pclntab`, or type/method names from .NET `#Strings`. List them.
6. **Write the one structural difference (the deliverable):** in one paragraph, state the
   *single* way your reader code for this table differs from the Cython relocation-walker of
   Chapter 3. (Expected answer for Go: you locate records by a **magic word + header +
   offset table**, not by an *adjacent-relocation pair* — a Go `pclntab` walker does **no
   relocation walk at all**, which is Delta C in its purest form. Expected for .NET: the
   "table" is a CLR metadata *stream* you index by *token*, not a relocation-flagged C
   array — the `find` step is "parse the stream directory," not "scan writable slots.")

> **Checkpoint:** you can now meet a stripped binary from a toolchain you have never
> reversed, name the table its runtime is forced to keep, recover that table's layout, read
> it structurally with the three machine deltas applied to your reader, re-attach the names,
> and verify — i.e. you have generalized the entire volume from *one* table to the
> *toolchain-to-table map*. This closes the name-recovery arc of Volume 301; the capstone
> ("name a stripped binary") asks you to do it cold, end to end, on a target you choose.
