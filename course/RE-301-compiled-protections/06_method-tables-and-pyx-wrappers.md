# RE 301 · Chapter 6 — Following Method Tables: Reaching Functions With No Symbol and No String Xref

> **Objective.** After this chapter you can recover and decompile a function that the
> bulk pass missed *entirely* — one that has no symbol and is referenced by no string
> the disassembler could anchor on — because the runtime reaches it only through a
> **dispatch table whose pointers are filled by relocations**. You'll walk module-init
> to a Cython `PyMethodDef` array, read the `ml_meth` function-pointer field by hand
> (struct `+4` on 32-bit, with the ARM Thumb low-bit cleared), define a function at that
> address even though Ghidra didn't, decompile the `__pyx_pw_` argument-unpacking
> wrapper, and chase its tail call to the `__pyx_pf_` implementation body at a computed
> address. Then you'll generalize the *dispatch-table chase* to vtables, RTTI, import
> thunks, and Go/.NET method tables.

---

## 1. Concept

Chapter 3 recovered *names*. Chapter 4 resolved the *helper thunks*. Both of those
operate on functions the disassembler **already found** — the wall of `FUN_…` it
carved out during auto-analysis. This chapter is about the functions it **did not
find at all.**

There is a quiet gap between two sets:

- **Every function the disassembler defined** — reachable by a fall-through, a direct
  `BL`, a string reference Ghidra turned into a data xref, or an exported entry point.
- **Every function that actually runs** — which includes functions reached *only*
  through a **runtime dispatch table** whose entries are pointers the *dynamic loader*
  writes at load time, not constants the linker baked into a call instruction.

When a function lives only in the second set, the standard discovery methods all fail
in the same way:

- **Symbol-driven** discovery fails: the binary is stripped, so there is no symbol that
  says "this address is a function."
- **String-driven** discovery (Chapter 3's complementary route, and the way the *sibling*
  method `PrtouchApax._handle_resault`'s wrapper region was first noticed) fails when the
  identifying string is not stored *next to* a code reference but inside a **data record**
  that the disassembler treats as bytes, and whose function pointer is a **relocation**,
  not an instruction operand.
- **Call-graph** discovery fails: nothing in the code section ever names the address with
  a `BL`. The only thing that "points at" the function is a 4-byte slot in a table, and
  that slot is `0x00000000` on disk — the real value is supplied by a relocation.

So the disassembler sees a table full of zeros (relocated at load) and a function body
sitting in `.text` with no inbound edge. It leaves the body undefined (or names it
`func_0x…` if a *computed* call elsewhere hints at it) and moves on.

**The transferable skill is dispatch-table chasing.** It is one move with four steps,
and it is the same move whether the table is a Cython `PyMethodDef` array, a C++ vtable,
a Go `itab`, or a PE import descriptor:

1. **Find the table.** It is referenced from a known root — here, *module-init*, which
   must register every method, so it references every method table.
2. **Decode one record's function-pointer field** for the target's bitness and ISA. On
   32-bit the pointer is at struct `+4`; on ARM the **low bit is the Thumb-state flag**,
   not part of the address, so you clear it (`& ~1`).
3. **Define a function at that address even if the tool didn't.** `createFunction()` at
   the computed entry; now the decompiler has something to work on.
4. **Follow the wrapper → implementation indirection.** Cython splits each method into a
   tiny `__pyx_pw_` *arg-unpacking wrapper* (the thing the table points at) that
   tail-calls the real `__pyx_pf_` *body* at a second, computed address. Define and
   decompile that too.

When you finish, the gap is closed: the function that "runs but was never found" is in
your decompile set, named, and readable.

> **The concrete win this chapter delivers.** Chapter 3 ended on a cliff-hanger. Its §2
> walked the wrapper `FUN_00041f84` line by line and pointed at line 55:
> `uVar2 = func_0x0003ac20(iStack_20,iStack_1c);` — "a *computed* call to an address
> Ghidra never turned into a function … the **real implementation body** at `0x0003ac20`."
> (`course/RE-301-compiled-protections/03_name-recovery.md:131-134`.) That body —
> `PrtouchApax._handle_resault`, 5,595 lines, 193 KB — is reachable by no other technique
> in this volume. This chapter is how it got decompiled.

---

## 2. What the bulk pass missed, and why

Recall the project's own one-line statement of the problem
(`scratch/transcriptions/workflow_findings_2026-05-28.md:239-241`, verbatim):

```text
**How recovered:** the method wasn't in the bulk decompile set because Cython reaches
it through a relocated `PyMethodDef`, not a string xref. Walked the method table from
module-init `FUN_0001ed38` (L1921 → `&DAT_001559f4` paired with the recovered name
string `PrtouchApax._handle_resault`).
```

Two facts in that sentence are the whole problem:

1. **"not a string xref."** The other `_handle_resault` (the `PrtouchPres` one) *was*
   reachable from a string — the MCU command literals `resault_prtouch_apax` / `espds`
   are how `DecompileStringXrefs` first located that family (see §6). But the **impl
   body** itself carries no anchoring string the auto-analyzer hung a function on, and
   its only inbound pointer is a relocation. So the bulk decompile — which fans out from
   discovered functions — never reached it.
2. **"through a relocated `PyMethodDef`."** The pointer to the wrapper lives in a data
   table (`&DAT_001559f4`); the pointer *inside* that table is a relocation. There is no
   instruction anywhere that says "call `0x41f84`" until you follow the table by hand.

So the function exists, runs on every probe, and is invisible to all three discovery
strategies. The fix is to stop relying on discovery and **walk the table the runtime
walks.**

---

## 3. The data structure Cython emits — `PyMethodDef`, and how module-init reaches it

A Python type's methods are registered with the interpreter through an array of
**`PyMethodDef`** records. On a 32-bit target each record is:

```c
struct PyMethodDef {
    const char *ml_name;    // +0x00  method name, e.g. "_handle_resault"
    PyCFunction ml_meth;    // +0x04  C function pointer (THE thing we want)
    int         ml_flags;   // +0x08  METH_VARARGS | METH_KEYWORDS | ...
    const char *ml_doc;     // +0x0C  docstring or NULL
};
```

The field that matters is **`ml_meth` at `+0x04`** — the actual machine-code entry the
interpreter calls when Python does `obj._handle_resault(params)`. Because the `.so` is a
PIE, that pointer is not a constant in the file; it is a **relocation**, filled at load
(exactly the mechanism Chapter 3 used to find the string-tab — same `.rel.dyn`, different
table).

### The root: module-init references every method table

The reason module-init is the right place to start is structural: a module's init
function (`PyInit_<modname>`, here `FUN_0001ed38`) **must** build every class and
register every method, so it references every method table. It is the one function
guaranteed to touch the dispatch tables.

Here is the head of the real module-init, exactly as Ghidra renders it from the stripped
`.so` (`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:1-26`,
verbatim — note the re-init guard, the signpost that this is a `PyInit_*`):

```c
/* FUN_0001ed38 @ 0001ed38 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0001ed38(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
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

That `"… has already been imported. Re-initialisation is not supported."` string is the
fingerprint of CPython's **module re-init guard** — the first thing `PyInit_*` does. When
you're hunting for the root of the dispatch tables in *any* stripped Cython `.so`, search
for that exact phrase; the function containing it is module-init.

### The table reference

This module-init is large — 3,913 decompiled lines — and it builds each method by calling
a Cython helper at **`FUN_0002d54c`** (the CyFunction constructor, `__Pyx_CyFunction_New`,
which takes the `PyMethodDef*` as its first argument). Down at line 1921 is our target
(`FUN_0001ed38@0001ed38.c:1920-1945`, verbatim — a few lines of lead-in/lead-out so you
can see *where* in the registration sequence this lands):

```c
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
    if (iVar3 < 0) {
      uVar8 = 0x149f1;
      uVar9 = 0x1a9;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
```

Read this one line as the entire lead:

```c
    iVar2 = FUN_0002d54c(&DAT_001559f4,DAT_0015de1c/*=PrtouchApax._handle_resault*/, ...);
```

Three landmarks, each load-bearing:

1. **`&DAT_001559f4`** — the **address of the `PyMethodDef` array** for this method.
   This is the table. Note the `&`: the helper takes a *pointer to* the record, not the
   record's contents.
2. **`DAT_0015de1c/*=PrtouchApax._handle_resault*/`** — the qualname string, **already
   recovered by Chapter 3's string-tab pass** and annotated inline. This is the pairing
   the findings doc calls out: the method-table address (`&DAT_001559f4`) sitting right
   next to the recovered name. *That pairing is what tells you which table to walk.*
3. **The result is stored into the class dict under `DAT_0015d35c/*=_handle_resault*/`**
   (`PyObject_SetItem(iVar5, "_handle_resault", iVar2)`) — confirming this CyFunction
   *is* the method `_handle_resault` on the class.

So the line reads, in Python terms:

```python
# module-init, ~line 0x1a9 of prtouch_v3_wrapper.py
cls._handle_resault = make_cyfunction(&methoddef_001559f4,
                                      "PrtouchApax._handle_resault", ...)
```

We have the table address. Now decode the pointer inside it.

> **Sibling for scale.** The very same construction appears 500 lines earlier at L1413 for
> `PrtouchPres._handle_resault` (`&DAT_00155954`, name `DAT_0015dd98`) — module-init does
> this *dozens* of times, once per method. Walking the table generalizes across all of
> them; we follow the `Apax` one because its impl is the function nothing else reached.

---

## 4. Worked example — decode the `ml_meth` pointer and define the function

This is the heart of the chapter: a script that, given a `PyMethodDef` address, reads
`ml_meth`, clears the Thumb bit, *defines a function there if Ghidra didn't*, decompiles
it, and recurses into its callees to reach the impl. Here is the core of
`ghidra_scripts/DecompileMethodDefs.java` (lines 51-75, verbatim — the `run()` method):

```java
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) { printerr("usage: <outDir> <methodDefHexAddr...>"); return; }
        outDir = new File(args[0]); outDir.mkdirs();
        ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions(); opts.setMaxPayloadMBytes(256);
        ifc.setOptions(opts); ifc.openProgram(currentProgram);
        AddressFactory af = currentProgram.getAddressFactory();
        Listing listing = currentProgram.getListing();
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
        println("DecompileMethodDefs: done -> " + outDir.getAbsolutePath());
    }
```

Walk the four landmark lines — these *are* the four steps of the dispatch-table chase:

1. **`int ptr = currentProgram.getMemory().getInt(mdef.add(4));`** — read the 4-byte
   little-endian word at **`PyMethodDef + 4`**, the `ml_meth` field. Because the
   relocation has already been applied in Ghidra's image, `getInt` returns the *resolved*
   pointer, not the on-disk zero. (Step 2: decode the function-pointer field for the
   target's bitness — `+4` is the 32-bit offset.)
2. **`long entry = fn & ~1L;`** — clear bit 0. On ARM, a function pointer with bit 0 set
   means "enter in **Thumb** state"; the bit is an ISA selector, **not** part of the
   address. Forget this and you define a function one byte past the real entry and the
   decompiler produces garbage. (Step 2, continued: the ISA call-bit.)
3. **`Function f = …getFunctionAt(fa); if (f == null) { f = createFunction(fa, null); }`**
   — if the auto-analyzer never made a function here (the common case — that is *why*
   it was missed), **create one.** This is the move that closes the gap: you are telling
   Ghidra "there is a function at this computed address; I read its pointer out of a
   table." (Step 3.)
4. **`dump(f, 2);`** — decompile, then recurse into direct callees to depth 2 to reach the
   `__pyx_pf_` impl behind the `__pyx_pw_` wrapper. (Step 4 — see the `dump()` helper
   below.)

The `dump()` helper (lines 22-49, verbatim) is what makes the recursion reach the impl —
note the depth-limited fan-out into `PcodeOp.CALL` targets:

```java
    void dump(Function f, int depth) throws Exception {
        if (f == null || done.contains(f.getEntryPoint().getOffset())) return;
        done.add(f.getEntryPoint().getOffset());
        File out = new File(outDir, f.getName() + "@" + f.getEntryPoint() + ".c");
        DecompileResults res = ifc.decompileFunction(f, 600, monitor);
        try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) {
            w.write("/* " + f.getName() + " @ " + f.getEntryPoint() + " (depth " + depth + ") */\n");
            w.write(res.decompileCompleted() ? res.getDecompiledFunction().getC()
                    : "/* decompile failed: " + res.getErrorMessage() + " */\n");
        }
        println("  wrote " + f.getName() + " @ " + f.getEntryPoint());
        if (depth <= 0 || !res.decompileCompleted()) return;
        // recurse into called functions (depth-limited) to reach the pf impl
        HighFunction hf = res.getHighFunction();
        if (hf == null) return;
        for (FunctionManager fmgr = currentProgram.getFunctionManager();;) {
            Iterator<PcodeOpAST> ops = hf.getPcodeOps();
            while (ops.hasNext()) {
                PcodeOpAST op = ops.next();
                if (op.getOpcode() == PcodeOp.CALL) {
                    Address t = op.getInput(0).getAddress();
                    Function cf = fmgr.getFunctionAt(t);
                    if (cf != null) dump(cf, depth - 1);
                }
            }
            break;
        }
    }
```

The catch — and the reason a *second* script exists — is the recursion's
`fmgr.getFunctionAt(t)`: it only follows a callee Ghidra already defined as a function. A
**computed** tail call (`func_0x0003ac20`) is *not* a defined function, so `getFunctionAt`
returns `null` and the recursion stops one hop short of the impl. We resolve that in §5.

### Run it — the verbatim invocation output

Driven headlessly (the harness from Chapter 2), the script prints exactly the pointer
arithmetic above. From the run log
(`evidence/2026-05-28_handle_resault.log:100-102` and `:126-127`, verbatim):

```text
INFO  SCRIPT: I:\eclipse-workspace\K2Plus\ghidra_scripts\DecompileMethodDefs.java (HeadlessAnalyzer)  
INFO  DecompileMethodDefs.java> methoddef 1559f4 -> ml_meth ptr 0x41f84 -> fn @ 00041f84 (GhidraScript)  
INFO  DecompileMethodDefs.java>   wrote FUN_00041f84 @ 00041f84 (GhidraScript)  
...
INFO  DecompileMethodDefs.java> methoddef 1559e4 -> ml_meth ptr 0xaa7e4 -> fn @ 000aa7e4 (GhidraScript)  
INFO  DecompileMethodDefs.java>   wrote FUN_000aa7e4 @ 000aa7e4 (GhidraScript)  
```

Read the first data line: **`methoddef 1559f4 -> ml_meth ptr 0x41f84 -> fn @ 00041f84`.**
The pointer read out of `PyMethodDef + 4` was `0x41f84` — note the **even** address: this
particular wrapper happens to have a clear bit 0 already, so `& ~1` is a no-op *here*, but
you still apply it because you cannot know in advance (the next entry, `0xaa7e4`, is also
even; many Cython wrappers land on even addresses, but ARM does **not** guarantee it, and
a single odd pointer silently corrupts the whole walk if you skip the mask). The function
`FUN_00041f84` was already defined by auto-analysis (the `wrote` line confirms it
decompiled cleanly), so `createFunction` was a no-op for the wrapper — the *impl* is where
`createFunction` will earn its keep.

That second method-def (`1559e4 -> 0xaa7e4`) is the script processing a *second* table
address passed on the same command line — proof the move is mechanical: feed it the
`&DAT_…` addresses from module-init, get back the wrapper for each.

---

## 5. Worked example — the `__pyx_pw_` / `__pyx_pf_` split and the tail-call chase

The function the table pointed at, `FUN_00041f84`, is **not** the implementation. It is
Cython's **`__pyx_pw_` wrapper** — a thin argument-unpacker that validates the call
shape, pulls `(self, params)` out of the args tuple or kwargs dict, and **tail-calls** the
real body. Here it is whole, exactly as decompiled — the same 56-line function Chapter 3
used to *recover names*, now read for its *tail call*
(`evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:3-63`, verbatim):

```c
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
  if (param_3 == 0) {
    if (iVar3 == 2) {
      iStack_20 = *(int *)(param_2 + 0xc);
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x000420dc;
    }
code_r0x000420ec:
    FUN_00026680("_handle_resault",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x49f1;
    goto code_r0x000420a4;
  }
  if (iVar3 == 1) {
code_r0x00042028:
    iStack_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x00042028;
    }
    if (iVar3 != 0) goto code_r0x000420ec;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    iStack_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314,*(undefined4 *)(DAT_0015d314 + 0xc));
    if (iStack_20 == 0) goto code_r0x000420ec;
    iVar1 = iVar1 + -1;
code_r0x0004205c:
    iStack_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d348,*(undefined4 *)(DAT_0015d348 + 0xc));
    if (iStack_1c == 0) {
      FUN_00026680("_handle_resault",1,2,2,1);
      uVar2 = 0x49e0;
      goto code_r0x000420a4;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto code_r0x0004205c;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,0x155da8,&iStack_20,iVar3,"_handle_resault"), -1 < iVar3)) {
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

The wrapper's shape is the standard `__pyx_pw_` pattern, and three landmarks identify it:

1. **`iVar3 = *(int *)(param_2 + 8);`** then branching on `iVar3 == 1 / == 2 / == 0` —
   this is `ob_size` of the args tuple, i.e. **`len(args)`**, dispatched by count. A pure
   argument-count switch with no real work is the wrapper signature. (Chapter 3 §2
   landmarks 1–3 read these same lines to recover the *signature*; we reuse the reading.)
2. **The error epilogue at `code_r0x000420a4`** calls
   `FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault", uVar2, 0x1a9,
   "klippy/extras/prtouch_v3_wrapper.py")` — Cython's exception-set-with-traceback helper,
   carrying the **qualname and source line `0x1a9` (= 425)**. This is the wrapper telling
   you, in plain `.rodata`, exactly which Python method it fronts.
3. **The happy path is the single line at `code_r0x000420dc`:**

   ```c
   uVar2 = func_0x0003ac20(iStack_20,iStack_1c);
   return uVar2;
   ```

   This is the **tail call to the implementation.** `iStack_20` and `iStack_1c` are the
   two unpacked arguments (`self`, `params`). `func_0x0003ac20` is a **computed call** —
   Ghidra wrote it `func_0x…` because it knew an indirect/computed branch targets that
   address but **never defined a function there.** That is the impl body, and it is the
   one thing `DecompileMethodDefs`'s recursion could not follow (§4: `getFunctionAt`
   returned `null` for it).

### Define and decompile the impl by raw address

The second script, `ghidra_scripts/DecompileFuncAddr.java`, exists precisely to define a
function at a **raw entry address** — for exactly these `func_0x…` computed-call targets.
Its `run()` (lines 47-66, verbatim):

```java
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 3) { printerr("usage: <outDir> <depth> <hexAddr...>"); return; }
        outDir = new File(args[0]); outDir.mkdirs();
        int depth = Integer.parseInt(args[1]);
        ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions(); opts.setMaxPayloadMBytes(512);
        ifc.setOptions(opts); ifc.openProgram(currentProgram);
        AddressFactory af = currentProgram.getAddressFactory();
        for (int i = 2; i < args.length; i++) {
            long entry = Long.parseLong(args[i], 16) & ~1L;   // clear ARM thumb bit
            Address fa = af.getDefaultAddressSpace().getAddress(entry);
            Function f = currentProgram.getFunctionManager().getFunctionAt(fa);
            if (f == null) { f = createFunction(fa, null); }
            println("addr " + args[i] + " -> fn @ " + fa);
            dump(f, depth);
        }
        println("DecompileFuncAddr: done -> " + outDir.getAbsolutePath());
    }
```

Same two load-bearing lines as before — `entry = … & ~1L` (clear the Thumb bit) and
`if (f == null) { f = createFunction(fa, null); }` (define it because Ghidra didn't) — but
now driven by a **raw address you read off the wrapper's tail call**, not a table. Its
`dump()` (lines 20-45) goes one better than `DecompileMethodDefs`: when a callee isn't a
defined function it *creates* one too (`if (cf == null) { try { cf = createFunction(t,
null); } catch (Exception e) {} }`), so the recursion no longer dies at the first
computed call.

Run it on `0x3ac20` (the address from the wrapper's tail call), depth 2. From the log
(`evidence/2026-05-28_handle_resault_impl.log:82-84`, verbatim):

```text
INFO  SCRIPT: I:\eclipse-workspace\K2Plus\ghidra_scripts\DecompileFuncAddr.java (HeadlessAnalyzer)  
INFO  DecompileFuncAddr.java> addr 3ac20 -> fn @ 0003ac20 (GhidraScript)  
INFO  DecompileFuncAddr.java>   wrote FUN_0003ac20 @ 0003ac20 (GhidraScript)  
```

**`addr 3ac20 -> fn @ 0003ac20`** then **`wrote FUN_0003ac20`** — the function the bulk
pass missed entirely is now defined and decompiled. It is 5,595 lines / 193,162 bytes
(`wc` of `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c`).

### Verify the loop closes — the impl's qualname matches the `ml_name` we started from

The chase started from a name in module-init (`PrtouchApax._handle_resault`, paired with
`&DAT_001559f4`). It must end at a body that *is* that method, or you followed the wrong
pointer. It does. The impl carries the same qualname literal in its own error epilogue
(`evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1036-1037`,
verbatim):

```c
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",local_80,local_7c,
               "klippy/extras/prtouch_v3_wrapper.py");
```

Identical qualname to the wrapper (§5) and to the module-init registration (§3,
`DAT_0015de1c/*=PrtouchApax._handle_resault*/`). Three independent points — table name,
wrapper epilogue, impl epilogue — all say the same method. The loop is closed; this is
the right function.

And the body is now legible. The head of the impl (with Chapter 3 + Chapter 4 maps
applied) shows the method doing real work — three `unzip_data` calls on the named streams
(`evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:139` and
`:161-164`, verbatim span):

```c
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d65c/*=unzip_data*/);
  if (puVar4 == (undefined *)0x0) {
    /* ... error epilogue: local_80 = 0x4a3c; local_7c = 0x1ab; ... */
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    puVar3 = (undefined *)PyObject_GetItem(param_2,DAT_0015e124/*=ticks*/);
  }
  else {
    puVar3 = (undefined *)FUN_00029448(param_2,DAT_0015e124/*=ticks*/);
```

`self.unzip_data(params['ticks'])` — then `'datas'` (L444) and `'espds'` (L664), the three
parallel MCU streams; then `clock_to_print_time` (L887), `clock32_to_clock64` (L924), and
the per-channel `apax_time`/`apax_data`/`apax_espd` extends (L1519/1614/1709). The findings
doc reconstructs the full Python from these landmarks
(`scratch/transcriptions/workflow_findings_2026-05-28.md:256-270`); the point for *this*
chapter is that **none of it was reachable until the table walk defined the function.**

---

## 6. The alternate route in — `DecompileStringXrefs` (when a string *does* exist)

The table walk is the route when there is **no** usable string. But it is worth knowing
the complementary discovery move, because it is how this whole family was first noticed
and because it's the right tool when a string anchor *does* exist. `DecompileStringXrefs`
finds a literal in memory, walks every reference to it, and decompiles the referencing
functions (`ghidra_scripts/DecompileStringXrefs.java:16-44`, verbatim):

```java
public class DecompileStringXrefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) { printerr("usage: <outDir> <string...>"); return; }
        File outDir = new File(args[0]); outDir.mkdirs();
        Memory mem = currentProgram.getMemory();
        ReferenceManager rm = currentProgram.getReferenceManager();
        FunctionManager fm = currentProgram.getFunctionManager();

        Set<Function> targets = new LinkedHashSet<>();
        for (int i = 1; i < args.length; i++) {
            String s = args[i];
            byte[] pat = s.getBytes("US-ASCII");
            Address found = mem.findBytes(currentProgram.getMinAddress(), pat, null, true, monitor);
            while (found != null) {
                println("string '" + s + "' @ " + found);
                // references to this string address
                ReferenceIterator it = rm.getReferencesTo(found);
                while (it.hasNext()) {
                    Reference r = it.next();
                    Function f = fm.getFunctionContaining(r.getFromAddress());
                    if (f != null) { targets.add(f); println("  ref from " + f.getName() + " @ " + f.getEntryPoint()); }
                }
                // also: pointers to the string may be in a data table; check refs to those pointers
                Address next = found.add(1);
                found = mem.findBytes(next, pat, null, true, monitor);
            }
        }
```

The script's own header documents the discovery (`DecompileStringXrefs.java:1-5`,
verbatim):

```java
// Find given ASCII strings in the program, locate every function that
// references them, and decompile those functions. Used to recover functions
// that weren't in the bulk decompile set (e.g. PrtouchApax._handle_resault,
// found via the "resault_prtouch_apax" / "espds" string xrefs).
```

So the **MCU command literals** `resault_prtouch_apax` and `espds` — strings shared
between the host `.so` and the nozzle-MCU data dictionary — were the original thread that
located the `_handle_resault` *family*. But that route lands you on the *callers* and the
*wrapper region*, not on the impl body, whose only inbound pointer is the relocation in
the method table. The two scripts are complementary: **`DecompileStringXrefs` when a
string anchors the function; `DecompileMethodDefs` + `DecompileFuncAddr` when only a
relocated table pointer does.** Knowing which gap you're in tells you which to reach for.

---

## 7. Diagram — the indirection chase, end to end

```{mermaid}
flowchart TD
  MI["module-init<br/><b>FUN_0001ed38</b> (PyInit_*)<br/>re-init guard = the root signpost"]
  MI -->|"L1921: FUN_0002d54c(<b>&DAT_001559f4</b>, ...)<br/>(__Pyx_CyFunction_New)"| TAB["PyMethodDef array<br/>@ <b>0x001559f4</b>"]

  subgraph REC["PyMethodDef record (32-bit)"]
    direction TB
    NM["+0x00 ml_name → 'PrtouchApax._handle_resault'<br/>(recovered in Ch.3 string-tab)"]
    MM["+0x04 ml_meth → 0x41f84<br/>(relocation; read with getInt(mdef+4))"]
  end
  TAB --> REC

  MM -->|"& ~1L (clear ARM Thumb bit)<br/>createFunction() if undefined"| PW["__pyx_pw_ wrapper<br/><b>FUN_00041f84</b><br/>arg-count switch on len(args)=ob_size@+8<br/>unpack self,params"]

  PW -->|"tail call: func_0x0003ac20(iStack_20, iStack_1c)<br/>(COMPUTED call — Ghidra left it func_0x…)"| PF["__pyx_pf_ impl body<br/><b>FUN_0003ac20</b> (5,595 lines)<br/>DecompileFuncAddr: createFunction + decompile"]

  PF -.->|"epilogue qualname literal ==<br/>'PrtouchApax._handle_resault'"| VERIFY["loop closes:<br/>impl IS the method<br/>named in the table"]
  NM -.-> VERIFY

  STR["alt route: a real string<br/>'resault_prtouch_apax' / 'espds'"] -. "DecompileStringXrefs<br/>(when a string anchors it)" .-> PW

  classDef gap fill:#fde,stroke:#b36
  class PF gap
```

The pink node is the gap: the impl body that *runs but was never found*. Every solid edge
is a pointer the runtime follows; the chase is just following the same pointers by hand —
clearing the Thumb bit on the `ml_meth` edge, and `createFunction`-ing the computed-call
edge that Ghidra refused to.

---

## 8. Recreate-anywhere recipe

The table differs per toolchain; the *chase* does not.

1. **Find the dispatch-table root.** Ask: what code is *forced* to reference every
   table? For a Python C-extension it's **module-init** (`PyInit_<mod>`; find it by the
   `"… already been imported. Re-initialisation is not supported."` re-init-guard
   string). For C++ it's the constructor that installs the vtable; for a driver it's the
   `*_init`/registration call; for a syscall/ioctl handler it's the dispatch `switch` or
   the ops-struct assignment.
2. **Locate the table record and its name pairing.** In module-init, the
   CyFunction-constructor call pairs a **table address** (`&DAT_…`) with a **qualname**
   (recovered in Chapter 3). That pairing tells you which table maps to which method.
3. **Decode the function-pointer field for the target's bitness/ISA.**
   - Offset: `PyMethodDef.ml_meth` is at **+4 on 32-bit**, **+8 on 64-bit** (pointer-sized
     after `ml_name`). A C++ vtable is an array of raw pointers at slot `n*ptrsize`.
   - ISA call-bit: **ARM/Thumb → clear bit 0** (`& ~1`). **MIPS16/microMIPS → also bit 0.**
     **x86/x86-64/AArch64 → no call-bit**, use the pointer as-is. **THUMB-2 on Cortex-M is
     the common trap.**
4. **Define a function at the computed address even if the tool didn't.** In Ghidra,
   `createFunction(addr, null)`; in IDA, `MakeFunction`/`add_func`; in radare2,
   `af @ addr`. This is the step that closes the discovery gap — the tool found no inbound
   edge because the only edge is a relocation/computed call.
5. **Follow wrapper → implementation indirection.** Cython: `__pyx_pw_` (arg-unpack,
   branches on `ob_size`) **tail-calls** `__pyx_pf_` (the body) at a *computed* address —
   read that address off the tail call and repeat step 4 for it. Other runtimes have
   analogous trampolines (PLT stub → real import; C++ thunk → covariant override; Go
   `wrapper` → method value).
6. **Verify the loop closes.** The implementation should carry the *same* identity you
   started from — Cython bakes the qualname + source path into the body's exception
   epilogue. If the impl's qualname ≠ the table's `ml_name`, you followed the wrong
   pointer (wrong offset, forgot the call-bit, or wrong address space — see Chapter 3 §7).

What changes off-target: **64-bit** moves `ml_meth` to `+8` and your `getInt` becomes
`getLong`. **Big-endian** flips the byte order of the pointer read. **Non-PIE** binaries
store the pointer as an absolute constant directly in the table (no relocation — but you
still read `+offset` and still clear the ISA bit). **x86** drops the Thumb-bit step
entirely. A **different runtime** (Go `pclntab`/`itab`, .NET method tables, ObjC
`__objc_methlist`) means a different table from step 1 — but steps 4–6 (define, follow
the trampoline, verify identity) are identical.

---

## 9. Pitfalls

- **Forgetting the Thumb low-bit (`& ~1`).** An odd `ml_meth` value means "Thumb entry";
  if you define a function at the odd address you start one byte into the prologue and the
  decompiler emits nonsense (or refuses). Symptom: garbage decomp or `createFunction`
  failing at an address that "should" be code. Fix: always `entry = ptr & ~1L`. In this
  module the wrappers happened to be even (`0x41f84`, `0xaa7e4`) — **don't generalize from
  that;** the next `.so` will bite you. The scripts mask unconditionally for this reason.
- **Wrong struct offset for the bitness.** Reading `+8` (the 64-bit `ml_meth` offset) on a
  32-bit target lands you on `ml_flags` — an integer like `0x43` (`METH_VARARGS |
  METH_KEYWORDS`) that you'll misread as a (bogus) function pointer. Symptom: the pointer
  points into `.text` at a non-function or into `.data`. Fix: confirm bitness (`file`),
  use `+4` on 32-bit.
- **Stopping at the wrapper.** `FUN_00041f84` *looks* like the method — it has the right
  name in its epilogue and the right arg-unpack. But it does **no work**; the body is the
  computed tail call. If your spec is built from the wrapper you'll conclude the method
  "just parses two args and returns," which is exactly backwards. Symptom: a "method" with
  no algorithm. Fix: every `__pyx_pw_` ends in a tail call to `__pyx_pf_` — follow it.
- **The recursion dies at the computed call.** `DecompileMethodDefs`'s `getFunctionAt`
  returns `null` for an undefined target, so depth-2 recursion silently *omits* the impl.
  Symptom: the wrapper is in your output set but the body isn't, and no error is printed.
  Fix: read the `func_0x…` address out of the wrapper and run `DecompileFuncAddr` on it
  (which `createFunction`s undefined callees), as in §5.
- **Address-space confusion (Chapter 3 §7, again).** The table address from module-init is
  in Ghidra's rebased space (`0x001559f4`); if you compute the raw-ELF reloc offset you
  must subtract the `+0x10000` rebase. Symptom: you "lose" the table or read a zero. Fix:
  know which space every number is in before you act.
- **Assuming module-init is small.** It is 3,913 lines here and registers dozens of
  methods; the one you want is buried. Don't read it top-to-bottom — `grep` it for the
  recovered qualname (Chapter 3 gave you those), and the `&DAT_…` paired on the same line
  is your table.

---

## 10. Exercise

You have `binaries/prtouch_v3_wrapper.cpython-39.so`, the three Ghidra scripts, and the
Chapter 3 name map.

1. **Reproduce the chase for `_handle_resault`.** In module-init (`FUN_0001ed38`), find the
   line pairing a `&DAT_…` with the qualname `PrtouchApax._handle_resault` (answer:
   L1921, `&DAT_001559f4`). Run `DecompileMethodDefs <out> 1559f4` and confirm the log
   prints `methoddef 1559f4 -> ml_meth ptr 0x41f84 -> fn @ 00041f84`.
2. **Decode `ml_meth` by hand.** Read the 4 bytes at `PyMethodDef + 4` (= `0x1559f8` in
   Ghidra space), interpret little-endian, clear bit 0, and confirm you get `0x41f84`.
   State in one sentence *why* you cleared bit 0 even though it was already 0.
3. **Confirm the wrapper shape, then follow the tail call.** In
   `FUN_00041f84@00041f84.c`, point at (a) the `len(args)` read (`*(int *)(param_2 + 8)`),
   (b) the qualname in the error epilogue, and (c) the tail call `func_0x0003ac20(...)`.
   Run `DecompileFuncAddr <out> 2 3ac20` and confirm `addr 3ac20 -> fn @ 0003ac20` /
   `wrote FUN_0003ac20`.
4. **Close the loop.** Grep the impl `FUN_0003ac20@0003ac20.c` for
   `PrtouchApax._handle_resault` and confirm the qualname literal in the impl's exception
   epilogue (≈L1036) matches the `ml_name` you started from in step 1. Argue why that match
   proves you followed the *right* pointer.
5. **Now do the sibling.** The log also processed `methoddef 1559e4 -> ml_meth ptr
   0xaa7e4`. Find *that* table's qualname in module-init, run the same chase on `0xaa7e4`,
   and identify which method it is. (Hint: it's a different class's method registered a few
   lines apart.)
6. **Generalize off-target.** Take any C++ binary with virtual functions on your machine,
   find a vtable (an array of `.text` pointers referenced from a constructor), pick slot
   *n*, define a function at that pointer (`createFunction`/`add_func`), and decompile it —
   the same four steps with `n*ptrsize` instead of `+4` and no Thumb bit. Argue what plays
   the role of the `__pyx_pw_`/`__pyx_pf_` split in C++ (answer: a covariant-return or
   non-virtual thunk that adjusts `this` and tail-calls the real override).

> **Checkpoint:** you can now reach a function that has *no symbol and no string xref* by
> walking the dispatch table the runtime walks — read the function-pointer field for your
> bitness/ISA, clear the call-bit, define the function the tool refused to, and follow the
> wrapper's tail call to the real body — and you can prove you landed on the right function
> by matching the identity literal back to the table entry. That closes the gap between
> "every function the disassembler found" and "every function that actually runs." Next
> volume (401) reads bodies *this* size — the 5,595-line `FUN_0003ac20` — to a behavioral
> spec.
