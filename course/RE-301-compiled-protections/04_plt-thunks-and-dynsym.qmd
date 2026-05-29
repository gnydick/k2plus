# RE 301 · Chapter 4 — Resolving the Call Side I: PLT Thunks and Surviving Dynamic Imports

> **Objective.** Chapter 3 named the *data* side — it turned every `DAT_0015df9c`
> into an interned identifier (`mesh_min`, `cmd_NOZZLE_CLEAR`). This chapter names the
> *call* side: for **every call that leaves the module**, produce an authoritative
> `stub_addr → bound_symbol` table, then propagate that name to all call sites. After
> this chapter you can walk a stripped shared object's PLT/GOT thunk layer, bind each
> tiny stub to the external symbol the loader resolves it to, and turn a wall of
> `FUN_x(opaque_pointer)` into `PyList_Append(list, item)` — across thousands of call
> sites at once.

---

## 1. Concept

A stripped binary has lost its `.symtab` — its *internal* names. But a dynamically
linked object **cannot** lose the names of the things it depends on, because the loader
binds those by name at load time. The mechanism is the **dynamic symbol table**
(`.dynsym`) plus the **PLT/GOT** machinery, and all three survive stripping by
construction: the running program needs them. So **imported and exported names are
"free"** — you can read them with `readelf --dyn-syms` or even `strings`, before you
open a decompiler.

The transferable skill is walking the **thunk layer**. When a shared object calls an
external function it does *not* jump straight to it (the address isn't known until load
time, and the object is position-independent). Instead the compiler emits a tiny
**PLT stub** per imported symbol; the stub jumps through a **GOT slot** that the dynamic
loader fills in. The decompiler shows that stub as a nondescript `FUN_x` /
`thunk_FUN_x` that branches through a `DAT_x` pointer. **Resolve which external symbol a
GOT slot binds to, and you have named the stub — and *every* call site that uses it.**

```text
recovered name side          this chapter recovers
-----------------------      ----------------------
DAT_  (data / globals)  ←──  Chapter 3: __pyx_string_tab  (a runtime table)
FUN_  (calls that leave) ←─  Chapter 4: .dynsym + PLT/GOT (the linkage tables)
```

This is the exact complement to Chapter 3. Chapter 3 recovered `DAT_` from a *runtime*
table the language compiler emitted (`__pyx_string_tab`). Chapter 4 recovers `FUN_`
from the *linker's* tables (`.dynsym`, `.rel.plt`, the PLT). The two annotations stack:
applied together, the wrapper from Chapter 3 stops being opaque and reads back as Python.

> **A second, sharper twist on our target.** A Cython `.so` actually has **two** call
> layers, and only one of them matters for reading the decompilation. There is (a) the
> raw PLT thunk table — the real ELF stubs that bind to libpython — and (b) a layer of
> **Cython runtime helpers** (`__Pyx_GetAttrStr`, `Py_DECREF`, `__Pyx_GetItemInt`)
> that Cython compiled *statically into the `.so`*. The decompiled module body almost
> never calls the raw PLT stubs directly; it calls the helper layer, which then calls
> libpython. Naming the call side means naming **both** — but knowing which layer the
> code actually touches (the helpers) is what makes the giant functions readable. §6
> is entirely about telling the two apart; §7 (the "LAYER NOTE" pitfall) is the trap
> that wastes a day if you miss it.

---

## 2. The free half — names the loader cannot strip

Before any tooling, dump the survivors. The `.dynsym`-borne imports show up plainly in
`strings`, and Chapter 1 §4 (Landmark C) already captured and explained them — the same
strings head, read there as proof the `.so` is native code bound to CPython 3.9. Here it
is again, now read for its *call-side* content
(`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:1-40`):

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

Chapter 1 §4 already established *why* this block survives stripping — the loader binds
these names at load time, so the toolchain cannot remove them. Here we read it for a
different purpose: as the call-side vocabulary. The three `DT_NEEDED` lines (`librt.so.1`,
`libpthread.so.0`, `libpython3.9.so.1.0`) name *which library every imported symbol
resolves into*; every `Py*` line below them is an **undefined symbol** this module imports
out of `libpython3.9.so.1.0`: `PyErr_SetString`, `PyObject_SetAttr`, `PyDict_Size`,
`PyObject_GetAttr`, `PyUnicode_FromString`, `PyTuple_Pack`, … These are the call side's
"free" half, the linkage-table equivalent of Chapter 3's inline string literals.

So before we touch Ghidra we already know the operation vocabulary: this module raises
`TypeError`/`ValueError`/`AttributeError`, reads attributes, sizes and indexes dicts,
builds tuples, and packs Python integers. What we *don't* yet know is **which `FUN_x`
in the decompilation is which of these** — that mapping is the work of §3–§6.

---

## 3. The script — enumerate every function and classify it

The whole call side is recoverable in one pass over Ghidra's `FunctionManager`. The
script is `ghidra_scripts/DumpThunksAndRetryDecomp.java`; its Phase 1 walks every
function, asks Ghidra "is this a thunk? is it external?", follows a thunk to its target,
reads the external location's bound label, and emits the table. Here is Phase 1
verbatim (`ghidra_scripts/DumpThunksAndRetryDecomp.java:38-96`):

```java
        // ----------------------------------------------------------- Phase 1: thunk dump
        File thunkFile = new File(outDir, "plt_imports_full.tsv");
        int total = 0, thunks = 0, externals = 0, emitted = 0;
        try (Writer w = new BufferedWriter(new OutputStreamWriter(
                new FileOutputStream(thunkFile), "UTF-8"))) {
            w.write("entry_addr\tresolved_name\tis_thunk\tis_external\tnotes\n");
            FunctionManager fm = currentProgram.getFunctionManager();
            FunctionIterator it = fm.getFunctions(true);
            while (it.hasNext()) {
                monitor.checkCanceled();
                Function f = it.next();
                total++;
                String name = f.getName();
                boolean isThunk = f.isThunk();
                boolean isExternal = f.isExternal();
                String entry = f.getEntryPoint().toString();
                String resolvedName = name;
                String notes = "";

                if (isThunk) {
                    thunks++;
                    Function thunked = f.getThunkedFunction(true);
                    if (thunked != null) {
                        resolvedName = thunked.getName();
                        if (thunked.getEntryPoint() != null) {
                            notes = "thunks->" + thunked.getEntryPoint();
                        }
                    }
                    ExternalLocation extLoc = f.getExternalLocation();
                    if (extLoc != null) {
                        if (extLoc.getLabel() != null) {
                            resolvedName = extLoc.getLabel();
                        }
                        if (extLoc.getLibraryName() != null) {
                            notes = "external@" + extLoc.getLibraryName();
                        }
                    }
                }
                if (isExternal) externals++;

                // Emit anything that looks like an external or has a
                // resolvable name; skip the bulk of plain FUN_xxxxxxxx
                // internal functions.
                if (isThunk || isExternal
                        || resolvedName.startsWith("Py")
                        || resolvedName.startsWith("__Pyx")
                        || resolvedName.startsWith("_Py")
                        || resolvedName.startsWith("PyOS")
                        || resolvedName.startsWith("PyImport")
                        || resolvedName.startsWith("PyMem")) {
                    w.write(entry + "\t" + resolvedName + "\t" + isThunk
                          + "\t" + isExternal + "\t" + notes + "\n");
                    emitted++;
                }
            }
        }
        println(String.format(
            "Phase 1: scanned %d functions, %d thunks, %d externals, %d emitted -> %s",
            total, thunks, externals, emitted, thunkFile.getAbsolutePath()));
```

Four lines do the load-bearing work, and they are the landmarks of this chapter:

1. **`f.isThunk()` vs `f.isExternal()` — the classification.** Ghidra recognized the
   ELF's PLT stubs during analysis and flagged each as a *thunk*: a function whose body
   is nothing but a jump to another function. `isExternal()` is the *other* category —
   a function that lives outside this program entirely (in a library Ghidra knows
   about). Every PLT stub here is a thunk; whether it's *also* marked external depends
   on whether Ghidra resolved the target library (here it did not — see §4 — so the
   external count is 0). Getting this distinction right is the difference between
   "284 thunks I can chase" and "0 externals, nothing to see."
2. **`f.getThunkedFunction(true)` — follow the stub to its target.** The `true` argument
   means "follow the chain to the *deepest* thunked function," not just one hop. For a
   PLT stub the deepest target is the external symbol the GOT slot points at. This is
   the single API call that turns a stub address into "what does this stub *call*."
3. **`f.getExternalLocation()` then `.getLabel()` / `.getLibraryName()`** — when Ghidra
   *has* an external location for the target, `getLabel()` is the bound symbol name
   (e.g. `PyList_Append`) and `getLibraryName()` is the library it came from. This is
   the authoritative "bound symbol," straight from the linkage metadata, not a guess.
4. **The emit filter.** A stripped Cython `.so` has hundreds of internal `FUN_xxxxxxxx`
   that are *not* interesting to the call-side map. The `if (isThunk || isExternal ||
   resolvedName.startsWith("Py") …)` gate keeps only thunks, externals, and anything
   whose recovered name already looks like a CPython/Cython symbol — so the TSV is the
   call side, not the whole program.

The script is two-phase: Phase 2 (lines 98–157, not shown here) re-decompiles the giant
functions at a raised budget. The raised-budget mechanism itself — the 512 MB payload cap
and 1800 s timeout that keep a 32k-line function from failing — is Chapter 2's subject
(§7, the buffer-cap trap); Chapter 5 runs Phase 2 in earnest to recover the helper bodies;
and reading the resulting giant body is Volume 401. We invoke only Phase 1 logic for the
census here; Phase 2 just happens to ride along in the same run.

### The reproducible census

Run it through `scripts/ghidra_headless.bat` and read Phase 1's verbatim result line
(`evidence/2026-05-28_ghidra_full_thunks.log:106`):

```text
INFO  DumpThunksAndRetryDecomp.java> Phase 1: scanned 557 functions, 284 thunks, 0 externals, 285 emitted -> I:\eclipse-workspace\K2Plus\evidence\2026-05-28_ghidra_full_thunks\plt_imports_full.tsv (GhidraScript)
```

Decode every number, because each is a claim you can re-derive:

- **`scanned 557 functions`** — the whole program: 557 functions Ghidra carved out of
  the `.so`.
- **`284 thunks`** — 284 of those are PLT stubs (jump-only functions). This is the
  **census**: the call side leaves the module through exactly 284 distinct stubs. It is
  reproducible — re-import the same `.so`, run Phase 1, get 284 again.
- **`0 externals`** — Ghidra resolved *zero* external locations, because the import step
  could not find the libraries (next section). This is *expected* and not a failure: the
  thunked-target name still resolves from the relocation, which is why we got names at
  all.
- **`285 emitted`** — 284 thunks plus one extra row that matched the `Py*`/`__Pyx*`
  name filter without being flagged a thunk (a near-miss the filter keeps deliberately).

That `0 externals` deserves emphasis: Ghidra told us during import exactly *why* it is
zero, and that the names came from somewhere else.

---

## 4. Why "0 externals" still gave us 284 names

When you import a `.so` into Ghidra without supplying its dependency libraries, Ghidra
records the `DT_NEEDED` list, tries to find each library, and — failing that — leaves
the external *symbols* unbound. The import log says so in plain words
(`evidence/2026-05-28_ghidra_full_thunks.log:58-66`):

```text
Linking the External Programs of 'prtouch_v3_wrapper.cpython-39.so' to imported libraries...
  [librt.so.1] -> not found in project
  [libpthread.so.0] -> not found in project
  [libpython3.9.so.1.0] -> not found in project
  [libc.so.6] -> not found in project
------------------------------------------------

Resolving External Symbols of [/prtouch_v3_wrapper.cpython-39.so] - 145 unresolved symbols, no external libraries configured - skipping
```

So `libpython3.9.so.1.0` was **not** in the project; 145 external symbols stayed
"unresolved" in the sense of "we don't have the library to bind against." That is
exactly why `getExternalLocation()` returned null for every thunk and the external count
is `0`. **But the names still came through** — via `getThunkedFunction(true)` reading
the symbol the PLT relocation *names* (`.rel.plt` / the dynamic symbol referenced by each
stub). The `.dynsym` entry for each stub carries the imported name even with no library
present to bind it. This is the chapter's quiet lesson: **you do not need the dependency
library to recover the imported names** — the importing object names its own imports.

(If you *do* drop `libpython3.9.so.1.0` into the project first, Ghidra binds them and
`externals` becomes non-zero, with `getLibraryName()` returning `libpython3.9.so.1.0`.
The names are identical either way; the library only adds signatures.)

---

## 5. The raw thunk table — and the two-layer surprise

Phase 1's TSV (`plt_imports_full.tsv`) is the raw PLT table. Its head
(`evidence/2026-05-28_ghidra_full_thunks/plt_imports_full.tsv:1-26`, verbatim):

```text
entry_addr	resolved_name	is_thunk	is_external	notes
00018980	PyUnicode_FromFormat	true	false	thunks->EXTERNAL:00000001
0001898c	PyNumber_Negative	true	false	thunks->EXTERNAL:00000002
00018998	PyObject_SetItem	true	false	thunks->EXTERNAL:00000003
000189a4	PyList_New	true	false	thunks->EXTERNAL:00000004
000189b0	_PyUnicode_Ready	true	false	thunks->EXTERNAL:00000005
000189bc	PyDict_SetItemString	true	false	thunks->EXTERNAL:00000006
000189c8	PyDict_Size	true	false	thunks->EXTERNAL:00000007
000189d4	PyException_SetTraceback	true	false	thunks->EXTERNAL:00000008
000189e0	PyDict_Items	true	false	thunks->EXTERNAL:00000009
000189ec	__cxa_finalize	true	false	thunks->EXTERNAL:0000000a
000189f8	_PyFloat_FormatAdvancedWriter	true	false	thunks->EXTERNAL:0000000b
00018a04	PyObject_Format	true	false	thunks->EXTERNAL:0000000c
00018a10	PyNumber_Lshift	true	false	thunks->EXTERNAL:0000000d
00018a1c	PyObject_ClearWeakRefs	true	false	thunks->EXTERNAL:0000000e
00018a28	_PyThreadState_UncheckedGet	true	false	thunks->EXTERNAL:0000000f
00018a40	Py_EnterRecursiveCall	true	false	thunks->EXTERNAL:00000011
00018a4c	PyFrame_New	true	false	thunks->EXTERNAL:00000012
00018a58	memmove	true	false	thunks->EXTERNAL:00000013
00018a64	PyNumber_InPlaceAdd	true	false	thunks->EXTERNAL:00000014
00018a70	PyNumber_Add	true	false	thunks->EXTERNAL:00000015
00018a7c	PyObject_GetAttrString	true	false	thunks->EXTERNAL:00000016
00018a88	PyUnicode_Join	true	false	thunks->EXTERNAL:00000017
00018a94	PyImport_AddModule	true	false	thunks->EXTERNAL:00000018
00018aa0	PyUnicode_AsUTF8String	true	false	thunks->EXTERNAL:00000019
00018aac	PyBytes_FromStringAndSize	true	false	thunks->EXTERNAL:0000001a
```

Each row is `stub_addr → bound_symbol`. `is_thunk=true` (it's a jump-only stub),
`is_external=false` (Ghidra had no library to bind, §4), and `notes=thunks->EXTERNAL:NN`
records the *external ordinal* — the index into the dynamic-symbol/relocation table that
this stub's GOT slot is bound to. Row 1: the stub at `0x00018980` jumps through the GOT
slot for external ordinal `1`, which the `.dynsym` names `PyUnicode_FromFormat`.

Now the surprise. Keep scanning the same TSV and the *same ordinals reappear at a second
address range* (`plt_imports_full.tsv:140-150`, verbatim):

```text
0015f000	PyUnicode_FromFormat	true	false	thunks->EXTERNAL:00000001
0015f004	PyNumber_Negative	true	false	thunks->EXTERNAL:00000002
0015f008	PyObject_SetItem	true	false	thunks->EXTERNAL:00000003
0015f00c	PyList_New	true	false	thunks->EXTERNAL:00000004
0015f010	_PyUnicode_Ready	true	false	thunks->EXTERNAL:00000005
0015f018	PyDict_SetItemString	true	false	thunks->EXTERNAL:00000006
0015f01c	PyDict_Size	true	false	thunks->EXTERNAL:00000007
0015f020	PyException_SetTraceback	true	false	thunks->EXTERNAL:00000008
0015f024	PyDict_Items	true	false	thunks->EXTERNAL:00000009
0015f028	__cxa_finalize	true	false	thunks->EXTERNAL:0000000a
0015f030	_PyFloat_FormatAdvancedWriter	true	false	thunks->EXTERNAL:0000000b
```

`0x0015f000` binds the *same* ordinal `1` (`PyUnicode_FromFormat`) as `0x00018980` did.
There are two physical address ranges in the raw PLT layer — one starting `0x18xxx`
(the `.plt` proper, stride 0x0c per stub) and one starting `0x15fxxx` (the
`.got.plt`/data side of the same imports). A quick census confirms the split (this
session, over the real TSV):

```text
total lines: 286
thunk rows (is_thunk true): 284
0x18xxx rows: 131
0x15fxxx rows: 147
```

`131 + 147 = 278` raw rows across the two ranges, plus a handful in adjacent stubs, sum
to the 284 thunks — two views of one import set. **Neither of these `0x18xxx` /
`0x15fxxx` addresses is what the decompiled module body actually calls**, which is the
whole point of the next section.

---

## 6. The layer that matters — Cython runtime helpers

Open the decompilation of a real module function and you will not see calls to
`0x18980`. You'll see calls to `FUN_00026bb0`, `FUN_00026ad8`, `FUN_0002d990` — all in
the `0x2xxxx` range. These are **Cython's runtime helpers**, statically compiled *into*
the `.so`. They are not imports (no `.dynsym` entry, no ordinal), so Phase 1's filter
caught them only by the body, not the relocation — they have to be identified by
**reading the decompiled body and matching it to a known shape**, then cross-checking
against the CPython 3.9.12 source. The authoritative result is captured in
`evidence/2026-05-28_plt_thunks.tsv`. Its header states the layer distinction and the
ground-truth method, verbatim (`evidence/2026-05-28_plt_thunks.tsv:1-19`):

```text
# Cython-helper / PLT-thunk address → resolved name.
#
# GROUND TRUTH (2026-05-28): every entry below was decompiled directly
# (Ghidra, scripts/ghidra_headless.bat + ghidra_scripts/DumpThunksAndRetryDecomp.java,
# 1800s budget). The decompiled bodies are in
# evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_<addr>@<addr>.c — each
# name here is verified against the actual function body, not inferred from
# call pattern. CPython signatures cross-checked at reference/Python-3.9.12/.
#
# LAYER NOTE: these addresses are in the 0x2xxxx Cython-helper range, NOT the
# raw PLT thunk table (which lives at 0x18xxx + 0x15fxxx — see
# plt_imports_full.tsv, 284 entries). cmd_AUTO_APAX makes ~1793 of its calls
# into these helpers and 0 into the raw thunk table, so this is the layer that
# matters for reading the decomp. Py_INCREF/Py_DECREF are CPython *macros*
# (absent from the PLT table); the helpers below are their compiled inline form.
#
# Columns: fun_addr  resolved_name  confidence  body_evidence  notes
#
fun_addr	resolved_name	confidence	body_evidence	notes
```

Read the LAYER NOTE twice. The decisive sentence is "`cmd_AUTO_APAX` makes ~1793 of its
calls into these helpers and **0** into the raw thunk table." The 284-entry raw table
from §5 is real and worth having, but the module body does not call it — it calls the
helper layer, which in turn calls libpython. So the call-side names you need to *read
the giant functions* are these `0x2xxxx` helpers. Here are the verified rows
(`evidence/2026-05-28_plt_thunks.tsv:20-32`, verbatim):

```text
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

### Reading a helper body to confirm its name

Each row's `confidence=CONFIRMED` rests on the decompiled body in
`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_<addr>@<addr>.c`. These are tiny — the
whole point of a helper is to be small and inlined — so we can show several *whole* and
match them to the documented CPython shape.

**`Py_DECREF` at `0x00026bb0`** (verbatim, `RETRY_FUN_00026bb0@00026bb0.c`):

```c
/* FUN_00026bb0 @ 00026bb0 — 1800s budget, took ~0s */

void FUN_00026bb0(int *param_1)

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

This is the `Py_DECREF` macro to the letter: load the refcount (`ob_refcnt` is the first
word of every `PyObject`, hence `*param_1`), decrement it, store it back, and *if it just
hit zero* call the deallocator. `_Py_Dealloc` is itself an import you can see in the raw
table. There is no plausible *other* function with this exact shape — refcount-at-`+0`,
decrement, branch-to-dealloc-on-zero — so the ID is solid.

**`Py_INCREF` at `0x00027a8c`** (verbatim):

```c
/* FUN_00027a8c @ 00027a8c — 1800s budget, took ~0s */

void FUN_00027a8c(int *param_1)

{
  *param_1 = *param_1 + 1;
  return;
}
```

Even simpler: increment the first word, no branch. That is `Py_INCREF` and nothing else.

**`__Pyx_GetAttrStr` at `0x00026ad8`** (verbatim):

```c
/* FUN_00026ad8 @ 00026ad8 — 1800s budget, took ~0s */

void FUN_00026ad8(int param_1)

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

The fingerprint here is structural: `*(int *)(param_1 + 4)` is the object's `ob_type`
(the type pointer sits at `+4` on 32-bit), and `+0x48` into the type object is the
`tp_getattro` slot. So this is "if the type has a `tp_getattro`, dispatch through it;
otherwise fall back to `PyObject_GetAttr`" — which is exactly Cython's `__Pyx_GetAttrStr`
inline. Note `PyObject_GetAttr` is a *named import* (it resolved from `.dynsym`),
confirming we're in the right neighborhood.

**`Py_IS_TYPE` at `0x00027688`** (verbatim):

```c
/* FUN_00027688 @ 00027688 — 1800s budget, took ~0s */

bool FUN_00027688(int param_1,int param_2)

{
  return param_2 == param_1;
}
```

A bare pointer-equality. The TSV note pins down *why this is `Py_IS_TYPE` and not
`PyObject_IsInstance`*: there is **no subclass walk** — just `a == b`. That negative
evidence ("NOT PyObject_IsInstance") is as important as the positive: it is the kind of
near-miss that the 5-of-13 error pass (next paragraph) was made of.

These bodies are why every row says `CONFIRMED` rather than `HYPOTHESIS`. The project's
own field notes record that the *first* hand-pass at this got 5 of 13 wrong, caught only
by going back and reading the bodies against CPython source — the discipline, not the
cleverness, is the lesson (`course/08_thunks_and_helpers.md:52-58`, verbatim):

```text
## We got 5 of 13 wrong on the first pass — and caught them

The first hand-identification of 13 thunks had **5 errors**. They were caught by
going back and decompiling the helper bodies and comparing to CPython source — the
fingerprints above didn't match for those five. This is exactly the failure mode
Chapter 0 warns about: a plausible label, believed too early. The fix was mechanical
verification, not cleverness.
```

The source note's "Chapter 0" is its own draft numbering; in this curriculum the
believe-a-label-too-early hazard is the **evidence rule** introduced in RE 101 Chapter 1
(`01_why-re-and-the-evidence-rule.md`) — that is the real target the quote points at. The
body-matching discipline itself is taken up rigorously in the next chapter (Chapter 5),
which reads each of these helper bodies against CPython 3.9.12 source; §6 here only
introduces enough of it to justify the `CONFIRMED` grades.

> One helper *calls another* — see `__Pyx_PyObject_CallOneArg` at `0x00030290`, whose
> body opens `iVar1 = FUN_00027688(uVar4,&PyFunction_Type, …)` then branches on
> `&PyCFunction_Type` and the method flags `0x8`/`0x80` (`METH_O`/`METH_FASTCALL`). That
> is the helper layer dispatching through *itself* (`Py_IS_TYPE`) before it ever reaches
> a raw import. Naming `Py_IS_TYPE` first is what makes `CallOneArg` legible — the layer
> has its own internal order of resolution.

---

## 7. Pitfall — the LAYER NOTE trap (the day-waster)

This is the one mistake that costs a day, so it gets its own section. If you take the
284-row `plt_imports_full.tsv` from §5, build a `FUN_addr → name` map from it, and run
it over the decompiled module, **almost nothing annotates** — because the module body
calls `0x2xxxx` helpers, not the `0x18xxx`/`0x15fxxx` raw stubs. You will conclude the
binary "doesn't call libpython much," which is wrong. The symptom is an annotation pass
that touches a handful of call sites in a 32k-line function that you *know* is dense with
Python operations.

The fix is the two-layer model:

| Layer | Address range | How named | Calls the module body uses |
|---|---|---|---|
| Raw PLT thunks | `0x18xxx` (`.plt`) + `0x15fxxx` (`.got.plt`) | `.dynsym` ordinal via `getThunkedFunction(true)` | almost none |
| Cython helpers | `0x2xxxx` | **read the body**, match CPython 3.9.12 source | ~all (1793 in `cmd_AUTO_APAX`) |

Both are "the call side"; only the second is what you read the decomp against. So you
need *both* maps: the raw table (free, from §3's script) for completeness and to identify
which import a helper eventually reaches, and the helper table (earned, from §6's body
reading) for actually de-fogging the giant functions. Annotate with the **helper** map.

Other real traps:

- **Treating `0 externals` as a failure.** §4: it just means the dependency library
  wasn't in the project. The thunked-target *names* still resolve from the importing
  object's own relocations. Don't go hunt for `libpython3.9.so.1.0` unless you want
  signatures.
- **Believing a helper ID from its call pattern alone.** The 5-of-13 error pass. A
  helper ID is a HYPOTHESIS until its *body* matches the documented CPython shape **and**
  the call sites make sense. `confidence=CONFIRMED` in the TSV means a body was read.
- **`Py_INCREF`/`Py_DECREF` are macros, not imports.** They will never appear in the raw
  PLT table — there is no symbol to import. Their `0x2xxxx` helper bodies *are* the
  compiled macro. Looking for them in `.dynsym` and finding nothing is not evidence they
  are absent.
- **Address space.** As in Chapter 3, Ghidra display addresses are the raw ELF vaddr
  here (the helper addresses `0x26bb0` etc. are the same in the decomp and the TSV — no
  `+0x10000` shift on these, because they're program addresses Ghidra assigned, not ELF
  globals you read out of `.data`). Always know which space a number is in.

---

## 8. Worked example — propagate the names to the call sites

Once you have a verified `FUN_addr → name` map, annotate the whole decompiled tree at
once. `scripts/annotate_thunks.ps1` reads the TSV and inserts an inline comment at every
*call site*. Its core, verbatim (`scripts/annotate_thunks.ps1:32-49`):

```powershell
foreach ($f in $files) {
    $text = [System.IO.File]::ReadAllText($f.FullName)
    # Match only call-site uses: FUN_xxxxxxxx followed by `(` to avoid hitting
    # address-only references in comments. The annotation goes between the
    # symbol and the open paren.
    $newText = [regex]::Replace($text, 'FUN_([0-9a-fA-F]{8})(?=\()', {
        param($m)
        $hex = $m.Groups[1].Value.ToLower()
        if ($map.ContainsKey($hex)) {
            $script:annotatedRefs++
            "FUN_$hex/*=$($map[$hex])*/"
        } else {
            $m.Value
        }
    })
    [System.IO.File]::WriteAllText((Join-Path $OutDir $f.Name), $newText, [System.Text.Encoding]::UTF8)
    if ($newText -ne $text) { $annotatedFiles++ }
}
```

The `(?=\()` lookahead is the load-bearing detail: it only rewrites a `FUN_x` that is
*immediately followed by `(`* — a **call site** — so address-only mentions in comments
are never touched, and the annotation lands exactly where you read it. The payoff, on a
real function from the annotated tree. Here is `FUN_0001d5b4` whole, verbatim
(`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001d5b4@0001d5b4.c`):

```c
/* FUN_0001d5b4 @ 0001d5b4 */

uint FUN_0001d5b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 uint param_5)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = (undefined *)PyObject_GetAttrString(param_1,param_3);
  if (puVar1 == (undefined *)0x0) {
    iVar2 = PyErr_ExceptionMatches(PyExc_AttributeError);
    if (iVar2 == 0) {
      param_5 = 0xffffffff;
    }
    else {
      PyErr_Clear();
      param_5 = 0;
    }
  }
  else {
    param_5 = param_5 & 1;
    if (puVar1 != &_Py_NoneStruct) {
      param_5 = 1;
    }
    if (param_5 != 0) {
      param_5 = PyDict_SetItemString(param_2,param_4,puVar1);
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar1);
  }
  return param_5;
}
```

Both halves of the call side are visible in one function. `PyObject_GetAttrString`,
`PyErr_ExceptionMatches`, `PyExc_AttributeError`, `PyErr_Clear`, `_Py_NoneStruct`, and
`PyDict_SetItemString` are the **free** imports from `.dynsym` — Ghidra printed them with
no help from us. The one opaque call, `FUN_00026bb0`, is now annotated `/*=Py_DECREF*/`
by the helper map. With both, the function reads back as Python prose: "get attribute
`param_3` off `param_1`; if it's missing, swallow `AttributeError` and return 0/-1;
otherwise, if it's not `None`, store it into dict `param_2` under key `param_4`; then
`DECREF`." — a `setattr`-into-dict-if-present helper, fully legible.

And the call side composes with Chapter 3's data side in a single statement. From
`cmd_AUTO_APAX`, line 278 of the annotated `FUN_0001ed38`
(`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:278`,
with two lines of context each side):

```c
    iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015dcbc/*=path*/);
    if (iVar5 == 0) {
      uVar8 = 0x14749;
      uVar9 = 0xc;
```

`FUN_00026ad8/*=__Pyx_GetAttrStr*/` is this chapter; `DAT_0015dcbc/*=path*/` is Chapter
3. Stacked, the line reads `iVar5 = iVar4.path` — a single, legible Python attribute
access recovered entirely from tables the toolchain could not strip. (The companion
`scripts/annotate_decomp.py` from Chapter 3 supplied the `DAT_` half; run thunks first,
then DAT strings, per `course/08_thunks_and_helpers.md:97-100`.)

---

## 9. Diagram — the linkage chain and the two layers

```{mermaid}
flowchart TD
  subgraph MOD["prtouch_v3_wrapper.cpython-39.so (stripped, PIE)"]
    direction TB
    CALL["call site in module body<br/>FUN_0001ed38 (cmd_AUTO_APAX)<br/>~1793 external calls"]
    subgraph HELP["Cython-helper layer  (0x2xxxx) — STATICALLY compiled in"]
      H1["FUN_00026bb0 = Py_DECREF<br/>(read body → matches macro)"]
      H2["FUN_00026ad8 = __Pyx_GetAttrStr<br/>(tp_getattro @ type+0x48)"]
      H3["FUN_00030290 = __Pyx_PyObject_CallOneArg"]
    end
    subgraph PLT["raw PLT thunk table — 284 stubs"]
      P1[".plt stubs  0x18xxx<br/>(131 rows)"]
      P2[".got.plt    0x15fxxx<br/>(147 rows)"]
    end
    GOT["GOT slot<br/>(loader-filled at load)"]
  end
  DYN[".dynsym + .rel.plt<br/>external ordinal NN → name<br/>(survives stripping)"]
  LIBPY["libpython3.9.so.1.0<br/>PyObject_GetAttr, _Py_Dealloc,<br/>PyUnicode_FromFormat, ..."]

  CALL -->|"~all calls"| HELP
  CALL -. "≈0 direct calls" .-> PLT
  HELP -->|"fall-through to import"| PLT
  P1 --> GOT
  P2 --> GOT
  GOT -->|"loader binds at load time"| LIBPY
  PLT -. "ordinal NN" .-> DYN
  DYN -->|"names the import"| LIBPY

  classDef earned fill:#fde,stroke:#b36
  classDef free fill:#dfe,stroke:#3b6
  class HELP earned
  class PLT,DYN,LIBPY free
```

The figure encodes the chapter's thesis. **Green** = the free linkage tables (`.dynsym`,
the raw PLT, libpython names) — recovered by §3's one-pass script with no body reading.
**Pink** = the earned helper layer — recovered only by reading each body (§6). The solid
arrow from the call site to the helper layer (vs the dashed near-zero arrow to the raw
PLT) is the LAYER NOTE: the module body talks to the helpers, the helpers talk to the
PLT, the PLT jumps through the GOT, and the loader binds the GOT to `libpython3.9.so.1.0`
by the names in `.dynsym`.

---

## 10. Recreate-anywhere recipe

The tables change per platform; the move does not.

1. **Dump the free names first.** `readelf --dyn-syms the.so` (or `nm -D`, `objdump -T`,
   or plain `strings`). The *undefined* (`UND`) entries are imports; the *defined* ones
   are exports. On a stripped dynamic library these always survive — they are the loader's
   contract. Note the `DT_NEEDED` list (`readelf -d`) so you know which library each
   import resolves into.
2. **Enumerate and classify every function in your disassembler.** In Ghidra: walk
   `FunctionManager`, test `isThunk()` / `isExternal()`. In IDA: the PLT stubs appear as
   `.plt` functions; in radare2/rizin `afl` plus `is` (imports). Record `stub_addr`,
   `is_thunk`, `is_external`.
3. **Follow each thunk to its bound symbol.** Ghidra: `getThunkedFunction(true)` then
   `getExternalLocation().getLabel()`. The deepest-thunk argument matters — chase the
   chain to the import, not one hop. Emit the authoritative `stub_addr → symbol` TSV, and
   record the *ordinal* (`.rel.plt` index) so you can dedupe `.plt` vs `.got.plt` views.
4. **You do not need the dependency libraries** to get the import *names* — the importing
   object names its own imports via `.dynsym`/`.rel.plt`. (Adding the libraries only buys
   you signatures.)
5. **Find the runtime-helper layer, if there is one.** Cython, Go, Rust, and C++ all emit
   *statically compiled* helper/runtime functions that are NOT imports and have no symbol.
   They live in their own address range, are tiny, and the module body calls *them*, not
   the raw PLT. Identify each by **reading its body** and matching a documented shape from
   the runtime's source. Mark `HYPOTHESIS` until the body matches.
6. **Determine which layer the code actually calls** (count call sites). Annotate with
   *that* map. Keep the raw PLT map for completeness and to trace a helper to its eventual
   import.
7. **Propagate.** Regex-rewrite call sites (`FUN_x(` → `FUN_x/*=name*/(`) across the whole
   decompiled tree, or rename in the tool's API. Use a call-site anchor (`(?=\()`) so you
   don't annotate comments.

What changes off-target: a non-PIE binary may call imports directly (no GOT indirection
to chase); **Windows** uses the Import Address Table (IAT) and `__imp_` thunks instead of
PLT/GOT (`dumpbin /imports`); **Go** statically links almost everything (few PLT entries —
recover names from `.gopclntab` instead, Chapter-3 style); **C++** PLT calls are mangled
(`readelf --dyn-syms` shows `_ZN…`; demangle with `c++filt`). The split between "free
linkage-table names" and "earned by body reading" is universal — only the table names
change.

---

## 11. Exercise

Use any stripped, dynamically linked Linux library on your machine that bears a
`.dynsym` (a `.cpython-3x-*.so` from NumPy/Pillow is ideal; or `/usr/lib/.../libssl.so`).

1. **Harvest the free names.** Run `readelf --dyn-syms the.so` and split the output into
   *exported* (defined) and *imported* (`UND`) symbols. Then `readelf -d the.so` for the
   `DT_NEEDED` list. Write down which library each imported name resolves into.
2. **List the thunks.** Load the library in Ghidra (or rizin), enumerate functions, and
   for each PLT stub record `stub_addr → bound_symbol`. Confirm the count is reproducible:
   re-import and re-run, get the same census (as our `284 thunks` did).
3. **Match thunks to `.dynsym`.** For five stubs, show that the bound symbol from the
   disassembler equals a `UND` entry from step 1. (This is the cross-check that your
   thunk-follow is correct.)
4. **Argue which names were free and which still need Chapter-3 work.** The imported and
   exported names came free from the linkage tables. The library's *internal* statics
   (its own globals, its private functions, any runtime-helper layer) did **not** — they
   need a table-reading pass like Chapter 3's `__pyx_string_tab`, or body-reading like §6.
   Name one internal identifier in your target that is *not* in `.dynsym`, and state which
   technique would recover it.
5. **(Stretch.)** If your target is a Cython `.so`, find one `0x2xxxx`-style runtime
   helper that the module body calls but `.dynsym` does *not* name. Decompile its body,
   match it to a CPython 3.x source shape, and add it to your map as the §6 helpers were
   added — `HYPOTHESIS` until the body matches.

> **Checkpoint:** you can now name the call side of a stripped dynamic library — read the
> free imported/exported names out of `.dynsym`, walk the PLT/GOT thunk layer to an
> authoritative `stub_addr → bound_symbol` table, recognize and separately recover a
> statically compiled runtime-helper layer by body-matching, and propagate every name to
> its call sites so the decompilation reads in library calls instead of opaque pointers.
> Chapter 3 gave you the `DAT_` side; this chapter gave you the `FUN_` side.
>
> The helper bodies introduced in §6 — the `0x2xxxx` Cython runtime-helper layer — were
> graded `CONFIRMED` here on a handful of fingerprints; **Chapter 5** earns that grade
> rigorously, reading each body against CPython 3.9.12 source before the **Chapter 7**
> annotation pipeline stamps them across the tree. The `DAT_` and `FUN_` maps annotated
> together are then the input to Volume 401, where we read the 32,592-line
> `cmd_BED_MESH_CALIBRATE` with both maps already applied.
