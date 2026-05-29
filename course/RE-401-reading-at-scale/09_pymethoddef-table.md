# RE 401 · Chapter 9 — The Method Table: Finding Implementations the Decompiler Never Named

> **Objective.** After this chapter you can locate a runtime's **method-dispatch
> table**, read a single table *entry* to recover **both** a function's source-level
> name **and** the address of its callable, and thereby reach implementations that have
> **no string xref** — functions that never appeared in any bulk decompile because the
> only thing that ever *names* them is a table the runtime walks at call time. This is
> the structural counterpart to RE 301's string-tab recovery: there you read a table
> that maps names → *data* (interned identifiers); here you read a table that maps
> names → *code* (callable entry points). You will do it on the Cython `PyMethodDef`
> array, then generalize to any vtable-driven runtime.

---

## 1. Concept

By now you have a powerful pipeline. RE 301 gave you names (`DAT_0015e198` →
`pres_data`) and thunk identities (`FUN_00026ad8` → `__Pyx_GetAttrStr`); RE 401's early
chapters taught you to orient in a 32k-line giant and to read its body by landmarks. All
of that assumes one thing: **that the function you want to read is in your decompile set
at all.** Most of them are. The bulk decompile was driven by string cross-references —
Ghidra found a function because some literal (a qualname, a gcode-command name, an error
message) pointed *at* it or sat *inside* it, and that gave you a starting address to
decompile from.

But some functions have **no string pointing at them.** Consider a method that is never
called by a literal name in the C — it is only ever *registered* once, at module load,
into a table of `{name, function-pointer}` pairs, and thereafter the runtime reaches it
by walking that table. The function pointer is stored as a raw address in a struct; the
*name* that would let a string-xref pass find it is a separate field in the same struct,
not embedded in the code. To a string-driven decompile sweep, such a function is
**invisible**: nothing in `.rodata` references its entry point, so nothing seeds a
decompile there, so it simply never shows up in your dump directory. You can grep your
entire annotated corpus for the method and find *the wrapper that registers it* — but
never the body it dispatches to.

The transferable principle: **dispatch tables are the index of last resort.** When a
name-driven search comes up empty, the runtime *still has to find the code somehow* —
and "somehow" is almost always a table it builds at init and walks at dispatch. Find
that table, learn its record layout, and each entry hands you a `(name, code-address)`
pair directly. For CPython/Cython that table is the **`PyMethodDef` array**:

```c
struct PyMethodDef {
    const char *ml_name;   // +0x00  the method's source-level name (a C string)
    PyCFunction ml_meth;   // +0x04  POINTER TO THE CALLABLE (the C function entry)
    int         ml_flags;  // +0x08  calling convention (METH_VARARGS, METH_O, …)
    const char *ml_doc;    // +0x0C  docstring, or NULL
};
```

Look at the first two fields. `ml_name` and `ml_meth` are **adjacent**, and one is the
identity and the other is the address. Reading *one entry* therefore gives you both at
once: the human name *and* the pointer to decompile from. This is exactly the shape of
RE 301's string-tab entry (`target`/`s` adjacent, one a slot and one a string) — except
here the second field is **executable code**, not interned data. Same move, new payoff:
instead of de-fogging a `DAT_`, you *manufacture a function to decompile* where the tool
had none.

And there is a structural gift on top: in a Cython module the **module-init function**
builds every one of these entries, and Ghidra has already inlined the name string into
each construction call. So the table-builder is *also* a name-annotated index of every
method in the module. Walk it, and each build-site line reads
`build_methoddef(&entry_struct, "ClassName.method_name", …)` — the entry address and the
name, side by side, in source order.

---

## 2. The blind spot, concretely — a method with no xref

Here is the problem as it actually presented in this project. The workflow log records
it verbatim, in the post-mortem on a deferred "unknown":

> "**How recovered:** the method wasn't in the bulk decompile set because Cython reaches
> it through a relocated `PyMethodDef`, not a string xref. Walked the method table from
> module-init `FUN_0001ed38` (L1921 → `&DAT_001559f4` paired with the recovered name
> string `PrtouchApax._handle_resault`). `DecompileMethodDefs.java 1559f4` read the
> `ml_meth` pointer at struct+4 → **`__pyx_pw` wrapper `FUN_00041f84`** (arg unpack: 2
> args, source def `prtouch_v3_wrapper.py:0x1a9`=L425), which tail-calls the **`__pyx_pf`
> impl at computed address `0x0003ac20`**."
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:239-245`

Read what that paragraph names as the failure mode: *"not a string xref."* The method
`PrtouchApax._handle_resault` — the K2 Plus load-cell handler that ingests the
pressure-advance probe streams — was missing from the bulk decompile **for a structural
reason**, not because anyone overlooked it. Cython compiles a Python method into a
two-layer pair:

- a **`__pyx_pw_` wrapper** (the "pseudo-wrapper") that unpacks `(self, args, kwargs)`,
  enforces the arg count, and tail-calls
- a **`__pyx_pf_` implementation** (the "pseudo-function") that holds the real body.

The *wrapper's* address is what gets stored in the `PyMethodDef.ml_meth` field. The
*implementation's* address appears only as the target of the wrapper's tail call — a
**computed call** Ghidra renders as `func_0x0003ac20(…)` and never promotes to a real
function. So:

1. Nothing references the wrapper by a string → the bulk sweep never seeds it.
2. The only reference to the wrapper is the `PyMethodDef` entry → invisible to xref.
3. The only reference to the impl is the wrapper's computed tail call → invisible *twice
   over* (it needs the wrapper found first, and even then it's an unpromoted address).

This is the chapter's whole problem in one sentence: **the name and the code are
connected only through a table the decompiler doesn't read.** The fix is to read the
table ourselves.

> **Continuity with RE 301.** You have already *met* the wrapper for this exact method.
> The 56-line function the name-recovery chapter dissected — `FUN_00041f84`, ending in
> `func_0x0003ac20(iStack_20, iStack_1c)` and the qualname literal
> `"extras.prtouch_v3_wrapper.PrtouchApax._handle_resault"` — **is** the `__pyx_pw_`
> wrapper for `_handle_resault` (`course/RE-301-compiled-protections/03_name-recovery.md:37-97`).
> Back then we noted the tail call to `0x0003ac20` as "the real implementation body …
> the subject of Volume 401." This is that chapter. The question RE 301 left open —
> *how did anyone find `FUN_00041f84` in the first place, when no string points at it?*
> — is answered here: through `&DAT_001559f4`, its `PyMethodDef`.

---

## 3. The table-builder — module-init `FUN_0001ed38`

Where does a `PyMethodDef` table get *built*? In a Cython module, at import time, in the
**module-init function**. We already know which function that is: `FUN_0001ed38`, whose
very first act is the re-import guard every CPython module-init emits —

```c
/* FUN_0001ed38 @ 0001ed38 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0001ed38(int param_1)

{
  int iVar1;
  int iVar2;
  /* … */
  if (DAT_0015cbf8 != 0) {
    if (DAT_0015cbf8 != param_1) {
      PyErr_SetString(PyExc_RuntimeError,
                      "Module \'prtouch_v3_wrapper\' has already been imported. Re-initialisation is not supported."
                     );
      return -1;
    }
    return 0;
  }
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:1-26`

That `"… has already been imported. Re-initialisation is not supported."` string is the
unmistakable fingerprint of CPython's module-init (`PyModule_FromDefAndSpec` machinery).
This function is the one place the whole module is wired up: it builds every class, every
method object, and installs them into the type dictionaries. So **every `PyMethodDef`
entry in the module is constructed here**, by repeated calls to one builder helper.

That helper is `FUN_0002d54c`. Here is a representative build site — the one for
`PrtouchPres._handle_resault`, shown with a few lines of lead-in and lead-out so you can
see the *pattern* it sits in (the surrounding `Py_DECREF` / `Py_IS_TYPE` /
`PyObject_SetItem` calls are the install-into-class-dict scaffolding around each build):

```c
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155954,DAT_0015dd98/*=PrtouchPres._handle_resault*/,0,DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,DAT_0015da8c,DAT_0015d360);
    if (iVar2 == 0) {
      uVar8 = 0x1490e;
      uVar9 = 0x6e;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d35c/*=_handle_resault*/,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d35c/*=_handle_resault*/,iVar2,*(undefined4 *)(DAT_0015d35c/*=_handle_resault*/ + 0xc));
    }
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:1412-1428`

Decode the build call with the RE 301 name annotations already applied:

```c
FUN_0002d54c(&DAT_00155954,                          // arg1: &PyMethodDef entry struct
             DAT_0015dd98/*=PrtouchPres._handle_resault*/, // arg2: the method's NAME string
             0,                                       // arg3: flags
             DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,   // arg4: module qualifier
             DAT_0015da8c,                            // arg5: the class/type dict
             DAT_0015d360);                           // arg6: doc / extra
```

`FUN_0002d54c` is Cython's "build a bound method object from a `PyMethodDef`" helper
(`__Pyx_CyFunction_New`-family). Its **first argument is the address of the `PyMethodDef`
struct**, and its **second is the method's qualified name** — which RE 301's string-tab
map has already recovered inline as `PrtouchPres._handle_resault`. So each build site is
a labeled row of the method table: *struct at `&DAT_00155954`, named
`PrtouchPres._handle_resault`*. The line after it (`PyObject_SetItem(iVar5,
DAT_0015d35c/*=_handle_resault*/, …)`) installs the freshly built method object into the
class dict under its short key `_handle_resault`. The two arguments we care about — the
**entry-struct address** and the **name** — sit right next to each other, exactly as §1
promised.

---

## 4. Worked example — read the entry, get the name *and* the code

Now the entry that solves the blind spot. The `PrtouchApax._handle_resault` build site is
at L1921, in the same shape, with the same lead-in (`Py_DECREF` of the previous object)
and lead-out (the dict install) so you can see it is the same template stamped again:

```c
    if (iVar3 < 0) {
      uVar8 = 0x149e5;
      uVar9 = 0x19d;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar2 = FUN_0002d54c(&DAT_001559f4,DAT_0015de1c/*=PrtouchApax._handle_resault*/,0,DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,DAT_0015da8c,DAT_0015d444);
    if (iVar2 == 0) {
      uVar8 = 0x149ef;
      uVar9 = 0x1a9;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d35c/*=_handle_resault*/,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d35c/*=_handle_resault*/,iVar2,*(undefined4 *)(DAT_0015d35c/*=_handle_resault*/ + 0xc));
    }
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:1913-1937`

The build site (L1921) gives us, for free, the two facts a string-xref sweep could never
recover:

1. **The name:** arg2 is `DAT_0015de1c/*=PrtouchApax._handle_resault*/`. So the
   `PyMethodDef` struct at `&DAT_001559f4` *is* the dispatch entry for
   `PrtouchApax._handle_resault`. The note at L1924 (`uVar9 = 0x1a9`) even carries the
   source line — `0x1a9 = 425` — the same line RE 301 read off the wrapper's qualname
   literal (`prtouch_v3_wrapper.py:0x1a9`). Two independent sources agree on the line:
   the build site and the wrapper. (Golden rule satisfied.)
2. **The entry-struct address:** arg1 is `&DAT_001559f4`. This is where the four-field
   `PyMethodDef` lives. We do **not** want `0x1559f4` itself — that is the *struct*. We
   want `ml_meth`, the function pointer at **struct + 4 = `0x1559f8`**, which holds the
   address of the callable.

That second step is the lever this chapter is built on, and §5 is the tool that performs
it. But notice what we have already achieved by *reading one line*: we turned an opaque
`&DAT_001559f4` into "the method table entry for `PrtouchApax._handle_resault`, whose
code pointer is four bytes in." A name-driven search gave us *nothing* for this method;
the table gave us its identity and the address of its pointer in a single line.

### 4.1 The same line registers the *type*, too

A few hundred lines below the method builds, the module-init installs the finished class
object. Watch how `PrtouchApax` itself enters the module dictionary — the same
read-the-args trick names the *class*:

```c
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar2 = FUN_0001e168(&PyType_Type,DAT_0015de00/*=PrtouchApax*/,DAT_0015d10c,iVar5);
    if (iVar2 == 0) {
      uVar8 = 0x14a6f;
      uVar9 = 0x16c;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(DAT_0015da8c,DAT_0015de00/*=PrtouchApax*/,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14a71;
      uVar9 = 0x16c;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:2261-2278`

`FUN_0001e168(&PyType_Type, "PrtouchApax", …, iVar5)` calls the metaclass to *create* the
type `PrtouchApax` (the `&PyType_Type` first argument is the dead giveaway — this is
`type(name, bases, dict)`), where `iVar5` is the class dict we have been stuffing
methoddef-built methods into for the last ~400 lines. Then
`PyDict_SetItem(DAT_0015da8c/*module dict*/, "PrtouchApax", iVar2)` publishes it under
its name. So the build order is exactly the Python source order: build each method into a
dict, then call `type()` on the dict to make the class. The `PyMethodDef` entries we read
at L1921 are the *contents* of the `iVar5` dict that L2262 turns into `PrtouchApax`. Class
identity and method identity both fall out of reading the argument that carries the
recovered name string.

---

## 5. Worked example — the tool that turns a struct address into a function

Reading the build site told us *which* struct holds the pointer. Now we extract the
pointer and decompile what it points at. That is `ghidra_scripts/DecompileMethodDefs.java`
— a headless Ghidra script (the RE 301 headless-driving skill applied to a new purpose).
Here is its core loop, verbatim, the part that does the actual work — lines 61-73:

```java
        for (int i = 1; i < args.length; i++) {
            Address mdef = af.getDefaultAddressSpace().getAddress(args[i]);
            // ml_meth = pointer at struct+4 (32-bit LE)
            int ptr = currentProgram.getMemory().getInt(mdef.add(4));
            long fn = ((long) ptr) & 0xffffffffL;
            // ARM thumb pointers have bit0 set; clear it for the function entry
            long entry = fn & ~1L;
            Address fa = af.getDefaultAddressSpace().getAddress(entry);
            println("methoddef " + args[i] + " -> ml_meth ptr 0x" + Long.toHexString(fn) + " -> fn @ " + fa);
            Function f = currentProgram.getFunctionManager().getFunctionAt(fa);
            if (f == null) { f = createFunction(fa, null); }
            dump(f, 2);
        }
```

> Source: `ghidra_scripts/DecompileMethodDefs.java:61-73`

Walk it line by line — every line is doing something load-bearing:

1. **`Address mdef = … .getAddress(args[i]);`** — the script's argument is the struct
   address you read off the build site (e.g. `1559f4`). This is the `PyMethodDef` base.
2. **`int ptr = currentProgram.getMemory().getInt(mdef.add(4));`** — *the* move. Read a
   32-bit little-endian integer at **`mdef + 4`** — i.e. the `ml_meth` field, which §1's
   struct layout puts at offset `+0x04`. The bytes stored there are the wrapper's
   address. The comment says it outright: `// ml_meth = pointer at struct+4 (32-bit LE)`.
3. **`long fn = ((long) ptr) & 0xffffffffL;`** — widen the signed `int` to an unsigned
   32-bit value so a high-bit address (≥ `0x80000000`) doesn't read back negative.
4. **`long entry = fn & ~1L;`** — **clear the low bit.** This is the ARM-specific subtlety
   that trips people up; §6 explains it fully. On ARM/Thumb, a function pointer has bit 0
   *set* to mean "enter in Thumb state" — but the function's actual *entry address* is
   even. ANDing off bit 0 (`& ~1`) converts the stored pointer into the real entry the
   disassembler indexes by. Skip this and you ask Ghidra for a function one byte past its
   start, and get garbage or nothing.
5. **`Function f = … .getFunctionAt(fa);`** then **`if (f == null) { f = createFunction(fa, null); }`**
   — and here is why this reaches code the bulk decompile missed: if Ghidra never made a
   function at that entry (because no xref seeded it), the script **creates one** at the
   recovered address. It manufactures the very function the string-driven sweep couldn't.
6. **`dump(f, 2);`** — decompile it, and recurse depth-2 into the functions it directly
   calls. *That recursion is what reaches the impl.* The wrapper's body tail-calls the
   `__pyx_pf_` implementation; depth-2 follows that call and decompiles the body too.

The `dump` routine (lines 22-49) is where the recursion lives — it decompiles `f`, then
for each `PcodeOp.CALL` in the result, resolves the call target and recurses
(`DecompileMethodDefs.java:40-45`). So one struct address fans out into: the wrapper, then
everything the wrapper calls — which includes the real implementation body.

Run it on `1559f4` and the chain prints exactly as the workflow log recorded:

> "`DecompileMethodDefs.java 1559f4` read the `ml_meth` pointer at struct+4 → **`__pyx_pw`
> wrapper `FUN_00041f84`** … which tail-calls the **`__pyx_pf` impl at computed address
> `0x0003ac20`**. Decompiled that … (189 KB / 5595 lines), then annotated with the thunk +
> strtab maps. Evidence: `evidence/2026-05-28_handle_resault{,_impl,_impl_annotated}/`."
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:242-247`

So `[ml_meth @ 0x1559f8] → FUN_00041f84` (the wrapper), and depth-2 recursion through the
wrapper's tail call → `FUN_0003ac20` (the impl). The deliverable pins the same chain
independently:

> "**PrtouchApax._handle_resault** (impl `FUN_0003ac20`, decompiled 2026-05-28 via
> PyMethodDef `0x1559f4` → `pw` `FUN_00041f84` → computed-call `pf` body) is the **apax
> 3-stream ingest** …"
>
> Source: `deliverables/prtouch_v3.md:681-683`

---

## 6. The endpoints — wrapper and impl, the two functions the table delivered

The table handed us two addresses. Look at what arrived at each, verbatim, because the
**shapes** confirm the chain is real (the golden rule again: the table says these are the
wrapper and impl; the code shapes prove it).

**The wrapper, `FUN_00041f84`** — exactly the function RE 301 dissected, now reached *via
the table* instead of being stumbled upon:

```c
/* FUN_00041f84 @ 00041f84 (depth 2) */

undefined4 FUN_00041f84(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iStack_20;
  int iStack_1c;
  
  iVar3 = *(int *)(param_2 + 8);
  iStack_20 = 0;
  iStack_1c = 0;
```

> Source: `evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:1-14`

Its three-arg `(self/module, args, kwargs)` shape and the `*(int *)(param_2 + 8)`
read-the-tuple-`ob_size` prologue are the `__pyx_pw_` fingerprints; that prologue is read
slot by slot in Ch. 10 §2/§3, so here it matters only as confirmation that the address the
table delivered really is the wrapper. The two lines that *close* this chapter's loop are
its tail call and its qualname error epilogue:

```c
code_r0x000420dc:
    uVar2 = func_0x0003ac20(iStack_20,iStack_1c);
    return uVar2;
  }
  uVar2 = 0x49e4;
code_r0x000420a4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",uVar2,0x1a9,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}
```

> Source: `evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:54-63`

`func_0x0003ac20(iStack_20, iStack_1c)` is the computed tail call — the wrapper handing
`(self, params)` to the impl. That is the call the depth-2 recursion in §5 followed (Ch. 10
§3.6/§3.7 read the tail-call hand-off and qualname epilogue in full). And the qualname
literal at L60 (`"…PrtouchApax._handle_resault"`, line `0x1a9`) is the *third* independent
confirmation of identity, agreeing with the build site's name string (§4) and source-line
code. Three sources, one identity.

**The impl, `FUN_0003ac20`** — the body that *was not in the bulk decompile set at all*
until the script created it:

```c
/* FUN_0003ac20 @ 0003ac20 (depth 2) */

undefined * FUN_0003ac20(undefined4 param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1-12`

The `(depth 2)` in the header is `DecompileMethodDefs.java` recording how deep the
recursion was when it reached this function — it is the literal proof that the table walk,
not a string xref, produced this dump. Its two-arg `(self, params)` shape matches what the
wrapper passed it (`func_0x0003ac20(iStack_20, iStack_1c)` — `self` and `params`). From
here, the body reads as the apax 3-stream ingest the deliverable describes
(`prtouch_v3.md:681-687`) — but the point of *this* chapter is that you are *holding the
body to read at all*. The table delivered it.

> **Why the low-bit clear matters, made concrete.** The `ml_meth` field at `0x1559f8`
> stores the wrapper pointer with bit 0 *set* (the Thumb-state marker). If the script had
> used `fn` directly instead of `entry = fn & ~1L`, it would have asked Ghidra for a
> function at `FUN_00041f84 | 1` = `0x41f85` — an *odd* address one byte into the
> function, where there is no instruction boundary. ARM function entries are 2- or
> 4-byte-aligned, so the real entry is always even; the stored pointer's odd low bit is
> *metadata for the CPU's branch unit*, not part of the address. `& ~1L` strips the
> metadata and leaves the address. This is the single most common way a method-table walk
> fails silently on ARM.

---

## 7. Diagram — the build site, the struct, and the two functions

```{mermaid}
flowchart TB
    subgraph INIT["module-init FUN_0001ed38 — the table-builder (build sites in source order)"]
        direction TB
        B1["L1413  FUN_0002d54c(&DAT_00155954, 'PrtouchPres._handle_resault', ...)"]
        B2["L1921  FUN_0002d54c(&DAT_001559f4, 'PrtouchApax._handle_resault', ...)  ← this chapter"]
        B3["L2157  FUN_0002d54c(&DAT_00155a24, 'PrtouchApax.cmd_AUTO_APAX', ...)"]
        TY["L2262  FUN_0001e168(&PyType_Type, 'PrtouchApax', dict)  → class object<br/>L2271  PyDict_SetItem(module_dict, 'PrtouchApax', class)"]
        B1 --> B2 --> B3 --> TY
    end

    subgraph STRUCT["PyMethodDef entry @ 0x1559f4  (the struct arg2 names 'PrtouchApax._handle_resault')"]
        direction TB
        F0["+0x00 ml_name  → 'PrtouchApax._handle_resault'"]
        F4["+0x04 ml_meth  = wrapper pointer (Thumb bit0 SET)"]
        F8["+0x08 ml_flags"]
        FC["+0x0C ml_doc"]
    end

    B2 -- "arg1 = &struct" --> STRUCT
    B2 -- "arg2 = recovered NAME" --> F0

    SCRIPT["DecompileMethodDefs.java L64-68:<br/>ptr = getInt(struct + 4)   // read ml_meth<br/>entry = ptr &amp; ~1L           // CLEAR ARM thumb low bit"]
    F4 --> SCRIPT

    SCRIPT -- "entry = 0x41f84" --> PW["__pyx_pw wrapper FUN_00041f84<br/>(self, args, kwargs); arg-unpack; qualname err @ py:0x1a9"]
    PW -- "computed tail call func_0x0003ac20(self, params)<br/>(depth-2 recursion follows it)" --> PF["__pyx_pf impl FUN_0003ac20<br/>(self, params) — apax 3-stream ingest<br/>NEVER in the string-driven bulk decompile"]
```

The diagram's spine: the build-site line (L1921) carries **both** the entry address
(`&DAT_001559f4`, → arg1) and the name (→ arg2). The struct's `ml_meth` at `+4` holds the
wrapper pointer; `& ~1L` makes it a real entry; depth-2 recursion through the wrapper's
computed tail call reaches the impl `FUN_0003ac20` — the function no string ever pointed
at.

---

## 8. Recreate-anywhere recipe

The `PyMethodDef`/Cython specifics are incidental; the move — *find the dispatch table,
read an entry for `(name, code-addr)`, reach the code* — is universal.

1. **Notice the symptom.** A method/function you can *name* (from the host source,
   strings, or a class registration) has no body in your decompile set, and nothing
   references its entry point. That absence is the tell: it is reached through a table,
   not a direct call.
2. **Identify the runtime's dispatch table.** Ask what table *this* runtime walks to find
   code by name:
   - **CPython/Cython** → `PyMethodDef[]` (`{ml_name, ml_meth, ml_flags, ml_doc}`),
     built in module-init (this chapter).
   - **C++** → the **vtable**: an array of code pointers per class; the class name comes
     from adjacent RTTI (`type_info`). Read slot *k* for virtual method *k*.
   - **Objective-C / Swift** → `__objc_methlist` / `__objc_selrefs`: `(SEL name, IMP
     code)` pairs — literally the same `(name, code)` adjacency.
   - **Go** → `itab`/`moduledata` method lists carry name+entry.
   - **Linux GOT/PLT, kernel syscall tables, driver `file_operations`** → arrays of
     function pointers indexed by number; the "name" is the index's meaning.
3. **Recover the record layout** — from headers/source (best: `PyMethodDef` is public
   CPython API) or by reversing one record. Note field offsets *for the target's
   bitness*: on 64-bit, `ml_meth` is at struct **+8**, not +4.
4. **Find the build site or the table base.** A name-annotated module-init (Cython) gives
   you both struct address and name per entry, in source order (§3-4). A bare table
   (vtable, syscall table) you locate by its xref from the constructor / dispatcher and
   walk by stride.
5. **Read the code pointer and normalize it.** Read the function-pointer field; then
   **fix the architecture's pointer encoding**: ARM/Thumb → `& ~1` (clear bit 0);
   ARM64/x86-64 → usually raw; some ABIs store *offsets* not absolute addresses (add the
   table base or image base); a PIE may need the relocation applied (RE 301's `.rel.dyn`
   trick) before the pointer is meaningful.
6. **Materialize the function and decompile it.** If the tool has no function there,
   *create one at the entry* (Ghidra `createFunction`, IDA `MakeFunction`/`add_func`).
   Then decompile, and **recurse into its calls** if (like Cython's pw→pf split) the real
   body is one tail call away.
7. **Confirm identity from two sides.** The table entry's name *and* a literal inside the
   reached function (qualname, source line, error string) should agree. If they do, the
   chain is sound (§6: build-site name = wrapper qualname = source line `0x1a9`).

What changes off-target: **64-bit** moves `ml_meth` to +8 and widens the pointer read.
**Big-endian** flips the `getInt` byte order. **Non-Thumb arches** drop the `& ~1` (but
watch for *other* tag bits: ARM64 pointer authentication, MIPS function descriptors,
PPC64 TOC-pointer pairs). **Offset-based tables** (Go's `pclntab`, some RTTI) need
`base + offset`, not a raw pointer. The constant across all of them: an entry pairs a
*name* (or an index whose meaning you know) with a *code address*, and reading the entry
is how you reach code the xref graph hid.

---

## 9. Pitfalls

- **Forgetting the Thumb low-bit clear (ARM).** You read `ml_meth`, hand the raw value to
  the decompiler, and get nothing — or worse, a plausible-looking function decoded one
  byte off. Symptom: "the function at that address is garbage / doesn't exist." Fix:
  `entry = ptr & ~1` on ARM (`DecompileMethodDefs.java:67`); the stored low bit is a CPU
  state flag, not part of the address (§6).

- **Reading the struct address as the function address.** `&DAT_001559f4` is the
  *struct*, not the code. The pointer is at `+4` (32-bit) / `+8` (64-bit). Symptom: you
  decompile the `.data` section as if it were code. Fix: always `+offsetof(ml_meth)`
  before reading the pointer (§5 step 2).

- **Wrong field offset for the bitness.** On 64-bit, `ml_name` is 8 bytes, so `ml_meth`
  is at `+8`. Using the 32-bit `+4` reads the *middle* of `ml_name`. Symptom: a pointer
  that lands in `.rodata` (a string), not `.text`. Fix: derive offsets from the target's
  pointer width.

- **Stopping at the wrapper.** The `__pyx_pw_` wrapper is only arg-parsing; the algorithm
  is in the `__pyx_pf_` impl one *computed* call away. Symptom: you decompile a 56-line
  function that just unpacks two args and "does nothing." Fix: follow the tail call
  (`func_0x...`) — recurse, as the script does at depth 2 (§5 step 6), or read the impl
  address out of the wrapper's tail call and create a function there directly.

- **Trusting the table without confirming identity.** A method-table walk is mechanical;
  it can land on the wrong struct if you mis-read the build site. Symptom: a function
  whose body doesn't match its supposed name. Fix: cross-check the build-site name string
  against a literal *inside* the reached function (qualname/source-line/error string) —
  they must agree (§6, three-source confirmation).

- **Assuming "not in the dump" means "not in the binary."** The whole chapter. A missing
  function is often *present but un-seeded* — reachable only through a table. Symptom: you
  declare a method "unknown / not found" when it is one struct read away. Fix: when a
  named method has no body, suspect a dispatch table *before* you write it off
  (`workflow_findings_2026-05-28.md:239` is exactly this realization).

---

## 10. Exercise

You have `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c`
(the module-init / table-builder), `ghidra_scripts/DecompileMethodDefs.java`, and the
reached functions in `evidence/2026-05-28_handle_resault*/`.

1. **List three method-table build sites and the method each registers, with line
   cites.** Open `FUN_0001ed38` and find three `FUN_0002d54c(&DAT_..., name, …)` calls.
   *Checkable result:* among the valid answers are
   `L1413 → &DAT_00155954 → PrtouchPres._handle_resault`,
   `L1921 → &DAT_001559f4 → PrtouchApax._handle_resault`, and
   `L2157 → &DAT_00155a24 → PrtouchApax.cmd_AUTO_APAX`. (There are ~30 such build sites in
   the function — the full list runs from `PrtouchPres.__init__` at L1362 through the
   `PRTouchEndstopWrapper.*` block past L2632.) For each, state which is arg1 (the entry
   struct) and which is arg2 (the name).

2. **Explain the struct-address → function-entry transform.** Using
   `DecompileMethodDefs.java:63-72`, write out in your own words exactly how the script
   turns `0x1559f4` into a decompilable entry: (a) which byte offset it reads and why
   (`getInt(mdef.add(4))` — `ml_meth` at struct+4), (b) why it masks with `& 0xffffffffL`
   (unsigned widen), (c) why it ANDs off the low bit (`fn & ~1L` — ARM Thumb-state marker
   is not part of the address; the real entry is even), and (d) what `createFunction(fa,
   null)` accomplishes that the bulk decompile didn't (materializes a function at an entry
   no string xref seeded). *Checkable result:* your offset is `+4`, your reason for `& ~1`
   is the Thumb bit, and you can state that `0x1559f8` holds the pointer to
   `FUN_00041f84`.

3. **Confirm the chain end-to-end from three sources.** Show that the *same identity*
   (`PrtouchApax._handle_resault`, source line `0x1a9`) is asserted by (a) the build-site
   name string at `FUN_0001ed38@0001ed38.c:1921`, (b) the wrapper's qualname literal at
   `evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:60`, and (c) the workflow
   log's recovery note at `workflow_findings_2026-05-28.md:239-245`. Explain why three
   agreeing sources upgrade this from a single-source hypothesis to a fact (CLAUDE.md's
   triangulation rule).

4. **Generalize to a vtable.** On your own machine, compile a small C++ program with a
   class that has two virtual methods, build it `-O0`, and decompile. Find the class's
   vtable (an array of code pointers in `.rodata`/`.data.rel.ro`), read slot 0 and slot 1,
   and decompile each target. Then argue, in two sentences, why this is the *same* move as
   §5 — and what plays the role of `ml_name` here (answer: the adjacent RTTI `type_info`
   name string, which names the class the vtable belongs to). Note whether your platform
   needed a pointer fix-up analogous to the ARM `& ~1` (x86-64: no; ARM64 with PAC: yes).

> **Checkpoint:** you can now find a runtime's method-dispatch table, read an entry to get
> a method's **name and code address together**, normalize the pointer for the target's
> architecture, and *materialize* and decompile an implementation that no string xref ever
> revealed. The blind spot RE 301 left at the wrapper's computed tail call is closed: you
> can follow indirection all the way to the body. Next: stitching these recovered bodies
> back into a single subsystem spec, where the method table becomes your *table of
> contents* for the whole module.
