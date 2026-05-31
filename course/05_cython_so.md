> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 5 — The wall: Cython `.so` and why you can't just decompile it

You've read the loaders. You've mapped the MCU protocol. Now you open `prtouch_v3.py`
to read the real host logic and find… almost nothing:

```python
from .prtouch_v3_wrapper import PrtouchV3Wrapper   # <- a .so
def load_config(config):
    return PrtouchV3Wrapper(config)
```

The logic is in `prtouch_v3_wrapper.cpython-39.so`. This is the wall. Understanding
*exactly* what kind of wall it is decides everything you do next.

## Two very different kinds of "compiled Python"

Beginners conflate these. They could not be more different to attack:

| | Python bytecode (`.pyc`) | Cython native (`.cpython-3x.so`) |
|---|---|---|
| What it is | CPython bytecode for the VM | **Compiled machine code** (ARM ELF here) |
| Made by | `python -m compileall` | the **Cython** compiler (`.pyx`→C→`gcc`) |
| Decompile with | `decompyle3` (3.9), `uncompyle6` (≤3.8) | **nothing** turns it back to Python |
| Recover source? | yes, often near-perfect | no — only machine code |
| Right tool | a bytecode decompiler | **Ghidra / `strings`** |

The naming gives it away: `*.cpython-39.so` means "compiled for CPython 3.9 ABI, as
a native shared object." Confirm with one command — and this is the single most
important diagnostic in the whole project:

```bash
file prtouch_v3_wrapper.cpython-39.so
# ELF 32-bit LSB shared object, ARM, EABI5 ... dynamically linked, stripped
```

`ELF ... ARM ... stripped` = native code with the symbol names removed. No bytecode
decompiler applies. You are now doing **binary** reverse engineering of ARM machine
code, exactly as if it were a hand-written C library — with two twists that make it
*easier* than arbitrary C (next section).

## Why Cython output is more tractable than arbitrary C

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

So the plan for the rest of the book:

- **Ch. 6** — get Ghidra to decompile the whole `.so` to C, in batch, reproducibly.
- **Ch. 7** — recover the names from `__pyx_string_tab` by walking ELF relocations.
- **Ch. 8** — identify the CPython-API helper functions so the decompiled C reads as
  Python operations.
- **Ch. 9** — actually read the resulting 30,000-line functions.

## A note on the interpreter version

`cpython-39` and our confirmed `Python 3.9.12` (Ch. 2) matter for one more thing:
the **exact CPython C-API and the exact Cython runtime** present in this `.so` match
that interpreter. When we identify a helper as, say, `_Py_Dealloc`, we cross-check it
against the *actual* CPython 3.9.12 source (we keep a copy in
`reference/Python-3.9.12/`), not against a guess. That source tree is a second source
in the golden-rule sense.

Next: [Chapter 6 — Driving Ghidra headlessly](06_ghidra_headless.md)
