# RE 401 · Chapter 7 — Loop Backbones and the Refcount/Error Epilogue

> **Objective.** After this chapter you can take a `goto`-laden decompiled function,
> separate the **algorithmic body** from the **per-iteration refcount and
> exception-cleanup boilerplate** the compiler interleaves with it, find the real
> **loop backbones** (`do {} while` and labeled-goto loops), and recognize the recurring
> "**all roads lead here on failure**" **epilogue** — the traceback helper that carries
> a qualname and a source-line number — so you never again mistake cleanup scaffolding
> for logic. You'll also learn to *read the balloon factor*: how much a branch swells
> under decompilation is itself a signal.

---

## 1. Concept

By Chapter 1 you can fix a giant function's frame — boundary, declaration wall,
null-init, first real statement, and the `Py_XDECREF` epilogue at the bottom. That gets
you *oriented*. But the body between those edges is still a wall of `if (x == 0) { …
goto LAB_…; }` blocks, and most of what's *inside* each block is not your program — it's
the compiler's bookkeeping. The 401-scale skill is to **mask that bookkeeping out on
sight** so the algorithm underneath becomes legible.

Three facts make this tractable, and all three are documented in this very project:

1. **Refcounting is boilerplate. Ignore it.** Cython/CPython manage object lifetimes by
   hand: every borrowed reference is bumped with `Py_INCREF`, every owned reference is
   released with `Py_DECREF`, and anything that *might* be NULL is released with the
   NULL-tolerant `Py_XDECREF`. The reading guide the project actually used says so
   outright — `Py_DECREF / Py_INCREF / Py_XDECREF = refcounting — IGNORE as boilerplate`
   (`scratch/apax_extract_workflow.js:26`). These calls do not change *what the program
   computes*; they only keep the heap honest. Grey them out in your mind's eye.

2. **The boilerplate is *voluminous*.** It is not a line here and there — it dominates.
   In one function, `Py_DECREF` appears **731×**, `Py_INCREF` **257×**, and `Py_XDECREF`
   **153×** (`deliverables/prtouch_v3.md:466-469`). A ten-line Python `if/else` was
   observed to *balloon to ~700 decompiled lines* of exactly this kind of cleanup
   (`scratch/transcriptions/workflow_findings_2026-05-28.md:350-356`). The corollary is
   the most useful single heuristic in this chapter: **counting how much a branch
   balloons tells you how much owned state it touches** — a 700-line branch is not 700
   lines of algorithm, it is a small amount of algorithm wrapped in a large amount of
   "release everything I was holding."

3. **The loops are still there — as `do {} while` and labeled gotos.** Cython lowers
   Python `for`/`while` into C loop primitives, and Ghidra renders them either as a real
   `do { … } while (cond);` (bounded counting loops) or as a labeled `goto` cycle
   (iterator-protocol loops). The backbone survives; the per-iteration refcount churn is
   draped over it. Find the backbone first, then read the *one* iteration's worth of real
   work hanging off it.

And tying it together: there is a **single abort sink**. Cython routes *every* failure
in a function — every `obj == NULL` guard — to one shared cleanup label, which runs the
`Py_XDECREF` wall and then calls the **traceback helper** carrying the function's
**qualname** and a **source line number**. That sink is the structural anchor of the
whole function. Once you find it, the rule inverts beautifully: **the path that does
*not* jump to the sink is the happy path.** You read forward from guard to guard; the
guards are the error handling; the gaps between them are the algorithm.

The transferable principle: **compiled exception-safe code is mostly an error-handling
skeleton with a thin thread of logic woven through it.** Learn the skeleton's shape once
— guard → stash error metadata → release owned refs → jump to the one sink — and you can
ignore 80–95% of the text and read the 5–20% that is your program.

---

## 2. The boilerplate pattern, verbatim

The cleanest place to *see* the pattern is the real implementation body of
`PrtouchApax._handle_resault` — `FUN_0003ac20`, the 5,595-line function the
arg-parse wrapper from Chapter 3 tail-called into (`func_0x0003ac20(iStack_20,
iStack_1c)`). We open it at the top of the body, where three consecutive operations each
produce a value, and each is immediately followed by an identical-looking null-check.
This is the annotated dump (RE 301's name + thunk maps already applied):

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
  puVar9 = local_64;
  if (local_64 == (undefined *)0x0) {
    local_80 = 0x4a28;
    local_7c = 0x1aa;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    local_58 = 0;
    local_54 = 0;
    goto LAB_0003ae50;
  }
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    local_54 = PyObject_GetItem(param_2,DAT_0015e120/*=len*/);
  }
  else {
    local_54 = FUN_00029448();
  }
  if (local_54 == 0) {
    local_80 = 0x4a2a;
    local_7c = 0x1aa;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    local_58 = 0;
    local_64 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  local_60 = (undefined *)PyList_New(0);
  puVar8 = local_60;
  if (local_60 == (undefined *)0x0) {
    local_80 = 19000;
    local_7c = 0x1ab;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_58 = 0;
    puVar9 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:39-118`

Read it once and notice how little of it is *content*. Strip the boilerplate and only
three lines of program survive:

- **L41–47** — `local_64 = params['ch']` (a dict-or-mapping subscript; `Py_IS_TYPE(…,
  &PyDict_Type)` picks the fast `PyDict` path `FUN_00029448` vs the generic
  `PyObject_GetItem(param_2, "ch")`).
- **L72** — `local_54 = params['len']` (same dict-subscript shape, key `len`).
- **L98** — `local_60 = []` (`PyList_New(0)` — create an empty list).

Everything else — three guard blocks of ~15 lines each — is the **same boilerplate
template** repeated. Look at the three `if (… == 0x0) { … goto LAB_0003ae50; }` blocks
(L49–68, L77–96, L100–117). They are nearly byte-identical. Each one:

1. stashes **two integers** — `local_80` (an error code) and `local_7c` (a **source
   line**, e.g. `0x1aa` = 426, `0x1ab` = 427), then
2. **zeroes ~13 stack locals** (`puVar6 = 0; puVar10 = 0; … local_58 = 0;`), then
3. jumps to the one label, **`goto LAB_0003ae50;`**.

That triple — *stash metadata, null my owned slots, jump to the sink* — is the unit you
learn to skip. The ~13 `local_xx = 0` assignments are not logic; they exist **so the
sink can `Py_XDECREF` every slot unconditionally without reading uninitialized memory**
(the same NULL-safe-cleanup contract Chapter 1 §4.4 noted at the function's top). Which
slots get nulled differs slightly per guard — because *which references are already live*
differs by how far execution got — but that bookkeeping is exactly the thing you ignore.

> **The balloon factor, made concrete.** Three lines of Python (`ch = params['ch']`,
> `len = params['len']`, `result = []`) decompiled to ~80 lines here — a ~25× swell, and
> this is the *mild* case (no loops, simple guards). The documented worst case is a
> 10-line `if/else` that ballooned to ~700 lines
> (`workflow_findings_2026-05-28.md:350-356`). When you see a branch swell by 25–70×,
> that is the refcount/cleanup template multiplying, **not** the algorithm getting
> complicated. Calibrate your surprise accordingly.

---

## 3. The abort sink — where all the gotos land

We saw 80 lines route three guards to `LAB_0003ae50`. Across the whole function that
label is jumped to **over 250 times** — it is the single drain every failure path flows
into. Here is the label itself, verbatim:

```c
LAB_0003ae50:
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  puVar9 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar6);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",local_80,local_7c,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_0003cc78:
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00027104/*=Py_XDECREF*/(puVar14);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  return puVar9;
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1026-1051`

This is the entire abort machinery, and it has exactly three parts:

1. **A `Py_XDECREF` wall** (L1027–1035, then again L1039–1050). Every owned reference the
   function might be holding is released. This is *why* each guard nulled its slots first:
   `Py_XDECREF` is NULL-tolerant, so releasing a slot the function never reached is a
   safe no-op. The wall is pure boilerplate — skip it.

2. **The traceback helper** (L1036–1037), the heart of the sink:

   ```c
   FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",local_80,local_7c,
                "klippy/extras/prtouch_v3_wrapper.py");
   ```

   This is Cython's `__Pyx_AddTraceback`. The first argument is the function's
   **qualname** — `extras.prtouch_v3_wrapper.PrtouchApax._handle_resault`, a free
   identity literal, identical to the one in the wrapper from Chapter 3. The fourth is
   the **source filename** `klippy/extras/prtouch_v3_wrapper.py`. And crucially, the
   third argument is `local_7c` — the **source line number each guard stashed before
   jumping here**. So the per-guard `local_7c = 0x1aa;` you learned to skip is not noise
   to the *runtime*: it is the `.py` line that will appear in the user's traceback. To
   *you* it is a free gift — it tells you exactly which Python source line each guard
   corresponds to. The guards at L49/L77 stashed `0x1aa` (426); the guard at L100 stashed
   `0x1ab` (427). The function's logic walks down its source file, one guard at a time.

3. **The `return`** (L1051) — returns `puVar9`, which the guards set to `0x0` (NULL).
   Returning NULL from a CPython C-function *is* the signal "an exception is set" — which
   is why the traceback was added first. The happy path returns a real object instead;
   the abort path returns NULL.

> **Why `LAB_0003cc78` exists separately.** Notice the second `Py_XDECREF` wall has its
> own label (L1038) and is *also* reached by the success path. Cython splits cleanup into
> "release the locals that only the failure path holds, then fall through to release the
> locals everyone holds." Both walls are boilerplate; the *only* line in this whole block
> that carries information is the `__Pyx_AddTraceback` call with its qualname + line.

Compare this sprawling impl-side sink to the **compact wrapper-side epilogue** from
Chapter 3 — same helper, same idea, a fraction of the size because the wrapper holds
almost no owned references:

```c
  uVar2 = 0x49e4;
code_r0x000420a4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",uVar2,0x1a9,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
```

> Source: `evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:58-62`

Here the line number is hard-coded `0x1a9` (= 425), the `def _handle_resault` line
itself — the wrapper's arg-parse errors are attributed to the function header. Same
qualname, same filename, same helper `FUN_00028ae4`, `return 0` (NULL). Once you can spot
this `__Pyx_AddTraceback(qualname, code, line, file)` shape, **you can identify the abort
path of *any* function in the module at a glance** — and therefore, by elimination, the
happy path.

---

## 4. The loop backbones — two shapes

With the sink identified, the body's *forward* structure becomes readable. Loops are the
backbone of any algorithm; in this decompile they take two recognizable shapes.

### 4.1 The bounded counting loop — `do { … } while (cond);`

Deep in `_handle_resault` (L3457) is a textbook Cython-lowered `for` loop. Here is the
head and the very next real operation:

```c
  iVar2 = 0;
  local_4c = local_70;
  do {
    local_70 = (undefined *)PyLong_FromLong(iVar2);
    if (local_70 == (undefined *)0x0) {
      local_70 = local_4c;
      local_80 = 0x4c42;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
    if (puVar8 == (undefined *)0x0) {
      local_80 = 0x4c46;
      local_7c = 0x1b3;
      /* … 8 lines of local_xx = 0 elided — identical zeroing template … */
      goto LAB_0003ae50;
    }
    local_3c = (undefined *)FUN_0002e468(puVar8,local_64);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4c48;
      local_7c = 0x1b3;
      /* … same zeroing template … */
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,6,0);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:3455-3501`
> (two of the per-guard zeroing blocks compressed to `/* … */` — they are the §2 template
> verbatim; the originals are L3476–3485 and L3489–3498)

And here is the loop's tail, ~200 lines down:

```c
    iVar2 = iVar2 + 1;
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    local_4c = local_70;
  } while (iVar2 != 5);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:3651-3654`

Read the backbone, ignore the cleanup:

- **`iVar2 = 0;` … `iVar2 = iVar2 + 1;` … `} while (iVar2 != 5);`** — this is
  `for iVar2 in range(5):`. The induction variable is `iVar2`; the bound is 5. *That is
  the entire loop control.* It took three lines (L3455, L3651, L3654) out of ~200.
- **`local_70 = PyLong_FromLong(iVar2);`** (L3458) — box the loop counter into a Python
  `int` so it can be passed to Python code. (The boxing helper from the legend:
  "`PyLong_From*` = number boxing — note the VALUE, ignore the box",
  `apax_extract_workflow.js:37`.)
- **`puVar8 = __Pyx_GetAttrStr(param_1, "chk_info");`** then
  **`local_3c = FUN_0002e468(puVar8, local_64);`** (L3474, L3487) — fetch the bound method
  `self.chk_info` and call it with `local_64` (which §2 told us is `params['ch']`). So the
  loop body is `result = self.chk_info(ch)`, five times.
- **`__Pyx_GetItemInt(local_3c, 6, 0)`** (L3501) — index that result: `result[6]`. The
  legend: "`__Pyx_GetItemInt(seq, i, ...) = seq[i]` (int index)"
  (`apax_extract_workflow.js:30`).

Reassembled, ~200 decompiled lines collapse to roughly:

```python
for i in range(5):                       # iVar2 = 0 .. while iVar2 != 5
    result = self.chk_info(ch)           # GetAttrStr "chk_info" + call(local_64)
    x = result[6]                        # __Pyx_GetItemInt(local_3c, 6, 0)
    ...                                  # (more body, same shape)
```

Every `if (… == 0x0) { … goto LAB_0003ae50; }` inside the loop is one of the §2
templates — a per-step "did this allocation/call fail?" guard, each stashing `local_7c =
0x1b3` (source line 435). They are the same boilerplate, **repeated once per operation,
inside the loop**, which is exactly why a 5-iteration loop balloons to 200 lines. After
the loop exits, the guards switch to `local_7c = 0x1b4` (436) — the source moves to the
next line.

### 4.2 The iterator-protocol loop — a labeled-goto cycle

Not every loop is a counted `do {} while`. A Python `for x in iterable:` over an
arbitrary iterable lowers to the **iterator protocol**, which Ghidra renders as a
labeled-goto cycle. Here is the one at `LAB_0003b9b8`:

```c
LAB_0003b9b8:
  if (pcVar13 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar8 + 8) <= iVar2) goto LAB_0003bc40;
      iVar5 = *(int *)(puVar8 + iVar2 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar8 + 8) <= iVar2) goto LAB_0003bc40;
      iVar5 = *(int *)(*(int *)(puVar8 + 0xc) + iVar2 * 4);
    }
    iVar2 = iVar2 + 1;
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
  }
  else {
    iVar5 = (*pcVar13)(puVar8);
    if (iVar5 == 0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003bc40;
        }
        /* … the §2 zeroing template, stashing local_7c = 0x1ad … */
        goto LAB_0003ae50;
      }
LAB_0003bc40:
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1052-1093`
> (the per-guard zeroing block at L1076–1089 compressed to `/* … */`)

This is the **`__Pyx_PyObject_GetIter` / `tp_iternext` fast-path idiom** — the C
expansion of `for x in seq:`. The two branches are an optimization, not two loops:

- **`if (pcVar13 == 0)`** — the "no custom iterator" fast path: `puVar8` is a built-in
  sequence. `Py_IS_TYPE(…, &PyList_Type)` checks list-vs-other, then it does a **bounds
  check** (`*(int *)(puVar8 + 8) <= iVar2` — `+8` is `ob_size`, the length, exactly as
  Chapter 3 §2 taught; `iVar2` is the index) and a **direct element fetch**
  (`puVar8 + iVar2 * 4 + 0xc` is `ob_item[iVar2]`). When the index reaches the length, it
  jumps to `LAB_0003bc40` — **the loop exit.**
- **`else`** — the general path: call the iterator's `tp_iternext` slot
  (`(*pcVar13)(puVar8)`). A NULL result means either the iterator is exhausted or a real
  error occurred. The disambiguation is the giveaway: **`PyErr_GivenExceptionMatches(…,
  PyExc_StopIteration)`** — if the pending exception is `StopIteration`, it's a normal end
  (`PyErr_Clear()`, jump to the `LAB_0003bc40` exit); any *other* exception falls into the
  §2 abort template and `goto LAB_0003ae50`.

So you recognize an iterator loop by three fingerprints, none of which require reading the
body: **(1)** a call through a code-pointer slot (`(*pcVar13)(…)`, the `tp_iternext`),
**(2)** a `StopIteration` match right after it, and **(3)** a clean exit label
(`LAB_0003bc40`) distinct from the error sink (`LAB_0003ae50`). The `iVar2 = iVar2 + 1` in
the fast path is the index advance. The `Py_INCREF(iVar5)` is — say it with me —
boilerplate (the borrowed element is owned for the loop body, released at the bottom).

The decisive structural insight: **this loop has two exits, and they are different
labels.** `LAB_0003bc40` is "the loop finished normally"; `LAB_0003ae50` is "something
failed." Telling the two apart — normal completion vs abort — *is* reading the control
flow. The `StopIteration` check is the seam between them.

---

## 5. Landmark walkthrough

Five signposts let you read a refcount-heavy goto function without drowning. All are real
lines in `FUN_0003ac20`.

### 5.1 The shared abort sink `LAB_0003ae50` (def at L1026; >250 jump sites)

The single drain. `grep -c "goto LAB_0003ae50"` on this file returns a number in the
hundreds — every `obj == NULL` guard converges here. **Find this label first.** It tells
you (a) where the function's cleanup lives, and (b) by negation, that any forward path
*not* ending in `goto LAB_0003ae50` is doing real work. The three guards at L68, L96, and
L117 (the §2 excerpt) are your first three confirmed jump sites; they prove the pattern
before you've read 120 lines.

### 5.2 The traceback helper `FUN_00028ae4(qualname, code, line, file)` (L1036)

The one informative line in the sink:

```c
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",local_80,local_7c,
               "klippy/extras/prtouch_v3_wrapper.py");
```

`__Pyx_AddTraceback`. It hands you the function's **qualname** (identity, free) and a
**live source-line variable** `local_7c`. Because every guard stashes its own line before
jumping, the abort sink is also a **map from decompiled position → `.py` line**: the §2
guards are source lines `0x1aa`/`0x1ab` (426/427), the §4.1 loop is `0x1b3` (435). You can
reconstruct *which Python statement* each guard protects without the `.py` source.

### 5.3 The per-guard zeroing block (e.g. L50–67) — the ignorable unit

```c
    local_80 = 0x4a28;       /* error code  -> __Pyx_AddTraceback arg 2  */
    local_7c = 0x1aa;        /* source line -> __Pyx_AddTraceback arg 3  */
    puVar6 = (undefined *)0x0;   /* ┐                                    */
    puVar10 = (undefined *)0x0;  /* │ null my owned slots so the sink's  */
    /* … 11 more `local_xx = 0` … */ /* │ Py_XDECREF wall is NULL-safe   */
    local_54 = 0;                /* ┘                                    */
    goto LAB_0003ae50;
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:50-68`
> (interior `local_xx = 0` lines compressed; the verbatim block is L50–67)

Two informative lines (the error code and the source line), then ~13 lines of pure
NULL-init, then the jump. When your eye lands on `… = 0x0; … = 0x0; goto LAB_…;`, that is
this template — read the *first two* assignments if you care about the traceback metadata,
skip the rest.

### 5.4 The `do { … } while (iVar2 != 5);` backbone (head L3457, tail L3654)

A counted loop. The induction variable `iVar2`, its `+1` increment (L3651), and the
constant bound `5` in the `while` are the whole control structure. Inside, `chk_info` is
fetched and called once per step (L3474/3487) and its result indexed at `[6]` (L3501).
Read the head, the tail, and *one* iteration's real calls; ignore the rest.

### 5.5 The iterator exit label `LAB_0003bc40` vs the error sink (L1074/1092)

A loop with **two destinations**: `LAB_0003bc40` for normal completion (reached on
bounds-exceeded or `StopIteration`) and `LAB_0003ae50` for abort. Distinguishing the
clean-exit label from the abort label is how you read an iterator loop's control flow. The
`PyErr_GivenExceptionMatches(…, PyExc_StopIteration)` at L1071 is the seam.

---

## 6. Diagram — one branch, before and after the boilerplate mask

The payoff of this chapter is a *subtraction*. On the left, the ~30 decompiled lines of
the first guard in §2 (the `local_64 == NULL` check) exactly as Ghidra emits them. On the
right, the three lines of Python they actually represent, with the boilerplate greyed out.

```{mermaid}
flowchart LR
  subgraph L["DECOMPILED — FUN_0003ac20 L41–68 (~28 lines)"]
    direction TB
    a1["local_64 = params['ch']<br/>(PyObject_GetItem / fast PyDict path)"]
    a2["if (local_64 == 0x0) {"]
    a3["local_80 = 0x4a28;  (error code)"]
    a4["local_7c = 0x1aa;   (source line 426)"]
    a5["puVar6=0; puVar10=0; puVar8=0;<br/>puVar4=0; local_5c=0; puVar3=0;<br/>puVar14=0; local_84=0; local_78=0;<br/>local_74=0; local_70=0; local_6c=0;<br/>local_68=0; local_60=0; local_58=0;<br/>local_54=0;  ← ~15 lines NULL-init"]
    a6["goto LAB_0003ae50;  }"]
    a1 --> a2 --> a3 --> a4 --> a5 --> a6
  end

  subgraph R["PYTHON — what it means (3 lines)"]
    direction TB
    b1["ch = params['ch']"]
    b2["if ch is None:"]
    b3["    raise (traceback at line 426)"]
    b1 --> b2 --> b3
  end

  a1 -. "REAL: the subscript" .-> b1
  a2 -. "REAL: the guard" .-> b2
  a4 -. "REAL: feeds __Pyx_AddTraceback line=" .-> b3
  a3 -. "boilerplate: error code" .-> GREY["GREYED OUT<br/>(refcount/state reset —<br/>safe to ignore)"]
  a5 -. "boilerplate: NULL my slots<br/>so Py_XDECREF is NULL-safe" .-> GREY
  a6 -. "boilerplate: jump to the one sink" .-> GREY
```

The ~28 decompiled lines carry exactly **two bits of program**: *the subscript* and *the
guard*. The error code is metadata, the line number is metadata-you-keep-for-free, and the
~15 zeroing lines plus the `goto` are scaffolding that exists only to make the shared sink
safe. Boilerplate-to-logic for this span is roughly **26:2 ≈ 13:1** (and it gets worse in
branches that hold more references — recall the 700:10 worst case from §1).

---

## 7. Recreate-anywhere recipe

The *specific* helper names are Cython/CPython; the *moves* generalize to any
exception-safe compiled runtime (C++ with destructors, Rust with `drop` glue, Go with
`defer`, SEH on Windows).

1. **Identify the cleanup vocabulary and grey it out.** For Cython/CPython that's
   `Py_INCREF` / `Py_DECREF` / `Py_XDECREF` (and `__Pyx_XDECREF`); recover their thunk
   addresses once (RE 301 Ch. 4–5 — the PLT thunks / dynsym, then the Cython helper
   bodies) and treat every call as invisible. For C++ it's the
   destructor calls the compiler inserts at scope exit; for Rust, the `core::ptr::drop_in_place`
   chains; for Go, the `runtime.deferreturn`. **First action on a new function: mask the
   teardown calls.**
2. **Find the single abort sink.** Look for the label that the most `goto`s point at
   (`grep -c` the label), or the basic block every error edge flows into. In Cython it's
   the block ending in `__Pyx_AddTraceback`. In C++ it's the landing pad / unwind block.
   The sink is your anchor.
3. **Read the sink for its one informative line.** Skip its release wall; find the call
   that carries identity + location. Cython: `__Pyx_AddTraceback(qualname, code, line,
   file)`. That call hands you the function name *and* a per-guard source line — collect
   the line constants to map decompiled position to source position.
4. **Invert the sink to find the happy path.** Every guard that jumps to the sink is error
   handling. The forward fall-through between guards is the algorithm. Read *that*.
5. **Find the loop backbones structurally, not by reading bodies.**
   - **Counted loop:** an induction variable set to 0/start, a `+ 1` (or `+ step`)
     update, and a `do { … } while (i != N)` / `for (…; i < N; …)`. Read those three
     lines and you have the bounds.
   - **Iterator loop:** a call through a slot/function-pointer (`tp_iternext`), followed by
     an end-of-iteration check (`StopIteration` for Python; a null/sentinel for C), with a
     **separate normal-exit label** from the abort label.
6. **Read one iteration's worth of real calls.** Inside the backbone, the non-boilerplate
   calls (attribute fetches, method calls, indexing) are the loop body — usually a handful
   of lines repeated under guards. Reassemble them into pseudocode; ignore the
   per-operation guard copies.
7. **Use the balloon factor as a triage signal.** Measure how many decompiled lines a
   branch occupies vs how many real operations it contains. A high ratio means "lots of
   owned state, little logic" — deprioritize it. A low ratio (dense calls, few guards) is
   where the actual algorithm lives — read it carefully.

What changes off-target: **no refcounting** (plain C) means no `XDECREF` wall — the sink
becomes a `goto fail;` that just sets `errno`/returns; loops look the same but without the
`Py_INCREF` churn. **C++/Rust** push cleanup into compiler-generated destructor/drop calls
at scope boundaries rather than an explicit goto wall, so the "sink" is a per-scope unwind
block, not one shared label. **Go** uses `defer`, so cleanup is registered up-front and run
by `deferreturn` — look for the deferred-call setup near the prologue. **64-bit** widens
the `+8` `ob_size` / `+0xc` `ob_item` offsets you used to recognize the list fast-path in
§4.2.

---

## 8. Pitfalls

- **Reading the `Py_XDECREF` wall as logic.** Thirty consecutive release calls *look*
  like they're doing something. They are not — they're the sink's teardown. Symptom: you
  start theorizing about why the function "processes" thirty objects at the end. Fix: the
  moment you see ≥3 consecutive `Py_XDECREF`/`Py_DECREF` calls, you're in the epilogue or a
  guard's pre-jump cleanup — skip to the next non-refcount statement.

- **Mistaking the per-guard zeroing for initialization of new work.** The
  `puVar6 = 0; puVar10 = 0; …` block (§5.3) looks like the start of a fresh computation.
  It's the opposite — it's pre-abort NULL-init so cleanup is safe. Symptom: you think a new
  phase begins where a phase is actually *aborting*. Fix: a run of `local_xx = 0x0;`
  immediately followed by `goto LAB_<sink>;` is *always* the abort template; the work (if
  any) is *above* it, in the guarded statement.

- **Treating the two loop exits as one.** In an iterator loop (§4.2), `LAB_0003bc40` (done)
  and `LAB_0003ae50` (failed) are different destinations. Conflating them makes you think a
  normal loop completion is an error. Symptom: "this loop always errors out." Fix: locate
  the `StopIteration` match — the path through it is *normal* completion, not abort.

- **Trusting `local_7c` as a runtime variable instead of a source-line constant.** It is
  *both*, but for *your* purposes it's a constant the compiler stamped per guard. Symptom:
  you try to data-flow-track `local_7c` as if the algorithm computes it. Fix: read its
  immediate constant assignment (`local_7c = 0x1aa;`) and convert to decimal — that's the
  `.py` line, full stop.

- **Counting `do {} while` bodies as the loop's complexity.** The 200 lines between L3457
  and L3654 are not 200 lines of loop logic — they're ~4 real operations, each wrapped in
  the §2 guard template. Symptom: you budget an hour to "understand this complex loop."
  Fix: read the three backbone lines (init / increment / `while`) plus the non-guard calls;
  the bound was `5` and the body was `result = self.chk_info(ch); … result[6]`.

- **Forgetting that `Py_INCREF` inside a loop is still boilerplate.** The `Py_INCREF(iVar5)`
  in §4.2 looks load-bearing because it's *inside* the hot path. It isn't — it's the
  borrowed-reference bump for the element you just fetched. Symptom: you ascribe meaning to
  the refcount bump. Fix: the legend is absolute — `Py_INCREF` = IGNORE
  (`apax_extract_workflow.js:26`), in a loop or out of it.

---

## 9. Exercise

You have `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c`
(the 5,595-line `_handle_resault` impl).

1. **Identify the single shared abort sink.** Open the file and confirm the label
   `LAB_0003ae50` is *defined* at L1026 and that the three guards in the §2 span (L41–118)
   each `goto LAB_0003ae50` — at L68, L96, and L117. *Checkable result:* `grep -c "goto
   LAB_0003ae50"` returns a count in the hundreds; the three §2 jump sites are among them.

2. **Rewrite the three guards as Python.** Using the recovered names in the excerpt,
   write the three guarded statements and their error checks. *Expected answer:*
   ```python
   ch  = params['ch']          # L41–47 (DAT_0015d344 = "ch")
   if ch is None:  raise ...   # L49 guard, traceback line 0x1aa = 426
   length = params['len']      # L72   (DAT_0015e120 = "len")
   if length is None: raise ...# L77 guard, traceback line 0x1aa = 426
   result = []                 # L98   (PyList_New(0))
   if result is None: raise ...# L100 guard, traceback line 0x1ab = 427
   ```
   (In real Python the `is None` checks are implicit — `params['ch']` raising `KeyError`
   *is* the failure — but the decompiled C makes the NULL check explicit. Note that.)

3. **Explain why the ~15 `local_xx = 0;` lines after each guard are safe to ignore.**
   *Expected answer:* they null every owned-reference slot so that the abort sink's
   `Py_XDECREF` wall (L1027–1050) can release each slot unconditionally — `Py_XDECREF` is
   NULL-tolerant, so a slot the function never populated is released as a no-op. The
   zeroing changes no observable program behavior; it only upholds the cleanup contract.
   The *only* two assignments in each block that matter to you are `local_80` (error code)
   and `local_7c` (the source line that ends up in the traceback).

4. **Estimate the boilerplate-to-logic ratio for L41–118.** Count the lines of real
   program (the subscript at L41, the second subscript at L72, the list create at L98 — and
   the three guard *conditions* themselves) versus the total span. *Expected answer:* ~6
   load-bearing lines (3 operations + 3 guard tests) out of ~78 lines ≈ **13:1**
   boilerplate-to-logic — consistent with the §6 diagram's per-guard 13:1, and a hint of
   the documented ~70:1 worst case (`workflow_findings_2026-05-28.md:350-356`).

5. **Generalize.** Take any large function in the same dir (or your own
   `-O2`-and-decompile a C function that uses `goto fail;` error handling) and, *without*
   reading the body top-to-bottom: find the sink, read its one informative line, list the
   loop backbones by their induction variable + `while`/exit-label, and produce a
   pseudocode reconstruction of the happy path. Argue why finding the sink first made the
   rest fast.

> **Checkpoint:** you can now look at a goto-and-refcount-laden decompiled function and
> *subtract* the noise — grey out `Py_INCREF`/`Py_DECREF`/`Py_XDECREF`, recognize the
> per-guard zero-then-`goto`-sink template, find the one `__Pyx_AddTraceback` sink that
> tells you the qualname and per-guard source lines, and read the `do {} while` and
> iterator-protocol backbones for the algorithm they carry. You can also *quantify* the
> noise — a branch's balloon factor is a triage signal, not an accident. Next chapter:
> tracking a single buffer through **in-place mutation across stages** — when the loop
> bodies you just learned to read rewrite the same storage pass after pass, so a name means
> a different quantity at each stage, and the limit that imposes on numeric reproduction.
