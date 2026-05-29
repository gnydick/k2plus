# RE 301 · Chapter 1 — Compiled-Python Triage: `.pyc` Bytecode vs Cython Native `.so`

> **Objective.** Given any artifact someone calls "compiled Python," decide **in one
> command** whether it is **VM bytecode** (recoverable to near-source with a bytecode
> decompiler) or **native machine code** (a binary-RE problem). After this chapter you
> will never again point `uncompyle6` at an ELF, or open Ghidra on a `.pyc` — you will
> read the toolchain's own self-description, branch correctly, and pick up the names the
> format already hands you for free.

---

## 1. Concept

"Compiled Python" is an overloaded phrase that hides a fork in the road wide enough to
waste a week. There are two completely different things people mean by it, and the
attack on each shares *nothing* with the other:

1. **CPython bytecode** — the `.pyc` you get from importing a module or running
   `python -m compileall`. It is *not* machine code; it is instructions for the CPython
   *virtual machine*. The original source structure (functions, classes, names,
   docstrings, line numbers) is largely preserved in the code object, so a **bytecode
   decompiler** (`decompyle3`, `uncompyle6`) can reconstruct near-original `.py`.

2. **Cython native extension** — a `.pyx` (or `.py`) run through the **Cython** compiler,
   which emits C that calls the CPython C-API, then through `gcc` to a **native shared
   object** (`*.cpython-3x.so`, a real ELF/Mach-O/DLL). There is no bytecode inside. It
   is ARM/x86 machine code. **No tool turns it back into Python.** You reverse it as you
   would any stripped C library — with `strings`, `readelf`, and Ghidra.

The transferable principle of this chapter: **the format announces itself, and the
toolchain leaves a fingerprint in the filename and the file header.** Your job is to
read that fingerprint *before* committing to a tool. The single command `file` resolves
the fork almost every time; the filename's ABI tag (`cpython-39`) and, for the native
branch, the dynamic-dependency list (`libpython3.9.so.1.0`) corroborate it and even
start the name-recovery for you.

> This is the gateway chapter of Volume 301. Get the triage wrong and every later
> chapter (headless Ghidra, name recovery from the string-tab, thunk resolution) is
> aimed at the wrong target. Get it right and you have already eliminated 90% of the
> blind alleys.

---

## 2. The worked target: one directory, both kinds, side by side

Our target is genuinely instructive because Creality shipped **both** kinds of compiled
Python in the *same directory*, for the *same subsystem*. From the chapter that pulled
the artifacts out of the firmware image, here is the file census and the decision it
forces (`course/02_getting_artifacts.md:46-66`, verbatim):

```bash
## Find the subsystem's files

Klipper host extensions live in a predictable place:

find rootfs -path '*klipper/klippy/extras/*' -name '*prtouch*'
# -> prtouch.py (v1, readable!), prtouch_v2.py, prtouch_v3.py (loaders)
#    prtouch_v3_wrapper.cpython-39.so   (the compiled logic)
#    prtouch.pyc / prtouch_v2.pyc / prtouch_v3.pyc (bytecode)

Identify the *type* of each before choosing a tool:

file rootfs/.../prtouch_v3_wrapper.cpython-39.so
# ELF 32-bit LSB shared object, ARM  -> a native library, NOT Python bytecode
```

And the fork in the road itself, stated as a rule (`course/02_getting_artifacts.md:63-67`):

```text
This single `file` command is the fork in the road:
- `.pyc` → Python bytecode → decompile with `decompyle3` (Py3.9) / `uncompyle6` (≤3.8).
- `.cpython-3x.so` → **native ELF** → `decompyle3` does **not** apply; this is a
  Ghidra/`strings` job (Chapters 5+).
```

The "(Chapters 5+)" there is the **source-note** numbering (`course/05_cython_so`), not
this volume's: in published RE 301 the Ghidra/`strings` work begins at **Chapter 2**
(headless Ghidra) and the name/thunk recovery runs through **Chapters 3–5**.

That is the entire chapter in two bullets. The rest is *learning to trust it* — proving
to yourself, on the real bytes, that each diagnostic means what it claims, so that when
you meet an artifact whose extension is a lie (renamed, embedded, or stripped of its
suffix) you can still call it correctly from the header alone.

The two kinds are laid out as a decision table in the source notes
(`course/05_cython_so.md:17-26`, verbatim):

```text
| | Python bytecode (`.pyc`) | Cython native (`.cpython-3x.so`) |
|---|---|---|
| What it is | CPython bytecode for the VM | **Compiled machine code** (ARM ELF here) |
| Made by | `python -m compileall` | the **Cython** compiler (`.pyx`→C→`gcc`) |
| Decompile with | `decompyle3` (3.9), `uncompyle6` (≤3.8) | **nothing** turns it back to Python |
| Recover source? | yes, often near-perfect | no — only machine code |
| Right tool | a bytecode decompiler | **Ghidra / `strings`** |
```

The project's own field notes name the same dichotomy as a *recurring Creality pattern*
to recognize on sight (`CLAUDE.md`, "Common Creality patterns", verbatim):

```text
- **Compiled-only modules**: Creality ships some modules compiled, in TWO distinct forms
  — do not confuse them. (a) Python bytecode `.pyc`: decompile with `uncompyle6` (Py2.7)
  / `decompyle3` (Py3). (b) **Cython native `.cpython-3x.so`** (e.g.
  `prtouch_v3_wrapper.cpython-39.so`, `box_wrapper`): these are stripped ARM ELF shared
  objects, NOT bytecode — `uncompyle6`/`decompyle3` do NOT apply; use `strings` + Ghidra,
  and recover gcode/config/MCU-command names from the embedded literals. The K2 Plus host
  interpreter is **Python 3.9**.
```

---

## 3. The one command — run it on the *real* artifacts

Everything above is doctrine. Here is the doctrine executed on this repo's actual files,
this session, with the **verbatim** output of `file` over all three artifact kinds at
once:

```text
$ file rootfs/usr/share/klipper/klippy/extras/prtouch.pyc \
       rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py \
       rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so
rootfs/usr/share/klipper/klippy/extras/prtouch.pyc:                      Byte-compiled Python module for CPython 3.9, hash-based, check-source flag set, hash: 0x2a997d9f3946dccd
rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:                    Python script, ASCII text executable, with CRLF line terminators
rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so: ELF 32-bit LSB shared object, ARM, EABI5 version 1 (SYSV), dynamically linked, stripped
```

Read those three lines as the three roads:

- **`prtouch.pyc` → `Byte-compiled Python module for CPython 3.9`.** `file` itself
  decoded the magic and told you it is *bytecode for CPython 3.9*. This is the
  `decompyle3` road. `file` even reports `hash-based, check-source flag set` — that is
  the PEP-552 deterministic-pyc header variant, which only confirms further that this is
  a genuine CPython bytecode container, not machine code.
- **`prtouch_v3.py` → `Python script, ASCII text executable`.** Plain source. No tool
  needed — just read it (Volume 101's "read the readable layer first"). It is in the
  same directory precisely so the *loader* stays human-readable while the *logic* hides
  in the `.so` next to it.
- **`prtouch_v3_wrapper.cpython-39.so` → `ELF 32-bit LSB shared object, ARM, EABI5
  version 1 (SYSV), dynamically linked, stripped`.** This is the wall. `ELF … ARM …
  stripped` = native machine code with the symbol table removed. **No bytecode
  decompiler applies.** This is the Ghidra/`strings` road, and it is the spine of the
  rest of Volume 301.

The source notes call this exact `file` invocation "the single most important diagnostic
in the whole project" (`course/05_cython_so.md:28-39`, verbatim):

```text
The naming gives it away: `*.cpython-39.so` means "compiled for CPython 3.9 ABI, as
a native shared object." Confirm with one command — and this is the single most
important diagnostic in the whole project:

file prtouch_v3_wrapper.cpython-39.so
# ELF 32-bit LSB shared object, ARM, EABI5 ... dynamically linked, stripped

`ELF ... ARM ... stripped` = native code with the symbol names removed. No bytecode
decompiler applies. You are now doing **binary** reverse engineering of ARM machine
code, exactly as if it were a hand-written C library
```

---

## 4. Landmark walkthrough — what each diagnostic actually *is*

`file` is fast, but it is reading underlying structure you should be able to read
yourself, because the day will come when `file` is unavailable, lies, or the suffix has
been stripped. Walk each load-bearing landmark down to its bytes.

### Landmark A — the `.pyc` magic number (the bytecode fingerprint)

A `.pyc` begins with a 4-byte magic number that pins the exact CPython bytecode version.
Here are the first four bytes of the real `prtouch_v3.pyc` (captured this session):

```text
$ xxd -l 4 rootfs/usr/share/klipper/klippy/extras/prtouch_v3.pyc
00000000: 610d 0d0a                                a...
```

The first two bytes little-endian decode to the magic value:

```text
$ printf '%d\n' 0x0d61
3425
```

`3425` is **CPython 3.9's** bytecode magic. (The two trailing bytes `0d 0a` — `\r\n` —
are a fixed sanity guard CPython appends so that naive FTP/ASCII transfers that mangle
newlines corrupt the magic and the file is rejected rather than silently misinterpreted.)
This is why `file` could print `Byte-compiled Python module for CPython 3.9` without
looking at anything but the header: the magic *is* the version. The lesson — **a `.pyc`
self-identifies in its first four bytes**, and that number both confirms "this is
bytecode" and tells you which decompiler era to reach for.

### Landmark B — the filename ABI tag `.cpython-39.so`

`prtouch_v3_wrapper.cpython-39.so` is not arbitrarily named. The middle token is a
**CPython extension-module ABI tag**, and it decodes:

```
prtouch_v3_wrapper  .  cpython-39  .  so
└── module name ────┘  └── ABI tag ┘  └── native shared-object suffix
                          │   │
                          │   └── minor: Python 3.9
                          └────── implementation: CPython
```

This token does **double duty**, and that is the side-note in the diagram below:

1. **Native-vs-bytecode:** the presence of an ABI tag + `.so` (not `.pyc`) says the
   importer expects to `dlopen` a *native* extension and call its `PyInit_*` entry point —
   i.e. machine code, the Ghidra road.
2. **Interpreter version:** `39` says the C-API and Cython runtime baked into this binary
   match **CPython 3.9** exactly. That is the same version `file` reported for the `.pyc`,
   and the same version proven independently in Landmark C — three sources agreeing on
   3.9 is the golden-rule cross-check Volume 101 demands.

The source notes spell out the convention (`course/05_cython_so.md:27-29`, verbatim):

```text
The naming gives it away: `*.cpython-39.so` means "compiled for CPython 3.9 ABI, as
a native shared object."
```

### Landmark C — the dynamic dependencies prove "native, linked against CPython 3.9"

The strongest single piece of evidence that this `.so` is native code *bound to a
specific CPython* is its own list of shared libraries it needs at load time. Those NEEDED
names survive in the dynamic section even though the binary is stripped, and they show up
plainly in `strings`. From the captured strings of the real `.so`
(`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:1-40`, verbatim head):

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
PyExc_ValueError
PyExc_NameError
PyExc_UnboundLocalError
PyDict_Size
PyExc_SystemError
Py_EnterRecursiveCall
Py_LeaveRecursiveCall
PyErr_Occurred
PyLong_FromLong
PyObject_Call
PyObject_IsTrue
_Py_TrueStruct
_Py_FalseStruct
_Py_NoneStruct
PyObject_GetAttr
PyErr_ExceptionMatches
PyExc_AttributeError
PyExc_ImportError
PySequence_Contains
PyType_Ready
PyOS_snprintf
Py_GetVersion
PyErr_WarnEx
PyUnicode_FromString
PyUnicode_FromFormat
PyTuple_Pack
PySlice_New
```

Three facts fall out of this block, and each one is independently load-bearing:

1. **`librt.so.1`, `libpthread.so.0`, `libpython3.9.so.1.0`** — these are the `DT_NEEDED`
   dynamic dependencies. A `.pyc` has *no* dynamic dependencies — it is data the VM reads.
   A file that **needs `libpython3.9.so.1.0`** is *native code that calls into the CPython
   3.9 runtime*. This is the definitive "it's a Cython/C extension, not bytecode"
   confirmation, and it re-confirms 3.9 a third time (matching Landmarks A and B).
2. **The `Py*` symbols are imported CPython C-API functions** — `PyErr_SetString`,
   `PyObject_GetAttr`, `PyDict_Size`, `PyTuple_Pack`, … These are the *undefined* symbols
   the loader resolves out of `libpython3.9.so` at load time. They survive stripping
   because they live in `.dynsym` (dynamic symbols), which a runtime-linked binary
   *cannot* discard — it needs them to bind. This is the "free" name recovery already
   visible: even before Ghidra, you know this module manipulates Python dicts, tuples,
   attributes, and raises `TypeError`/`ValueError`/`AttributeError`.
3. The density of `Py*` calls is the Cython tell. Hand-written C extensions call a few
   C-API functions; **Cython** output calls the C-API for *everything* (every attribute
   access, every add, every truth test). A wall of `PyNumber_*`, `PyObject_GetAttr`,
   `PyDict_*` is the signature of machine-generated Cython — which is exactly why the next
   chapters can read this binary back toward Python idiom by idiom.

The deeper into the strings the same picture holds — the import list is almost entirely
CPython C-API (`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:90-119`, verbatim):

```text
PyMethod_New
PyUnicode_InternFromString
_PyThreadState_UncheckedGet
PyFrame_New
PyEval_EvalFrameEx
PyTuple_New
PyMem_Malloc
PyMem_Realloc
PyTraceBack_Here
PyNumber_Subtract
PyNumber_Power
PyErr_SetNone
PyExc_StopIteration
PyNumber_Add
PyNumber_Multiply
PyNumber_TrueDivide
PyNumber_Negative
PyModule_NewObject
PyDict_GetItemWithError
PyExc_KeyError
PyMapping_Keys
PySequence_GetItem
PyDict_SetItem
PyExc_IndexError
PyDict_Type
PyDict_Items
PyUnicode_AsUTF8String
PyErr_GivenExceptionMatches
PyImport_AddModule
PyObject_SetAttrString
```

`PyEval_EvalFrameEx`, `PyFrame_New`, `PyTuple_New`, `PyNumber_Add`, `PyDict_SetItem` —
this is the entire vocabulary of "run Python from C." A bytecode file contains none of
this; it *is* the input *to* `PyEval_EvalFrameEx`. Seeing these symbols **imported** (not
defined) is the final proof you are on the native road.

> **Why this matters for the rest of the volume.** The `Py*` imports you just read are
> exactly the symbols that *do* resolve in Ghidra's decompilation (they live in
> `.dynsym`), while the module's own functions show up as `FUN_…` and its globals as
> `DAT_…`. Recognizing that split here — imported C-API names survive, internal names are
> stripped — is the setup for Chapter 3's name recovery (read the `__pyx_string_tab`) and
> Chapter 4's thunk resolution (map the `FUN_` helpers back to `__Pyx_*`/C-API).

---

## 5. Diagram — the triage decision tree

```{mermaid}
flowchart TD
  A["artifact someone calls<br/>'compiled Python'"] --> F["run: <b>file ARTIFACT</b>"]

  F --> B1{"output says…"}

  B1 -->|"'Byte-compiled Python module<br/>for CPython 3.x'<br/>(magic 0x0d61 = 3425 → 3.9)"| BC["BYTECODE branch<br/>(.pyc / VM instructions)"]
  B1 -->|"'ELF … ARM … stripped'<br/>(or Mach-O / PE)"| NAT["NATIVE branch<br/>(machine code)"]
  B1 -->|"'Python script, ASCII text'"| SRC["plain source —<br/>just read it"]

  BC --> BCV{"interpreter version?"}
  BCV -->|"3.9 (≤3.10)"| D3["decompyle3"]
  BCV -->|"≤3.8 / 2.7"| U6["uncompyle6"]
  D3 --> NEARSRC["near-source .py recovered"]
  U6 --> NEARSRC

  NAT --> TOOLS["strings + readelf + Ghidra<br/>(NO bytecode decompiler)"]
  TOOLS --> FREE[".dynsym: imported Py* names<br/>survive = 'free' recovery"]
  TOOLS --> NEXT["→ Ch.2 headless Ghidra<br/>→ Ch.3 __pyx_string_tab names<br/>→ Ch.4 thunks → C-API"]

  ABI["filename ABI tag<br/><b>.cpython-39.so</b>"] -. "decodes to TWO decisions" .-> NAT
  ABI -. "minor version 39" .-> BCV
  NEEDED["DT_NEEDED:<br/>libpython3.9.so.1.0<br/>librt / libpthread"] -. "proves native+CPython-linked" .-> NAT

  classDef trap fill:#fde,stroke:#b36
  class NAT,TOOLS trap
```

The side-channel arrows are the point of the figure: the **`.cpython-39`** ABI tag feeds
*both* the native-vs-bytecode decision *and* the interpreter-version decision, and the
**`DT_NEEDED` list** (`libpython3.9.so.1.0`) is the corroborating proof of the native
branch. You never rely on a single signal — `file`, the filename tag, and the dynamic
deps all have to agree, and here they do (all three say "native, CPython 3.9").

---

## 6. Recreate-anywhere recipe

The artifacts change; the triage move does not.

1. **Run `file ARTIFACT` first, always.** It decodes the container before you commit a
   tool. Note the *exact* string. The three answers you care about:
   - `Byte-compiled Python module for CPython X.Y …` → **bytecode** branch.
   - `ELF … / Mach-O … / PE32 … , … stripped` → **native** branch.
   - `Python script, … text …` → plain source; read it.
2. **If `file` is unavailable or the suffix was renamed, read the header yourself.**
   - First 4 bytes are a known CPython magic (e.g. `61 0d 0d 0a` = 3425 = Py3.9) → `.pyc`.
     The trailing `0d 0a` after the magic is the CPython sanity guard. Magic→version
     tables ship in CPython's `Lib/importlib/_bootstrap_external.py`.
   - First bytes `7f 45 4c 46` (`\x7fELF`) → ELF native; `cf fa ed fe`/`fe ed fa cf` →
     Mach-O; `4d 5a` (`MZ`) → PE/DLL. Native branch.
3. **On the bytecode branch, match the decompiler to the version.** Py3.9–3.10 →
   `decompyle3`; Py2.7–3.8 → `uncompyle6`; newer 3.11+ → `decompyle3` forks /
   `pycdc`. Wrong-version decompilers silently mis-decode opcodes — pin the version from
   the magic, not a guess.
4. **On the native branch, confirm it is a *Python extension* (not generic C) and pin
   the interpreter.** Check the filename ABI tag (`.cpython-3x-<plat>.so`,
   `.pyd` on Windows) and the dynamic dependencies: a `DT_NEEDED` on `libpythonX.Y` (Linux),
   `Python.framework` (macOS), or `pythonXY.dll` (Windows) proves "native code linked
   against CPython X.Y." `readelf -d` / `otool -L` / Dependency Walker / a quick
   `strings | grep -i libpython` all surface it.
5. **Harvest the free names before opening a decompiler.** Dump exported/imported dynamic
   symbols (`readelf --dyn-syms`, `nm -D`, `objdump -T`, or just `strings`). For a Cython
   `.so` the imported `Py*`/`__Pyx_*` names tell you the operation vocabulary immediately;
   the `PyInit_<modname>` export confirms the module identity.
6. **Only now choose heavy tooling.** Bytecode → the matched decompiler. Native → Ghidra
   (Chapter 2) plus the name-recovery and thunk work (Chapters 3–4).

What changes off-target: a **frozen/embedded** interpreter (PyInstaller, `freeze`,
`py2exe`) wraps `.pyc` *inside* a native EXE — `file` says "ELF/PE," but the payload is
bytecode you must first carve out (look for the `PYZ`/`pyi` markers, then unpack, then
decompile). **Nuitka** compiles Python to C like Cython but with a different runtime — it
is the native branch, but the recoverable string table differs. **PyPy** `.pyc` uses a
different magic. The decision *shape* is identical: read the container, branch, harvest
free names, then commit.

---

## 7. Pitfalls

- **Trusting the suffix instead of the header.** A `.so` can be renamed `data.bin`; a
  `.pyc` can be renamed `module.dat`. The extension is a hint, not proof. `file` (or the
  4-byte magic) is the source of truth. Symptom: `uncompyle6` chokes with a binary-junk
  traceback (you fed it an ELF) or Ghidra shows a tiny "file with no code" (you fed it
  bytecode). Fix: run `file`; read the magic.
- **Pointing a bytecode decompiler at a `.cpython-3x.so`.** This is *the* canonical
  beginner mistake and the reason CLAUDE.md flags it as a recurring Creality trap. There
  is **nothing** inside the `.so` for `decompyle3` to read — it is machine code. Symptom:
  the tool errors immediately or emits nonsense. Fix: `ELF … stripped` ⇒ Ghidra/`strings`,
  full stop.
- **Wrong-version bytecode decompiler.** Decompiling a 3.9 `.pyc` with a 3.6-only build
  appears to *work* but emits subtly wrong code (mis-mapped opcodes). Symptom: plausible
  but semantically broken output, off-by-one control flow. Fix: read the magic
  (`0x0d61`=3425=3.9) and pin the decompiler to that version.
- **Assuming "stripped" means "no names at all."** Stripping removes `.symtab`
  (static/internal symbols) but **cannot** remove `.dynsym` from a dynamically-linked
  binary — it needs those to bind at load. So the imported `Py*` names are still there for
  free (Landmark C). Treating the binary as totally opaque throws away the easiest 20% of
  the recovery. Fix: dump dynamic symbols first.
- **Confusing the ABI tag's version with the *host* Python you happen to be running.**
  `.cpython-39` is the version the binary was *built for*; your dev box might run 3.11.
  For RE it does not matter (you are not importing it), but if you ever try to *load* it,
  only a 3.9 interpreter will accept it. Fix: read the version from the artifact, not from
  `python --version` on your machine.

---

## 8. Exercise

You have all three artifacts in `rootfs/usr/share/klipper/klippy/extras/`:
`prtouch_v3.pyc`, `prtouch_v3.py`, and `prtouch_v3_wrapper.cpython-39.so`.

1. **Triage all three with one `file` command** and write down which branch each takes.
   Confirm you reproduce the three lines in §3 (one bytecode, one source, one native ELF).
2. **Verify the `.pyc` magic by hand.** `xxd -l 4` the `.pyc`, read the first two bytes
   little-endian, and confirm `0x0d61 = 3425 = CPython 3.9`. Then state which decompiler
   you would use (answer: `decompyle3`, because 3.9 > 3.8).
3. **Prove the `.so` is native-linked-against-CPython without opening Ghidra.** Using only
   `strings` (or `readelf -d` / `nm -D` if available), find the `DT_NEEDED` entry that
   names `libpython3.9.so.1.0`, and list five imported `Py*` C-API functions. Argue, in
   one sentence each, why those two facts together rule out the bytecode branch.
4. **Defeat a renamed suffix.** Copy the `.so` to `mystery.dat` and the `.pyc` to
   `other.dat`; run `file` on both and confirm you can still tell them apart from the
   header alone. (This is the skill that survives an adversary who strips suffixes.)
5. **Generalize.** Find any `.cpython-3x-*.so` already installed on your own machine
   (e.g. NumPy's `_multiarray_umath`), run the same triage, and identify (a) its target
   CPython version from the ABI tag and (b) its `libpython` dependency. Confirm your local
   `python --version` and explain why it need *not* match the tag for static RE.

> **Checkpoint:** given any "compiled Python" blob you can now, in one command plus a
> 4-byte header read, decide bytecode-vs-native, pin the interpreter version, and harvest
> the names the format already exposes — so you never burn a day pointing the wrong tool
> at the wrong artifact. Next chapter: now that we know it's native and stripped, drive
> **Ghidra headlessly** to decompile the whole `.so` reproducibly.
