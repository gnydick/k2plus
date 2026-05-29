# RE 401 · Chapter 4 — Boxed Arithmetic: Reading `PyNumber_*` Back Into Operators

> **Objective.** After this chapter you can read a chain of
> `PyNumber_Add` / `PyNumber_Subtract` / `PyNumber_Multiply` / `PyNumber_TrueDivide` /
> `PyNumber_Power` calls on boxed `PyObject*`s and recover the **exact arithmetic
> expression** — every operator, every constant — that the original Python source wrote.
> You will turn a 70-line wall of `PyNumber_*` calls and `DAT_` operands into one line of
> Python (`self.sys_pavl = (a + b) / 2 + self.oft_rest`, clamped at 0), and you will know
> *which constant is which* and how confident you are in each.

---

## 1. Concept

In Chapter 1 you fixed the **frame** of a giant function (boundary, declaration wall,
epilogue) so a line number means something. In Chapters 2–3 you navigated the body by
landmarks (the string-and-call table of contents) and turned that outline into a
line-ordered call graph. This chapter is about reading the **arithmetic** at those
landmarks — because once you find the line that computes the thing you care about, you
still have to recover *what it computes*, and Cython does not make that easy.

Cython does not emit `a + b`. CPython numbers are heap objects, so `a + b` on two Python
floats compiles to a C call into the CPython number protocol:

| Python source | Cython-emitted C call |
|---|---|
| `a + b` | `PyNumber_Add(a_obj, b_obj)` |
| `a - b` | `PyNumber_Subtract(a_obj, b_obj)` |
| `a * b` | `PyNumber_Multiply(a_obj, b_obj)` |
| `x / 2` | `PyNumber_TrueDivide(x_obj, two_obj)` |
| `x % n` | `PyNumber_Remainder(x_obj, n_obj)` |
| `v ** 0.5` | `PyNumber_Power(v_obj, half_obj, None)` |
| `-x` | `PyNumber_Negative(x_obj)` |

That table is not folklore — it is the **LEGEND** the extraction harness injected into
every agent that read this module, verbatim:

```js
  PyFloat_FromDouble / PyLong_From*   = number boxing — note the VALUE, ignore the box
  PyNumber_Add/Subtract/Multiply/TrueDivide/Remainder/Power/Negative = + - * / % ** -x
```

> Source: `scratch/apax_extract_workflow.js:37-38`

Every operand to those calls is a **boxed** `PyObject*`: a small heap object wrapping a
C `double` or a C integer, produced by `PyFloat_FromDouble(2.0)` or `PyLong_FromLong(2)`.
The literal `2` in `x / 2` is not the immediate `2` you'd see in C — it is a *pointer to
a pre-allocated PyObject* that holds 2*, stored in a global slot (`DAT_0015d0b4`).

So the skill is two moves, applied repeatedly:

1. **Note the value, ignore the box.** When you see `PyNumber_TrueDivide(x, DAT_0015d0b4)`,
   the `DAT_0015d0b4` is just "the box around some constant." You record *that there is a
   constant operand here* and move on; you resolve its value separately (§6).
2. **Reassemble the operator tree from the nesting of calls.** The output of one
   `PyNumber_*` call is the input to the next. `PyNumber_Add(s, oft)` whose first argument
   `s` was itself produced by `PyNumber_TrueDivide(sum, 2)` is the expression
   `(sum / 2) + oft`. The C is flat (one call per line, results threaded through
   temporaries) but the **data flow encodes the parse tree** — read the threading and the
   tree falls out.

The transferable principle: **a boxed-arithmetic runtime turns an expression into a
post-order sequence of protocol calls.** Recovering the expression is just rebuilding the
tree from that sequence — the same move whether the runtime is CPython's number protocol,
Java's `BigInteger.add`, .NET's `op_Addition`, or a calculator VM's opcode stream. The
operators are *named in the call*; only the *operands* (and their constants) need work.

---

## 2. The target — the apax bisection midpoint

Our worked example is the line that updates the pressure-advance estimate inside the
binary-search loop of `cmd_AUTO_APAX`. The deliverable already states the answer at the
spec level, so we know what we're aiming to recover:

> `sys_pavl = (a+b)/2 + self.oft_rest`, clamp `<0→0` (L8851-8922); tracks both
> (up/down candidates) → **bisection** …
>
> Source: `deliverables/prtouch_v3.md:642`

and the verified workflow notes pin each operator to a line:

> **Bisection midpoint (CONFIRMED ops)**: `sys_pavl = (a + b)/2 + self.oft_rest`,
> then clamp `<0 → 0` (Add L8851, TrueDivide-by-2 L8863, Add oft_rest L8887,
> RichCompare-vs-0 L8922). This is binary search between an up-bound and a
> down-bound, not `pa += step`.
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:29-32`

That is the *destination*. This chapter is about how you get there from the raw decomp —
how you read `PyNumber_Add(puVar17,puVar11)` and *know* it is `a + b`, and how you read
`PyNumber_TrueDivide(puVar8,DAT_0015d0b4)` and *know* `DAT_0015d0b4` is the literal `2`.

The function is `FUN_0011a248 = PrtouchApax.cmd_AUTO_APAX`, 27,874 lines (`wc -l`
confirms: `27874 FUN_0011a248@0011a248.c`). We are reading a **~70-line span** of it,
L8849–L8922 — found by the landmark technique of Chapter 2 (the workflow notes hand us
the line range; you would otherwise find it by searching for the `sys_pavl`
`__Pyx_SetAttrStr` write). Everything outside that span we ignore.

---

## 3. Worked example — read the midpoint span verbatim

Here is the span exactly as Ghidra renders it, from the `Py_DECREF` that closes the
*previous* statement (L8849, lead-in so you can see where the expression *starts*) down
through the clamp's `RichCompare` (L8922). It is pasted untouched — refcount calls and
all — because the refcount calls are part of what you must learn to *skip past*. The five
landmark lines are called out in §4; read the whole block first to feel the rhythm.

```c
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  puVar8 = (undefined4 *)
                                                           PyNumber_Add(puVar17,puVar11);
                                                  if (puVar8 == (undefined4 *)0x0) {
                                                    local_130 = (undefined4 *)0x6e16;
                                                    local_12c = (undefined4 *)0x2be;
                                                    puVar18 = (undefined4 *)0x0;
                                                    puVar27 = (undefined4 *)0x0;
                                                    local_134 = (code *)0x0;
                                                    goto LAB_0011a64c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar17);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  puVar11 = (undefined4 *)
                                                            PyNumber_TrueDivide(puVar8,DAT_0015d0b4)
                                                  ;
                                                  if (puVar11 == (undefined4 *)0x0) {
                                                    local_130 = (undefined4 *)0x6e1a;
                                                    local_12c = (undefined4 *)0x2be;
                                                    puVar17 = (undefined4 *)0x0;
                                                    puVar18 = (undefined4 *)0x0;
                                                    puVar27 = (undefined4 *)0x0;
                                                    local_134 = (code *)0x0;
                                                    goto LAB_0011a64c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  puVar8 = (undefined4 *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed78/*=oft_rest*/);
                                                  if (puVar8 == (undefined4 *)0x0) {
                                                    local_130 = (undefined4 *)0x6e1d;
                                                    local_12c = (undefined4 *)0x2be;
                                                    puVar17 = (undefined4 *)0x0;
                                                    puVar18 = (undefined4 *)0x0;
                                                    puVar27 = (undefined4 *)0x0;
                                                    local_134 = (code *)0x0;
                                                    goto LAB_0011a64c;
                                                  }
                                                  puVar17 = (undefined4 *)
                                                            PyNumber_Add(puVar11,puVar8);
                                                  if (puVar17 == (undefined4 *)0x0) {
                                                    local_130 = (undefined4 *)0x6e1f;
                                                    local_12c = (undefined4 *)0x2be;
                                                    puVar18 = (undefined4 *)0x0;
                                                    puVar27 = (undefined4 *)0x0;
                                                    local_134 = (code *)0x0;
                                                    goto LAB_0011a64c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/,puVar17)
                                                  ;
                                                  if (iVar9 < 0) {
                                                    local_134 = (code *)0x0;
                                                    puVar11 = (undefined4 *)0x0;
                                                    local_130 = (undefined4 *)0x6e23;
                                                    local_12c = (undefined4 *)0x2be;
                                                    puVar8 = (undefined4 *)0x0;
                                                    puVar27 = (undefined4 *)0x0;
                                                    goto LAB_0011a64c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar17);
                                                  puVar8 = (undefined4 *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/);
                                                  if (puVar8 == (undefined4 *)0x0) {
                                                    local_130 = (undefined4 *)0x6e2d;
                                                    local_12c = (undefined4 *)0x2bf;
                                                    /* … */
                                                  }
                                                  puVar11 = (undefined4 *)
                                                            PyObject_RichCompare
                                                                      (puVar8,DAT_0015cc98,0);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:8849-8924`
> (the error-bookkeeping block after L8912 trimmed to `/* … */` — it is the same
> `local_130 = 0x6e2d; … goto LAB_0011a64c;` shape as the others, ~6 lines).

Look at the **shape**. There are *five* lines of actual program here, and they are buried
in identical 8-to-10-line error blocks. Every `PyNumber_*` / `__Pyx_*` call is followed by
`if (result == 0) { … goto LAB_0011a64c; }` — that is Cython's "did this operation raise?"
check, threading toward a single error label. **Those blocks carry no algorithm.** They
are the boxed-arithmetic analog of the declaration wall from Chapter 1: bulk you measure
and skip. Train your eye to read *only* the assignment lines and the operands threaded
between them:

```c
puVar8  = PyNumber_Add(puVar17, puVar11);            // L8851
puVar11 = PyNumber_TrueDivide(puVar8, DAT_0015d0b4); // L8863
puVar8  = __Pyx_GetAttrStr(param_1, "oft_rest");     // L8876
puVar17 = PyNumber_Add(puVar11, puVar8);             // L8887
__Pyx_SetAttrStr(param_1, "sys_pavl", puVar17);      // L8898
```

That five-line distillation *is* the algorithm. The other ~65 lines are refcount hygiene
and exception plumbing. Recognizing that ratio — five signal lines in seventy — is the
whole reading skill.

---

## 4. Landmark walkthrough — the five signposts

Read the five distilled lines in order and watch the expression tree assemble. Each is a
real line at a real address; each threads its result into the next via a temporary.

### 4.1 `PyNumber_Add(puVar17, puVar11)` (L8851) — the `a + b`

```c
                                                  puVar8 = (undefined4 *)
                                                           PyNumber_Add(puVar17,puVar11);
```

> `FUN_0011a248@0011a248.c:8850-8851`

`puVar17` and `puVar11` are the bisection bounds — the up-bound `a` and the candidate
`b` the search produced earlier (they were computed and `Py_INCREF`'d above this span;
their provenance is the search-loop body, not our concern here). The operator is *named*:
`PyNumber_Add` ⇒ `+`. So `puVar8 = a + b`. We have the **root's left subtree's left
operand chain** started: a sum.

The `if (puVar8 == 0)` immediately below is the raise-check; `0x6e16` is the source-line
cookie Cython stashes for the traceback if the add overflows/raises (it won't, for
floats, but Cython emits the guard unconditionally). **Ignore it.**

### 4.2 `PyNumber_TrueDivide(puVar8, DAT_0015d0b4)` (L8863) — the `/ 2`

```c
                                                  puVar11 = (undefined4 *)
                                                            PyNumber_TrueDivide(puVar8,DAT_0015d0b4)
                                                  ;
```

> `FUN_0011a248@0011a248.c:8862-8864`

The first operand is `puVar8` — *the very sum we just computed at L8851*. The result is
threaded straight in. So this is `(a + b) / DAT_0015d0b4`. The second operand
`DAT_0015d0b4` is a **boxed constant** — note the value-slot, ignore the box. §6 resolves
it to the literal `2`; for now record "divide the sum by a constant." This is the
**midpoint** of a bisection — the single most diagnostic line in the span, because
`(a+b)/2` between an up-bound and a down-bound is *the definition of binary search*, and
it is what told the analysts this is a bisection and not a `pa += step` linear sweep
(workflow_findings L32).

### 4.3 `__Pyx_GetAttrStr(param_1, "oft_rest")` (L8876) — fetch `self.oft_rest`

```c
                                                  puVar8 = (undefined4 *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed78/*=oft_rest*/);
```

> `FUN_0011a248@0011a248.c:8875-8876`

This is not arithmetic — it is the **operand fetch for the next add**. `param_1` is `self`
(the gcode-handler convention from Chapter 1), and the recovered name `oft_rest`
(RE 301's `DAT_ → name` map, applied inline as `/*=oft_rest*/`) tells you this loads
`self.oft_rest`. Recognizing an operand-fetch *between* two `PyNumber_*` calls is part of
the rhythm: the tree's leaves are often `GetAttrStr`/`GetItemInt`/`PyFloat_FromDouble`
calls sitting between the operators that consume them.

### 4.4 `PyNumber_Add(puVar11, puVar8)` (L8887) — the `+ self.oft_rest`

```c
                                                  puVar17 = (undefined4 *)
                                                            PyNumber_Add(puVar11,puVar8);
```

> `FUN_0011a248@0011a248.c:8886-8887`

Now thread the temporaries. `puVar11` is **the midpoint from L8863** (`(a+b)/2`). `puVar8`
is **`self.oft_rest` from L8876**. So `puVar17 = (a+b)/2 + self.oft_rest`. The second `Add`
sits *above* the `TrueDivide` in the tree because it consumes the divide's output — the
**nesting of the calls is the precedence of the operators**. You did not need parentheses
in the source to recover them; the data flow supplied them.

### 4.5 `__Pyx_SetAttrStr(param_1, "sys_pavl", puVar17)` (L8898) — the assignment target

```c
                                                  iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/,puVar17)
                                                  ;
```

> `FUN_0011a248@0011a248.c:8898-8899`

The whole expression's value (`puVar17`) is written back to `self.sys_pavl`. This closes
the statement: **`self.sys_pavl = (a + b) / 2 + self.oft_rest`**. The recovered name
`sys_pavl` (deliverable L480-481 confirms it is the baseline/working PA value) and the
`SetAttrStr` thunk (the same helper Chapter 1 met at the `isCalibrateFlg` write) name both
sides of the `=`.

### 4.6 The clamp — `RichCompare(sys_pavl, 0, Py_LT)` then `if < 0 → 0` (L8922)

The statement isn't the end of the *logic*. Immediately after, the code re-reads
`self.sys_pavl` (L8910-8911) and compares it against another boxed constant:

```c
                                                  puVar11 = (undefined4 *)
                                                            PyObject_RichCompare
                                                                      (puVar8,DAT_0015cc98,0);
```

> `FUN_0011a248@0011a248.c:8922-8924`

`PyObject_RichCompare(v, w, op)` with `op = 0` is **`Py_LT`** (CPython's rich-compare
op-id table: `Py_LT=0, Py_LE=1, Py_EQ=2, Py_NE=3, Py_GT=4, Py_GE=5`). So this is
`sys_pavl < DAT_0015cc98`. The boxed constant `DAT_0015cc98` is the clamp threshold; §6
resolves it to `0`. The branch that follows uses the result: when the compare is *true*
(`sys_pavl < 0`) the code substitutes `DAT_0015cc98` itself as the new value
(L8946 `puVar17 = DAT_0015cc98;` taken on the `iVar9 != 0` path, L8961-8963
`Py_INCREF(DAT_0015cc98)`), then writes it back with another `SetAttrStr(…, "sys_pavl", …)`
at L8964. That is exactly:

```python
if self.sys_pavl < 0:
    self.sys_pavl = 0
```

— the `mid < 0 → 0` clamp the workflow notes cite (`workflow_findings_2026-05-28.md:31`,
"RichCompare-vs-0 L8922"). A negative pressure-advance is nonsensical, so the bisection
floors it at zero.

Stack the six landmarks and the seventy lines read back as **two lines of Python**:

```python
self.sys_pavl = (a + b) / 2 + self.oft_rest   # L8851 / L8863 / L8887 / L8898
if self.sys_pavl < 0:                          # L8922 (RichCompare op=0 = Py_LT)
    self.sys_pavl = 0                          # L8946/8964
```

---

## 5. A second idiom — `PyNumber_Power(v, 0.5, None)` is a square root

Division by a boxed `2` is the easy case. The trickier one is `**`, because Python's power
operator is **ternary** at the C level — `pow(base, exp, mod)` — so Cython always passes a
third argument. For `v ** 0.5` the modulus is `None`. Here is the standard-deviation
computation inside `probe_outlier_check` (`FUN_000c26f0`, 19,828 lines), shown with enough
lead-in to see the variance being formed first:

```c
  iVar5 = puVar8[2];
  /* … raise-check elided … */
  FUN_00026bb0/*=Py_DECREF*/();
  puVar8 = (undefined4 *)PyLong_FromSsize_t(iVar5);
  /* … raise-check elided … */
  puVar11 = (undefined4 *)PyNumber_TrueDivide(pcVar7,puVar8);
  /* … raise-check elided … */
  FUN_00026bb0/*=Py_DECREF*/(pcVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  local_140 = (undefined4 *)PyNumber_Power(puVar11,DAT_0015db10,&_Py_NoneStruct);
  /* … raise-check elided … */
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  FUN_00027104/*=Py_XDECREF*/(local_120);
  puVar8 = (undefined4 *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e9c8/*=err_vari*/);
  /* … raise-check elided … */
  puVar11 = (undefined4 *)PyNumber_Multiply(puVar8,local_140);
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_000c26f0@000c26f0.c:10060-10170`
> (four `if (result == 0) { … goto LAB_000c285c; }` raise-blocks elided as `/* … */`,
> ~15 lines each).

Walk the threading exactly as in §4:

- **L10060** `iVar5 = puVar8[2]` — read `ob_size` (the **length**) off a list object
  (offset `+8` / index `[2]` into a 32-bit list header is `ob_size`, the Chapter-1
  tuple/list-length fingerprint). **L10082** boxes it: `PyLong_FromSsize_t(iVar5)` ⇒ the
  divisor `len(errs)` as a `PyObject*`. Note the value (a length), ignore the box.
- **L10103** `PyNumber_TrueDivide(pcVar7, puVar8)` ⇒ `pcVar7 / len` — `pcVar7` is the
  running `sum((x-mean)**2)` from the loop above this span, so this quotient is the
  **variance** `var = sum(...) / len`.
- **L10125** `PyNumber_Power(puVar11, DAT_0015db10, &_Py_NoneStruct)` ⇒
  `var ** DAT_0015db10` with `mod = None` (`&_Py_NoneStruct` is the singleton `None`).
  The boxed exponent `DAT_0015db10` resolves to `0.5` (§6) ⇒ **`var ** 0.5`**, i.e. the
  **standard deviation** `spread = var ** 0.5`.
- **L10149/L10170** the very next lines fetch `self.err_vari` and
  `PyNumber_Multiply(err_vari, spread)` ⇒ `err_vari * spread` — the scaled spread that
  becomes the outlier band half-width. That `Multiply` *confirms* the Power output is a
  spread, not something else: it is used exactly as a std-dev would be.

This matches the verified spec:

> **Detection criterion uses GLOBAL mean + std-dev** (CONFIRMED) … `var = sum((x-mean)**2)/len`;
> `spread = var**0.5` (std-dev; exponent INFERRED 0.5).
>
> Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:88-90`

Note the honesty tag the repo preserves: the exponent is marked **INFERRED 0.5**, not
CONFIRMED. §6 explains why — and why that is the *correct* confidence level for a boxed
float you cannot read directly.

---

## 6. Resolving the boxed constants — value, not box

You have three boxed constants to pin: `DAT_0015d0b4` (the `/`), `DAT_0015cc98` (the
clamp `<`), and `DAT_0015db10` (the `**`). The naïve hope is "read the IEEE bytes at the
`DAT_` address." Try it, and you learn the first hard lesson of boxed arithmetic.

Translate the Ghidra addresses to ELF vaddrs (subtract the `+0x10000` rebase from
RE 301 Ch. 3 §7) and ask which section they live in. The `v2f`-style scan from that chapter,
applied to the section headers of the `.so`:

```text
$ py -3 (section scan of prtouch_v3_wrapper.cpython-39.so)
DAT_0015d0b4 vaddr=0014d0b4 -> .bss
DAT_0015db10 vaddr=0014db10 -> .bss
DAT_0015cc98 vaddr=0014cc98 -> .bss
```

> Output reproduced from a section-classification scan of
> `binaries/prtouch_v3_wrapper.cpython-39.so` (`.bss` spans vaddr `0x0014cbf0`–`0x0014efc8`;
> `.bss` is `SHT_NOBITS`, type 8, so it has **no bytes on disk**).

**All three are `.bss` slots.** That is the whole point of "ignore the box": a `DAT_` that
points into `.bss` is **not the constant** — it is the *runtime slot that will hold a
pointer to the boxed `PyObject`*, filled at module-init by a `PyFloat_FromDouble(...)` /
`PyLong_FromLong(...)` call against a value stored elsewhere (in `.rodata` / the const
table). Reading the four bytes at the `DAT_` address before the module loads gives you
zeroes (`.bss` is zero-initialized), not `2.0`. The box is a *mailbox*; the value arrives
at load time.

So how *do* you pin the value? Three routes, in descending order of certainty:

1. **By role in the operator tree (strongest here).** `DAT_0015d0b4` is the divisor that
   turns the sum of two bisection bounds into the value the search converges on. The only
   constant that makes `(a + b) / k` a **midpoint** is `k = 2`. The structure *forces* the
   value — which is why the workflow notes mark the `/2` reading **CONFIRMED**
   (`workflow_findings_2026-05-28.md:32`, "TrueDivide-by-2 L8863") and the deliverable
   writes `(a+b)/2` outright (`prtouch_v3.md:642`). Likewise `DAT_0015cc98` is the RHS of a
   `Py_LT` clamp on a quantity that must not go negative, and the false-branch substitutes
   *that same constant* as the floored value — a floor at anything but `0` would be
   arbitrary, so it is `0`.
2. **By the IEEE low word (with the documented caveat).** When role alone won't pin it, you
   read the float's low 32-bit word from wherever the init value *is* stored and recognize
   the bit pattern. This is exactly how the repo bounds other constants — e.g. the thermal
   `now_comp` upper clamp:

   > `now_comp` clamped to `[0, ~0.1]` (upper 0.1 INFERRED from IEEE low word).
   >
   > Source: `deliverables/prtouch_v3.md:675-676`

   and the `get_bst_time` rotation gain:

   > `×K … K = DAT_0015db1c, exact value unresolved — low word 0x33333333`.
   >
   > Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:70`

   The **caveat**, stated plainly in the repo: a low word can be **ambiguous**. `0.1` as a
   double ends in low word `0x9999999a`, but so do other values that share that tail —
   hence the thermal cap is tagged **INFERRED**, not CONFIRMED
   (`workflow_findings_2026-05-28.md:123-124`: "upper bound 0.1 INFERRED … could be another
   value sharing that low word"). For `var ** 0.5`, the exponent is likewise tagged
   **INFERRED 0.5** — the *role* (a Power feeding a `* err_vari` band, used as a spread)
   strongly implies a square root, but the boxed float was not byte-confirmed, so the repo
   keeps the honest tag (`workflow_findings_2026-05-28.md:90`).
3. **By cross-check against a known value.** A length divisor that came from
   `PyLong_FromSsize_t(ob_size)` (§5, L10082) is *not* a literal at all — it is the runtime
   list length. Recognizing a "box of a computed value" vs a "box of a source literal" is
   itself a read: only the latter needs constant resolution.

The discipline: **state your confidence by how you pinned it.** Role-forced ⇒ CONFIRMED
(the `2`, the clamp `0`). Low-word-only ⇒ INFERRED, with the ambiguity noted (the `0.5`,
the `0.1`, the rotation `K`). Never silently promote an INFERRED constant to a fact.

---

## 7. Diagram — the expression tree of the apax midpoint

The flat C is a post-order walk of this tree; the temporaries (`puVar8`, `puVar11`,
`puVar17`) are the internal edges. Read bottom-up to see the operators nest, and note the
clamp hanging off the assignment.

```{mermaid}
flowchart TB
    A["a  (up-bound, puVar17)"]
    B["b  (candidate, puVar11)"]
    ADD1["PyNumber_Add  ⇒ a + b<br/>L8851  → puVar8"]
    TWO["DAT_0015d0b4<br/><i>boxed literal 2 (.bss slot)</i>"]
    DIV["PyNumber_TrueDivide  ⇒ (a+b) / 2<br/>L8863  → puVar11"]
    OFT["__Pyx_GetAttrStr(self, &quot;oft_rest&quot;)<br/>L8876  → puVar8"]
    ADD2["PyNumber_Add  ⇒ (a+b)/2 + self.oft_rest<br/>L8887  → puVar17"]
    SET["__Pyx_SetAttrStr(self, &quot;sys_pavl&quot;, puVar17)<br/>L8898   self.sys_pavl = …"]
    ZERO["DAT_0015cc98<br/><i>boxed literal 0 (.bss slot)</i>"]
    CMP["PyObject_RichCompare(sys_pavl, 0, op=0=Py_LT)<br/>L8922   if sys_pavl < 0"]
    CLAMP["sys_pavl = 0<br/>L8946/8964  (false-branch substitutes the 0 box)"]

    A --> ADD1
    B --> ADD1
    ADD1 --> DIV
    TWO --> DIV
    DIV --> ADD2
    OFT --> ADD2
    ADD2 --> SET
    SET --> CMP
    ZERO --> CMP
    CMP -->|"true: sys_pavl < 0"| CLAMP
```

The diagram's point: the **operators are read straight off the call names**
(`PyNumber_Add` → `+`, `PyNumber_TrueDivide` → `/`); the **tree shape is read off the
temporaries** (`puVar8` feeds `DIV`, `DIV`'s result `puVar11` feeds `ADD2`); and the
**only work left** is resolving the two `.bss`-boxed leaves `2` and `0` (§6). Four call
lines (L8851/8863/8887/8898) plus one compare (L8922) reconstruct the entire statement.

---

## 8. Recreate-anywhere recipe

The runtime here is CPython's number protocol; the *move* is universal to any
boxed-arithmetic VM/runtime. To turn a chain of arithmetic-protocol calls back into an
expression:

1. **Learn the operator table for your runtime.** Write down the call→operator map once
   (CPython: `PyNumber_Add/Subtract/Multiply/TrueDivide/FloorDivide/Remainder/Power/
   Negative`; Java: `BigInteger.add/.subtract/.multiply/.divide/.pow`; .NET:
   `op_Addition`/`op_Subtraction`/…; a bytecode VM: its `ADD`/`MUL`/`DIV` opcodes). The
   operator is *named*; that half is free.
2. **Distill the span to assignment lines.** Strip the boilerplate — for Cython that is
   every `if (result == 0) { … goto <err>; }` raise-guard and every `Py_INCREF`/`DECREF`/
   `XDECREF`. What remains is one `lhs = OP(args);` per operation.
3. **Thread the temporaries into a tree.** The output of one op is an input to a later op;
   follow the variable names. The nesting *is* the operator precedence — you recover
   parentheses you never see, from data flow alone.
4. **Find the leaves.** Operands that are *not* op outputs are leaves: attribute fetches
   (`__Pyx_GetAttrStr` → `self.x`), subscripts (`__Pyx_GetItemInt` → `seq[i]`), boxes of
   computed values (`PyLong_FromSsize_t(ob_size)` → `len(seq)`), and **boxed constants**
   (a `DAT_`/global slot).
5. **Resolve constants by the §6 ladder:** role-forced (CONFIRMED) > IEEE low word (INFERRED,
   note ambiguity) > cross-check. For a *boxed* constant, remember the `DAT_` is the
   **slot**, not the value — in a PIE it is a `.bss`/`.got` mailbox filled at load; read the
   *initializer's* value, not the slot's pre-load bytes.
6. **Find the assignment target and any clamp/guard.** A `SetAttrStr`/`STORE_*` names the
   `lhs`; a trailing `RichCompare`(…, op) + branch is often a clamp — decode the op-id
   (`Py_LT=0 … Py_GE=5`) to recover `<`/`<=`/`==`/`!=`/`>`/`>=`.
7. **Write the one-line expression and tag each constant's confidence.**

What changes off-target: **64-bit** boxes are wider but the protocol calls are identical.
**A non-PIE / native build** stores literals as immediates or in `.rodata` *directly* (no
`.bss` mailbox — read the bytes at the address). **`PyNumber_InPlaceAdd`** (`a += b`)
appears for augmented assignment — same operator, in-place variant. **A stack VM** (Python
*bytecode*, JVM, .NET IL) gives you the post-order even more explicitly as
`LOAD a; LOAD b; BINARY_ADD` — the operand stack *is* the temporary threading.

---

## 9. Pitfalls

- **Reading the `.bss` slot bytes as the constant.** A `DAT_` pointing into `.bss` is a
  zero-initialized *mailbox*; before load it is `0x00000000`, not `2.0`. Symptom: every
  boxed float "is zero." Fix: the value lives in the module-init `PyFloat_FromDouble`
  source (`.rodata`/const table) or is forced by role (§6); resolve it there, never from
  the slot's static bytes.

- **Trusting an IEEE low word as exact.** `0.1`, `0.2`, and friends can share a low word
  with other doubles; a single 32-bit tail is not a unique fingerprint. Symptom: a "clean"
  `0.1` that is really `0.10000001` or an unrelated value. Fix: mark low-word-only reads
  **INFERRED** and say what would confirm them (the high word, a runtime log, a config
  default) — exactly as the repo tags the `0.1` cap and the `0.5` exponent.

- **Mistaking the raise-guards for control flow.** The `if (result == 0) { … goto
  <err>; }` after every `PyNumber_*` is exception plumbing, not algorithm. Symptom: you
  "discover" a branch on every arithmetic step and think the function is wildly
  conditional. Fix: collapse all of them to "this op might raise; ignore," and read only
  the assignment lines (§3).

- **Losing the tree by reading lines in isolation.** `PyNumber_TrueDivide(puVar8, …)` is
  meaningless until you know `puVar8` came from the `Add` above it. Symptom: you get the
  operators but not the precedence (you read `a + b / 2` instead of `(a + b) / 2`). Fix:
  always thread the temporaries; the nesting of producers/consumers *is* the parenthesization.

- **Forgetting `PyNumber_Power`'s third argument.** `v ** 0.5` is `PyNumber_Power(v, half,
  None)` — the `&_Py_NoneStruct` is the modulus, not a third operand of a 3-way operation.
  Symptom: you invent a `pow(v, e, m)` with a real modulus. Fix: `mod == None` ⇒ ordinary
  binary `**`.

- **Promoting role-inferred constants silently.** It is fine to read `2` from "this is a
  midpoint" — but say *how* you know. Symptom: a deliverable states `0.5` as fact when only
  the role implied it, and a later reader can't tell CONFIRMED from INFERRED. Fix: carry the
  tag (the repo does: `/2` CONFIRMED, `**0.5` INFERRED).

---

## 10. Exercise

You have `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c`
and the verified notes in `scratch/transcriptions/workflow_findings_2026-05-28.md`.

1. **Reconstruct the statement.** From `FUN_0011a248` lines **8851–8922**, distill the span
   to its assignment lines (drop the raise-guards and refcount calls) and write the full
   Python expression for `sys_pavl` as **one line**, including the clamp.
   *Checkable result:* `self.sys_pavl = max(0, (a + b) / 2 + self.oft_rest)` — equivalently
   the two-line `(a+b)/2 + self.oft_rest` followed by `if sys_pavl < 0: sys_pavl = 0`.
   Your operators must be `+` (L8851), `/` (L8863), `+` (L8887), and the clamp `<` (L8922).

2. **Pin the boxed constant `DAT_0015d0b4`.** Argue *how you know it is `2`* — and
   specifically why it is `2` (a `PyLong`) rather than a `2.0`-vs-`0.5` ambiguity you might
   fear from a low-word read. *Expected reasoning:* the value is forced by **role** — it is
   the divisor that turns `(a + b)` into a bisection **midpoint**, so it can only be `2`; no
   IEEE byte read is needed, and that is precisely why the repo marks `/2` **CONFIRMED**
   while it marks the `**` exponent only **INFERRED 0.5**. State which `workflow_findings`
   line cites confirm your reading. *Expected cites:* `workflow_findings_2026-05-28.md:29-32`
   (the four operator lines, "TrueDivide-by-2 L8863", "RichCompare-vs-0 L8922") and the
   independent deliverable statement `prtouch_v3.md:642` (`(a+b)/2 + self.oft_rest`, clamp
   `<0→0`).

3. **Decode a `Power`.** Open `FUN_000c26f0@000c26f0.c` at L10125, identify the three
   arguments of `PyNumber_Power`, and explain why the third (`&_Py_NoneStruct`) means this
   is binary `**` and not a 3-arg `pow`. Then justify the exponent's **INFERRED** (not
   CONFIRMED) tag by naming the two §6 routes that support `0.5` (role: feeds
   `* err_vari` as a spread, L10170) and the one that does not (no byte-confirmed float).

4. **Generalize.** Compile a small expression at `-O2` on your own machine in a
   boxed-arithmetic language (e.g. a CPython C-extension via Cython, or a tiny JVM/.NET
   method), decompile it, and reconstruct the source expression from the protocol-call
   chain using §8. Argue why the *operator* recovery is trivial (named calls) but the
   *constant* recovery is the part that needs the §6 confidence ladder.

> **Checkpoint:** you can now read a chain of `PyNumber_*` calls — buried in raise-guards
> and refcount noise — and recover the exact expression the Python source wrote, operators
> and all, by threading the temporaries into a tree and resolving each boxed constant at the
> right confidence level. The midpoint of a 27,874-line bisection is now one legible line.
> Next: the **attribute and item idioms** — `__Pyx_GetAttrStr` / `SetAttrStr` /
> `GetItemInt` — that name the operands those expressions read and write, recovering the
> object's field layout and the direction of every access.
