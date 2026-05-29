# RE 401 · Chapter 6 — Branch Dispatch and Guard Idioms

> **Objective.** After this chapter you can look at compiled control flow and read back
> the *original conditional* — not just "there's a branch here," but the **exact
> comparison operator and operand order**. You will recognize three idioms on sight: a
> **cascade of integer `==` comparisons** (the compiled form of `if mode == 0 / 1 / 2`),
> a **truthiness gate** (`__Pyx_PyObject_IsTrue` after an attribute fetch — `if self.flag:`),
> and an **exact-type check** (`Py_IS_TYPE(obj, &PyXxx_Type)` — `type(x) is Xxx`, *not*
> `isinstance`). And you will internalize the discipline that keeps you from getting the
> operator backwards — because in this very project, two first-pass readings flipped one,
> and the binary caught both.

---

## 1. Concept

By Chapter 1 you can fix a giant function's frame; by the chapters between, you can
navigate its body by landmarks and read named attribute accesses. But landmarks tell you
*where* the algorithm makes a decision — they do not tell you *what* the decision is. A
spec is wrong if it says `if x > 0` when the binary says `if x < 0`. At 401 scale, the
single most common way a faithful-looking spec turns out *unfaithful* is a **flipped
comparison operator** or an **exact-vs-subtype confusion** — and both are invisible
unless you read the actual comparison primitive, not the surrounding prose.

The transferable principle: **control flow compiles to a small alphabet of recognizable
shapes, and each shape pins one original conditional exactly.** Learn the alphabet and
you stop guessing:

- A run of **integer-equality comparisons against successive constants** (`== 0`, then
  `== 1`, then `== 2`, …) is **mode dispatch** — the compiled form of a Python
  `if mode == 0: … elif mode == 1: …` chain (or a dict/jump dispatch). The constants
  *are* the mode values; the order *is* the source order.
- A **truthiness conversion** of a value that was just fetched off an object
  (`IsTrue(obj.attr)`) is `if obj.attr:` — a boolean gate on an attribute. The trap:
  `IsTrue` is **`bool(x)`**, not **`len(x)`** — a different primitive that happens to
  also "test a container" but means something else.
- An **exact-type pointer-equality check** (`Py_IS_TYPE(obj, &PyDict_Type)`) is
  `type(obj) is dict` — an **exact** type test. The trap: it is **not** `isinstance`;
  it does no subclass walk, so a `dict` subclass would take the *other* branch.
- A **numeric comparison against a domain threshold** (`temp < min_extrude_temp`) is a
  real precondition. The trap: which side of the `<` is which, and whether it's `<`,
  `<=`, `==`, or `>`.

Each of these is decided by **one primitive call or one comparison opcode**. Read *that*,
verbatim, and the operator is no longer a guess — it is a fact you can cite. Summaries
go wrong precisely here, because prose blurs `<` into "checks the temperature" and `is`
into "checks the type." This chapter teaches you to refuse the blur.

---

## 2. The four primitives you must be able to read

In a Cython-compiled CPython module on ARM, the four idioms above bottom out in four
recognizable primitives. Three are runtime helpers whose names we recovered (RE 301,
Chapter 4) and **verified by decompiling each helper body**; one is a bare CPython API
that survives in `.dynsym`. Here is the legend, as recorded in the extraction harness's
own reading guide — trust these because each was checked against the helper's body, not
guessed from call pattern:

```text
  __Pyx_PyObject_IsTrue(x)            = bool(x)          (truthiness, NOT len)
  Py_IS_TYPE(obj->type, &PyXxx_Type)  = type(obj) is Xxx (EXACT type, not isinstance)
  PyErr_GivenExceptionMatches(e, t)   = isinstance-style exception match
  PyNumber_Add/Subtract/Multiply/TrueDivide/Remainder/Power/Negative = + - * / % ** -x
```

> Source: `scratch/apax_extract_workflow.js:34-36` (the `LEGEND` injected into every
> extraction agent; lines 34, 35 are the two reproduced above plus context).

Two of those one-liners are the entire thesis of this chapter, and the comments — *"NOT
len"*, *"EXACT type, not isinstance"* — are there because each was a live trap. The
remaining primitive is `PyObject_RichCompare(a, b, op)`, the CPython entry point for
every `< <= == != > >=`. Its third argument is the **operator selector**, and you must
know the table cold, because it *is* the operator:

| `op` value | macro | Python operator |
|---|---|---|
| 0 | `Py_LT` | `a < b` |
| 1 | `Py_LE` | `a <= b` |
| 2 | `Py_EQ` | `a == b` |
| 3 | `Py_NE` | `a != b` |
| 4 | `Py_GT` | `a > b` |
| 5 | `Py_GE` | `a >= b` |

When you see `PyObject_RichCompare(x, y, 0)` you do not write "compares x and y." You
write `x < y`. The `0` is not noise — it is the operator.

These three helper names are not folklore; they were each decompiled and confirmed. The
thunk table records the verdict and, crucially, the *rejected* first guess:

```text
00027688	Py_IS_TYPE	CONFIRMED	RETRY_FUN_00027688	return (a==b). Exact-type pointer equality, called as Py_IS_TYPE(obj->ob_type, &PyXxx_Type). NOT PyObject_IsInstance (no subclass walk). 135 calls.
00026a6c	__Pyx_PyObject_IsTrue	CONFIRMED	RETRY_FUN_00026a6c	True->1,False/None->0/1 fast, else PyObject_IsTrue. Truthiness test. NOT PyObject_Length. 32 calls.
```

> Source: `evidence/2026-05-28_plt_thunks.tsv:24,30`. Header (`:3-8`): *"every entry below
> was decompiled directly … each name here is verified against the actual function body,
> not inferred from call pattern."*

Read those two rows slowly. `FUN_00027688` was a *candidate* for `PyObject_IsInstance`
and is in fact `Py_IS_TYPE` — "**no subclass walk**." `FUN_00026a6c` was a candidate for
`PyObject_Length` and is in fact `__Pyx_PyObject_IsTrue` — "**NOT PyObject_Length**." The
earlier deliverable still carries the superseded guesses (`prtouch_v3.md:470` lists
`FUN_00027688 → PyObject_IsInstance`; `:476` lists `FUN_00026a6c → PyObject_Length`) —
which is exactly why the thunk TSV was produced: to replace inference with a decompiled
verdict. **The whole chapter is about not stopping at the first plausible name.**

---

## 3. The equality-comparison helper, read to the operator

Before we read the dispatch ladder, we have to read the *thing the ladder is built from*.
In `cmd_AUTO_APAX` the integer-equality comparisons are not raw `==` opcodes — Cython
routes small-int equality through a helper, `FUN_00029ee4`, and that helper is short
enough to show whole. This is the lever for the entire chapter: if you can read this 40-
line function, you can read every dispatch built on it.

```c
/* FUN_00029ee4 @ 00029ee4 */

undefined4 FUN_00029ee4(int param_1,int param_2,undefined4 param_3)

{
  uint extraout_r2;
  int extraout_r2_00;
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  
  if (param_1 != param_2) {
    uVar2 = *(undefined4 *)(param_1 + 4);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyLong_Type,param_3,&PyLong_Type,param_1,&PyLong_Type);
    if (iVar1 == 0) {
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyFloat_Type);
      if (iVar1 == 0) {
        uVar2 = PyObject_RichCompare(param_1,param_2,2);
        return uVar2;
      }
      if (*(double *)(param_1 + 8) != (double)(longlong)extraout_r2_00) goto LAB_00029f58;
    }
    else {
      if (extraout_r2 == 0) {
        bVar3 = *(int *)(param_1 + 8) == 0;
      }
      else {
        if (*(int *)(param_1 + 8) != 1) goto LAB_00029f58;
        bVar3 = extraout_r2 == *(ushort *)(param_1 + 0xc);
      }
      if (!bVar3) {
LAB_00029f58:
        iVar1 = 0x284;
        goto LAB_00029efc;
      }
    }
  }
  iVar1 = 0x2a0;
LAB_00029efc:
  uVar2 = *(undefined4 *)((int)&__DT_PLTGOT + iVar1);
  FUN_00027a8c/*=Py_INCREF*/(uVar2);
  return uVar2;
}
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00029ee4@00029ee4.c:1-43`
> (the function in full, untouched).

Walk it as a sequence of landmarks — this is what "reading to the operator" looks like:

1. **The signature `(param_1, param_2, param_3)`** where the body never compares against a
   third operand: `param_3` is a *flag* (intern/known-hash hint), not data. The real
   comparison is `param_1` vs `param_2`. This is the shape of a binary comparison helper:
   two operands, one mode flag.
2. **`if (param_1 != param_2)`** (pointer identity) is the fast path: if the two
   `PyObject*` are *the same object*, skip straight to the "equal" result. Pointer
   inequality only means *not the same object*, so the slow path follows.
3. **`FUN_00027688/*=Py_IS_TYPE*/(uVar2, &PyLong_Type, …)`** — note the helper appears with
   *six* arguments here. That is Ghidra mis-recovering the arg count; the LEGEND warns of
   exactly this (`apax_extract_workflow.js:44`: *"Ghidra may mis-recover arg counts on the
   helpers … trust the helper SEMANTICS"*). Read it as `Py_IS_TYPE(uVar2, &PyLong_Type)` —
   "is the left operand exactly an `int`?" When yes, it does a raw C integer compare
   (`*(int *)(param_1 + 8) == 0`, the boxed `ob_digit`); when it's a `float`, a `double`
   compare; otherwise it falls back to the general path.
4. **The fallback `PyObject_RichCompare(param_1, param_2, 2)`.** Here is the payoff. The
   `2` is `Py_EQ`. So when the operands are *not* both small ints, this helper computes
   `param_1 == param_2` — and the fast integer paths above are just optimized
   special-cases of that same `==`. **`FUN_00029ee4(a, b, flag)` is `a == b`.** Full stop.
5. **The two return constants `0x2a0` and `0x284`** index `&__DT_PLTGOT` to fetch the
   interned `Py_True` / `Py_False` singletons (then `Py_INCREF` one). So the helper returns
   a *boxed Python bool* — which the caller must convert to a C truth value with
   `__Pyx_PyObject_IsTrue`. That two-step — *compute `==` into a bool, then `IsTrue` the
   bool* — is the fingerprint of every dispatch arm in the next section.

You have now read an equality test all the way down to its operator (`Py_EQ`, via the
`RichCompare(…, 2)` at the helper's heart) without trusting a single summary. Every
`FUN_00029ee4(value, K, n)` call site in `cmd_AUTO_APAX` is therefore `value == K`, and
`n` is just which interned-constant `K` is. Hold that.

---

## 4. Worked example A — the RUN_TYPE dispatch ladder

`cmd_AUTO_APAX` (the pressure-advance tuner, `FUN_0011a248`, 27,874 lines) takes a gcode
parameter `RUN_TYPE` and dispatches on it. The embedded help string and the workflow
record pin the meaning:

> `RUN_TYPE` (CONFIRMED, embedded help string): 0=stop, 1=run E-only before print,
> 2=run XYZE before print, 3=adjust during printing. Dispatch via EQ comparisons
> (L1308/2640/5172/5262).

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:17-18`.

Four EQ comparisons, four `RUN_TYPE` values. Now read the comparisons themselves, in
order, and confirm each constant. First, `RUN_TYPE == 0` (the "stop" arm), at L1305-1308:

```c
                                            else if (iVar9 == 0) {
LAB_0011acd4:
                                              local_54 = (undefined4 *)
                                                         FUN_00029ee4(puVar23,DAT_0015cc98,0);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:1305-1308`.

The `iVar9 == 0` at L1305 is an *inner* C branch; the *Python-level* comparison is the
`FUN_00029ee4(puVar23, DAT_0015cc98, 0)` at L1308. By §3, that reads `puVar23 == DAT_0015cc98`.
What is `DAT_0015cc98`? It is the integer `default` value the arg-parser stored for
`RUN_TYPE` — you can see it being installed into the `get_int` kwargs dict earlier in the
same function:

```c
      iVar9 = PyDict_SetItem(puVar8,DAT_0015d13c/*=default*/,DAT_0015cc98);
```

> Source: `…/FUN_0011a248@0011a248.c:196`.

`DAT_0015cc98` is paired with the key `"default"` for the `RUN_TYPE` `get_int` call, i.e.
the default is the small int **`0`**. So L1308 is `RUN_TYPE == 0` — the "stop" arm. (And
the very next chapter's worked example, the `STATE` gate in §6, uses *this exact same
constant* `DAT_0015cc98` as its `default`, which is how we know that default is `0` there
too.)

Now the `== 1` and `== 2` arms — note the constant *changes*, and so does the third
argument to the helper (it carries the interned operand):

```c
                                                    local_48 = (undefined4 *)
                                                               FUN_00029ee4(puVar23,puVar18,1);
```

> Source: `…/FUN_0011a248@0011a248.c:5171-5172` (the `== 1` / E-only arm; `puVar18` was
> just loaded from `DAT_0015ccc4` at L5162-5164).

```c
                                                          local_48 = (undefined4 *)
                                                                     FUN_00029ee4(puVar23,
                                                  DAT_0015d0b4,2);
```

> Source: `…/FUN_0011a248@0011a248.c:5261-5263` (the `== 2` / XYZE arm).

The pattern is now unmistakable. The same left operand `puVar23` (the parsed `RUN_TYPE`
int) is compared for equality against a *sequence of constants* — `DAT_0015cc98` (=0),
then the interned `1` (`DAT_0015ccc4`), then `DAT_0015d0b4` (=2) — each via the
`== `-helper from §3, each followed downstream by an `IsTrue` to branch. **That is an
integer-equality dispatch ladder**: the decompiled form of

```python
if   RUN_TYPE == 0:   # stop                  (L1308)
    ...
elif RUN_TYPE == 1:   # run E-only before print   (L5172)
    ...
elif RUN_TYPE == 2:   # run XYZE before print      (L5262)
    ...
elif RUN_TYPE == 3:   # adjust during printing     (the 4th EQ, L2640)
    ...
```

Three things make this reading *defensible*, not impressionistic:

- **The operator is `==`, proven at the primitive** (§3's `RichCompare(…, 2)`), not
  assumed from "it's a dispatch so probably equality."
- **The constants are recovered**, not guessed: `DAT_0015cc98 = 0` is pinned by its role
  as the `RUN_TYPE` default (L196), and the arm meanings come from the embedded help
  string (workflow_findings L17-18) — two independent sources agreeing, per the golden
  rule.
- **The arm order matches the source order** of the EQ call sites (L1308 < L2640 < L5172
  < L5262 in the cited list), so `0/1/2/3` map to stop/adjust/E-only/XYZE in *decomp*
  order — and you would re-sort to source-line order before asserting the `elif` chain's
  textual sequence. (The cited line list is not monotonic by value; that is a reminder
  that *decomp* line order is emission order, not necessarily Python source order — see
  §8.)

---

## 5. Worked example B — the exact-type check (`type(x) is dict`)

Now the second idiom, on the pressure-advance result handler. The `_handle_resault`
implementation body (`FUN_0003ac20`, the `__pyx_pf` impl reached by the wrapper you met
in RE 301 Chapter 3) opens by deciding *how to read its argument* — and the decision is
an **exact-type** test:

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

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:39-47`.

Read the landmarks:

1. **`Py_IS_TYPE(*(param_2 + 4), &PyDict_Type)`** at L41. `param_2 + 4` is the `ob_type`
   slot of the argument object; comparing it for *pointer equality* against `&PyDict_Type`
   asks **"is `type(arg)` exactly `dict`?"** Per the verified thunk (`plt_thunks.tsv:24`,
   "no subclass walk"), this is `type(arg) is dict`, **not** `isinstance(arg, dict)`. A
   `collections.OrderedDict` or any `dict` subclass would compare *unequal* and take the
   `iVar2 == 0` branch.
2. **The two arms encode "kwargs dict vs positional."** When the type is *not* exactly
   `dict` (`iVar2 == 0`), the code does `PyObject_GetItem(param_2, "ch")` — subscript the
   argument by the key `"ch"`. When it *is* exactly `dict`, it calls `FUN_00029448()` (a
   fast known-dict accessor). This is Cython's standard `params['ch']` lowering: it
   special-cases the exact-`dict` fast path and falls back to the general `__getitem__`
   for anything else.
3. **The same check repeats per key**, immediately below, for the next field:

```c
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    local_54 = PyObject_GetItem(param_2,DAT_0015e120/*=len*/);
  }
  else {
    local_54 = FUN_00029448();
  }
```

> Source: `…/FUN_0003ac20@0003ac20.c:70-76`.

So `_handle_resault` reads `params['ch']` (L43) and `params['len']` (L72), each guarded by
the exact-dict fast path. The *recovered* spec of the handler (workflow_findings L257-259)
confirms the read: `ch = params['ch']`, then the unzip of `ticks`/`datas`/`espds`.

Why this matters for fidelity: if you'd glossed `Py_IS_TYPE` as `isinstance`, your spec
would say "accepts any mapping." The binary says "fast-paths exactly `dict`, falls back
to general subscript otherwise" — a different and more precise statement, and the kind of
difference that bites when you re-implement against a `Mapping` that isn't a `dict`.

---

## 6. Worked example C — the guard with an operator, and the one that was corrected

Two numeric guards, side by side, are the heart of why this chapter exists.

### 6.1 The heat guard — read the operator, don't infer it

Still in `cmd_AUTO_APAX`: before running a pressure-advance pass, the firmware checks the
nozzle is hot enough to extrude. The workflow record states the guard:

> Heat guard (CONFIRMED): for RUN_TYPE>=1, if `NOZ_TEMP < extruder.heater.min_extrude_temp`
> take the heat-wait branch (L2545).

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:27`.

Read it from the decomp, in two pieces. First the two operands are fetched. `NOZ_TEMP`
(the requested nozzle temperature from the gcode args) is in `puVar25` by this point;
`min_extrude_temp` is fetched off the heater object right here:

```c
                                                      else {
                                                        local_50 = (undefined4 *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,
                                                  DAT_0015ee18/*=min_extrude_temp*/);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:2495-2498`.
> (`NOZ_TEMP` is the recovered name `DAT_0015ee14`, fetched/used at L2233 and L2282 a few
> hundred lines above, in the same call-build prologue.)

`__Pyx_GetAttrStr(local_54, "min_extrude_temp")` → `local_50 = heater.min_extrude_temp`.
Then the comparison:

```c
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined4 *)0x0;
                                                    local_54 = (undefined4 *)
                                                               PyObject_RichCompare
                                                                         (puVar25,local_50,0);
```

> Source: `…/FUN_0011a248@0011a248.c:2541-2546`.

`PyObject_RichCompare(puVar25, local_50, 0)`. The `0` is `Py_LT` (the §2 table). So the
guard is exactly:

```python
if NOZ_TEMP < heater.min_extrude_temp:   # take the heat-wait branch
    ...
```

Note what you did **not** do: you did not write "checks the temperature is high enough"
(which loses the operator), and you did not assume the operand order. You read `puVar25`
as the *left* operand and `local_50` as the *right*, and the op selector `0` as `Py_LT`,
yielding `NOZ_TEMP < min_extrude_temp` — left-to-right, operator pinned. That is the
whole discipline: **the operator and operand order come from the `RichCompare` call, not
from the gist.**

### 6.2 The corrected gate — `STATE == default`, not `STATE < default`

Now the cautionary twin. `cmd_SET_TEMP_NOT_LINEAR` (`FUN_0002e788`) reads three float
coefficients plus a `STATE` parameter and uses `STATE` to choose **preview vs apply**.
The first-pass reading had this as `STATE < default`. It is not. The record corrects it
in plain language:

> Reads `a,b,c` floats + `STATE` (default 0). **Gate is `STATE == default` (Py_EQ,
> hardcoded in helper FUN_00029ee4), NOT `STATE < default`** (CORRECTED). With default 0:
> `STATE==0 → preview` (caches now_comp only), else → apply …

> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:116-118`.

And the decomp shows the *same* `== `-helper from §3, with the *same* `default` constant
`DAT_0015cc98` you met in §4, followed by the `IsTrue` conversion that turns the boxed
bool into a C branch:

```c
            iVar1 = FUN_00029ee4(local_58,DAT_0015cc98,0);
            if (iVar1 == 0) {
              local_60 = 0xcb38;
              local_5c = 0x554;
              /* … null-init / error-cleanup arm … */
              goto LAB_0002f7d4;
            }
            iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
            if (iVar2 < 0) {
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0002e788@0002e788.c:387-402`.

Read it with §3 in hand. `FUN_00029ee4(local_58, DAT_0015cc98, 0)` is `STATE == default`
(the helper's `RichCompare(…, 2)` = `Py_EQ`), producing a boxed bool in `iVar1`. The
`if (iVar1 == 0)` at L388 is *not* the Python comparison — it is the **C null-check** on
the helper's return (did the comparison itself succeed?), the standard Cython error
guard. The actual *truth* of `STATE == default` is then taken by
`__Pyx_PyObject_IsTrue()` at L401 (the bound-into-`r0` boxed bool; Ghidra dropped the arg,
another arg-count miss). So the Python is:

```python
if STATE == default:   # default == 0  → preview (cache now_comp only)
    ...
else:                  # apply: write temp_non_linaer_a/b/c
    ...
```

The trap that produced the original `STATE < default` reading is instructive: an `IsTrue`
gate *looks* like "if something," and if you sketch it as "if STATE is below the default"
without reading the helper, you invent a `<`. The helper says `Py_EQ`. **The operator was
never `<`; it was `==` all along** — and the only way to know is to read `FUN_00029ee4`'s
body (§3) rather than its name.

---

## 7. Diagram — `cmd_AUTO_APAX`'s RUN_TYPE dispatch and heat guard

The control flow you reconstructed in §3–6.1, drawn as the decision graph it really is.
Every edge carries its line cite so the diagram is checkable against the decomp.

```{mermaid}
flowchart TB
    START["cmd_AUTO_APAX(self, gcmd)<br/>RUN_TYPE = gcmd.get_int('RUN_TYPE', default=0)<br/>default const = DAT_0015cc98 (=0), set at L196"]

    START --> D0{"RUN_TYPE == 0 ?<br/>FUN_00029ee4(puVar23, DAT_0015cc98=0, 0)<br/>L1308 — helper == is RichCompare(…,2)=Py_EQ (§3)"}
    D0 -- "True" --> STOP["RUN_TYPE 0: STOP<br/>(no PA pass)"]
    D0 -- "False" --> D3{"RUN_TYPE == 3 ?<br/>4th EQ, L2640"}
    D3 -- "True" --> ADJ["RUN_TYPE 3: adjust DURING printing"]
    D3 -- "False" --> D1{"RUN_TYPE == 1 ?<br/>FUN_00029ee4(puVar23, DAT_0015ccc4=1, 1)<br/>L5172"}
    D1 -- "True" --> EONLY["RUN_TYPE 1: run E-only before print"]
    D1 -- "False" --> D2{"RUN_TYPE == 2 ?<br/>FUN_00029ee4(puVar23, DAT_0015d0b4=2, 2)<br/>L5262"}
    D2 -- "True" --> XYZE["RUN_TYPE 2: run XYZE before print"]

    EONLY --> HG
    XYZE --> HG
    ADJ --> HG

    HG{"HEAT GUARD (RUN_TYPE >= 1)<br/>min_extrude_temp = heater.min_extrude_temp<br/>(__Pyx_GetAttrStr, L2498)<br/>PyObject_RichCompare(NOZ_TEMP, min_extrude_temp, 0)<br/>op 0 = Py_LT  ⇒  NOZ_TEMP < min_extrude_temp  (L2544-2546)"}
    HG -- "True (too cold)" --> WAIT["heat-wait branch:<br/>heat to NOZ_TEMP, then proceed"]
    HG -- "False (hot enough)" --> RUN["proceed with PA pass"]

    classDef op fill:#fff,stroke:#333;
```

The diagram's load-bearing detail is the two operator boxes. The dispatch boxes say
`== ` (because §3 proved the helper is `Py_EQ`); the guard box says `Py_LT` with the
operands in left-to-right order `NOZ_TEMP < min_extrude_temp` (because the `RichCompare`
op selector is `0`). Neither operator is a guess; both are cited to a primitive.

---

## 8. Recreate-anywhere recipe

The *helpers* are Cython-specific; the *idioms* are universal. To recover a conditional's
exact operator on any target:

1. **Find the decision point by landmark** (Ch. 2): a branch right after an attribute
   fetch, a known-method call, or an arg-parse. Don't read everything — read at the fork.
2. **Identify the comparison primitive, then read its operator argument.** In CPython that
   is `PyObject_RichCompare(a, b, op)` — and `op` *is* the operator (0=`<`, 1=`<=`,
   2=`==`, 3=`!=`, 4=`>`, 5=`>=`). In raw machine code it is the **condition code on the
   branch** after a `cmp`/`subs` (`BLT`/`BGE`/`BEQ` on ARM; `jl`/`jge`/`je` on x86) — and
   *that* flag, with the operand order of the `cmp`, gives you `<` vs `>` exactly.
3. **If the comparison goes through a helper, read the helper's body once** (§3). A helper
   named "compare" or "equal" might fold several operators; the only authority is the
   `op`/condition-code at the bottom of it. Verify the name against the body, not the call
   pattern — exactly as `plt_thunks.tsv` did (`PyObject_IsInstance` → actually
   `Py_IS_TYPE`).
4. **Distinguish exact-type from subtype.** Pointer-equality of `ob_type` against a type
   object (`Py_IS_TYPE`, or `obj->ob_type == &T` in C++/COM vtable checks) is `type(x) is
   T`. A subtype walk (`PyObject_IsInstance`, `PyType_IsSubtype`, C++ `dynamic_cast`/RTTI
   walk) is `isinstance`. They differ on subclasses — never conflate them.
5. **Distinguish truthiness from length.** `bool(x)` (`__Pyx_PyObject_IsTrue`,
   `PyObject_IsTrue`) and `len(x)` (`PyObject_Length`, `__pyx_…__len__`) are *different
   calls*. A gate on `bool(x)` is `if x:`; a gate on `len(x)` against 0 is `if len(x):`
   only by coincidence of value — and against any other constant it isn't truthiness at
   all.
6. **Pin every constant in a dispatch ladder.** A ladder of `== K0`, `== K1`, … is mode
   dispatch; recover each `Ki` (interned-constant table, immediate operand, or the default
   it was installed with) so you can name the modes. The *meaning* of each mode then needs
   a second source (a help string, an enum, an upstream analog) — golden rule.
7. **Re-sort by source order before asserting an `if/elif` chain.** Decompiler line order
   is *emission* order, which a jump table or branch-reordering pass can scramble (our
   RUN_TYPE EQ sites are at L1308/2640/5172/5262 — not monotonic by value). Map each arm
   to its constant first; arrange the `elif` chain by what the source most plausibly wrote,
   and flag the order as INFERRED if the decomp can't settle it.

What changes off-target: **native C/C++** has no `RichCompare` — you read the condition
code directly off the branch, which is *more* reliable (the operator is in the
instruction). **Go** compiles `switch` to either a jump table or an `if`-cascade; the
cases are the dispatch constants. **A `match`/`switch` on a non-integer** may compile to a
hash-then-equality ladder — same idiom, the constants are just hashed first. The
exact-vs-subtype trap recurs as `is` vs `isinstance` (Python), `==`-on-`type_info` vs
`dynamic_cast` (C++), and `GetType() ==` vs `is` (C#).

---

## 9. Pitfalls

- **Reading the C null-check as the Python comparison.** After `x = compare_helper(a,b)`,
  the line `if (x == 0)` is almost always *"did the helper fail / return NULL?"*, **not**
  `a == b`. The Python truth is taken one step later by `__Pyx_PyObject_IsTrue`. Symptom:
  you report `STATE == 0` when the gate is really "comparison errored." Fix: the boxed-bool
  → `IsTrue` → branch chain is the real conditional; the intermediate `== 0` is error
  handling (§6.2, L388 vs L401).

- **Inferring the operator from the gist instead of the primitive.** "It waits for heat,
  so it checks temp is high enough" silently invents an operator. The binary's
  `RichCompare(NOZ_TEMP, min_extrude_temp, 0)` says `Py_LT` — `NOZ_TEMP < min_extrude_temp`.
  This is the exact class of error that flipped `STATE == default` to `STATE < default` on
  first pass. Symptom: your spec's `if` runs the *opposite* branch from the firmware. Fix:
  read the `op` selector / condition code, every time.

- **Treating `Py_IS_TYPE` as `isinstance`.** They agree on the common case and diverge on
  subclasses — and the divergence is exactly where a re-implementation breaks. The thunk
  TSV had to *correct* this (`PyObject_IsInstance` → `Py_IS_TYPE`, "no subclass walk",
  `plt_thunks.tsv:24`). Symptom: your port accepts a `dict` subclass the firmware would
  route down the other arm. Fix: pointer-equality of `ob_type` is exact type; a subtype
  walk is `isinstance` — confirm which by reading the helper body.

- **Treating `__Pyx_PyObject_IsTrue` as `len`.** Same superseded-guess trap on the other
  helper (`PyObject_Length` → `__Pyx_PyObject_IsTrue`, "NOT PyObject_Length",
  `plt_thunks.tsv:30`). Symptom: you reconstruct `if len(self.flag) …` where the source is
  `if self.flag:`. Fix: a single-arg truth conversion feeding a branch is `bool()`.

- **Trusting Ghidra's arg count on a helper.** You will see `Py_IS_TYPE(uVar2, &PyLong_Type,
  param_3, &PyLong_Type, …)` (six args) and `__Pyx_PyObject_IsTrue()` (zero args). Both are
  arg-recovery misses (`apax_extract_workflow.js:44`). Symptom: you theorize about phantom
  parameters. Fix: trust the helper's *known semantics* (2-arg type check; 1-arg truth
  test), not Ghidra's signature.

- **Asserting `elif` order from decomp line order.** The EQ sites for RUN_TYPE are not in
  value order in the file. Symptom: you publish "0 then 1 then 2 then 3" when the source
  wrote them in a different sequence. Fix: recover each arm's *constant*, map value→meaning,
  and only then arrange the chain — flagging order as INFERRED if unresolved (§8 step 7).

---

## 10. Exercise

You have `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c`,
`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00029ee4@00029ee4.c`, the
thunk map `evidence/2026-05-28_plt_thunks.tsv`, and the record
`scratch/transcriptions/workflow_findings_2026-05-28.md`.

1. **Reconstruct the heat guard as a Python `if`.** In `FUN_0011a248`, locate the
   `min_extrude_temp` fetch (expect it near L2498, via `__Pyx_GetAttrStr`) and the
   `PyObject_RichCompare(…, …, op)` that follows (expect near L2544-2546). Read the operand
   order and the `op` selector, and write the guard as a single Python `if` line.
   *Checkable result:* `if NOZ_TEMP < heater.min_extrude_temp:` — operands in that order,
   operator `<` (op `0` = `Py_LT`). State, in one sentence, how you know it is `<` and not
   `<=` or `>`.

2. **Prove the dispatch operator from the helper, not the name.** Open `FUN_00029ee4` and
   find the one line that fixes the operator for *all* its callers. *Checkable result:* it
   is the fallback `PyObject_RichCompare(param_1, param_2, 2)` (L18) — `op 2` = `Py_EQ` — so
   every `FUN_00029ee4(a, b, n)` is `a == b`. Then explain why the integer fast paths above
   it (the `Py_IS_TYPE(&PyLong_Type)` arms) do not change the operator.

3. **Find the project's flipped-operator example, and name the discipline that catches it.**
   Using `workflow_findings_2026-05-28.md`, identify one comparison whose **operator was
   read backwards on first pass and later corrected**, quote the correction line, and point
   at the decomp evidence that settles the true operator. *Checkable result:* the
   `cmd_SET_TEMP_NOT_LINEAR` `STATE` gate — "`Gate is STATE == default (Py_EQ …), NOT STATE
   < default` (CORRECTED)" (`workflow_findings:116`) — settled by `FUN_00029ee4`'s
   `RichCompare(…, 2)`=`Py_EQ` (§3) at the call site `FUN_0002e788@0002e788.c:387`. The
   discipline: **read the comparison primitive's operator argument (or the helper's body)
   before writing the operator down** — never infer `<`/`==`/`>` from the surrounding gist.
   (Bonus: find the *second* corrected operator in the same file — the outlier-check
   `min`/`max` inversion at `workflow_findings:91-93` — and argue whether reading the
   primitive would have caught it the same way.)

4. **Generalize to a non-Cython target.** Compile a small C program with an `if (a < b)`
   and a `switch (mode)` at `-O2`, disassemble it, and find (a) the condition code on the
   branch that encodes `<` and (b) the comparison constants of the switch. Argue why, in
   native code, the operator is *easier* to recover than in Cython (it is literally the
   branch's condition flag — no helper to read).

> **Checkpoint:** you can now turn a compiled branch into the *exact* original conditional
> — operator, operand order, and exact-vs-subtype — by reading the comparison primitive
> instead of the gist, and you know the specific traps (`< vs ==`, `is vs isinstance`,
> `bool vs len`, error-null vs Python-truth) that have flipped real readings in this
> project. Next, we read the **loop backbones** and the shared abort/refcount **epilogue**
> — separating the algorithm from the cleanup scaffolding so the work the dispatch's *True*
> arm selects becomes legible through the loop structure that carries it.
