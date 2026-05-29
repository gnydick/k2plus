# RE 301 · Chapter 5 — Resolving the Call Side II: Identifying Cython `__Pyx_*` Helpers Against CPython Source

> **Objective.** After this chapter you can take a runtime helper that has an
> *address but no name and no import to bind* — the statically-compiled inline of
> `Py_INCREF`, `Py_DECREF`, `__Pyx_GetAttrStr`, `__Pyx_GetItemInt`,
> `__Pyx_PyObject_CallOneArg`, … — read its tiny decompiled body, recognize the
> **shape** of the canonical implementation, and **confirm it against the runtime's
> own published source** (here CPython 3.9.12 in `reference/Python-3.9.12/`). And you
> can do it with the discipline that makes it survive review: every label is a
> *hypothesis* until the body matches the source. This is the chapter where "I got 5
> of 13 wrong on the first pass" is taught as the **normal, recoverable** failure mode.

---

## 0. Where we are

Chapter 3 recovered the **`DAT_` side** — the interned identifiers (`self`, `params`,
`mesh_min`, `cmd_NOZZLE_CLEAR`) from `__pyx_string_tab`. The previous chapter began the
**`FUN_` side**: the calls *out of* the `.so`. Some of those resolve trivially — a call
into `libpython3.9.so` goes through a **PLT thunk** whose bound symbol survives in
`.dynsym`, so Ghidra already prints `PyDict_Size`, `PyObject_GetAttr`, `PyErr_Format`.
Chapter 3's `FUN_00041f84` showed exactly that split: `PyDict_Size` and
`_PyDict_GetItem_KnownHash` printed with names; the module's own helpers stayed `FUN_`.

This chapter is about the helpers that **never get a name for free** and **cannot be
bound to an import** — because they are not imports at all. They are the Cython
runtime's hot inlines: `Py_INCREF`/`Py_DECREF` (CPython *macros*), `__Pyx_GetAttrStr`,
`__Pyx_GetItemInt`, the `__Pyx_PyObject_Call*` family. The compiler stamped copies of
them straight into our `.so`. They have addresses (`FUN_00026bb0`, `FUN_00027a8c`, …)
and they get *called thousands of times*, but there is no symbol and no relocation to
follow. The only way to name them is to **read the body and match the shape** — then
**check that shape against the published source**.

> **Why this matters for the rest of the project.** In `cmd_AUTO_APAX` (the pressure-
> advance tuner) **1,793 of the calls** land in this helper layer and **0** in the raw
> PLT thunk table (`evidence/2026-05-28_plt_thunks.tsv:12-15`). Until these ~13
> functions are named, 90% of the call sites in the decomp are noise. Name them and the
> decompiled C reads back as Python.

---

## 1. Concept

A compiler does not call its runtime's hottest primitives through a function pointer —
it **inlines** them, or emits a private static copy, for speed. Reference counting is
the canonical case: `Py_INCREF(x)` is *one machine instruction's worth* of work
(increment a field), so CPython ships it as a **macro**, and Cython emits it inline
everywhere it touches an object. The result, in a stripped binary, is a function that:

- has a **real entry address** (it gets called, sometimes hundreds of times),
- has **no name in `.symtab`** (stripped) and **no name in `.dynsym`** (it is *not*
  imported — it is *defined* inside this module), and
- has **no relocation** pointing at a named symbol (there is nothing external to bind).

So the three free name sources you relied on so far — symbol table, dynamic symbols,
PLT/GOT bindings — **all fail at once**. What is left is the *only* thing the compiler
could not strip: the **instructions themselves**. The transferable skill is therefore
**body-fingerprinting**:

> Read the tiny decompiled function. Recognize the canonical implementation by its
> *shape*. Then **open the runtime's own source for that primitive and confirm the
> shape matches** before you write the name down.

The shapes are small and distinctive, and they map to documented source:

| Fingerprint (the shape in the body) | Canonical name | What it is |
|---|---|---|
| `*rc += 1;` — increment a `+4` field, **no branch** | `Py_INCREF` | refcount up |
| `*rc -= 1; if (rc-1 == 0) _Py_Dealloc();` | `Py_DECREF` | refcount down, free at zero |
| `if (p != 0) Py_DECREF(p);` | `Py_XDECREF` | NULL-safe decref |
| `return a == b;` (two pointers) | `Py_IS_TYPE` | **exact-type** identity |
| dispatch `*(type + 0x48)` (a slot) else `PyObject_GetAttr` | `__Pyx_GetAttrStr` | `obj.attr` |
| dispatch `*(type + 0x4c)` else `PyObject_SetAttr` | `__Pyx_SetAttrStr` | `obj.attr = v` |
| dispatch `*(type + 0x40)` (tp_call) w/ recursion guard | `__Pyx_PyObject_Call` | `obj(args, kw)` |

The **last column of the verified table is a corroboration channel, not the proof**:
`Py_DECREF` is called 731 times, `Py_INCREF` 257 times, `__Pyx_GetAttrStr` 205 times
(`evidence/2026-05-28_plt_thunks.tsv:20-22`). A function called 731 times with a single
pointer arg is *almost certainly* a refcount primitive — but "almost certainly" is a
hypothesis. The body is the proof, and the source is the judge.

This is the hard discipline of the chapter, stated once and enforced throughout:

> **A helper ID is a HYPOTHESIS until its body matches the documented CPython
> implementation.** Labelling from the call pattern alone is exactly how the first pass
> got **5 of 13 wrong** (§7). Reading the body and matching CPython 3.9.12 is how all 5
> were caught and fixed.

---

## 2. The run that produced the bodies

You cannot fingerprint a body you have not decompiled, and the helpers are scattered in
the `0x2xxxx` range. The two-phase Ghidra script from the previous chapter does both
jobs: Phase 1 dumps the PLT thunk table; **Phase 2 re-decompiles a list of addresses at
a raised budget** so we get each helper's *full* body. Here is the relevant slice of the
driver (`ghidra_scripts/DumpThunksAndRetryDecomp.java:103-150`, verbatim — the Phase-2
decompile loop):

```java
        DecompInterface ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        // Default max payload is 50 MB; cmd_BED_MESH_CALIBRATE (FUN_000ddc1c)
        // overflows it ("Response buffer size exceeded" after ~859s — a buffer
        // limit, not a timeout). Bump well past the largest function so the
        // decompiler can return the full body.
        opts.setMaxPayloadMBytes(512);
        ifc.setOptions(opts);
        ifc.openProgram(currentProgram);
        AddressFactory addrFactory = currentProgram.getAddressFactory();
        FunctionManager fm2 = currentProgram.getFunctionManager();
        int timeoutSec = 1800;

        for (int i = 1; i < args.length; i++) {
            String addrStr = args[i];
            try {
                Address addr = addrFactory.getDefaultAddressSpace().getAddress(addrStr);
                Function f = fm2.getFunctionAt(addr);
                if (f == null) {
                    printerr("Phase 2: no function at " + addrStr);
                    continue;
                }
                String outName = "RETRY_" + f.getName() + "@"
                               + f.getEntryPoint() + ".c";
                File out = new File(outDir, outName);
                try (Writer w = new BufferedWriter(new OutputStreamWriter(
                        new FileOutputStream(out), "UTF-8"))) {
                    println("Phase 2: decompiling " + f.getName()
                          + " @ " + addr + " (budget " + timeoutSec + "s)...");
                    long start = System.currentTimeMillis();
                    DecompileResults res = ifc.decompileFunction(
                        f, timeoutSec, monitor);
```

Each retry address is written to its own `RETRY_<name>@<addr>.c`. The run log records
the outcome of every one (`evidence/2026-05-28_ghidra_full_thunks.log:107-134`, verbatim):

```text
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00026bb0 @ 00026bb0 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (15 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00027a8c @ 00027a8c (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (8 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00026ad8 @ 00026ad8 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (17 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00027104 @ 00027104 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (11 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00027688 @ 00027688 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (7 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_000265b0 @ 000265b0 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (17 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00026af0 @ 00026af0 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (13 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_000299c8 @ 000299c8 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (55 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_0002d990 @ 0002d990 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (80 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00030164 @ 00030164 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (46 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00026a6c @ 00026a6c (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (20 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_00030290 @ 00030290 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (34 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_000269c4 @ 000269c4 (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 0s (28 lines) (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_000ddc1c @ 000ddc1c (budget 1800s)... (GhidraScript)
INFO  DumpThunksAndRetryDecomp.java>   -> FAILED after 859s: Exception while decompiling 000ddc1c: Response buffer size exceeded for: prtouch_v3_wrapper.cpython-39.so
```

There are **two kinds of entry in this one run, and the contrast is the landmark**:

1. **The helpers come back instantly** — every one is `-> OK after 0s` with a tiny line
   count (7, 8, 11, 13, 15, 17, …). These are the inlined primitives. A function that
   decompiles in *zero seconds to fewer than 20 lines* is, structurally, a candidate
   helper: small, leaf-or-near-leaf, hot. (This was the same script that, in Volume
   401, finally pulls the 32,592-line `cmd_BED_MESH_CALIBRATE` body out — the giant on
   the same list. Here `FUN_000ddc1c` is the **one** entry that does *not* fit: `FAILED
   after 859s: Response buffer size exceeded`. Same budget, opposite extreme — the
   tiny-body retries vs the giant-function retry, side by side.)

The line counts in the log are themselves a triage signal: the 7-line and 8-line
returns (`FUN_00027688`, `FUN_00027a8c`) are the *most* primitive — pointer equality and
a bare increment. We chase those first because their shapes are unambiguous.

---

## 3. Worked example — three fingerprints, body and source side by side

Chapter 4 §6 already showed several of these helper bodies and graded them `CONFIRMED` on
their fingerprints alone; this is the chapter that *earns* that grade. The method is:
**decompiled body on the left, CPython 3.9.12 source on the right, confirm the shape, then
write the name.** We keep the bodies *whole* — they are short enough that there is no
"elision," and seeing the whole thing is the point. The bodies recur from Chapter 4 by
design: there we read them to separate the two call layers; here we read them against the
runtime's published source.

### Fingerprint 1 — `Py_INCREF`: increment, **no branch**

Whole decompiled body (`evidence/2026-05-28_handle_resault_impl_annotated/FUN_00027a8c@00027a8c.c`,
verbatim — the annotation `/*=Py_INCREF*/` is the *conclusion* of this section, already
applied in the annotated tree):

```c
/* FUN_00027a8c @ 00027a8c (depth 0) */

void FUN_00027a8c/*=Py_INCREF*/(int *param_1)

{
  *param_1 = *param_1 + 1;
  return;
}
```

One statement: load the int at `param_1`, add one, store. **No branch, no call, no
return value.** The `+0` offset here is `ob_refcnt`, the first field of `PyObject` on
32-bit. Now the source it must match — CPython's `_Py_INCREF`
(`reference/Python-3.9.12/Include/object.h:403-409`, verbatim):

```c
static inline void _Py_INCREF(PyObject *op)
{
#ifdef Py_REF_DEBUG
    _Py_RefTotal++;
#endif
    op->ob_refcnt++;
}
```

With `Py_REF_DEBUG` off (the production build), the entire function *is*
`op->ob_refcnt++;` — exactly the one statement in the body. **Shape matches → CONFIRMED.**
The corroboration: 257 calls in `cmd_AUTO_APAX`, the table notes one observed as
`Py_INCREF(&_Py_NoneStruct)` — incrementing the immortal `None` singleton, a textbook
refcount site. But the *proof* is the one-statement body matching the one-statement
source.

### Fingerprint 2 — `Py_DECREF`: decrement, **then dealloc on zero**

Whole body (`evidence/2026-05-28_handle_resault_impl_annotated/FUN_00026bb0@00026bb0.c`,
verbatim):

```c
/* FUN_00026bb0 @ 00026bb0 (depth 0) */

void FUN_00026bb0/*=Py_DECREF*/(int *param_1)

{
  int iVar1;

  iVar1 = *param_1;
  *param_1 = iVar1 + -1;
  if (iVar1 + -1 != 0) {
    return;
  }
  _Py_Dealloc();
  return;
}
```

Read the shape: load the refcount, store `refcount - 1`, and **iff the new value is 0**,
call `_Py_Dealloc`. (`_Py_Dealloc` *did* resolve — it is an imported `.dynsym` symbol —
so Ghidra prints the real name; that named callee is a second corroborating clue.) The
source (`reference/Python-3.9.12/Include/object.h:413-432`, verbatim, with the
`Py_REF_DEBUG` blocks that are compiled *out* of production left visible so you can see
they are absent from the body):

```c
static inline void _Py_DECREF(
#ifdef Py_REF_DEBUG
    const char *filename, int lineno,
#endif
    PyObject *op)
{
#ifdef Py_REF_DEBUG
    _Py_RefTotal--;
#endif
    if (--op->ob_refcnt != 0) {
#ifdef Py_REF_DEBUG
        if (op->ob_refcnt < 0) {
            _Py_NegativeRefcount(filename, lineno, op);
        }
#endif
    }
    else {
        _Py_Dealloc(op);
    }
}
```

Strip the `#ifdef Py_REF_DEBUG` blocks (off in production) and the source collapses to
`if (--op->ob_refcnt != 0) { } else { _Py_Dealloc(op); }` — which is *precisely* the
decompiled control flow: decrement, if-nonzero-return, else-dealloc. **Shape matches →
CONFIRMED.** This is the most-called helper in the module — **731 calls in
`cmd_AUTO_APAX`** (`evidence/2026-05-28_plt_thunks.tsv:20`) — and it is the single most
important one to get right, because mislabelling it poisons your reading of every
cleanup epilogue in the binary.

> **A landmark inside the landmark:** notice the decompiler wrote `if (iVar1 + -1 != 0)`
> rather than reusing the stored value. That is Ghidra recovering `--op->ob_refcnt != 0`
> as "new-value compared to zero," the *pre*-decrement-then-test form. Recognizing that
> `--x != 0` and `(x-1) != 0` are the same predicate is part of reading the shape — do
> not be thrown by the decompiler's spelling.

### Fingerprint 3 — `__Pyx_GetAttrStr`: dispatch the `tp_getattro` slot at `+0x48`

The refcount macros have no import. `__Pyx_GetAttrStr` is the other kind of helper: a
Cython wrapper that *fast-paths* a C-API call. Whole body
(`evidence/2026-05-28_handle_resault_impl_annotated/FUN_00026ad8@00026ad8.c`, verbatim):

```c
/* FUN_00026ad8 @ 00026ad8 (depth 1) */

void FUN_00026ad8/*=__Pyx_GetAttrStr*/(int param_1)

{
  code *UNRECOVERED_JUMPTABLE;

  UNRECOVERED_JUMPTABLE = *(code **)(*(int *)(param_1 + 4) + 0x48);
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00026ae8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)();
    return;
  }
  PyObject_GetAttr();
  return;
}
```

The load is the whole story: `*(int *)(param_1 + 4)` is `param_1->ob_type` (the type
pointer at `+4`, the second field of `PyObject` on 32-bit), and `+ 0x48` indexes a
function-pointer field inside the type object. If that slot is non-NULL, **call it**;
otherwise fall back to the imported `PyObject_GetAttr`. That is the *exact* shape of
Cython's `__Pyx_GetAttrStr`: prefer the type's `tp_getattro` slot, fall back to the
generic C-API.

We confirm `+0x48` *is* `tp_getattro` against the type-object layout
(`reference/Python-3.9.12/Include/cpython/object.h:193-220`, verbatim, head through the
relevant slots):

```c
struct _typeobject {
    PyObject_VAR_HEAD
    const char *tp_name; /* For printing, in format "<module>.<name>" */
    Py_ssize_t tp_basicsize, tp_itemsize; /* For allocation */

    /* Methods to implement standard operations */

    destructor tp_dealloc;
    Py_ssize_t tp_vectorcall_offset;
    getattrfunc tp_getattr;
    setattrfunc tp_setattr;
    PyAsyncMethods *tp_as_async; /* formerly known as tp_compare (Python 2)
                                    or tp_reserved (Python 3) */
    reprfunc tp_repr;

    /* Method suites for standard classes */

    PyNumberMethods *tp_as_number;
    PySequenceMethods *tp_as_sequence;
    PyMappingMethods *tp_as_mapping;

    /* More standard operations (here for binary compatibility) */

    hashfunc tp_hash;
    ternaryfunc tp_call;
    reprfunc tp_str;
    getattrofunc tp_getattro;
    setattrofunc tp_setattro;
```

Count the fields on a 32-bit build (every pointer / `Py_ssize_t` is 4 bytes;
`PyObject_VAR_HEAD` is `ob_refcnt`+`ob_type`+`ob_size` = 12 bytes): walking from the
start of the struct, `tp_getattro` lands at offset **0x48** and `tp_setattro` at
**0x4c** — and `tp_call` lands at **0x40**. Those three offsets are the **fingerprints**
that let you tell three nearly-identical dispatch helpers apart by a single number:

| Slot read in the body | Type-object field | Helper |
|---|---|---|
| `*(type + 0x40)` | `tp_call` | `__Pyx_PyObject_Call` |
| `*(type + 0x48)` | `tp_getattro` | `__Pyx_GetAttrStr` |
| `*(type + 0x4c)` | `tp_setattro` | `__Pyx_SetAttrStr` |

And indeed the sibling helpers read exactly those offsets. `__Pyx_SetAttrStr`
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_000265b0@000265b0.c`, verbatim) is the
**same shape one slot over** — `+ 0x4c`, fall back to `PyObject_SetAttr`:

```c
/* FUN_000265b0 @ 000265b0 — 1800s budget, took ~0s */

void FUN_000265b0(int param_1)

{
  code *UNRECOVERED_JUMPTABLE;

  UNRECOVERED_JUMPTABLE = *(code **)(*(int *)(param_1 + 4) + 0x4c);
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000265c0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)();
    return;
  }
  PyObject_SetAttr();
  return;
}
```

…and `__Pyx_PyObject_Call`
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_000269c4@000269c4.c`, verbatim) reads
`+ 0x40` (= `tp_call`), wraps the dispatch in `Py_EnterRecursiveCall` /
`Py_LeaveRecursiveCall`, and falls back to the imported `PyObject_Call`:

```c
/* FUN_000269c4 @ 000269c4 — 1800s budget, took ~0s */

int FUN_000269c4(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  code *pcVar2;

  pcVar2 = *(code **)(*(int *)(param_1 + 4) + 0x40);
  if (pcVar2 == (code *)0x0) {
    iVar1 = PyObject_Call();
    return iVar1;
  }
  iVar1 = Py_EnterRecursiveCall(" while calling a Python object");
  if (iVar1 == 0) {
    iVar1 = (*pcVar2)(param_1,param_2,param_3);
    Py_LeaveRecursiveCall();
    if (iVar1 != 0) {
      return iVar1;
    }
    iVar1 = PyErr_Occurred();
    if (iVar1 == 0) {
      PyErr_SetString(PyExc_SystemError,"NULL result without error in PyObject_Call");
      return 0;
    }
  }
  return 0;
}
```

The free name `"NULL result without error in PyObject_Call"` is the corroboration: that
exact string lives in CPython's generic call path. **Three helpers, three offsets, three
CONFIRMED labels** — and the *only* thing distinguishing the first two is the byte
`0x48` vs `0x4c`. Misread that byte and you swap getattr for setattr. The offset *is*
the fingerprint.

---

## 4. Landmark walkthrough — the structural signposts

Across the helper bodies, the same landmarks recur. Train your eye on them:

1. **The `+4` refcount field (and `+0` on 32-bit).** `Py_INCREF`/`Py_DECREF` touch the
   refcount. In the decompiled bodies above the pointer arg is typed `int *param_1` and
   the operation is on `*param_1` directly — that is `ob_refcnt` at offset 0. (The
   `param + 4` you see in *other* helpers — `*(int *)(param_1 + 4)` in
   `__Pyx_GetAttrStr` — is `ob_type`, the *second* `PyObject` field; the refcount is the
   first. Know which `+4` you are looking at: `+4` *into a PyObject* is `ob_type`; the
   refcount lives at `+0`.)

2. **The type-object slot offsets `+0x40` / `+0x48` / `+0x4c`.** Dereference the type
   pointer, add a small constant, call the result: that is **tp-slot dispatch**, the
   signature of a Cython attribute/call helper. The constant tells you *which* slot —
   `tp_call`, `tp_getattro`, `tp_setattro` — and therefore *which* helper, confirmed
   against the `_typeobject` layout in §3.

3. **`Py_INCREF`/`Py_DECREF` are CPython MACROS — absent from the PLT table.** This is a
   landmark by *absence*. The authoritative PLT thunk dump has 284 entries
   (`evidence/2026-05-28_ghidra_full_thunks/plt_imports_full.tsv`, 285 emitted +
   header), and `Py_INCREF`/`Py_DECREF` **are not in it** — because they are macros, not
   exported symbols (only the underlying `_Py_Dealloc` is thunked). So if you are
   waiting for the PLT table to hand you these names, you wait forever. The table's own
   header says it (`evidence/2026-05-28_plt_thunks.tsv:14-15`, verbatim):

   ```text
   # matters for reading the decomp. Py_INCREF/Py_DECREF are CPython *macros*
   # (absent from the PLT table); the helpers below are their compiled inline form.
   ```

   Their absence from the import table is *positive evidence* that `FUN_00026bb0` (731
   calls, one pointer arg) and `FUN_00027a8c` (257 calls) are the **compiled inlines of
   the macros** — there is no other place they could come from.

4. **`OK after 0s` tiny bodies vs the one giant retry.** Re-read the §2 log as a
   landmark: thirteen `-> OK after 0s (N lines)` with N in 7..80, then one `-> FAILED
   after 859s: Response buffer size exceeded`. The tiny-fast ones are the helper layer;
   the slow-huge one (`FUN_000ddc1c` = `cmd_BED_MESH_CALIBRATE`) is application logic.
   *Decompile time and line count themselves classify the function.*

5. **The call-count column as corroboration — never as proof.** 731 `Py_DECREF`, 257
   `Py_INCREF`, 205 `__Pyx_GetAttrStr`, 153 `Py_XDECREF`, 135 `Py_IS_TYPE`
   (`evidence/2026-05-28_plt_thunks.tsv:20-24`). High frequency + tiny body + pointer
   args *suggests* a primitive. It is a ranking signal that tells you which helpers are
   worth identifying first (the ID *matters* most for the ones called hundreds of
   times). But the body is the evidence and the source is the judge — §7 shows what
   happens when you let the call pattern decide.

---

## 5. The verified table — ground truth, and what each row's body proves

The output of this whole pass is `evidence/2026-05-28_plt_thunks.tsv` — the same verified
table Chapter 4 §6 reproduced when it introduced the helper layer; shown here in full
because it is *this* chapter's deliverable, with each row now backed by the body-to-source
match above. Its header states the methodology and the discipline
(`evidence/2026-05-28_plt_thunks.tsv:1-9`, verbatim):

```text
# Cython-helper / PLT-thunk address → resolved name.
#
# GROUND TRUTH (2026-05-28): every entry below was decompiled directly
# (Ghidra, scripts/ghidra_headless.bat + ghidra_scripts/DumpThunksAndRetryDecomp.java,
# 1800s budget). The decompiled bodies are in
# evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_<addr>@<addr>.c — each
# name here is verified against the actual function body, not inferred from
# call pattern. CPython signatures cross-checked at reference/Python-3.9.12/.
```

"Verified against the actual function body, not inferred from call pattern" — that is
the chapter in one sentence. The data rows (`evidence/2026-05-28_plt_thunks.tsv:19-31`,
verbatim — the full verified helper table, columns
`fun_addr  resolved_name  confidence  body_evidence  notes`):

```text
fun_addr	resolved_name	confidence	body_evidence	notes
00026bb0	Py_DECREF	CONFIRMED	RETRY_FUN_00026bb0	*rc-=1; if (rc-1==0) _Py_Dealloc(). Exact Py_DECREF macro. 731 calls in cmd_AUTO_APAX.
00027a8c	Py_INCREF	CONFIRMED	RETRY_FUN_00027a8c	*rc+=1. Exact Py_INCREF macro. 257 calls.
00026ad8	__Pyx_GetAttrStr	CONFIRMED	RETRY_FUN_00026ad8	dispatches tp_getattro (type+0x48) else PyObject_GetAttr. Cython getattr-by-str. 205 calls.
00027104	Py_XDECREF	CONFIRMED	RETRY_FUN_00027104	if (p!=0) Py_DECREF(p). Exact Py_XDECREF. 153 calls.
00027688	Py_IS_TYPE	CONFIRMED	RETRY_FUN_00027688	return (a==b). Exact-type pointer equality, called as Py_IS_TYPE(obj->ob_type, &PyXxx_Type). NOT PyObject_IsInstance (no subclass walk). 135 calls.
000265b0	__Pyx_SetAttrStr	CONFIRMED	RETRY_FUN_000265b0	dispatches tp_setattro (type+0x4c) else PyObject_SetAttr. Cython setattr-by-str.
00026af0	__Pyx_GetModuleGlobalName	CONFIRMED	RETRY_FUN_00026af0	GetAttr on module-globals dict; raises NameError "name '%U' is not defined" if absent. Global-name load, NOT module import.
000299c8	PyErr_GivenExceptionMatches	CONFIRMED	RETRY_FUN_000299c8	identity fast-path + exc-subclass tuple walk, falls to PyErr_GivenExceptionMatches(err,expected). 2-arg given-exception variant.
0002d990	__Pyx_GetItemInt	CONFIRMED	RETRY_FUN_0002d990	fast PyList/PyTuple integer indexing (neg-index normalized via len at +8), else PyLong_FromSsize_t + PyObject_GetItem. Cython seq[i]. 48 calls.
00030164	__Pyx_PyObject_Call2Args	CONFIRMED	RETRY_FUN_00030164	build PyTuple_New(2)=[arg1,arg2], call callable; fast paths PyFunction/PyCFunction. callable(arg1,arg2). NOT SetItemInt. 46 calls.
00026a6c	__Pyx_PyObject_IsTrue	CONFIRMED	RETRY_FUN_00026a6c	True->1,False/None->0/1 fast, else PyObject_IsTrue. Truthiness test. NOT PyObject_Length. 32 calls.
00030290	__Pyx_PyObject_CallOneArg	CONFIRMED	RETRY_FUN_00030290	1-arg call; fast paths PyFunction (vectorcall), PyCFunction METH_O(0x8)/FASTCALL(0x80). callable(arg). 85 calls.
000269c4	__Pyx_PyObject_Call	CONFIRMED	RETRY_FUN_000269c4	tp_call (type+0x40) dispatch w/ Py_EnterRecursiveCall guard, else PyObject_Call. Generic callable(args_tuple, kwargs). 28 calls.
```

Every `notes` cell is a one-line restatement of the *body shape* that earned the name —
and three of them carry an explicit **`NOT …`** disclaimer (`NOT PyObject_IsInstance`,
`NOT SetItemInt`, `NOT PyObject_Length`). Those three are the corrected errors. §7 tells
that story.

---

## 6. Diagram — the helper-ID loop

```{mermaid}
flowchart TD
  PICK["pick a FUN_ in the 0x2xxxx range<br/>(hot + tiny: from the call-count column)"]
  DEC["Phase-2 decompile the body<br/>(DumpThunksAndRetryDecomp, 1800s)<br/>→ RETRY_FUN_addr@addr.c"]
  SHAPE{"match body SHAPE to<br/>CPython 3.9.12 source<br/>(reference/Python-3.9.12/)"}
  CONF["CONFIRMED:<br/>record resolved_name +<br/>body_evidence + call count<br/>in plt_thunks.tsv"]
  REJ["REJECT the hypothesis name<br/>(call-pattern guess was wrong)<br/>→ try next candidate name"]

  PICK --> DEC --> SHAPE
  SHAPE -->|"shape matches"| CONF
  SHAPE -->|"no match"| REJ
  REJ --> SHAPE

  subgraph FP["three worked fingerprints (the body shapes)"]
    direction TB
    F1["Py_INCREF<br/><b>*rc += 1; no branch</b><br/>= object.h _Py_INCREF"]
    F2["Py_DECREF<br/><b>*rc -= 1; if(0) _Py_Dealloc()</b><br/>= object.h _Py_DECREF"]
    F3["__Pyx_GetAttrStr<br/><b>*(type+0x48) tp_getattro<br/>else PyObject_GetAttr</b><br/>= _typeobject layout"]
  end

  F1 -.-> SHAPE
  F2 -.-> SHAPE
  F3 -.-> SHAPE

  classDef good fill:#dfe,stroke:#393
  classDef bad fill:#fde,stroke:#b36
  class CONF good
  class REJ bad
```

The loop's load-bearing edge is **`no match → REJECT`**. A call-pattern hypothesis that
the body refutes does not get "softened to MEDIUM confidence" — it gets *rejected* and
you try the next candidate. The next section is what that edge looks like in practice.

---

## 7. We got 5 of 13 wrong — and the body caught every one

The first hand-identification of these 13 helpers labelled them from the **call pattern**
— "it's called with `&PyList_Type`, must be an isinstance check"; "it builds something
and stores by index, must be SetItemInt." Decompiling the bodies and matching them to
CPython source **corrected 5 of the 13**. The before→after, exactly as recorded in the
deliverable (`deliverables/prtouch_v3.md:500-509`, verbatim):

```text
   **Helper bodies decompiled (ground truth) — 5 of 13 hand-IDs corrected:**
   `00026bb0`=`Py_DECREF`✓, `00027a8c`=`Py_INCREF`✓, `00026ad8`=`__Pyx_GetAttrStr`✓,
   `00027104`=`Py_XDECREF`✓, `000265b0`=`__Pyx_SetAttrStr`✓,
   `00027688`=`Py_IS_TYPE` (was IsInstance — body is bare `a==b`),
   `00026af0`=`__Pyx_GetModuleGlobalName` (was ImportModule — getattr-on-globals +
   NameError), `000299c8`=`PyErr_GivenExceptionMatches`,
   `0002d990`=`__Pyx_GetItemInt`✓, `00030164`=`__Pyx_PyObject_Call2Args` (was SetItemInt
   — builds a 2-tuple and calls), `00026a6c`=`__Pyx_PyObject_IsTrue` (was Length —
   True/False/None fast-path then `PyObject_IsTrue`), `00030290`=`__Pyx_PyObject_CallOneArg`,
   `000269c4`=`__Pyx_PyObject_Call`. Verified names + body evidence in
   `evidence/2026-05-28_plt_thunks.tsv`.
```

Two of those corrections are worth walking, because they are the *exact* traps the
chapter is about.

### Trap A — `Py_IS_TYPE` mislabelled as `PyObject_IsInstance`

The call sites pass type objects (`&PyList_Type`, `&PyTuple_Type`), so the first-pass
guess was `PyObject_IsInstance`. But the whole body
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_00027688@00027688.c`, verbatim) is:

```c
/* FUN_00027688 @ 00027688 — 1800s budget, took ~0s */

bool FUN_00027688(int param_1,int param_2)

{
  return param_2 == param_1;
}
```

`return param_2 == param_1;` — a single **pointer equality**. There is **no subclass
walk**, no `tp_mro` traversal, no `PyType_IsSubtype` — which is what a real
`isinstance` *must* do. The body is therefore `Py_IS_TYPE` (exact-type identity), and
the source agrees (`reference/Python-3.9.12/Include/object.h:127-130`, verbatim):

```c
static inline int _Py_IS_TYPE(const PyObject *ob, const PyTypeObject *type) {
    return ob->ob_type == type;
}
#define Py_IS_TYPE(ob, type) _Py_IS_TYPE(_PyObject_CAST_CONST(ob), type)
```

The contrast that exposes the trap: `PyObject_IsInstance` walks the subclass chain;
`Py_IS_TYPE` compares one pointer. They are observationally similar at the call site
(both take an object and a type) and **completely different in the body**. The
call-pattern guess could not tell them apart; the two-line body settles it instantly.
The `notes` field bakes the lesson in: *"NOT PyObject_IsInstance (no subclass walk)"*
(`evidence/2026-05-28_plt_thunks.tsv:24`).

For contrast — so you can *see* what a real subclass walk looks like — here is the body
that genuinely does it, `PyErr_GivenExceptionMatches`
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_000299c8@000299c8.c`, the
identity-fast-path + the `for`/`while` loop over the exception tuple, verbatim head):

```c
/* FUN_000299c8 @ 000299c8 — 1800s budget, took ~0s */

undefined4 FUN_000299c8(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;

  if (param_1 == param_2) {
    return 1;
  }
  iVar2 = FUN_00029924(*(undefined4 *)(param_1 + 4));
```

…which continues (elided here, ~40 lines on, the `for (iVar2 = 0; iVar2 < iVar5; …)`
loop walking the tuple of expected exceptions before falling to the imported
`PyErr_GivenExceptionMatches`). The point: **a walk has a loop; identity does not.** The
shape tells you which is which.

### Trap B — `__Pyx_PyObject_Call2Args` mislabelled as `__Pyx_SetItemInt`

The first-pass guess was `SetItemInt` — "it stores things at indices 0xc and 0x10." But
read the whole body
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_00030164@00030164.c`, verbatim core):

```c
      iVar2 = PyTuple_New(2);
      iVar1 = iVar2;
      if (iVar2 != 0) {
        FUN_00027a8c(param_2);
        *(undefined4 *)(iVar2 + 0xc) = param_2;
        FUN_00027a8c(param_3);
        *(undefined4 *)(iVar2 + 0x10) = param_3;
        uVar4 = FUN_00027a8c(param_1);
        iVar1 = FUN_000269c4(uVar4,iVar2,0);
        FUN_00026bb0(iVar2);
        FUN_00026bb0(param_1);
      }
```

The "stores at 0xc and 0x10" are real — but they are storing `arg1` and `arg2` into the
**ob_item array of a freshly `PyTuple_New(2)`** (offsets `+0xc`/`+0x10` are
`ob_item[0]`/`ob_item[1]` of a 32-bit tuple, the same tuple layout Chapter 3 used to
read `args[0]`/`args[1]`). Each store is preceded by `FUN_00027a8c` (= `Py_INCREF`, the
tuple stealing a reference) and the whole thing is handed to `FUN_000269c4` (=
`__Pyx_PyObject_Call`, §3) then cleaned up with `FUN_00026bb0` (= `Py_DECREF`). This is
**building a 2-tuple and calling a callable with it** — `callable(arg1, arg2)` — i.e.
`__Pyx_PyObject_Call2Args`, **not** an item-store. The `notes` field again records the
correction: *"NOT SetItemInt. 46 calls."* (`evidence/2026-05-28_plt_thunks.tsv:29`).

Notice that **this body could only be read correctly once its callees were named.**
`Py_INCREF`, `Py_DECREF`, and `__Pyx_PyObject_Call` had to be confirmed first; then the
2-tuple-build-and-call shape became obvious. Helper identification is **iterative** — the
leaf primitives first (§2's 7- and 8-line returns), then the helpers that call them.

The third correction (`00026a6c` = `__Pyx_PyObject_IsTrue`, mislabelled `PyObject_Length`)
is the same lesson once more — the body
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_00026a6c@00026a6c.c`) fast-paths the
`&_Py_TrueStruct`/`&_Py_FalseStruct`/`&_Py_NoneStruct` singletons then falls to
`PyObject_IsTrue`, which has nothing to do with length.

> **The methodological takeaway.** Five wrong out of thirteen on the first pass is **not
> a disaster — it is the expected hit rate of call-pattern guessing, and it is fully
> recoverable** by the mechanical step of reading the body against source. The fix was
> not cleverness; it was *discipline*: treat every label as a hypothesis, decompile the
> body, match the source, reject what does not match. The errors were caught **because**
> the method requires the body, not because anyone got smarter the second time.

---

## 8. How you know you are right (verification)

A helper ID, like any recovered name, is a hypothesis until checked. The confirmations
stacked here:

- **Body-to-source match (primary).** Every `CONFIRMED` row required the decompiled
  shape to match the documented CPython 3.9.12 implementation in
  `reference/Python-3.9.12/` — `_Py_INCREF`, `_Py_DECREF`, `_Py_IS_TYPE`, the
  `_typeobject` slot layout. This is the proof.
- **Offset cross-check.** The dispatch helpers were confirmed by computing the slot
  offset from the `_typeobject` struct (`+0x40`/`+0x48`/`+0x4c`) and matching it to the
  number in the body — an independent arithmetic check that the body shape and the field
  name agree.
- **The macro-absence argument.** `Py_INCREF`/`Py_DECREF` are *absent* from the 284-entry
  PLT table because they are macros; their presence as tiny inlined bodies with the right
  shape, called 257/731 times, is positively consistent with "compiled macro" and
  inconsistent with anything else.
- **Call-pattern corroboration (secondary, never primary).** High call counts and
  argument shapes rank candidates and sanity-check the result — but §7 is the standing
  reminder that they *cannot* be the proof: they are exactly what produced the 5 errors.

---

## 9. Recreate-anywhere recipe

The runtime changes; the move does not.

1. **Identify the runtime-helper layer.** After the PLT/import names are resolved, the
   remaining unnamed `FUN_` that are **small, hot, and leaf-ish** are your helper
   candidates. Rank them by call count (most-called first — that is where the ID pays
   off) and by tiny decompile time / line count (the §2 `OK after 0s` signal).
2. **Get the full body.** Decompile each candidate at a generous budget so you have the
   *complete* function, not a truncated one. Save one file per address.
3. **Form a hypothesis from the shape — and mark it a hypothesis.** Increment-no-branch
   → refcount-up; decrement-then-conditional-free → refcount-down; deref-type-add-const-
   call → tp-slot dispatch; build-tuple-then-call → a call helper. Write the candidate
   name with a question mark.
4. **Open the runtime's own source and confirm.** For CPython that is
   `Include/object.h` (refcount macros, `_Py_IS_TYPE`), `Include/cpython/object.h`
   (`_typeobject` layout → slot offsets), and the C-API headers. Match the body to the
   documented implementation. If it matches, `CONFIRMED`. If it does not, **reject and
   try the next candidate** — do not soften.
5. **Use struct offsets as fingerprints.** Compute the field offsets for the target's
   bitness and use the *number in the body* to disambiguate near-identical helpers
   (getattr vs setattr vs call differ only by the slot offset).
6. **Record body evidence, not just the name.** Each verified row should cite the
   decompiled file and a one-line shape description, so the next reader can re-confirm
   without re-deriving.

What changes off-target: **64-bit** doubles every offset — refcount at `+0`, `ob_type`
at `+8`, and the `_typeobject` slot offsets roughly double (recompute from the struct).
A **different runtime** means a different source to match against: Go's `runtime.*`
helpers (match against the Go runtime source), C++ STL inlines (match against the
library headers / Itanium ABI), a game engine's allocator inlines. **Nuitka** (Python →
C, like Cython but a different runtime) inlines a *different* helper set — same method,
different source tree. The invariant is: *small + hot + unnamed + un-importable ⇒
fingerprint the body, confirm against the runtime's published source, reject on mismatch.*

---

## 10. Pitfalls

- **Labelling from the call pattern.** The headline trap, and the source of all 5
  first-pass errors. `&PyList_Type` at a call site does *not* prove `isinstance` — the
  body might be bare pointer equality (`Py_IS_TYPE`). Symptom: a plausible name that the
  body contradicts. Fix: the body is the proof; the call site is a hint.
- **Confusing the two `+4`s.** `+4` *into a PyObject* is `ob_type` (32-bit); the
  *refcount* is at `+0`. A helper that reads `*(int*)(p+4)` is reaching for the **type**,
  not the count — likely a slot-dispatch helper, not a refcount op. Symptom: calling a
  getattr helper a "decref." Fix: know the `PyObject`/`PyVarObject` header layout cold.
- **Misreading one slot offset for its neighbour.** `0x48` (`tp_getattro`) vs `0x4c`
  (`tp_setattro`) vs `0x40` (`tp_call`) are one nibble apart and otherwise identical in
  shape. Symptom: getattr labelled as setattr. Fix: derive the offset from the
  `_typeobject` struct for your bitness and match the exact byte.
- **Expecting `Py_INCREF`/`Py_DECREF` in the import/PLT table.** They are macros; they
  will never be there. Symptom: "I can't find the refcount functions among the imports."
  Fix: they are inlined bodies — identify by shape, and treat their *absence* from the
  PLT table as confirmation.
- **Stopping at the first plausible match.** A helper that builds a tuple and stores at
  `+0xc`/`+0x10` *looks* like an item-store until you notice the store target is a fresh
  `PyTuple_New(2)` and the next call consumes it (`__Pyx_PyObject_Call2Args`). Fix: read
  the *whole* body, including what happens to the thing it builds, and name the callees
  first.
- **Trusting `MEDIUM`/`LOW` confidence as a resting place.** `MEDIUM`/`LOW` are *not*
  part of this book's evidence-grade vocabulary (CONFIRMED / INFERRED / HYPOTHESIS /
  CORRECTED / RESOLVED / DEFERRED); they were the earlier, ad-hoc confidence tiers the
  project used before the grades were standardized. The earlier 13-entry table carried
  "4 MEDIUM, 1 LOW" labels (`deliverables/prtouch_v3.md:460`), and those soft labels were
  exactly where the errors hid. The fix was to drive every one to `CONFIRMED`-by-body or
  reject it — an ad-hoc confidence tier is a to-do list, not a grade.

---

## 11. Exercise

You will reproduce the chapter's core skill on three real helpers, then deliberately
expose the failure mode.

1. **Decompile three unnamed sub-20-line helpers.** From any stripped Cython `.so` (use
   `binaries/prtouch_v3_wrapper.cpython-39.so` and the addresses in
   `evidence/2026-05-28_plt_thunks.tsv` if you want the answer key), run
   `ghidra_scripts/DumpThunksAndRetryDecomp.java` with three helper addresses and read
   the resulting `RETRY_FUN_*.c`. Good starters: `00027a8c`, `00027688`, `00027104`
   (`Py_INCREF`, `Py_IS_TYPE`, `Py_XDECREF` — 8, 7, 11 lines).
2. **Write your hypothesis name from the body shape alone** — *before* opening any
   source. One line per helper: what does the shape say it is?
3. **Open the matching CPython source and confirm or reject.** For these three:
   `Include/object.h:403` (`_Py_INCREF`), `:127` (`_Py_IS_TYPE`), `:494`
   (`_Py_XDECREF`). Does each body match the documented implementation? Mark each
   `CONFIRMED` or `REJECT`.
4. **Now expose the trap.** Take `FUN_00027688` (the `a == b` body) and write down the
   name you would have assigned *from its call sites alone* (hint: it is called with
   `&PyList_Type` / `&PyTuple_Type` — the same calling shape as `isinstance`). Then
   confirm from the body why that guess is wrong. Record which of your three you would
   have mislabelled from call-pattern alone — that count is your personal version of "5
   of 13."
5. **Generalize.** Pick a helper you have *not* seen (e.g. `0002d990` =
   `__Pyx_GetItemInt`, 80 lines). From the body, identify (a) the negative-index
   normalization (`+8` is `ob_size`/length), (b) the `PyList`/`PyTuple` fast paths, and
   (c) the slow fallback `PyLong_FromSsize_t` + `PyObject_GetItem`. Argue why the fast
   paths prove it is a *sequence subscript* helper and not an attribute helper.

> **Checkpoint:** you can now name a runtime helper that has an address but no symbol,
> no import, and no relocation — by reading its body, recognizing the canonical shape,
> and **confirming it against the runtime's own published source** — and you treat every
> label as a hypothesis until the body matches, which is what turns a 5-of-13 first pass
> into 13-of-13 verified. Combined with Chapter 3's `DAT_` → identifier map and the
> PLT-thunk names, the annotated decomp now reads back as Python — the input Volume 401
> needs to walk the 30,000-line functions.
