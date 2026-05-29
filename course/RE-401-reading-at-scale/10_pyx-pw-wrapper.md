# RE 401 · Chapter 10 — The `__pyx_pw` Wrapper: Argument Unpacking and the Computed Tail-Call

> **Objective.** After this chapter you can read a Cython `__pyx_pw` argument-unpacking
> wrapper end to end — distinguish its positional path from its keyword path, follow the
> kwargs-dict fetch by *pre-hashed* key, read the argument-count validation — and then
> identify the **computed tail-call** that hands control to the hidden real
> implementation, an address the decompiler left as `func_0x...` rather than a named
> function. You will then know exactly how to make that hidden impl appear: the one-line
> Ghidra invocation that *defines* a function at a computed target so it can be
> decompiled. This is the door RE 301 only pointed at; 401 walks through it.

---

## 1. Concept

Cython compiles every Python method into **two** C functions, not one:

- a thin **`__pyx_pw_...`** *wrapper* — the `PyCFunction` the interpreter actually calls.
  Its only job is to take the raw `(self, args, kwargs)` the CPython calling convention
  hands it and turn that into a fixed list of unpacked argument slots; and
- a **`__pyx_pf_...`** *implementation* — the real body, written to take those already-
  unpacked arguments directly.

The wrapper is the **bridge between the method table and the real code.** In RE 301
Chapter 3 you recovered the *names* in this exact wrapper, `FUN_00041f84`, and in
Chapter 9 you saw how the module-init builds the `PyMethodDef` table whose `ml_meth`
slot *points at* such a wrapper. This chapter reads the wrapper itself as a piece of
machinery and then steps across the one edge RE 301 deliberately left for 401: the
wrapper ends with a **computed call** — an indirect branch to a raw address the
decompiler never promoted to a function. That address is the impl. Following it is the
whole point of "following indirection to a hidden implementation."

The transferable principle: **an argument-parsing wrapper has a fixed skeleton, and at
its end is a single hand-off to the body.** Read the skeleton — count from the tuple's
`ob_size`, branch on the positional count, fall back to a dict lookup by key for the
keyword case, validate the count — and the tail-call falls out as the last thing the
wrapper does. The skeleton is the same whether the wrapper takes two arguments or
twenty; only the count of slots changes.

One more framing, because it is the engine of this whole volume. A decompiler renders a
call as `FUN_xxxxxxxx(...)` when it has already analyzed the target as a function, and
as `func_0xXXXXXXXX(...)` when it has **not** — the target is an address it computed but
never carved into a function. The second form is not a dead end; it is an *instruction
to you*: go define a function there. §7 is the recipe.

---

## 2. The whole wrapper, verbatim

Here is `FUN_00041f84` exactly as Ghidra renders it from the stripped `.so`, all 63
lines, header comment included. This is the *same* function RE 301 §2 read for name
recovery — there we were learning to turn `DAT_` into `self`/`params`; here we read it
as a *machine* and chase its exit. Read it once top to bottom; then we walk it.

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

> Source: `evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:1-63` (verbatim,
> whole function — nothing elided).

Sixty-three lines, no loop, four `goto` labels, and one indirect call. That is the
*entire* shape of a two-argument `__pyx_pw` wrapper. Everything in it is one of four
moves: read the count, take the positional path, take the keyword path, validate and
hand off. We walk each as a landmark, in execution order.

The header line `(depth 2)` is itself a clue and a forward reference: this dump came out
of `DecompileFuncAddr.java` (§7) run at depth 2, which is *why* the file exists at all —
this wrapper is not reachable by a string xref (Cython reaches it through a relocated
`PyMethodDef`, per Chapter 9), so it was decompiled by address. Hold that thought; it is
the same mechanism that will surface the impl.

---

## 3. Landmark walkthrough

### 3.1 `iVar3 = *(int *)(param_2 + 8)` (L12) — `len(args)` from the tuple's `ob_size`

```c
  iVar3 = *(int *)(param_2 + 8);
  iStack_20 = 0;
  iStack_1c = 0;
```

> `FUN_00041f84@00041f84.c:12-14`

`param_2` is the positional-args tuple (`PyObject *args`); `param_3` is the keyword dict
(`PyObject *kwargs`) — the standard CPython `(self, args, kwargs)` shape RE 301 §2 §1
pinned. On 32-bit CPython a `PyTupleObject` is `{ ob_refcnt(+0), ob_type(+4),
ob_size(+8), ob_item[0](+0xc), ob_item[1](+0x10), … }`. So `*(int *)(param_2 + 8)` is
`ob_size` — **`iVar3` = `len(args)`**, the count this whole wrapper dispatches on. (Per
the threads registry, `iVar3` is the `argcount` object — but note `argcount` is a
*per-excerpt* scratch thread: this same `iVar3` name gets reused for an unrelated return
value at L52, so trust the *value's lifetime*, not the slot's name across the function —
exactly the slot-reuse pitfall from Chapter 1 §10.)

L13–L14 then zero the two destination slots `iStack_20` and `iStack_1c`. Those are the
two unpacked argument slots; zeroing them up front means "not yet supplied," and lets the
keyword path below detect a missing argument with a simple `== 0` test.

### 3.2 `*(int *)(param_2 + 0xc)` / `+ 0x10` (L17–L18) — `args[0]` / `args[1]` positional

```c
  if (param_3 == 0) {
    if (iVar3 == 2) {
      iStack_20 = *(int *)(param_2 + 0xc);
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x000420dc;
    }
```

> `FUN_00041f84@00041f84.c:15-20`

This is the **fast path**: `param_3 == 0` means *no keyword arguments at all* (the kwargs
dict pointer is NULL). When all arguments came positionally, the wrapper just reads them
straight out of the tuple's `ob_item` array: `param_2 + 0xc` is `ob_item[0]` →
`iStack_20`, `param_2 + 0x10` is `ob_item[1]` → `iStack_1c`. Two arguments, two reads.
That `iStack_20 = args[0]; iStack_1c = args[1]` is the proof the Python signature has
**exactly two parameters** (you saw this conclusion in RE 301 §2 ¶3; here you see it is
the *only* assignment of both slots that requires no dict lookup).

The `goto code_r0x000420dc` jumps straight to the hand-off (§3.5) — when args arrive
positionally and the count is right, there is nothing left to validate, so the wrapper
short-circuits to the tail-call. Note the asymmetry: this fully-positional, no-kwargs,
count==2 case is the *only* one that skips the validation block entirely.

L21–L24 (`code_r0x000420ec:`) is the no-kwargs *wrong-count* arm: if `param_3 == 0` but
`iVar3 != 2`, fall through to the error helper (§3.6).

### 3.3 The mixed positional/keyword fan-out (L26–L36)

```c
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
```

> `FUN_00041f84@00041f84.c:26-36`

We are now on the path where `param_3 != 0` — there *is* a kwargs dict, so some arguments
may have come by keyword. Cython still takes whatever came positionally first:

- `iVar3 == 1`: one positional arg → it's `args[0]` → `iStack_20` (the first parameter).
- `iVar3 == 2`: two positional args → read `args[1]` into `iStack_1c`, then fall through
  the shared label `code_r0x00042028` to also read `args[0]` into `iStack_20`.
- `iVar3 == 0`: no positional args (everything by keyword) → take neither read.
- anything else (`iVar3 > 2`): `goto code_r0x000420ec` — too many positional args, error.

The label `code_r0x00042028` is the "read `args[0]`" rung shared by the 1-positional and
2-positional cases. After this block, `iStack_20`/`iStack_1c` hold whatever came
positionally and remain `0` for whatever must still come from the dict.

### 3.4 `_PyDict_GetItem_KnownHash(param_3, DAT_0015d314/self, …)` (L39) and `DAT_0015d348/params` (L43) — the keyword path

```c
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
```

> `FUN_00041f84@00041f84.c:37-51`

This is the **keyword path**, and it is the most idiom-dense span in the wrapper. Read it
slowly:

- `iVar1 = PyDict_Size(param_3)` (L37) — count the keyword arguments given. This is the
  running "how many kwargs are still unaccounted for" tally; the validation in §3.5
  checks it lands at zero.
- `if (iVar3 == 0)` (L38) — no positional args came, so *both* parameters must be fetched
  from the dict. Fetch the first:
  `iStack_20 = _PyDict_GetItem_KnownHash(param_3, DAT_0015d314, *(DAT_0015d314 + 0xc))`.
  Per the threads registry, `DAT_0015d314` is the interned key string `self`. The third
  argument `*(undefined4 *)(DAT_0015d314 + 0xc)` is the string object's **cached hash**,
  read straight out of `PyUnicodeObject` at `+0xc` — this is the *KnownHash* variant of
  the dict lookup: Cython interned the key *and* its hash at module load, so the per-call
  lookup skips re-hashing. **`iStack_20 = kwargs['self']`**, computed without hashing the
  string.
- `if (iStack_20 == 0) goto code_r0x000420ec` (L40) — the first parameter wasn't supplied
  positionally *or* by keyword → argument error.
- `iVar1 = iVar1 + -1` (L41) — one kwarg consumed; decrement the tally.
- `code_r0x0004205c:` (L42) — the shared "fetch the second parameter" rung. Reached
  either by falling through from the `iVar3==0` arm, or jumped to from L51 when *one*
  positional came (`else if (iVar3 == 1) goto code_r0x0004205c`): in that case `args[0]`
  filled `iStack_20`, so only the second parameter is still missing.
- `iStack_1c = _PyDict_GetItem_KnownHash(param_3, DAT_0015d348, *(DAT_0015d348 + 0xc))`
  (L43) — fetch the second parameter by its interned key. `DAT_0015d348` is `params` (the
  threads registry's `params` thread, same object as `param_3`/`kwargs` semantically). So
  **`iStack_1c = kwargs['params']`**.
- `if (iStack_1c == 0)` (L44–L48) — second parameter missing → `FUN_00026680(…,1)` (the
  arg-error helper, §3.6) and bail with code `0x49e0`.
- `iVar1 = iVar1 + -1` (L49) — second kwarg consumed.

Stack §3.2–§3.4 and the recovered signature from RE 301 §2 ¶6 is now visible *as
machinery*: the two destination slots are filled either positionally (`args[0]`,
`args[1]`) or by interned-key dict lookup (`kwargs['self']`, `kwargs['params']`), and the
function is `def _handle_resault(self, params)`.

### 3.5 `FUN_0002b674(…, 0x155da8, …)` (L53) — generic keyword-table validation, then the count check

```c
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,0x155da8,&iStack_20,iVar3,"_handle_resault"), -1 < iVar3)) {
code_r0x000420dc:
    uVar2 = func_0x0003ac20(iStack_20,iStack_1c);
    return uVar2;
  }
```

> `FUN_00041f84@00041f84.c:52-57`

`iVar1` is the kwargs-remaining tally from §3.4. The validation reads as a short-circuit
`||`:

- `if (iVar1 < 1)` — **all keyword arguments were consumed** by the two named fetches
  (none left over). The common, happy case: skip straight into the `{ … }` and the
  tail-call.
- otherwise `FUN_0002b674(param_3, 0x155da8, &iStack_20, iVar3, "_handle_resault")` — there
  are *leftover* kwargs (e.g. an unexpected keyword, or a positional-or-keyword collision),
  so call Cython's generic argument-parser to reconcile the kwargs dict against the
  method's full keyword table. `FUN_0002b674` is `__Pyx_ParseOptionalKeywords` (its body,
  at `FUN_0002b674@0002b674.c:1-87`, walks `PyDict_Next(param_1, …)` over the dict and
  raises `"%.200s() keywords must be strings"` / `"%s() got an unexpected keyword
  argument '%U'"` on mismatch — verbatim error strings at L31 and L65). Its `0x155da8`
  argument is the *static keyword-name table* for this method (the array of interned key
  PyObjects: `[self, params]`); `&iStack_20` is the base of the two destination slots so
  the parser can write directly into them; `iVar3` is the positional count already
  consumed; the literal `"_handle_resault"` is the function name for any error message.
  A return `>= 0` (`-1 < iVar3`) means parsing succeeded → proceed; `< 0` means it raised
  → fall to the traceback epilogue (§3.6).

So `0x155da8` is the keyword table and `FUN_0002b674` is the generic fallback parser; the
fast `iVar1 < 1` test is what lets the common call skip it. Either way, success lands on
`code_r0x000420dc:` — the hand-off.

### 3.6 The error epilogue — `FUN_00026680` and `FUN_00028ae4(…, 0x1a9, …)` (L58–L62)

```c
  uVar2 = 0x49e4;
code_r0x000420a4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",uVar2,0x1a9,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}
```

> `FUN_00041f84@00041f84.c:58-63`

Two distinct error helpers appear in this wrapper, and it is worth separating them:

- `FUN_00026680("_handle_resault", 1, 2, 2, count)` (L22, L45) — Cython's
  `__Pyx_RaiseArgtupleInvalid`. Its body (`FUN_00026680@00026680.c:1-28`) formats
  `"%.200s() takes %.8s %zd positional argument%.1s (%zd given)"` via `PyErr_Format`; the
  `(1, 2, 2)` arguments are `(exact_flag, min_args, max_args)` — exactly two positional
  args required — and the last argument is how many were actually given. This is the
  "wrong number of arguments" raiser.
- `FUN_00028ae4(qualname, line_code, 0x1a9, filename)` (L59–L60) — Cython's
  `__Pyx_AddTraceback`. Its body (`FUN_00028ae4@00028ae4.c:1-33`) builds a Python frame
  (`PyFrame_New`) and calls `PyTraceBack_Here()` so the exception unwinds with a real
  Python-level location.

The two free string literals nail the wrapper's identity (RE 301 §2 ¶4): the qualname
`"extras.prtouch_v3_wrapper.PrtouchApax._handle_resault"` and the filename
`"klippy/extras/prtouch_v3_wrapper.py"`. The third argument **`0x1a9` = 425** is the
**source line number** of the `def` in that `.py` — Cython hard-codes the line of the
method definition into its traceback call so a runtime error points at the right source
line. So `0x1a9` tells you, without the source, that `def _handle_resault(...)` is at
**line 425** of `prtouch_v3_wrapper.py` — the recovered chain in
`workflow_findings_2026-05-28.md:241-247` records exactly this (`source def 0x1a9=L425`).

### 3.7 `func_0x0003ac20(iStack_20, iStack_1c)` (L55) — the computed tail-call

This is the landmark the whole chapter exists for.

```c
code_r0x000420dc:
    uVar2 = func_0x0003ac20(iStack_20,iStack_1c);
    return uVar2;
```

> `FUN_00041f84@00041f84.c:54-56`

Every successful path through the wrapper converges on `code_r0x000420dc:` and does one
thing: call `func_0x0003ac20(iStack_20, iStack_1c)` and return its value unchanged. The
two slots the entire wrapper laboured to fill — `iStack_20` (= `self`) and `iStack_1c`
(= `params`) — are passed straight through. This is the **`__pyx_pf` implementation
hand-off**: the wrapper's job is done, control passes to the real body.

Notice the *form* of the callee: `func_0x0003ac20`, **not** `FUN_0003ac20`. Ghidra writes
`func_0x...` when it computed a call target but never analyzed it as a function — here the
wrapper loaded the impl's address (Cython stores it as a constant) and branched to it
indirectly, and Ghidra rendered that as a call to a bare address. **`func_0x0003ac20` is
the door.** RE 301 §2 ¶7 spotted that this door exists and named it a landmark; it
explicitly deferred walking through it to Volume 401. We are at the threshold now: §7
opens it.

(All four registry forms of the impl thread — `func_0x0003ac20`, `FUN_0003ac20`,
`0x0003ac20`, `0x3ac20` — name the same object. The wrapper calls it as
`func_0x0003ac20`; once we define a function there, it becomes `FUN_0003ac20`.)

---

## 4. Why the decompiler left it as `func_0x...` — and what that costs you

A normal call site, `FUN_00026680(...)`, links two pieces of analysis: Ghidra found a
function at `0x00026680` *and* found a call to it, so it shows you a named call and you
can click through. A computed call, `func_0x0003ac20(...)`, links only one: Ghidra
resolved *what address* is being called, but never created a function object at that
address, so:

1. there is **no decompilation** of `0x0003ac20` anywhere in your dump — you cannot click
   through, because there is nothing to click to;
2. the impl is **absent from any function-list dump**, so a name-recovery pass keyed on
   xrefs (RE 301) or a callee-walk that only follows *known* functions will silently miss
   it; and
3. the wrapper's data flow **dead-ends** at the call — you have proven `self` and `params`
   go *in*, but the body that uses them is off-screen.

The cost, then, is that the most interesting code — the actual `_handle_resault` body
that unpacks the MCU `ticks`/`datas`/`espds` streams (per
`workflow_findings_2026-05-28.md:255-269`) — is invisible until you tell the tool the
function is there. That is a one-command fix, and it is the same command that produced
*this* wrapper dump (recall the `(depth 2)` header in §2).

---

## 5. Diagram — the control flow of `FUN_00041f84`

```mermaid
flowchart TB
    START["entry FUN_00041f84(param_1=self-or-module,<br/>param_2=args tuple, param_3=kwargs dict)"]
    OBSIZE["L12  iVar3 = *(param_2 + 8)<br/><i>= ob_size = len(args)</i><br/>L13-14 zero iStack_20, iStack_1c"]
    KW0{"L15  param_3 == 0 ?<br/><i>(no kwargs dict)</i>"}

    POS2{"L16  iVar3 == 2 ?"}
    FASTPOS["L17-18  iStack_20 = *(param_2+0xc)  = args[0]<br/>iStack_1c = *(param_2+0x10) = args[1]"]

    MIXED["L26-36  take positionals first:<br/>iVar3==1 -> iStack_20=args[0]<br/>iVar3==2 -> iStack_1c=args[1], then args[0]<br/>iVar3==0 -> none ; iVar3&gt;2 -> error"]
    DSIZE["L37  iVar1 = PyDict_Size(param_3)"]
    KWFETCH["L39  iStack_20 = _PyDict_GetItem_KnownHash(param_3, DAT_0015d314/self, hash@+0xc)<br/>L43  iStack_1c = _PyDict_GetItem_KnownHash(param_3, DAT_0015d348/params, hash@+0xc)<br/><i>decrement iVar1 per kwarg consumed</i>"]

    VALID{"L52  iVar1 &lt; 1 ?<br/>OR  L53 FUN_0002b674(param_3, 0x155da8/kwtable,<br/>&iStack_20, iVar3, '_handle_resault') &gt;= 0 ?"}

    HANDOFF["code_r0x000420dc (L54-56)<br/><b>uVar2 = func_0x0003ac20(iStack_20, iStack_1c)</b><br/><i>COMPUTED TAIL-CALL into the __pyx_pf impl</i><br/>return uVar2"]

    IMPL["FUN_0003ac20  =  __pyx_pf__handle_resault<br/>def _handle_resault(self, params): ...  (5595 lines)"]

    ERR["code_r0x000420ec / 0x49xx codes<br/>FUN_00026680 __Pyx_RaiseArgtupleInvalid<br/>then code_r0x000420a4:<br/>FUN_00028ae4 __Pyx_AddTraceback(qualname, code, 0x1a9=L425, file)<br/>return 0"]

    START --> OBSIZE --> KW0
    KW0 -- "yes (positional only)" --> POS2
    POS2 -- "yes" --> FASTPOS --> HANDOFF
    POS2 -- "no (wrong count)" --> ERR
    KW0 -- "no (kwargs present)" --> MIXED --> DSIZE --> KWFETCH --> VALID
    VALID -- "yes" --> HANDOFF
    VALID -- "no (leftover/unexpected kwargs)" --> ERR
    HANDOFF --> IMPL
```

The shape to memorize: **read `ob_size` → branch on positional count → (positional reads
at `+0xc`/`+0x10` | keyword `_PyDict_GetItem_KnownHash` by interned key) → count-validate
→ one computed tail-call → impl.** Every two-argument `__pyx_pw` wrapper in the module is
this graph with different keys and a different `func_0x...` target.

---

## 6. The impl is real — confirm before you chase

Before running any tool, confirm the target is a plausible function entry and not, say, a
data address Ghidra mis-resolved. Two cheap checks, both from files already on disk:

```text
$ head -5 evidence/2026-05-28_handle_resault_impl/FUN_0003ac20@0003ac20.c
/* FUN_0003ac20 @ 0003ac20 (depth 2) */

undefined * FUN_0003ac20(undefined4 param_1,int param_2)

{
$ wc -l evidence/2026-05-28_handle_resault_impl/FUN_0003ac20@0003ac20.c
5595 evidence/2026-05-28_handle_resault_impl/FUN_0003ac20@0003ac20.c
```

Two confirmations fall out, and they are the golden-rule pair (two independent sources
agree):

1. **The arity matches.** The impl's signature is `FUN_0003ac20(undefined4 param_1, int
   param_2)` — **two** parameters, exactly the `(iStack_20, iStack_1c)` = `(self,
   params)` the wrapper passes at L55. A `__pyx_pf` impl takes the *unpacked* args, so its
   arg count must equal the wrapper's slot count. It does. (Contrast the *wrapper's* own
   3-arg `(param_1, param_2, param_3)` raw-CPython shape — the impl drops the args/kwargs
   tuples because the wrapper already unpacked them.)
2. **It is a substantial body, not a stub.** 5,595 lines — consistent with
   `workflow_findings_2026-05-28.md:245-246` ("189 KB / 5595 lines") and with the
   deliverable's identification of `FUN_0003ac20` as the `PrtouchApax._handle_resault`
   impl reached via `PyMethodDef 0x1559f4 → pw FUN_00041f84 → computed-call pf body`
   (`deliverables/prtouch_v3.md:681-682`).

Now chase it.

---

## 7. Walk through the door — `DecompileFuncAddr.java`

The whole reason `func_0x0003ac20` had no decompilation is that **no function object
exists at `0x0003ac20`**. The fix is to create one and decompile it. Here is the script
that does it, `ghidra_scripts/DecompileFuncAddr.java`, header and core verbatim:

```java
// Decompile one or more functions BY RAW ENTRY ADDRESS (plus their callees,
// depth-limited). Defines a function at the address if Ghidra didn't already,
// so it works for computed-call targets that show up as `func_0xXXXXXXXX`
// (e.g. a Cython __pyx_pf_ implementation tail-called by its __pyx_pw_ wrapper).
//
// Args: <outDir> <depth> <hexAddr...>   (Ghidra addresses, no 0x)
```

> `ghidra_scripts/DecompileFuncAddr.java:1-6`

That comment is not decoration — it states the exact use case: a Cython `__pyx_pf_`
implementation tail-called by its `__pyx_pw_` wrapper, showing up as `func_0xXXXXXXXX`.
The body that performs the trick is the `run()` method:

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

> `ghidra_scripts/DecompileFuncAddr.java:47-66`

Three lines are load-bearing, and each maps to a fact about the target:

- **`long entry = Long.parseLong(args[i], 16) & ~1L;` (L58) — clear the ARM Thumb bit.**
  The `.so` is ARM, and ARM stores a function's address with bit 0 set to mean "this code
  is Thumb." A computed target like `0x0003ac21` (odd) is really the function at
  `0x0003ac20` running in Thumb mode. `& ~1L` strips that bit so the address is the true
  entry. For `0x3ac20` (already even) it is a no-op — but it is *why* you can paste either
  the even or the Thumb-tagged form. (Off ARM, this masking is unnecessary; see §8.)
- **`Function f = ... getFunctionAt(fa); if (f == null) { f = createFunction(fa, null); }`
  (L60–L61) — define the function if it isn't one yet.** This is the exact move that
  surfaces a `func_0x...` target: `getFunctionAt` returns null (Ghidra never made a
  function here), so `createFunction(fa, null)` carves one out from scratch (the `null`
  lets Ghidra name it `FUN_<addr>`). After this line, the address that the wrapper called
  as `func_0x0003ac20` *is* a function — and so decompilable.
- **`dump(f, depth);` (L63)** — decompile it and, recursively to `depth` levels, its
  callees. The same `createFunction(t, null)` trick is applied to *each* computed callee
  inside `dump` (L41: `if (cf == null) { try { cf = createFunction(t, null); } catch
  (Exception e) {} }`), so an impl that itself makes computed calls keeps unfolding.

`DecompileOptions.setMaxPayloadMBytes(512)` (L54) raises Ghidra's response-buffer ceiling
— the same precaution Chapter 1 noted for the 32k-line `cmd_BED_MESH_CALIBRATE`, needed
because these impls are large.

**The exact invocation** that produced the impl dump (matching the recovered chain in
`workflow_findings_2026-05-28.md:245-246`, "`DecompileFuncAddr.java … 2 3ac20`") is, in
the headless form this workspace uses:

```text
ghidra_scripts/DecompileFuncAddr.java  <outDir>=evidence/2026-05-28_handle_resault_impl  <depth>=2  <hexAddr>=3ac20
```

i.e. argument 0 is the output directory, argument 1 is the recursion depth (`2`), and
argument 2 is the impl address with **no `0x` prefix and the Ghidra rebase already
applied** (`3ac20` — and note `getDefaultAddressSpace().getAddress(entry)` interprets it
in Ghidra's space, the same `+0x10000`-rebased space RE 301 §7 warned about; the file
lands as `FUN_0003ac20@0003ac20.c`, the `(depth 2)` header proving the depth argument).
Run it and you have the 5,595-line body §6 confirmed — the hidden impl, now visible.

---

## 8. Recreate-anywhere recipe

The toolchain (Cython/CPython, ARM PIE, Ghidra) fixes the *specific* idioms; the move is
general. To follow a computed call to a hidden implementation on any target:

1. **Recognize the wrapper shape.** A thin function whose body is: read a length/count,
   branch on it, fetch arguments (from a tuple/array positionally or a map by key),
   validate, then make one trailing call passing the gathered arguments through. In
   CPython/Cython that's `__pyx_pw`; in other runtimes it's a marshalling thunk, a trampoline,
   or a vtable forwarder — same skeleton.
2. **Read the count and the slots.** Find where the wrapper reads the argument count
   (`ob_size` at `+8` here), where it reads positional slots (`+0xc`/`+0x10` = the array),
   and where it falls back to a keyed lookup (`_PyDict_GetItem_KnownHash` by interned key).
   The number of distinct destination slots *is* the implementation's arity.
3. **Spot the computed call.** It renders as `func_0x...` (Ghidra) / `(*sub_...)` or an
   indirect `call`/`blx`/`jmp reg` (IDA/raw disasm) / a call through a register or table
   slot. The tell is that the target has **no function** at it and **no decompilation**.
4. **Confirm the target is a real entry.** Check arity consistency (impl arity == wrapper
   slot count), and that the bytes there look like a prologue, not data.
5. **Define a function at the target, then decompile it.** Ghidra: `createFunction(addr,
   null)` (this script). IDA: `MakeFunction(ea)` / `ida_funcs.add_func(ea)`. Binary Ninja:
   `bv.create_user_function(addr)`. radare2: `af @ addr`. All do the same thing — promote
   an address to a function so the decompiler will emit it.
6. **Mind the architecture quirks.** ARM: clear the Thumb bit (`& ~1`) before defining.
   MIPS: watch the `+1` microMIPS bit analog. Everywhere: apply the tool's rebase/load
   bias so the address is in the same space the call site used.
7. **Recurse if needed.** If the impl itself makes computed calls, apply the same
   create-and-decompile at depth (the script's `dump(f, depth-1)` loop).

What changes off-target: a non-PIE native binary often resolves the call directly (the
target *is* a named function — no `func_0x...`), so step 5 is unnecessary; a virtual
dispatch (`this->vtable[n]()`) needs you to recover the vtable first (RE 301's table-
reading) before the target address is even known; a JIT or interpreter loop may compute
the target at *runtime*, in which case static definition is impossible and you fall back
to a dynamic trace (Volume PhD).

---

## 9. Pitfalls

- **Reading the wrapper as the implementation.** A 63-line function that "takes self and
  params" *looks* like the method — but it only *parses* arguments and forwards them. The
  real `_handle_resault` is the 5,595-line `FUN_0003ac20`. Symptom: you conclude the
  method "does almost nothing." Fix: a wrapper that ends in a single
  `return <call>(slots…)` is a `__pyx_pw` wrapper; the body is at the call target.

- **Treating `func_0x...` as a missing/external symbol.** It is *not* an unresolved import
  (those keep their `.dynsym` name, e.g. `_PyDict_GetItem_KnownHash`). `func_0x0003ac20`
  is an address *inside this module* that Ghidra simply never made a function. Symptom:
  you go hunting for it in `.dynsym` and find nothing. Fix: define a function there (§7).

- **Forgetting the Thumb bit on ARM.** If you paste an odd computed address (`…ac21`)
  straight into `createFunction`, Ghidra will refuse or carve a misaligned, garbage
  function. Symptom: decompile fails or emits nonsense from the first byte. Fix: mask
  `& ~1` first — which is exactly why L58 does it for you.

- **Pasting the un-rebased address.** The impl is `0x3ac20` *in Ghidra's space*. If you
  ever derived the target from raw ELF math you'd be off by the `+0x10000` rebase (RE 301
  §7). Symptom: `createFunction` lands in the middle of another function or in data. Fix:
  know which address space your number is in before you create.

- **Trusting the `iVar3` slot's identity end to end.** `iVar3` is `len(args)` at L12 but
  is *reassigned* to `FUN_0002b674`'s return value at L53. Symptom: "but `iVar3` was the
  count!" Fix: track the *value* (Chapter 1 §10's slot-reuse rule), not the slot name.

- **Mistaking `0x1a9` for a runtime value.** It is a *compile-time* constant: the source
  line of the `def`. Symptom: you look for where `0x1a9` is computed. Fix: it isn't
  computed — Cython baked the `def` line (425) into the traceback call. It tells you where
  in the `.py` the method lives, nothing more.

---

## 10. Exercise

You have `evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c` (the wrapper),
`ghidra_scripts/DecompileFuncAddr.java`, and the impl dump
`evidence/2026-05-28_handle_resault_impl/FUN_0003ac20@0003ac20.c`.

1. **Read the wrapper end to end and write the Python signature it implements.** From the
   two destination slots (§3.2/§3.4) and the recovered keys (`DAT_0015d314 → self`,
   `DAT_0015d348 → params`), state the `def` line. *Checkable result:*
   `def _handle_resault(self, params):`.

2. **Write a 4-line pseudocode of its argument dispatch.** Capture: read
   `n = len(args)`; if no kwargs and `n == 2`, take both positionally; else take the
   positionals you have and fetch the rest from `kwargs` by interned key (`self`,
   `params`); validate the count; tail-call the impl. *Checkable result:* your four lines
   correspond to L12, L15-36, L37-53, L54-56 respectively.

3. **Identify the computed-call target address and give the exact invocation to
   decompile it.** Read L55 to get the target; then, using `DecompileFuncAddr.java:49-63`,
   give the three arguments you'd pass. *Checkable result:* target is `0x0003ac20`;
   invocation is `<outDir> <depth=2> <hexAddr=3ac20>` (e.g.
   `evidence/2026-05-28_handle_resault_impl 2 3ac20`) — no `0x`, Ghidra-rebased address,
   and the script's L58 will mask any Thumb bit, L60-61 will `createFunction` at the
   target, L63 will dump it. Confirm the resulting file's header reads `(depth 2)` and the
   signature is the 2-arg `(self, params)` shape.

4. **State what `0x1a9` in the epilogue tells you about the source.** Read L60. *Checkable
   result:* `0x1a9 = 425` is the line number of `def _handle_resault` in
   `klippy/extras/prtouch_v3_wrapper.py` (the `__Pyx_AddTraceback` source-line argument) —
   matching `workflow_findings_2026-05-28.md:241-247`.

5. **Generalize.** Take any wrapper/trampoline in a binary on your own machine (compile a
   small Cython module at `-O2`, or grab a stripped `.so`), find a forwarding call whose
   target your tool left undefined, and define-then-decompile it with your tool's
   equivalent of `createFunction` (§8 step 5). Argue why the arity of the target must
   equal the count of distinct argument slots the wrapper fills.

> **Checkpoint:** you can read a `__pyx_pw` argument-unpacking wrapper as a machine —
> count from `ob_size`, positional reads vs `_PyDict_GetItem_KnownHash` keyword fetches,
> the count validation — and you can recognize the computed tail-call `func_0x...` for
> what it is: the entrance to the hidden `__pyx_pf` implementation. More than recognize
> it: you can *open* it, with the one Ghidra move (`createFunction` + Thumb-bit mask) that
> turns a bare address into a 5,595-line body. RE 301 stood at this door and named it;
> you just walked through. Next: reading the body on the other side.
