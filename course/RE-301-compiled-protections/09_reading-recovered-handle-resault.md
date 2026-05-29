# RE 301 · Chapter 9 — Reading a Recovered Function End to End: `_handle_resault` from `FUN_` to Python

> **Objective.** After this chapter you can take a function that has been through every
> recovery layer of this volume — `DAT_` names re-attached (Ch. 3), `FUN_` helpers
> resolved to `__Pyx_*`/C-API (Ch. 5), the wrapper/impl split chased to the hidden
> implementation body (Ch. 6) — and **read it back to its Python source**: a signature
> you can defend from the arg-count dispatch, and a body where every statement is cited
> to a specific decompiled line and tagged **CONFIRMED** (two sources agree) or
> **INFERRED** (structure only). The transferable skill is treating a fully-annotated
> decompile as *the source it was compiled from*, while keeping the discipline that a
> reconstructed body is a **hypothesis** until it is line-cited and triangulated.

---

## 1. Concept

Name recovery is not the goal. **Reading is.** Chapters 3 through 6 of this volume each
produced a *map*:

- Ch. 3 read Cython's `__pyx_string_tab` and turned every `DAT_<addr>` into an interned
  identifier (`self`, `params`, `ch`, `apax_time`, `unzip_data`, …).
- Ch. 5 read the PLT thunks and turned every internal `FUN_<addr>` helper into its
  `__Pyx_*` / C-API meaning (`FUN_00026ad8 → __Pyx_GetAttrStr`, `FUN_00026bb0 →
  Py_DECREF`, `FUN_00030164 → __Pyx_PyObject_Call2Args`, …).
- Ch. 6 walked the `PyMethodDef` table from module-init to find the `ml_meth` pointer,
  which named the `__pyx_pw_` *wrapper* and let us chase its tail-call to the `__pyx_pf_`
  *implementation* body at a computed address Ghidra never turned into a function.

Two more chapters sit between those maps and this reading. **Chapter 7** is the two-pass
annotation pipeline that *applied* the Ch.3 and Ch.5 maps across the whole decomp tree —
it produced the `_annotated/` files this chapter reads from throughout. And **Chapter 8**
(the immediately preceding chapter) is the structural reloc-walk fallback that guaranteed
the `DAT_` map was *complete* when Ghidra's own data view returned zero entries — so the
identifiers we lean on here are not just recovered but exhaustive. In short: Chapters 3–6
produced the maps, Chapter 7 stamped them onto the tree, and Chapter 8 backstopped the
`DAT_` half; this chapter reads the result.

A map is not a destination. This chapter is where the maps **pay off**: applied together
to one real method, they collapse a 5,595-line wall of `puVar`/`local_`/`goto` into a
~12-line Python function. The technique is mechanical and repeatable:

1. **Fix identity from the qualname literal.** Cython inlines the function's dotted
   qualified name and source line into `.rodata` for its exception machinery. That string
   is free and unambiguous — it tells you *which* Python method you are reading before you
   read one statement of its body.
2. **Recover the signature from the arg-count dispatch.** The `__pyx_pw_` wrapper branches
   on the argument tuple's `ob_size` and pulls fixed slots out of the tuple (and the
   kwargs dict by pre-hashed key). The number of slots *is* the arity; the recovered
   kwargs keys *are* the parameter names.
3. **Read each statement as a Python operation.** With helpers named, every
   `__Pyx_GetAttrStr(self, X)` is `self.X`, every `__Pyx_PyObject_Call2Args(f, a, b)` is
   `f(a, b)`, every `PyObject_GetItem(d, K)` is `d[K]`. The decompile reads as Python with
   refcounting noise.
4. **Recover data flow from the repeated structure.** A handler that ingests a stream
   shows the same three-statement shape (`GetAttr → subscript → extend`) once per channel
   buffer. Recognizing the *repetition* recovers the loop/body shape the source had.
5. **Tag every reconstructed statement.** A statement is **CONFIRMED** only when a second,
   independent source agrees — here, the MCU-side command's wire-field list. Where only
   the decompile's structure supports it, it stays **INFERRED**. Never let a clean-looking
   reconstruction launder a single-source guess into a fact.

The worked target continues the exemplar (Ch. 3). That chapter showed the *wrapper*
`FUN_00041f84` and stopped at its tail call into the impl. **This chapter reads the impl.**

---

## 2. Where we left off — the wrapper, recovered (Ch. 3 recap)

Chapter 3's worked function was the `__pyx_pw_` wrapper at `FUN_00041f84`. Here is the
exact decompile it recovered, verbatim (`course/RE-301-compiled-protections/03_name-recovery.md:36-97`):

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

Chapter 3 read three things off this wrapper, and they are the three things this chapter
*starts from*:

- **Identity, from the qualname literal.** `"extras.prtouch_v3_wrapper.PrtouchApax._handle_resault"`
  (passed to the exception helper `FUN_00028ae4`) is the function's own dotted name; the
  `0x1a9` (= 425) beside it is the source line. So this method **is**
  `PrtouchApax._handle_resault`, defined at `prtouch_v3_wrapper.py:425`.
- **Arity, from `ob_size@+8`.** `iVar3 = *(int *)(param_2 + 8)` reads the args tuple's
  `ob_size`; the branches `iVar3 == 1 / == 2 / == 0` are argument-count dispatch. The
  wrapper pulls **two** positional slots — `param_2 + 0xc` (`args[0]`) and `param_2 + 0x10`
  (`args[1]`) — into `iStack_20` and `iStack_1c`. **Two arguments.**
- **The parameter names, from the kwargs keys.** When args arrive by keyword, the wrapper
  fetches them from the kwargs dict by pre-hashed key:
  `_PyDict_GetItem_KnownHash(param_3, DAT_0015d314, …)` and `(…, DAT_0015d348, …)`.
  Chapter 3's string-tab recovery resolved those two `DAT_` globals (we re-confirm them in
  §4): `DAT_0015d314 → self`, `DAT_0015d348 → params`. So `iStack_20 = self`,
  `iStack_1c = params`, and the Python signature falls out:

```python
def _handle_resault(self, params):   # __pyx_pw wrapper; impl at 0x0003ac20
```

The exemplar deliberately stopped at the wrapper's last act: the **tail call**
`uVar2 = func_0x0003ac20(iStack_20, iStack_1c);` — handing `(self, params)` to a computed
address Ghidra never named. That address, `0x0003ac20`, is the `__pyx_pf_` implementation
body. Chapter 6 chased the `PyMethodDef` to confirm it and forced a decompile of it. **The
rest of this chapter reads `FUN_0003ac20`.**

---

## 3. The run that produced the impl — and what came back named

The impl body lives at a *computed* call target, so Ghidra's auto-analysis never created a
function there. We forced it with the headless decompiler script from Ch. 6, pointed at
the bare address. The verbatim run header
(`evidence/2026-05-28_handle_resault_impl.log:82-84`):

```text
INFO  SCRIPT: I:\eclipse-workspace\K2Plus\ghidra_scripts\DecompileFuncAddr.java (HeadlessAnalyzer)
INFO  DecompileFuncAddr.java> addr 3ac20 -> fn @ 0003ac20 (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote FUN_0003ac20 @ 0003ac20 (GhidraScript)
```

The script decompiles the target *and every callee to a fixed depth*, which is why the
same log goes on to write out the helper tree — and, crucially, the helpers come back with
**real C-API names** because they live in `.dynsym` and survive stripping
(`evidence/2026-05-28_handle_resault_impl.log:87-98`, head of the callee dump):

```text
INFO  DecompileFuncAddr.java>   wrote PyDict_GetItemWithError @ 00019010 (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote PyErr_Occurred @ 00018d7c (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote FUN_00029378 @ 00029378 (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote PyTuple_Pack @ 00018fc8 (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote PyErr_SetObject @ 00018b0c (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote FUN_00026bb0 @ 00026bb0 (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote FUN_00027a8c @ 00027a8c (GhidraScript)
INFO  DecompileFuncAddr.java>   wrote PyList_New @ 000189a4 (GhidraScript)
```

The result was a **189 KB, 5,595-line** decompile of the single function `FUN_0003ac20`
(findings doc, `scratch/transcriptions/workflow_findings_2026-05-28.md:246`), then run
through the Ch. 3 (`DAT_`) and Ch. 5 (`FUN_`/thunk) annotators to produce the file we read
below: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c`.

The `WARN  … Unable to disassemble EXTERNAL block location` lines scattered through the log
(e.g. `:95`, `:114`) are not errors in *our* function — they are the decompiler hitting the
PLT stub forwarders for the imported C-API on the second copy of each symbol; the primary
copy decompiles fine, which is why each warned name still appears with a `wrote …` line.

---

## 4. The four maps, re-confirmed against the impl

Before reading the body, pin the maps it depends on. Every identifier this chapter leans
on is traceable to a recovered table, so the reading rests on evidence, not memory.

**The `DAT_` identities (Ch. 3, the `__pyx_string_tab`).** The impl references a dozen
`DAT_` globals; here are the ones that carry the body, each verified against the recovered
string table (`evidence/2026-05-27_prtouch_v3_so_strtab.tsv`, columns
`slot_ghidra  slot_elf  string_addr  len  string`):

```text
0x0015d314  0x0014d314  0x001315d0   5  self
0x0015d348  0x0014d348  0x001312b2   7  params
0x0015d344  0x0014d344  0x00131861   3  ch
0x0015d65c  0x0014d65c  0x001303e0  11  unzip_data
0x0015e130  0x0014e130  0x001314d2   6  espds
0x0015e128  0x0014e128  0x0012f172  20  clock_to_print_time
0x0015e12c  0x0014e12c  0x0012f357  19  clock32_to_clock64
0x0015e144  0x0014e144  0x00130818  10  apax_time
0x0015e148  0x0014e148  0x0013082c  10  apax_data
0x0015e14c  0x0014e14c  0x00130822  10  apax_espd
```

This is the chapter-3 product *in action*: the wrapper's kwargs keys `DAT_0015d314` and
`DAT_0015d348` are exactly the rows `self` and `params` — so the signature
`def _handle_resault(self, params)` is not asserted, it is *read off the table*.

**The `FUN_` helper meanings (Ch. 5, the PLT-thunk map).** The body's verbs are all
named helpers; from `evidence/2026-05-28_plt_thunks.tsv` (verbatim rows):

```text
00026bb0	Py_DECREF	CONFIRMED	RETRY_FUN_00026bb0	*rc-=1; if (rc-1==0) _Py_Dealloc(). Exact Py_DECREF macro. 731 calls in cmd_AUTO_APAX.
00026ad8	__Pyx_GetAttrStr	CONFIRMED	RETRY_FUN_00026ad8	dispatches tp_getattro (type+0x48) else PyObject_GetAttr. Cython getattr-by-str. 205 calls.
00027688	Py_IS_TYPE	CONFIRMED	RETRY_FUN_00027688	return (a==b). Exact-type pointer equality, called as Py_IS_TYPE(obj->ob_type, &PyXxx_Type). NOT PyObject_IsInstance (no subclass walk). 135 calls.
0002d990	__Pyx_GetItemInt	CONFIRMED	RETRY_FUN_0002d990	fast PyList/PyTuple integer indexing (neg-index normalized via len at +8), else PyLong_FromSsize_t + PyObject_GetItem. Cython seq[i]. 48 calls.
00030164	__Pyx_PyObject_Call2Args	CONFIRMED	RETRY_FUN_00030164	build PyTuple_New(2)=[arg1,arg2], call callable; fast paths PyFunction/PyCFunction. callable(arg1,arg2). NOT SetItemInt. 46 calls.
00030290	__Pyx_PyObject_CallOneArg	CONFIRMED	RETRY_FUN_00030290	1-arg call; fast paths PyFunction (vectorcall), PyCFunction METH_O(0x8)/FASTCALL(0x80). callable(arg). 85 calls.
```

So `__Pyx_GetAttrStr(o, "x")` reads `o.x`; `__Pyx_PyObject_Call2Args(f, a, b)` is
`f(a, b)`; `__Pyx_PyObject_CallOneArg(f, a)` is `f(a)`; `Py_IS_TYPE` is the runtime's
fast-path type check guarding both. The `Py_DECREF`/`Py_INCREF`/`Py_XDECREF` calls are pure
refcount bookkeeping — **noise** to be read past, not Python statements.

**The subscript helper.** One in-module helper, `FUN_0002e468`, is *not* a PLT thunk (it
has no `.dynsym` entry), so Ch. 5's table doesn't name it. We read its annotated body
directly to learn what it is (`evidence/2026-05-28_handle_resault_impl_annotated/FUN_0002e468@0002e468.c:21-32`):

```c
  iVar5 = *(int *)(*(int *)(param_1 + 4) + 0x34);
  if ((iVar5 == 0) || (*(int *)(iVar5 + 0xc) == 0)) {
    pcVar3 = "\'%.200s\' object is not subscriptable";
    uVar4 = *(undefined4 *)(*(int *)(param_1 + 4) + 0xc);
    uVar2 = PyExc_TypeError;
  }
  else {
    iVar5 = FUN_00027788(param_2);
    if ((iVar5 != -1) || (iVar1 = PyErr_Occurred(), iVar1 == 0)) {
      uVar2 = FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,iVar5,1);
      return uVar2;
    }
```

The `"… object is not subscriptable"` error message and the tail call to
`__Pyx_GetItemInt(container, index, …)` identify `FUN_0002e468(container, index)` as
**`container[index]`** with an integer index. (This matches the findings-doc note that
`FUN_0002e468` is a subscript helper, *not* `PyNumber_Subtract`, at
`workflow_findings_2026-05-28.md:53-54`.) So `FUN_0002e468(self.apax_time, ch)` reads
`self.apax_time[ch]`.

**The MCU wire fields (the triangulating second source).** Independently of the host
binary, the nozzle-MCU's data dictionary declares the command this handler consumes
(`deliverables/prtouch_v3.md:133`, verbatim):

```text
resault_prtouch_apax     oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s
```

Three packed variable-length streams per channel — `ticks`, `datas`, `espds` — keyed by
`ch`. This is the **second source** that turns the reconstructed body from a single-source
read of the decompile into a CONFIRMED claim: every field the host unzips and buffers has a
matching field on the wire.

---

## 5. Reading the body, landmark by landmark

Now read `FUN_0003ac20` itself. It is 5,595 lines, but ~95% of those lines are the
on-error cleanup blocks Cython emits after every fallible C-API call (the long runs of
`puVar… = (undefined *)0x0; … goto LAB_0003ae50;`). Read **past** those; the body lives in
the few lines *between* them. Each landmark below is a small verbatim span with its
surroundings, so you can see where in the file you are.

### Landmark A — the prologue: `ch = params['ch']`

The function opens by pulling `ch` out of `params`
(`FUN_0003ac20@0003ac20.c:39-47`):

```c
  local_3c = (undefined *)0x0;
  local_38 = (undefined *)0x0;
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    local_64 = (undefined *)PyObject_GetItem(param_2,DAT_0015d344/*=ch*/);
  }
  else {
    local_64 = (undefined *)FUN_00029448();
  }
```

`param_2` is `params` (the impl takes `(param_1=self, param_2=params)`). The
`Py_IS_TYPE(params->ob_type, &PyDict_Type)` test is Cython's fast path: *if `params` is
exactly a dict, use the dict-specialized getter (`FUN_00029448`); otherwise fall back to
the generic `PyObject_GetItem(params, "ch")`.* Both branches compute the same thing —
**`params['ch']`** — and store it in `local_64`. That `local_64` is the channel index that
threads through the whole rest of the function; hold onto it.

### Landmark B — the three `unzip_data` calls (the body's spine)

The handler's real work begins with three identical fetch-and-call patterns. First, it
gets the helper object `prtouch.unzip_data` (`FUN_0003ac20@0003ac20.c:119,139`):

```c
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  /* … 18 lines of on-error cleanup elided … */
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d65c/*=unzip_data*/);
```

Read with the maps: `__Pyx_GetAttrStr(self, "prtouch")` is `self.prtouch`, then
`__Pyx_GetAttrStr(self.prtouch, "unzip_data")` is `self.prtouch.unzip_data` — a bound
method object. The very next landmark fetches the `'ticks'` stream from `params` and calls
that method on it; ~280 lines later the second `unzip_data` runs on `'datas'`
(`FUN_0003ac20@0003ac20.c:423,444`):

```c
        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015d65c/*=unzip_data*/);
        /* … on-error cleanup elided … */
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
        if (iVar2 == 0) {
          puVar9 = (undefined *)PyObject_GetItem(param_2,DAT_0015d64c/*=datas*/);
        }
```

and ~220 lines after that, the third runs on `'espds'`
(`FUN_0003ac20@0003ac20.c:642,664`):

```c
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d65c/*=unzip_data*/);
        /* … on-error cleanup elided … */
        if (iVar2 == 0) {
          local_3c = (undefined *)PyObject_GetItem(param_2,DAT_0015e130/*=espds*/);
        }
```

Three `unzip_data` calls — on `params['ticks']`, `params['datas']`, `params['espds']` —
exactly the three `%.*s` packed streams the MCU command declares (§4). This is the spine of
the function: **unzip each of the three wire streams.** The findings doc cites these same
three sites at `workflow_findings_2026-05-28.md:260-262` (decomp L139/L423/L642).

### Landmark C — tick → print-time conversion

The `ticks` stream is integer MCU clock counts; the host converts them to print-time
seconds through two `mcu` methods. The span (`FUN_0003ac20@0003ac20.c:887,907,924`):

```c
    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015e128/*=clock_to_print_time*/);
    /* … on-error cleanup elided … */
    local_84 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
    /* … on-error cleanup elided … */
    puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_84,DAT_0015e12c/*=clock32_to_clock64*/);
```

So `self.mcu` is fetched, then `self.mcu.clock32_to_clock64` and `clock_to_print_time` are
the two methods. The actual calls are a few lines on
(`FUN_0003ac20@0003ac20.c:944,951`):

```c
      iVar11 = 0;
      local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar6,iVar5);
    }
    else {
      /* … bound-method fast-path bookkeeping … */
      local_3c = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar10,iVar11,iVar5);
```

`__Pyx_PyObject_CallOneArg(clock32_to_clock64, t)` is `self.mcu.clock32_to_clock64(t)`; the
`Call2Args` form is the same call dispatched through the bound-method fast path (the
`if (Py_IS_TYPE(.., &PyMethod_Type))` test selects which). The 32-bit MCU tick is widened
to 64 bits, then handed to `clock_to_print_time` for the seconds conversion — the standard
Klipper clock pipeline, here applied per tick. Findings doc:
`workflow_findings_2026-05-28.md:263-264` (decomp L887/907/924/944/951).

### Landmark D — the three per-channel `.extend(...)` (data flow recovered)

The payoff. The function appends each unzipped/converted stream to a per-channel buffer,
and it does so with the **same three-statement shape three times** — `GetAttr the buffer →
subscript by ch → GetAttr extend → call`. First, `apax_time`
(`FUN_0003ac20@0003ac20.c:1519,1538,1558`):

```c
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
      /* … on-error cleanup elided … */
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      /* … on-error cleanup elided … */
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
```

Read it with the maps and `local_64 = ch` from Landmark A:
`__Pyx_GetAttrStr(self, "apax_time")` → `self.apax_time`; `FUN_0002e468(self.apax_time, ch)`
→ `self.apax_time[ch]` (the subscript helper from §4); `__Pyx_GetAttrStr(.., "extend")` →
`.extend`. The call that follows it (a `CallOneArg`/`Call2Args` pair like Landmark C) makes
the whole thing **`self.apax_time[ch].extend(times)`**.

The identical shape repeats for `apax_data` (`FUN_0003ac20@0003ac20.c:1614,1633,1653`):

```c
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
      /* … on-error cleanup elided … */
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      /* … on-error cleanup elided … */
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
```

and for `apax_espd` (`FUN_0003ac20@0003ac20.c:1709,1728,1748`):

```c
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
      /* … on-error cleanup elided … */
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      /* … on-error cleanup elided … */
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
```

Three buffers, same `ch`, same `.extend`. That repeated structure *is* the data flow: the
three wire streams are accumulated into three parallel per-channel lists. Findings doc:
`workflow_findings_2026-05-28.md:265-267` (decomp L1519/L1614/L1709, py-source lines
0x1c0/0x1c1/0x1c2 = 448/449/450, visible as the `local_7c = 0x1c0/1c1/1c2` markers in the
error blocks above each).

### Landmark E — the tail (optional debug + validation), and the verdict

After the three extends, the body has a few more named touches — `per_step_mm`
(`FUN_0003ac20@0003ac20.c:3169`, an e-speed steps→mm conversion), an optional
`APAX_CH%d_CHART` debug-row path to `dbg_file` (`:3032`, `:4556`, `:4707`, `:5193`), and a
swarm of `chk_info(...)` validation/error-accounting calls (the `DAT_0015e13c/*=chk_info*/`
attribute appears ~19 times across `:1094`–`:4390`). These are diagnostics and bookkeeping
around the same three streams — not new data products.

So the verdict, stated plainly: `_handle_resault` is a **pure stream-ingestion /
accumulation handler**. It unzips the three MCU streams, time-converts the ticks, and
buffers all three per channel. The pressure-advance *objective* and the bisection search
that *consume* `apax_time/apax_data/apax_espd` live elsewhere, in `cmd_AUTO_APAX`
(`FUN_0011a248`) — not here. And critically, because the stream content is raw MCU data
with **no lossy math** in this function, the reconstruction **closes cleanly** — unlike the
sibling `get_bst_time` (Unknown #1), whose in-place mutation defeated byte-exact repro
(`workflow_findings_2026-05-28.md:272-277`).

---

## 6. The reconstructed Python — and the honest tags

Stacking all five landmarks gives the body below. This is the CONFIRMED reconstruction
from the findings doc (`workflow_findings_2026-05-28.md:256-270`), with each statement
line-cited into the annotated impl:

```python
def _handle_resault(self, params):                 # py def L425; wrapper FUN_00041f84
    ch    = params['ch']                            # impl L43  (params['ch'])
    times = self.unzip_data(params['ticks'])        # impl L139  (unzip_data #1)
    datas = self.unzip_data(params['datas'])        # impl L423  (unzip_data #2)
    espds = self.unzip_data(params['espds'])        # impl L642  (unzip_data #3)
    # MCU 32-bit tick -> 64-bit -> host print-time seconds  (py L427)
    times = [self.mcu.clock_to_print_time(
                 self.mcu.clock32_to_clock64(t)) for t in times]   # impl L887/907/924/944/951
    self.apax_time[ch].extend(times)                # impl L1519-1558 (py L448)
    self.apax_data[ch].extend(datas)                # impl L1614-1653 (py L449)
    self.apax_espd[ch].extend(espds)                # impl L1709-1748 (py L450)
    # + per_step_mm (L3169) e-speed steps->mm; optional APAX_CH%d_CHART debug rows
    #   "%.3f\t%d\t%.6f\n" -> dbg_file; chk_info(...) validation/err accounting (x19)
```

Now the discipline that separates a reconstruction from a guess — **tag every line**:

| Statement | Decomp evidence | Second source | Tag |
|---|---|---|---|
| `def _handle_resault(self, params)` | wrapper `ob_size@+8` arg-dispatch pulls 2 slots; kwargs keys `DAT_0015d314`/`DAT_0015d348` | strtab rows `self`/`params` | **CONFIRMED** |
| `ch = params['ch']` | impl L43, `PyObject_GetItem(params, DAT_0015d344/*=ch*/)` | MCU field `ch=%c` | **CONFIRMED** |
| `self.unzip_data(params['ticks'/'datas'/'espds'])` ×3 | impl L139/L423/L642, `GetAttr unzip_data` on each `params[stream]` | MCU fields `ticks/datas/espds=%.*s` | **CONFIRMED** |
| tick → `clock32_to_clock64` → `clock_to_print_time` | impl L887/907/924/944/951, the two `mcu` method names + 1-arg calls | mainline Klipper clock pipeline (same API) | **CONFIRMED** (structure); the list-comprehension *form* is **INFERRED** |
| `self.apax_{time,data,espd}[ch].extend(...)` ×3 | impl L1519/L1614/L1709, identical `GetAttr → [ch] → extend → call` shape | the 3 MCU streams map 1:1 to the 3 buffers | **CONFIRMED** |
| `per_step_mm`, `APAX_CH%d_CHART` debug, `chk_info` | impl L3169/L4556/L1094… (named attrs present) | none yet | **INFERRED** (present, but exact use not transcribed) |

The reason the core body is CONFIRMED and not merely plausible is the **two-source rule**:
the host decompile *and* the MCU wire-field list independently say "three streams, keyed by
channel." Where only the decompile speaks — the comprehension's exact form, the tail
diagnostics' precise behavior — the tag stays INFERRED, on purpose. A clean-reading
reconstruction is still a hypothesis until a second source agrees; this table is where you
record which lines have earned the upgrade.

---

## 7. Diagram — layered de-fog of one function

```{mermaid}
flowchart TD
  subgraph RAW["FUN_00041f84(param_1, param_2, param_3)  +  computed call → FUN_0003ac20"]
    W["wrapper: ob_size@+8 dispatch<br/>slots args[0],args[1] / kwargs DAT_0015d314,DAT_0015d348"]
    I["impl FUN_0003ac20(param_1, param_2)<br/>5,595 lines of puVar/local_/goto"]
  end

  MAPS["apply maps:<br/>Ch.3 DAT_ names · Ch.5 FUN_ helpers · Ch.6 wrapper→impl chase"]
  RAW --> MAPS

  MAPS --> SIG["def _handle_resault(self, params)<br/>(CONFIRMED: arity + kwargs keys)"]
  SIG --> CH["ch = params['ch']  (CONFIRMED · impl L43)"]
  CH --> UZ["unzip_data(ticks/datas/espds)  (CONFIRMED · L139/L423/L642)"]
  UZ --> CK["clock32_to_clock64 → clock_to_print_time<br/>(CONFIRMED structure / INFERRED form · L887-951)"]
  CK --> EX["apax_time[ch].extend / apax_data[ch].extend / apax_espd[ch].extend<br/>(CONFIRMED · L1519/L1614/L1709)"]
  EX --> DBG["per_step_mm · APAX_CH%d_CHART · chk_info  (INFERRED · L3169/L4556/L1094…)"]

  subgraph MCU["MCU wire (second source · deliverables/prtouch_v3.md:133)"]
    M["resault_prtouch_apax oid ch len ticks datas espds"]
  end
  M -. "ch=%c"      .-> CH
  M -. "ticks=%.*s" .-> UZ
  M -. "datas=%.*s" .-> EX
  M -. "espds=%.*s" .-> EX

  classDef conf fill:#dfd,stroke:#393
  classDef inf  fill:#ffd,stroke:#aa3
  class SIG,CH,UZ,EX conf
  class DBG inf
```

The figure is the chapter in one picture: the two raw artifacts on top, the three maps as
the de-fog operator, and the recovered Python below — colored **green where a second
source confirms it** and **yellow where only the decompile's structure supports it**. The
dotted MCU arrows are the second source doing its job: each wire field lands on exactly the
statement it confirms.

---

## 8. Recreate-anywhere recipe

The target is Cython; the *move* — read a fully-recovered function back to source — is
toolchain-agnostic.

1. **Fix identity first, from a free literal.** Find the artifact's self-naming string —
   Cython's inlined qualname + line (here), a Go `funcInfo` name, a C++ RTTI
   `type_info::name`, a .NET method token, an assert/`__func__` string. Identity *before*
   body: you must know *which* function you are reading before you trust any reconstruction
   of it.
2. **Recover the signature from the calling convention, not a guess.** For a CPython
   C-method that means the `ob_size`-dispatch in the `__pyx_pw_` wrapper: count the tuple
   slots it pulls (= arity) and resolve the kwargs keys (= parameter names). For other
   targets: read the ABI's argument registers/stack slots, or the metadata's parameter
   list. The arity is a *fact in the code*, not an inference.
3. **Apply your name maps and read verbs as operations.** With helpers named, every call
   site is a source-level operation: `GetAttrStr(o,"x") = o.x`; `Call2Args(f,a,b) = f(a,b)`;
   `GetItem(d,k) = d[k]`; the subscript helper = `seq[i]`. Read *past* the runtime
   bookkeeping (refcounts, type fast-paths, on-error cleanup) — it is noise, not logic.
4. **Recover data flow from repeated structure.** A stream/loop body emits the *same shape*
   per iteration or per channel. Spotting the repetition (three identical `GetAttr → index
   → extend` blocks) recovers the source's loop/structure even when the decompiler has
   fully unrolled or duplicated it.
5. **Reconstruct, then tag every statement.** Write the Python; beside each line cite the
   decomp line(s) and name a second source. Tag **CONFIRMED** only where two independent
   sources agree (here: host decompile + MCU wire fields); else **INFERRED**. Keep the
   `unknown`/`HYPOTHESIS` framing the project uses — never launder a single-source read
   into a fact because it reads cleanly.

What changes off-target: a language without a wrapper/impl split (plain C++, Go) skips step
2's two-stage chase — the signature is in one place. A target with no second source to
triangulate against (a self-contained algorithm) means *more* lines stay INFERRED, and you
say so. A function with lossy math (like the sibling `get_bst_time`) cannot reach
byte-exact closure from logged data alone — the honest endpoint is "spec recovered, numeric
repro deferred," which is the PhD-volume topic, not a failure.

---

## 9. Pitfalls

- **Drowning in the cleanup blocks.** In a Cython impl, ~95% of lines are the post-error
  `puVar… = 0x0; … goto LAB_…;` runs after each fallible call. Reading them top-to-bottom
  buries the body. Symptom: a 5,595-line function feels unreadable. Fix: read only the
  lines *between* the cleanup blocks — the `GetAttrStr`/`GetItem`/call sites carry the
  logic; the zeroing/`goto` is bookkeeping.
- **Mistaking a type fast-path for branching logic.** `if (Py_IS_TYPE(x, &PyDict_Type))
  {fast} else {generic}` (impl L41) is *one* operation with two implementations, not an
  if/else in the source. Symptom: you reconstruct a phantom conditional. Fix: recognize the
  Cython fast-path idiom — both arms compute the same value.
- **Reading the wrong address space.** The impl lives at ELF `0x3ac20`, but `DAT_` globals
  are Ghidra-rebased `+0x10000` (Ch. 3 §7). When you cross-check a `DAT_0015e144` against
  the strtab, use the `slot_ghidra` column (`0x0015e144`), not `slot_elf` (`0x0014e144`).
  Symptom: a global "isn't in the table." Fix: know which column you're pasting.
- **Trusting a clean reconstruction as CONFIRMED with one source.** The body reads like
  obvious Python — but "reads obvious" is not evidence. Without the MCU `resault_prtouch_apax
  … ticks/datas/espds` field list as the second source, the three-stream claim would be
  INFERRED. Symptom: a tidy table of "facts" all sourced to the same decompile. Fix: name a
  *different* artifact per CONFIRMED tag, or downgrade to INFERRED.
- **Confusing the two `_handle_resault` methods.** `PrtouchApax._handle_resault` (impl
  `FUN_0003ac20`, 3 streams) is *not* `PrtouchPres._handle_resault` (`FUN_00045720`, 2
  streams, the `cmd_TEST_PRES_AMPLITUDE` path). Same method name, different class, different
  arity of streams (`workflow_findings_2026-05-28.md:46-48`, `:102`). Symptom: you attribute
  amplitude math to the apax handler. Fix: the qualname literal (Landmark, §2) disambiguates
  — read it before the body.

---

## 10. Exercise

You have the annotated impl `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c`,
the strtab `evidence/2026-05-27_prtouch_v3_so_strtab.tsv`, the thunk map
`evidence/2026-05-28_plt_thunks.tsv`, and the MCU dict line in `deliverables/prtouch_v3.md:133`.

1. **Write the body yourself, cite-as-you-go.** Without looking at §6, read the impl from
   L39 down and write the Python. For *each* statement, write the decomp line number beside
   it. You should independently arrive at `ch = params['ch']` (L43), three `unzip_data`
   calls (L139/L423/L642), the clock conversion (L887–951), and three `[ch].extend(...)`
   blocks (L1519/L1614/L1709).
2. **Tag every statement CONFIRMED or INFERRED, and justify each tag.** A tag is CONFIRMED
   only if you can name a *second* artifact that agrees. For the three streams, that second
   source is the MCU `ticks/datas/espds=%.*s` fields. For the tail (`per_step_mm`,
   `chk_info`), there is no second source yet — so it is INFERRED, and you must say what
   would confirm it (e.g. transcribing the `APAX_CH%d_CHART` row format and matching it to a
   logged `dbg_file`).
3. **Prove the subscript, not assume it.** Open `FUN_0002e468@0002e468.c` and confirm from
   the `"… not subscriptable"` error string and the `__Pyx_GetItemInt` tail call that
   `FUN_0002e468(self.apax_time, ch)` is `self.apax_time[ch]` — not subtraction, not a
   buffer pointer add. Argue why the integer-index path (`__Pyx_GetItemInt`) and not a
   string-key path is the right read here.
4. **Generalize.** Take any function you decompiled in your own work where you have *both* a
   host-side artifact and a wire/protocol description (a network handler + its packet
   format, a syscall shim + its man page). Reconstruct its body, then build the same
   CONFIRMED/INFERRED table, citing a line for every statement and a second source for every
   CONFIRMED tag.

> **Checkpoint:** you can now combine every recovery layer of this volume — `DAT_` names,
> `FUN_` helper meanings, and the wrapper→impl chase — to read a stripped, 5,595-line
> decompiled function back to a defensible ~12-line Python function, and you can state, line
> by line, which parts are CONFIRMED by two sources and which remain INFERRED. That is the
> volume's recovered map producing source you can defend. Volume 401 takes the next step:
> reading the 27,874-line *consumer* of these buffers (`cmd_AUTO_APAX`) — a function too
> large to hold in your head, which forces the landmark-navigation technique to scale.
