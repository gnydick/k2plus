# RE 401 · Chapter 5 — Method and Attribute Idioms: GetAttrStr / SetAttrStr / GetItemInt

> **Objective.** After this chapter you can read the
> `__Pyx_GetAttrStr` / `__Pyx_SetAttrStr` / `__Pyx_GetItemInt` / `__Pyx_SetItemInt`
> family **on sight** and rewrite each call in place as `obj.attr`, `obj.attr = v`,
> `seq[i]`, or `seq[i] = v`. Two payoffs come with the skill. First, the *set* of
> attribute names you encounter across all the `GetAttrStr`/`SetAttrStr` call sites
> **is** the reconstructed class layout — the `cdef` field list of the object, recovered
> for free. Second, telling a **read** (`GetAttrStr`) from a **write** (`SetAttrStr`)
> is exactly what tells you which way data flows — e.g. *capturing a baseline* versus
> *restoring it* — which is often the whole point of the function.

---

## 1. Concept

In RE 301 you learned that the runtime helpers Cython emits — `FUN_00026ad8`,
`FUN_000265b0`, `FUN_0002d990` — had their identities recovered *by decompiling the
helper body once* (RE 301 Ch. 5, seeded by the PLT-thunk recovery in Ch. 4) and were
then written back into the decompilation as inline `/*=name*/` comments. RE 401 Ch. 1 used those annotations to skim a 32k-line frame. This
chapter cashes them in for *meaning*: once you trust the legend, a whole class of lines
stops being indirection and becomes ordinary attribute and subscript access.

The transferable principle is this: **object-oriented code in any compiled language
collapses to a tiny vocabulary of accessor helpers, and each accessor encodes a
*direction*.** A method dispatch, a field read, a field write, an array index — each is a
distinct, named helper with a distinct argument shape. The helper *name* tells you the
operation; its *arguments* tell you the operand and the direction. Reading them is
mechanical, but it is not free: you must hold two facts in your head at once.

1. **The name encodes the operation and the direction.** `GetAttrStr` reads,
   `SetAttrStr` writes. The difference between "this function reads `self.sys_pavl`" and
   "this function writes `self.sys_pavl`" is the difference between *consuming* a value
   and *establishing* one — and at the algorithm level that is the difference between
   "restore the saved PA" and "save the current PA as the baseline." You cannot recover
   the data flow without reading the direction off the helper name.

2. **The attribute-name argument is a piece of the data model.** Every distinct
   `/*=name*/` you see as the second argument to `GetAttrStr`/`SetAttrStr` on the same
   object is one field of that object. Collect them across the whole function and you
   have re-derived the class's field list without ever seeing the source `cdef`. This is
   how you turn "I'm staring at a 27k-line method" into "this object has these fifteen
   fields, and here is which ones the method reads and which it writes."

There is a third member of the family that indexes *sequences* rather than *objects*:
`__Pyx_GetItemInt(seq, i, …)` is `seq[i]` and `__Pyx_SetItemInt(seq, i, v, …)` is
`seq[i] = v`. Same idea — name = operation + direction, first argument = operand — but
the operand is a list/tuple and the key is an integer constant baked into the call.

> **Continuity.** This chapter reads the *body* of the very function whose *wrapper* you
> dissected in RE 301 Ch. 3. There, `FUN_00041f84` was the `__pyx_pw` arg-parse wrapper
> for `PrtouchApax._handle_resault`; its tail call `func_0x0003ac20(iStack_20, iStack_1c)`
> handed `(self, params)` to "the real implementation body at `0x0003ac20`" and Ch. 3
> said chasing it was "the subject of Volume 401." This is that subject. `FUN_0003ac20`
> is the `__pyx_pf` impl — 5,592 lines — and we are about to read its first 130 lines as
> ordinary Python attribute and item access.

---

## 2. The legend you are trusting (and why you may)

Everything in this chapter rests on one table, and the table is not a guess — it is the
shared orientation injected into every extraction agent in
`scratch/apax_extract_workflow.js`. Here is the relevant block verbatim, lead-in
included so you see it is a *contract*, not a footnote:

```js
const LEGEND = `
This file is Ghidra decompiler output of a Cython-compiled Python module
(prtouch_v3_wrapper.cpython-39.so, ARM, Python 3.9.12). Reading guide:

INLINE ANNOTATIONS (trust these — they are recovered ground truth):
  DAT_xxxxxxxx/*=foo*/   = the Python identifier/string constant "foo"
  FUN_xxxxxxxx/*=Bar*/   = a resolved CPython API or Cython helper "Bar"

CYTHON HELPER SEMANTICS (verified by decompiling each helper body):
  Py_DECREF / Py_INCREF / Py_XDECREF  = refcounting — IGNORE as boilerplate
  __Pyx_GetAttrStr(obj, /*=attr*/)    = obj.attr        (attribute read)
  __Pyx_SetAttrStr(obj, /*=attr*/, v) = obj.attr = v    (attribute write)
  __Pyx_GetModuleGlobalName(/*=g*/)   = load global/builtin g  (NameError if absent)
  __Pyx_GetItemInt(seq, i, ...)       = seq[i]          (int index)
  __Pyx_PyObject_CallOneArg(f, a)     = f(a)
```

> Source: `scratch/apax_extract_workflow.js:17-31` (the legend continues to L53 with the
> call/number/type helpers; the conventions block at L40-45 is quoted in §3).

The word that licenses this chapter is **"verified by decompiling each helper body."**
The legend is not asserting these meanings from naming convention — the deliverable
records the verification: `00026ad8`=`__Pyx_GetAttrStr`✓, `000265b0`=`__Pyx_SetAttrStr`✓,
`0002d990`=`__Pyx_GetItemInt`✓, each read from the helper's own body
(`deliverables/prtouch_v3.md:500-510`). And critically, the same passage records that
two of the *original hand-IDs were wrong* and were corrected against the body:
`00030164` was first labelled `SetItemInt` but its body "builds a 2-tuple and calls," so
it is actually `__Pyx_PyObject_Call2Args` (`prtouch_v3.md:506`). That is the discipline:
the legend you trust is the *post-verification* legend, and you should always know which
helpers were confirmed against a body versus guessed from a name.

The conventions block is just as load-bearing:

```js
CONVENTIONS:
  param_1 is almost always 'self' (the PRTouchEndstopWrapper / PrtouchPres / PrtouchApax instance).
  Self-attribute reads/writes via __Pyx_GetAttrStr/__Pyx_SetAttrStr name the field in /*=...*/.
  Local PyObject* temporaries (local_xx, puVarN, iVarN) are intermediate values.
```

> Source: `scratch/apax_extract_workflow.js:40-43`

So when you see `FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1, DAT_xxxx/*=foo*/)`, the
convention `param_1 == self` plus the legend `GetAttrStr == read` give you, with no
further thought, `self.foo` (a read). That is the entire technique. The rest of this
chapter is practice and the two payoffs.

---

## 3. Worked example — read the first 130 lines of `_handle_resault` as attribute access

Open the impl that RE 301 Ch. 3 left dangling. Here is the top of `FUN_0003ac20`,
verbatim, from its header through the `prtouch` attribute read at L119 — the whole
argument-access prologue, so you can see *where* each landmark sits relative to the
function's edges:

```c
/* FUN_0003ac20 @ 0003ac20 (depth 2) */

undefined * FUN_0003ac20(undefined4 param_1,int param_2)

{
  undefined *puVar1;
  /* … ~30 local/temporary declarations elided (L6–L37): puVarN, iVarN, code *pcVar13,
     and the stack slots local_84 … local_30[3] — the declaration wall (Ch. 1 §3) … */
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
    /* … 18-line null-out + goto LAB_0003ae50 error epilogue (L50–L68), elided … */
    goto LAB_0003ae50;
  }
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1-69`
> (declaration wall L6–L37 and the error-epilogue null-out L50–L68 elided; the next
> landmark, the `len` fetch, is ~3 lines below at L70).

The two args match RE 301's prediction exactly: `param_1` is `self`, and `param_2` is
`params` (the `gcmd`/dict-or-tuple argument the wrapper passed). Now read the body as
data accesses, in order. There are two *kinds* of access interleaved here, and learning
to tell them apart is the lesson:

**Item access on `params` (L41-46).** The `Py_IS_TYPE(*(param_2+4), &PyDict_Type)` test
asks "is `params` a `dict`?" (`*(param_2+4)` is the object's `ob_type`). If **not** a
dict (`iVar2 == 0`), it fetches the value with `PyObject_GetItem(param_2, /*=ch*/)` —
that is `params['ch']`. If it **is** a dict, it takes the `FUN_00029448()` path instead
(a specialized dict-fetch helper). Either way the *recovered key* is `ch`, so this line
is `ch = params['ch']`. The same shape repeats immediately for the next key:

```c
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    local_54 = PyObject_GetItem(param_2,DAT_0015e120/*=len*/);
  }
  else {
    local_54 = FUN_00029448();
  }
  if (local_54 == 0) {
    /* … error epilogue (L78–L96), elided … */
    goto LAB_0003ae50;
  }
  local_60 = (undefined *)PyList_New(0);
```

> Source: `FUN_0003ac20@0003ac20.c:70-98` (error epilogue L78–L96 elided).

So far: `ch = params['ch']`, then `len = params['len']`, then `PyList_New(0)` builds an
empty result list (`local_60 = []`). These are **item** accesses — `params[key]` — gated
by the dict-vs-non-dict branch. Hold that thought; the Exercise asks you to explain it.

**Attribute access on `self` (L119).** Now the landmark this chapter is named for. After
the empty-list allocation, the body fetches an *attribute of `self`*:

```c
  local_60 = (undefined *)PyList_New(0);
  puVar8 = local_60;
  if (local_60 == (undefined *)0x0) {
    /* … PyList_New-failed error epilogue (L101–L117), elided … */
    goto LAB_0003ae50;
  }
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar3 == (undefined *)0x0) {
    /* … getattr-failed error epilogue (L121–L137), elided … */
```

> Source: `FUN_0003ac20@0003ac20.c:98-137` (two error epilogues elided; the next landmark
> is at L139, three lines past the snippet).

Apply the legend mechanically. `FUN_00026ad8` is `__Pyx_GetAttrStr` (a **read**);
`param_1` is `self`; `DAT_0015d30c` is `/*=prtouch*/`. Therefore **L119 is
`puVar3 = self.prtouch`** — a read of `self`'s `prtouch` field into a temporary. The
`if (puVar3 == 0)` immediately after is Cython's mandatory "did the attribute lookup
raise?" check; on failure it nulls everything and jumps to the shared error epilogue at
`LAB_0003ae50`. You will see that exact two-line shape — *call the accessor, branch on
NULL to the epilogue* — after **every** `GetAttrStr`/`GetItemInt` in the function. It is
the helper's error-propagation contract, and once you recognize it you skip it as
boilerplate, the same way Ch. 1 taught you to skip the `Py_XDECREF` wall.

**Chained attribute read (L119 → L139).** The very next access proves a subtlety worth
internalizing: `GetAttrStr` reads an attribute off *whatever object you pass it*, not
only `self`. Three lines later:

```c
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d65c/*=unzip_data*/);
  if (puVar4 == (undefined *)0x0) {
    /* … error epilogue (L141–L156), elided … */
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    puVar3 = (undefined *)PyObject_GetItem(param_2,DAT_0015e124/*=ticks*/);
  }
  else {
    puVar3 = (undefined *)FUN_00029448(param_2,DAT_0015e124/*=ticks*/);
  }
```

> Source: `FUN_0003ac20@0003ac20.c:139-165` (one error epilogue L141–L156 elided).

L139 reads `GetAttrStr(puVar3, /*=unzip_data*/)` — but `puVar3` is the result of L119,
i.e. `self.prtouch`. So `puVar4 = self.prtouch.unzip_data` — a **chained** attribute
read, the bound method `unzip_data` fetched off the `prtouch` sub-object. (Note this
corrects a simplification in the workflow notes, which wrote `self.unzip_data`
(`workflow_findings_2026-05-28.md:259`); the decomp is unambiguous that `unzip_data`
lives on `self.prtouch`, not `self`.) Then L158 `Py_DECREF(puVar3)` releases the
temporary `prtouch` reference now that the bound method is captured, and L159-165 does
the *third* item access — `ticks = params['ticks']` — via the same dict-vs-non-dict
branch you saw twice already. The call that consumes all this (`self.prtouch.unzip_data(
params['ticks'])`) is built a few lines further down through the
`PyFunction_Type`/`PyCFunction_Type` dispatch at L204-213.

Stack those four readings and the opaque prologue reads back as Python:

```python
def _handle_resault(self, params):              # FUN_0003ac20, py def line 0x1a9 = 425
    ch    = params['ch']                         # L41-46  (item access, dict-or-tuple gated)
    n     = params['len']                        # L70-77  (params['len'])
    out   = []                                   # L98     PyList_New(0)
    fn    = self.prtouch.unzip_data              # L119 self.prtouch ; L139 .unzip_data
    times = fn(params['ticks'])                  # L159-165 params['ticks'] ; call at L204-213
    ...
```

Every line of that reconstruction is a mechanical application of the legend to a real
call site — no inference, no "probably." That is what "read on sight" means.

---

## 4. Worked example — direction is the algorithm: `sys_pavl` capture vs restore

The `_handle_resault` prologue shows the *mechanics*. The payoff of reading *direction*
shows up in the pressure-advance tuner `cmd_AUTO_APAX` (`FUN_0011a248`), where the **same
attribute** `sys_pavl` is both written and read, and which-is-which is the entire data
flow. We met this exact line in the deliverable's worked read:

> `FUN_000265b0/*=PyObject_SetAttrString*/(self, DAT_0015ed84/*=sys_pavl*/, puVar18)`
> reads cleanly as `self.sys_pavl = puVar18`, confirming on the spot that `sys_pavl` is
> the baseline-PA restore target in apax's abort path.

> Source: `deliverables/prtouch_v3.md:478-482`

(`000265b0` is the same helper the legend calls `__Pyx_SetAttrStr`; the deliverable's
earlier hand-ID `PyObject_SetAttrString` is the same operation — a write — and was later
confirmed against the body, `prtouch_v3.md:502`.) Now find it in the decompilation. **The
baseline write** is at L3748:

```c
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                    local_48 = (undefined4 *)0x0;
                                                    iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/,
                                                                         puVar18);
                                                    if (iVar9 < 0) {
                                                      /* … SetAttr-failed error null-out (L3751–…) … */
```

> Source:
> `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:3745-3751`

`SetAttrStr(self, /*=sys_pavl*/, puVar18)` ⇒ **`self.sys_pavl = puVar18`** — a write. The
`if (iVar9 < 0)` is the *write*'s error contract: `SetAttrStr` returns an `int` status
(`< 0` on failure), where `GetAttrStr` returned a pointer (`== 0` on failure). **The
return-shape of the error check is itself a read/write tell**: branch on `< 0` ⇒ a
setter; branch on `== 0`/NULL ⇒ a getter. The workflow notes pin what `puVar18` holds
here: `self.sys_pavl = extruder.extruder_stepper.pressure_advance` — the **baseline
capture** (`workflow_findings_2026-05-28.md:24`, cited as L3748). So this write *saves
the printer's current PA* so it can be restored later.

Now the **read**, ~2,170 lines deeper, at L5921:

```c
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar18);
                                                        puVar18 = (undefined4 *)
                                                                  FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed84/*=sys_pavl*/)
                                                        ;
                                                        puVar24 = DAT_0015ee10/*=SET_PRESSURE_ADVANCE ADVANCE=%.3f*/;
                                                        if (puVar18 == (undefined4 *)0x0) {
```

> Source: `FUN_0011a248@0011a248.c:5918-5924`

`GetAttrStr(self, /*=sys_pavl*/)` ⇒ **`puVar18 = self.sys_pavl`** — a read, error-checked
by `== 0` (pointer NULL), exactly the getter contract. And look at the *very next line*:
`puVar24 = /*=SET_PRESSURE_ADVANCE ADVANCE=%.3f*/`. The read of `sys_pavl` immediately
feeds a `SET_PRESSURE_ADVANCE` gcode format string — i.e. this read *applies* the saved
PA value. Direction told you everything: the **write** at L3748 is *capture the
baseline*; the **read** at L5921 is *apply/restore it*. Same field, opposite roles, and
the only thing distinguishing them in the decompilation is `Set` vs `Get` and the
`< 0` vs `== 0` error check.

The pattern recurs through the function — a second baseline write at L8898
(`SetAttrStr(self, /*=sys_pavl*/, puVar17)`, error-checked `< 0`,
`FUN_0011a248@0011a248.c:8898`) and further reads at L8911/8949/9002/27315 — and it is
how the deliverable concluded `sys_pavl` is the *restore target*: a value you only ever
*read to apply* and *write to checkpoint* is, by definition, a saved baseline.

A second field shows the identical capture/restore signature in miniature — `run_cont`,
the continue-iteration bound. A **read** at L932:

```c
                                  else {
                                    local_50 = (undefined4 *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d4fc/*=run_cont*/);
                                    if (local_50 == (undefined4 *)0x0) {
```

> Source: `FUN_0011a248@0011a248.c:931-933`

— `local_50 = self.run_cont` (getter; NULL-checked) — paired with a **write** at L1214:

```c
                                          iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015d4fc/*=run_cont*/,local_54);
                                          if (iVar9 < 0) {
```

> Source: `FUN_0011a248@0011a248.c:1214-1215`

— `self.run_cont = local_54` (setter; `< 0`-checked). The workflow notes read these two
together as `self.run_cont = gcmd.get_int('CUT_CONT', default=self.run_cont)` — a
*read-then-write* that "reads-and-persists `self.run_cont`"
(`workflow_findings_2026-05-28.md:20-21`, citing L932 and L1214). You could only derive
"reads the old value, then overwrites with the gcmd default" by noticing one site is a
`Get` and the other a `Set`. **Direction is not a detail; it is the dataflow.**

---

## 5. The item idiom — `GetItemInt` is `seq[i]` with a constant index

The third family member indexes a *sequence* by an integer literal. Back in
`_handle_resault`, after the bound method is assembled, the function pulls a fixed
element out of a local list:

```c
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_6c,1,0);
  if (puVar4 != (undefined *)0x0) {
    FUN_00026bb0/*=Py_DECREF*/(local_6c);
    uVar12 = *(undefined4 *)(puVar4 + 4);
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
```

> Source: `FUN_0003ac20@0003ac20.c:306-311`

Read `FUN_0002d990` as `__Pyx_GetItemInt(local_6c, 1, 0)` ⇒ **`local_6c[1]`**. The
second argument `1` is the integer index (a *constant*, baked into the call — that is
what distinguishes `GetItemInt` from the general `PyObject_GetItem` you saw fetching
`params['ch']` with a *string* key); the trailing `0` is a flags/boundscheck argument you
ignore. The error contract is the *getter* shape again — here written as the positive
test `if (puVar4 != 0)` guarding the success path, with the failure falling through.
Other index constants appear at the same call site shape elsewhere in the function —
`GetItemInt(puVar8, 5, 0)` ⇒ `puVar8[5]` (L1130), `GetItemInt(puVar9, 6, 0)` ⇒
`puVar9[6]` (L1187) — each a fixed-offset unpack of a list or tuple.

Two cautions the legend embeds:

- **`GetItemInt` = integer index; `PyObject_GetItem` = arbitrary key.** Both are subscript
  reads (`seq[k]`), but the *Int* variant has the index as an immediate argument, so the
  key is recoverable directly from the call (`1`, `5`, `6`). The general
  `PyObject_GetItem(params, /*=ch*/)` carries its key as a recovered `DAT_` string. Don't
  conflate them: one tells you "element 1 of a sequence," the other "the `'ch'` entry of a
  mapping."
- **The write side exists but is rarer.** `__Pyx_SetItemInt` (`seq[i] = v`) is the
  mirror; the deliverable lists `FUN_00030164` for it (`prtouch_v3.md:475`) — though note
  *that* address was later re-identified as `__Pyx_PyObject_Call2Args` after its body was
  decompiled (`prtouch_v3.md:506`). This is the §2 lesson made concrete: when a helper's
  identity matters to your conclusion, confirm it against the body, because the
  hand-labelled `SetItemInt` here was the *wrong* function. In the spans we read, item
  access is read-only (`GetItemInt`), consistent with unpacking incoming MCU stream
  records.

---

## 6. The payoff — the attribute set IS the reconstructed class

Here is why reading these idioms is worth a whole chapter and not a footnote: **collect
every distinct `/*=name*/` passed to `GetAttrStr`/`SetAttrStr` with `param_1` (`self`) as
the object, and you have re-derived the class's field list** — the `cdef` layout — without
ever seeing the source. Scanning the `cmd_AUTO_APAX` decompilation for that exact pattern
yields, among others, these real call sites (address column is the decomp line, op column
is Get/Set):

```text
L932   Get  self.run_cont          L1214  Set  self.run_cont
L3748  Set  self.sys_pavl          L5921  Get  self.sys_pavl
L1404  Get  self.printer           L2733  Get  self.toolhead
L2936  Get  self.prtouch           L4527  Set  self.sys_limt
L4661  Get  self.run_limt          L8876  Get  self.oft_rest
L6633  Get  self.max_pavl          L6782  Get  self.acq_tkms
L6944  Get  self.apax_time         L7334  Get  self.apax_espd
L8149  Get  self.ned_hold          L8192  Get  self.cal_fter
L11000 Get  self.run_pose          L11342 Get  self.apa_limt
```

> Sources (each line verified verbatim in
> `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c`):
> `run_cont` L932/L1214; `sys_pavl` L3748/L5921; `printer` L1404; `toolhead` L2733;
> `prtouch` L2936; `sys_limt` L4527; `run_limt` L4661; `oft_rest` L8876; `max_pavl`
> L6633; `acq_tkms` L6782; `apax_time` L6944; `apax_espd` L7334; `ned_hold` L8149;
> `cal_fter` L8192; `run_pose` L11000; `apa_limt` L11342. `enable_accu_g28` is read in a
> sibling method, `prec_get_zeor_z`/`FUN_000854f8@000854f8.c:50`.

That table is a class definition. The names tell a story even before you read the
arithmetic: `sys_pavl`/`sys_limt` are the *system baselines* (only ever Set-then-Get =
capture/restore — see §4); `run_cont`/`run_limt`/`run_pose` are the *per-run* working
copies; `apa_limt`/`max_pavl`/`oft_rest` are the *search bounds and offset* for the PA
bisection; `apax_time`/`apax_espd` are the *accumulated sample streams* (the very buffers
`_handle_resault` in §3 was filling). You recovered the data model of a class from a
stripped binary purely by reading attribute idioms — which is the chapter's headline.

> **Honesty note (preserve the unknowns).** The brief for this chapter suggested an
> `err_vari`/`err_dead` pair as candidate fields. I searched the entire `evidence/`
> corpus and found **no** `GetAttrStr`/`SetAttrStr` site with those names
> (`Grep "=err_vari\*/|=err_dead\*/"` → no matches), so they are **omitted** from the
> reconstructed layout rather than drawn from memory. The diagram below contains only
> fields I can cite to a real call site. If a later dump surfaces them, add them — but a
> class diagram is a claim, and every box in it must point at a line.

---

## 7. Diagram — `PRTouchEndstopWrapper` / `PrtouchApax`, reconstructed from accessor call sites

The boxes are fields recovered *only* from `GetAttrStr`/`SetAttrStr` call sites in §6;
the arrows record the direction(s) observed (R = read via `GetAttrStr`, W = write via
`SetAttrStr`). A field with both R and W in the body is a working/checkpoint value; a
field seen only R is read from elsewhere (config/init); a Set-then-Get baseline is
called out.

```{mermaid}
classDiagram
    class PrtouchApax_cmd_AUTO_APAX {
        +run_cont   : R/W  (continue-iter bound; read old, write gcmd default)
        +sys_pavl   : W then R  (baseline PA: capture L3748 / restore L5921)
        +sys_limt   : W  (kinematics-limit baseline snapshot L4527)
        +run_limt   : R  (per-run kinematics limits L4661)
        +run_pose   : R  (per-run pose L11000)
        +apa_limt   : R  (PA upper-bound guard L11342)
        +max_pavl   : R  (max PA L6633)
        +oft_rest   : R  (PA offset added to bisection midpoint L8876)
        +acq_tkms   : R  (acquisition tick window L6782)
        +apax_time  : R  (accumulated tick stream L6944)
        +apax_espd  : R  (accumulated e-speed stream L7334)
        +ned_hold   : R  (L8149)
        +cal_fter   : R  (L8192)
        +printer    : R  (host objects L1404)
        +toolhead   : R  (host objects L2733)
        +prtouch    : R  (sub-object; owns unzip_data L2936)
    }

    class PrtouchApax__handle_resault {
        reads self.prtouch (L119)
        then self.prtouch.unzip_data (L139, chained)
        params['ch'] / params['len'] / params['ticks']  (item access, L41/70/161)
        local_6c[1]  (GetItemInt, L307)
    }

    PrtouchApax_cmd_AUTO_APAX --> sys_pavl_baseline : Set L3748 (capture)
    sys_pavl_baseline --> PrtouchApax_cmd_AUTO_APAX : Get L5921 (apply, feeds SET_PRESSURE_ADVANCE)
    class sys_pavl_baseline { saved pressure-advance }
```

The diagram is not decoration: each member is one row of the §6 table, and the
`sys_pavl` capture→apply arrows are the §4 dataflow. Reading the accessor idioms *is*
drawing this picture.

---

## 8. Recreate-anywhere recipe

The helper *names* are Cython-specific; the *move* — "accessor name = operation +
direction; operand-name argument = data-model field" — is universal.

1. **Establish the legend, verified.** Identify the runtime's accessor helpers and
   confirm each against its body once (RE 301 Ch. 4–5 — PLT-thunk recovery then
   helper-body identification against CPython source), not by name alone. For Cython:
   `__Pyx_GetAttrStr`/`__Pyx_SetAttrStr`/`__Pyx_GetItemInt`/`__Pyx_SetItemInt`. Record
   *which were body-confirmed* vs guessed (the §2 `SetItemInt`→`Call2Args` correction is
   why).
2. **Pin `self`.** In a method, the first argument is the receiver (`param_1` here).
   Every accessor whose object is `self` names a field of `self`'s class.
3. **Read operation + direction off the helper name.** `Get*` reads, `Set*` writes. Cross-
   check with the *error contract*: getters branch on NULL (`== 0`), setters on a negative
   status (`< 0`). The error-check shape alone disambiguates a getter from a setter even
   if the annotation were missing.
4. **Read the operand off the arguments.** Object + `/*=name*/` ⇒ `obj.name`. Sequence +
   integer literal ⇒ `seq[i]`. Sequence/mapping + string key ⇒ `seq[key]`
   (`PyObject_GetItem`, not the *Int* variant).
5. **Follow chains.** `GetAttrStr(t, /*=b*/)` where `t` came from
   `GetAttrStr(self, /*=a*/)` is `self.a.b`. Don't assume every `GetAttrStr` reads `self`.
6. **Harvest the field set = the class.** Collect distinct `self`-attribute names across
   the whole function; that list is the reconstructed `cdef` layout. Tag each field
   read-only / write-only / read-write — that classification is most of the semantics.

What changes off-target: **C++** field access is offset arithmetic off `this`
(`*(this + 0x10)`), so there is no name to read — you recover the layout from RTTI/debug
info or by clustering offsets, and "direction" is whether the offset is an lvalue or
rvalue. **Go** method calls go through interface tables; field access is offset-based
like C++. **.NET/JVM** keep named field/method tokens in metadata, so the accessor *does*
carry the name (closest to this chapter). **Plain CPython C-API** (non-Cython) uses
`PyObject_GetAttrString`/`PyObject_SetAttrString` directly — same read/write split, same
NULL-vs-`<0` contract, no `__Pyx_` prefix.

---

## 9. Pitfalls

- **Reading a write as a read (or vice-versa) because you ignored the prefix.** The two
  helpers differ by three letters (`Get`/`Set`) and you will skim past it. Symptom: you
  conclude a function *uses* a value it actually *establishes*, inverting the dataflow
  (you'd call the §4 capture an apply). Fix: never read the operand without first reading
  `Get` vs `Set`; confirm with the error-check shape (`==0` getter / `<0` setter).

- **Assuming every `GetAttrStr(x, …)` reads `self`.** L139 reads `unzip_data` off
  `self.prtouch`, not `self` — a chained access. Symptom: you invent a `self.unzip_data`
  field that doesn't exist (the workflow notes did exactly this,
  `workflow_findings_2026-05-28.md:259`). Fix: trace the *object* argument back to where
  it was produced before naming the attribute's owner.

- **Trusting a helper ID that was never body-confirmed.** `FUN_00030164` was hand-labelled
  `__Pyx_SetItemInt` and is actually `__Pyx_PyObject_Call2Args` (`prtouch_v3.md:506`). If
  you'd read it as `seq[i] = v` you'd have hallucinated a write. Symptom: a "write" with a
  weirdly-shaped operand list. Fix: when a helper's identity changes your conclusion,
  decompile its body (§2) before relying on it.

- **Confusing `GetItemInt` (constant index) with `PyObject_GetItem` (key).** Both are
  `seq[k]` reads. Symptom: you report "element 'ch'" or "the `1` entry of a dict." Fix:
  integer-literal second arg ⇒ positional `seq[i]`; `DAT_`-string second arg ⇒ keyed
  `mapping[key]`.

- **Putting a field in the class diagram you can't cite.** A reconstructed layout is a
  set of claims; an uncited box (like the `err_vari`/`err_dead` the §6 note dropped) is a
  fabrication waiting to mislead the next reader. Fix: every member must point at a real
  `Get`/`Set` line.

---

## 10. Exercise

You have `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c`
(the 5,592-line `_handle_resault` impl) and the legend in
`scratch/apax_extract_workflow.js`.

1. **Scan L41–L130 and list every distinct attribute/item access** with (a) the recovered
   name, (b) the operand (`self` / `self.prtouch` / `params` / a local), and (c) the
   direction (read/write). *Checkable result:* you should find the item reads
   `params['ch']` (L43), `params['len']` (L72), `params['ticks']` (L161); the attribute
   reads `self.prtouch` (L119) and `self.prtouch.unzip_data` (L139, chained); and **zero
   writes** in this span (the prologue only *reads* its inputs). If you wrote down a
   `SetAttrStr`, re-check — there isn't one here.

2. **Assemble the partial signature** `def _handle_resault(self, params): …` and justify
   each parameter: `self` from the `param_1` convention (`apax_extract_workflow.js:41`),
   `params` from the fact that *every* item access in §3 fetches off `param_2` by key.
   Cross-check your `def` line against RE 301 Ch. 3, which derived the same signature from
   the *wrapper* `FUN_00041f84` (`03_name-recovery.md:129-130`) — two independent
   derivations, the golden rule.

3. **Explain the `Py_IS_TYPE(*(param_2+4), &PyDict_Type)` branch at L41.** Why does the
   function test `params`'s type before each fetch, and what is the difference between the
   `iVar2 == 0` arm (`PyObject_GetItem(params, /*=ch*/)`) and the `else` arm
   (`FUN_00029448(...)`)? *Answer sketch:* `gcmd`-style args arrive sometimes as a `dict`
   (keyword call) and sometimes as a non-dict sequence/object (positional); when it *is* a
   dict the function takes the specialized dict-fetch (`FUN_00029448`), otherwise the
   generic `PyObject_GetItem` — but both retrieve the same recovered key, so the *value*
   read is `params['ch']` regardless. (This is the runtime echo of the `__pyx_pw`
   wrapper's dict-vs-tuple arg dispatch you read in RE 301 Ch. 3 §2,
   `03_name-recovery.md:60-85`.)

4. **Generalize.** Take any compiled OO binary on your machine (a Cython `.so`, or a C++
   class compiled at `-O2`). Find ten field accesses and classify each read/write and
   name/offset. For the C++ case, argue why you *can't* read the field name off the call
   the way you can here, and what artifact (RTTI, debug info, or offset clustering) you'd
   need instead — i.e. why the named-accessor case is the *easy* one.

> **Checkpoint:** you can now read the `GetAttrStr`/`SetAttrStr`/`GetItemInt`/`SetItemInt`
> family on sight, rewrite each as `obj.attr`, `obj.attr = v`, or `seq[i]`, tell a read
> from a write by both the helper prefix and its error contract, and harvest the full set
> of accessed attribute names into a reconstructed class layout. Next chapter: reading the
> compiled **branch and guard idioms** at the attribute reads you just learned to decode —
> the `==` dispatch ladder, the `IsTrue` truthiness gate, the `Py_IS_TYPE` exact-type
> check, and the `RichCompare` operator selector.
