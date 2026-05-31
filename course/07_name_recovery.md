> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 7 — Recovering names from a stripped binary (`.rel.dyn`)

The `.so` is *stripped*: Ghidra names everything `FUN_000ddc1c`, `DAT_0014a2a8`.
Reading 30,000 lines of `FUN_x` calling `FUN_y` is hopeless. But Cython, to build
Python objects at runtime, embeds a table of **every identifier from the original
`.pyx`** — method names, attribute names, gcode strings. Recover that table and you
can re-attach human names to the binary. This chapter is the single biggest
force-multiplier in the project.

## What `__pyx_string_tab` looks like

Cython emits a static array of string descriptors. On a 32-bit target each entry is
roughly:

```c
struct __Pyx_StringTabEntry {
    PyObject **target;   // a slot in .bss where the interned PyObject* will live
    const char *s;       // pointer into .rodata: the actual C string bytes
    Py_ssize_t  n;       // length (strlen, or strlen+1 depending on Cython version)
    const char *encoding;// usually NULL
    char is_unicode, is_str, intern;   // flags
};
```

The two pointers (`target`, `s`) are the key. In a **position-independent** shared
object (PIE), absolute pointers can't be baked in at link time — they're filled in at
load time by the dynamic loader using **relocations**. So each `target`/`s` pointer
shows up as a relocation entry in the `.rel.dyn` section.

## The insight that makes recovery mechanical

A string-table entry is recognizable purely by its **relocation footprint**:

- a relocation at file offset `O` whose addend points into **.bss/.data/.got**
  (that's `target`), and
- a relocation at `O+4` whose addend points into **.rodata** (that's `s`), and
- a static 4-byte length at `O+8` that **equals `strlen(s)`** (or `strlen+1`).

Two adjacent relocations with the right target *sections*, plus a length that matches
the string they point at, is a string-table entry with extremely low false-positive
rate. No disassembly required — just ELF structure arithmetic.

For a PIE, `R_ARM_RELATIVE` (type 23) relocations store the target vaddr directly as
the addend, and `R_ARM_ABS32` (type 2) with symbol 0 behaves the same. So "read the
addend" = "read the pointer."

## The script

`scripts/extract_strtab_relocs.py` does exactly this in plain Python 3 (stdlib
`struct` only — no `pyelftools`, no external tools), so it's reproducible anywhere a
Python 3 runs. (Invoke it as `py -3 scripts/extract_strtab_relocs.py <in.so> <out.tsv>`
on this Windows box — bare `python` is a dead Microsoft-Store stub here.)

1. Walk the **section header table** to locate `.rodata`, `.rel.dyn`, `.bss`,
   `.data`, `.got` (vaddr + file offset + size of each).
2. Build a `vaddr → file offset` translator (skipping `.bss`, which has no file
   bytes — `SHT_NOBITS`).
3. Read every relocation (`r_offset`, `r_info` — 8 bytes each); keep types 23 and 2.
4. Index them as `r_offset → addend`.
5. Scan every 4-aligned address in the writable range. If both it *and* `+4` are
   relocated, and addend-A lands in .got/.data/.bss and addend-B lands in .rodata,
   read the string at B and the length at `+8`. If the length matches, **emit it.**

The core of the scan loop (note: increment-first so a `continue` can't infinite-loop):

```python
v = start_v
while v < end_v:
    this_v = v
    v += 4
    add_a = rel_addend.get(this_v)          # -> .bss/.data/.got slot
    if add_a is None:
        continue
    add_b = rel_addend.get(this_v + 4)      # -> .rodata string ptr
    if add_b is None:
        continue
    if not (bss_lo <= add_a < bss_hi):
        continue
    if not (rodata_lo <= add_b < rodata_hi):
        continue
    declared_len = u32(v2f(this_v + 8))
    s = read_str(add_b)
    if not s or (declared_len != len(s) and declared_len != len(s) + 1):
        continue
    # emit: slot_addr(Ghidra), slot_addr(elf), string_addr(elf), length, string
```

Output is a TSV mapping a **.bss slot address → the interned string** that will live
there. Each row links a Ghidra `DAT_xxxxxxxx` (a global the decompiled code reads) to
a real Python identifier.

> **One decode subtlety:** read the bytes as ASCII and map anything ≥ `0x80` to `?`.
> A few of Creality's error strings have non-ASCII (Chinese) bytes; rendering them as
> `?` keeps the TSV clean and the addresses/lengths exact. (When we ported this parser
> between two languages, holding to that one convention made the output **byte-for-byte
> identical** across implementations — a free correctness check: if your parser
> reproduces a known-good table exactly, the ELF arithmetic is right.)

## The +0x10000 rebase gotcha

We work in raw ELF vaddrs, but **Ghidra rebases the image by `+0x10000`** when it
displays addresses. The script emits both: the raw ELF address *and* the Ghidra
address (`addA + 0x10000`), so you can paste either into the right tool. Mixing the
two up is a classic way to "lose" a function that's actually right there — always
know which address space you're in.

## What this buys you

After running it you have a dictionary like:

```
0x0014a2b8  ...  cmd_BED_MESH_CALIBRATE
0x0014a2c4  ...  get_bst_time
0x0014a2d0  ...  _handle_resault
0x0014a2dc  ...  pres_cfg_regs
0x0014a2e8  ...  start_print_temp
```

Now when a decompiled function loads `DAT_0014a2c4` and calls through it, you know
it's invoking `get_bst_time`. The stripped binary starts speaking Python again.
Cython wrapper/impl pairs follow the convention `__pyx_pw_<name>` (the C-level method
wrapper) and `__pyx_pf_<name>` (the actual implementation body) — recovering the
name tells you which is which.

Next: [Chapter 8 — Resolving PLT thunks and Cython helpers with the CPython source](08_thunks_and_helpers.md)
