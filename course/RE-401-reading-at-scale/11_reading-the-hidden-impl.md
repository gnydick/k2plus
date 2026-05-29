# RE 401 · Chapter 11 — Inside the Hidden Impl: Reading `__pyx_pf` End to End

> **Objective.** After this chapter you can take a freshly-decompiled `__pyx_pf`
> implementation body — the *real* method, reached through the `PyMethodDef → __pyx_pw
> → __pyx_pf` indirection of Chapters 9–10 — and read it to a **verified
> Python-equivalent** of the method. Every idiom from Movement B converges here:
> the attribute/item accessors (Ch. 5) give you the data model, the boxed arithmetic
> (Ch. 6) gives the math, the loop backbones (Ch. 7) give the structure, the in-place
> staging (Ch. 8) tells you what is a moving target. And then you do the one thing that
> turns a *reading* into a *spec*: you cross-check the recovered behavior against an
> **independent source** — here, the nozzle-MCU data dictionary that defines, byte for
> byte, the wire fields the method unpacks — so the result rests on **two agreeing
> sources, not one act of reading**.

---

## 1. Concept

Everything before this chapter was preparation. RE 301 turned `DAT_0015d65c` into
`unzip_data` and `FUN_00026ad8` into `__Pyx_GetAttrStr`. RE 401 Ch. 1 taught you to
fix a giant's frame; Ch. 5–8 taught you to read its idioms; Ch. 9–10 taught you to
*find* the hidden impl behind the `__pyx_pw` wrapper's computed tail-call. You now have,
sitting in front of you, the decompiled body of a real method. This chapter is about
**finishing the job**: reading that body all the way to a Python function you would
stake a port on.

There are two halves to "finishing," and the second is the one beginners skip.

The first half is *convergence*. A `__pyx_pf` body is not a new kind of puzzle — it is
all the puzzles you already solved, stacked. Read the accessors and you have the **data
model** (which attributes of `self` and which keys of the argument dict the method
touches). Read the calls and you have the **operations**. Read the loop backbones and
you have the **structure**. The skill at this point is not learning a new idiom; it is
*applying every idiom you know in one pass over one function* and writing down the Python
as you go.

The second half is *triangulation*, and it is the whole reason this is RE and not
guesswork. A reading of a single source — even a careful, idiom-by-idiom reading of real
decompiled code — is **one source**. The golden rule of this entire series (Vol 101) is
that a claim is solid when **two independent sources agree**. So once you have read the
impl, you ask: *what else, that I did not derive from this binary, must also be true if
my reading is right?* For a method that consumes an MCU response, the answer is sitting
in the firmware's own **data dictionary** — the table the MCU and host both compile
against, which defines the exact name, count, and type of every field on the wire. If
your reading says the method unpacks three streams called `ticks`, `datas`, `espds`, and
the MCU dictionary *independently* says the response carries exactly those three fields,
you have two sources agreeing. If they disagree, one of them is wrong and you have just
found a bug in your reading (or a firmware-vs-host skew worth documenting).

The transferable principle: **a recovered behavior is a hypothesis until an independent
artifact confirms it; a consumer's reading and the producer's interface specification are
two such artifacts, and the best specs cite both.**

Our worked target is `PrtouchApax._handle_resault` — the host-side handler for the
nozzle MCU's `resault_prtouch_apax` response. We reached its impl in Ch. 10: the
`PyMethodDef` at `0x1559f4` named `PrtouchApax._handle_resault`, its `ml_meth` pointing
at the `__pyx_pw` wrapper `FUN_00041f84` (the very function RE 301 Ch. 3 dissected),
which tail-calls the `__pyx_pf` impl at the computed address `0x0003ac20`
(`workflow_findings_2026-05-28.md:237-247`). That impl is the file we read in this
chapter, and the nozzle-MCU dictionary `evidence/2026-05-28_noz_mcu_F008.dict.json` is
our second source.

---

## 2. The impl prologue — pinning identity and the data model in one pass

Open the impl. It is 5,595 lines (`wc -l … FUN_0003ac20@0003ac20.c → 5595`), so the
frame technique of Ch. 1 applies: read the header, the entry shape, the first real
statements, and the epilogue, and skip the declaration wall. Here is the top exactly as
Ghidra renders it, after the RE 301 name + thunk maps were applied (the `/*=…*/`
comments are the recovered ground truth from `scratch/apax_extract_workflow.js:21-24`):

```c
/* FUN_0003ac20 @ 0003ac20 (depth 2) */

undefined * FUN_0003ac20(undefined4 param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined *puVar3;
  /* … ~30 more temporaries + stack locals elided (L7–L37): the declaration wall … */
  undefined *local_30 [3];
  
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

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1-47`
> (the declaration wall L7–L37 elided — all the same `undefined *`/`int`/`code *` shape).

Three landmarks, three facts, before any algorithm:

1. **The header `(depth 2)`** (L1) is Ghidra's note that this function was *not* reached
   from an exported symbol — it was decompiled by address because Ch. 10 walked the
   method table to it. "depth 2" means two hops from the symbol root (`pw` → `pf`). That
   is your reminder you are inside the **hidden impl**, the place RE 301 Ch. 3's landmark
   #7 promised "is the subject of Volume 401."

2. **The entry shape `(undefined4 param_1, int param_2)`** (L3). Two arguments — the
   `(self, params)` convention that RE 301 §2 recovered for `_handle_resault`'s wrapper.
   `param_1` is the `PrtouchApax` instance (`self`); `param_2` is the response object
   (`params`) the wrapper handed down. We confirm `param_2` is a dict-or-mapping
   immediately: L41 tests `Py_IS_TYPE(*(param_2 + 4), &PyDict_Type)` — *is `params` exactly
   a `dict`?* — and branches to a fast `dict` path (`FUN_00029448`) or the generic
   `PyObject_GetItem` (Ch. 5's subscript idiom). Either way, **L43 reads
   `params['ch']`** (`DAT_0015d344/*=ch*/`) into `local_64`. The function's first act is
   to pull the channel index off the response.

3. **The data model starts accumulating on sight.** This first subscript already gives
   us one wire field (`ch`) and one local binding (`local_64 = params['ch']`). Read on a
   few lines (L70–L72 in the file) and the same dict-or-mapping idiom fetches
   `params['len']` (`DAT_0015e120/*=len*/`) into `local_54`. Two of the response's
   fields are now named, and we have not read past line 72.

Then comes the first attribute fetch off `self` — the landmark RE 301 Ch. 3 named "the
real implementation body," now legible:

```c
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar3 == (undefined *)0x0) {
    /* … abort: set local_80 = 0x4a3a; local_7c = 0x1ab; null everything; goto LAB_0003ae50 … */
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d65c/*=unzip_data*/);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:119-139`
> (the 18-line abort block L120–L137 elided — it is the null-everything-and-goto pattern
> of §6).

Read with Ch. 5's accessor idiom: L119 is `self.prtouch` (a `GetAttrStr` *read* of the
`prtouch` attribute into `puVar3`), and L139 is `self.prtouch.unzip_data` (a second
`GetAttrStr`, this time off `puVar3`, fetching the **bound method** `unzip_data`). So the
method's machinery is: get `self.prtouch`, get its `unzip_data`, and — as the next
sections show — call it once per stream. The data model now reads:

| Local | Recovered binding | Source line | Idiom (Ch.) |
|---|---|---|---|
| `local_64` | `params['ch']` | L43 | item read (Ch. 5) |
| `local_54` | `params['len']` | L72 | item read (Ch. 5) |
| `puVar3` | `self.prtouch` | L119 | attr read (Ch. 5) |
| `puVar4` | `self.prtouch.unzip_data` | L139 | bound-method read (Ch. 5) |

That table is the payoff of "convergence": four lines of idiom-reading and the data model
is already half-built — and we have not yet touched the algorithm.

---

## 3. Landmark 1 — the three `unzip_data` calls: one per MCU stream

The structural backbone of this method is *three near-identical blocks*, each fetching one
raw byte-string field off `params`, then calling `self.prtouch.unzip_data` on it. The
three blocks are the heart of the method and the first thing to confirm against the MCU
side. Here they are, each shown with its surrounding fetch so you can see *which* field it
unzips.

**Stream 1 — `ticks` (the `unzip_data` bound-method fetch at L139, the field fetch at
L161):**

```c
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d65c/*=unzip_data*/);
  /* … abort block elided … */
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    puVar3 = (undefined *)PyObject_GetItem(param_2,DAT_0015e124/*=ticks*/);
  }
  else {
    puVar3 = (undefined *)FUN_00029448(param_2,DAT_0015e124/*=ticks*/);
  }
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:139-165`
> (the L140–L157 abort block elided).

**Stream 2 — `datas` (`unzip_data` re-fetched at L423, field at L444):**

```c
        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015d65c/*=unzip_data*/);
        /* … abort block elided … */
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
        if (iVar2 == 0) {
          puVar9 = (undefined *)PyObject_GetItem(param_2,DAT_0015d64c/*=datas*/);
        }
        else {
          puVar9 = (undefined *)FUN_00029448();
        }
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:423-448`
> (the L424–L441 abort block elided).

**Stream 3 — `espds` (`unzip_data` re-fetched at L642):**

```c
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d65c/*=unzip_data*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4b1b;
          local_7c = 0x1ad;
          /* … null everything … */
          goto LAB_0003ae50;
        }
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:642-659`.

Three `__Pyx_GetAttrStr(..., DAT_0015d65c/*=unzip_data*/)` call sites — **L139, L423,
L642** — and the field each one is paired with: `ticks` (`DAT_0015e124`, L161), `datas`
(`DAT_0015d64c`, L444), and (a few lines below the third `unzip_data` fetch) `espds`. The
pattern is mechanical and identical: *test dict, subscript the field, fetch the
`unzip_data` method, call it.* In Python:

```python
times = self.unzip_data(params['ticks'])   # block @ L139/L161
datas = self.unzip_data(params['datas'])    # block @ L423/L444
espds = self.unzip_data(params['espds'])    # block @ L642
```

(The findings doc records the same three sites at L139/L423/L642,
`workflow_findings_2026-05-28.md:260-261`. Note the decompile shows `self.prtouch.unzip_data`;
the deliverable's confirmed body abbreviates it `self.unzip_data` — `prtouch` is the
wrapper-to-core delegation. The *count* and the *field names* are what we triangulate, and
those are unambiguous.)

**Why "three" matters.** A reader who saw only the first block might write a one-stream
handler. A reader who counted *blocks* sees three. But "three" is exactly the kind of
claim that wants a second source — and §5 supplies it.

---

## 4. Landmark 2 — the clock-conversion chain: MCU 32-bit tick → host print-time

The `ticks` stream is not used raw. Between unzipping it and storing it, the method runs
each value through a two-step conversion that turns an MCU hardware tick into a host
print-time in seconds. This is the most *algorithmically* interesting span in the method,
and it is a textbook Ch. 5 + Ch. 7 read: a chain of attribute fetches feeding a call. Here
it is, verbatim and contiguous (L887–L951), abort blocks left in so you can see how the
chain guards each fetch:

```c
    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015e128/*=clock_to_print_time*/);
    if (puVar3 == (undefined *)0x0) {
      local_80 = 0x4a9f;
      local_7c = 0x1ab;
      /* … null everything … */
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_84 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
    if (local_84 == (undefined *)0x0) {
      local_80 = 0x4aa2;
      local_7c = 0x1ab;
      /* … null everything … */
      goto LAB_0003ae50;
    }
    puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_84,DAT_0015e12c/*=clock32_to_clock64*/);
    if (puVar6 == (undefined *)0x0) {
      local_80 = 0x4aa4;
      local_7c = 0x1ab;
      /* … null everything … */
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_84);
    iVar11 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar6 + 4),&PyMethod_Type);
    if ((iVar11 == 0) || (iVar11 = *(int *)(puVar6 + 0xc), iVar11 == 0)) {
      iVar11 = 0;
      local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar6,iVar5);
    }
    else {
      puVar10 = *(undefined **)(puVar6 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar11);
      FUN_00027a8c/*=Py_INCREF*/(puVar10);
      FUN_00026bb0/*=Py_DECREF*/(puVar6);
      local_3c = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar10,iVar11,iVar5);
      puVar6 = puVar10;
    }
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:887-952`.

Walk it with the Ch. 5 accessor legend and the Ch. 7 call-shape legend:

- **L887** `__Pyx_GetAttrStr(local_3c, "clock_to_print_time")` → fetch the bound method
  `clock_to_print_time` (off the object in `local_3c`, which a few lines earlier was set
  to `self.mcu` — see the immediately-following re-fetch).
- **L907** `__Pyx_GetAttrStr(param_1, "mcu")` → `self.mcu`.
- **L924** `__Pyx_GetAttrStr(local_84, "clock32_to_clock64")` → `self.mcu.clock32_to_clock64`.
- **L941–L951** the `Py_IS_TYPE(..., &PyMethod_Type)` test then
  `__Pyx_PyObject_CallOneArg` / `__Pyx_PyObject_Call2Args` — Ch. 7's "is this a bound
  method?" dispatch. Either way, this is **calling** `clock32_to_clock64(t)` on a tick
  value (`iVar5`) and then handing the result to `clock_to_print_time`.

So the composition is, per tick:

```python
t_print = self.mcu.clock_to_print_time(self.mcu.clock32_to_clock64(t))
```

`clock32_to_clock64` widens the MCU's 32-bit free-running counter to the host's 64-bit
clock (it disambiguates wraps using the host's notion of current time);
`clock_to_print_time` then maps that 64-bit MCU clock onto the print's time axis in
seconds. This is **the** load-bearing transform of the handler: the load-cell samples
(`datas`) and extruder speeds (`espds`) are meaningless without a common time base, and
this chain is what puts the `ticks` stream onto the host's print-time axis so the three
streams can be correlated downstream (in `cmd_AUTO_APAX`). The findings doc records the
chain at the same lines (`workflow_findings_2026-05-28.md:262-264`, citing L887/907/924/944/951).

---

## 5. The independent second source — the nozzle-MCU data dictionary

Here is the triangulation step, and it is short because the work was done by the MCU
toolchain: the firmware embeds a **data dictionary** — the table that both the MCU's
command parser and the host's command layer compile against — naming every command,
response, and its exact field list and types. We have it as
`evidence/2026-05-28_noz_mcu_F008.dict.json`. Inside its `responses` object, verbatim:

```json
"resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s":94
```

> Source: `evidence/2026-05-28_noz_mcu_F008.dict.json` (the `responses` map; response id 94).
> The companion start command is also present:
> `"start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u":39`.

Read the format string the way RE 201 taught you to read a Klipper data-dictionary line:
each `name=%fmt` pair is one wire field. `oid=%c` and `ch=%c` and `len=%c` are single
bytes (the object id, the channel, and a length); `ticks=%.*s`, `datas=%.*s`,
`espds=%.*s` are three **counted byte-strings** (`%.*s` = "length-prefixed blob"). So the
MCU, *independently of anything we read in the host binary*, declares that this response
carries **exactly three variable-length streams, named `ticks`, `datas`, `espds`** —
plus the `ch` selector and a `len`.

Now lay the two sources side by side:

| Fact | Source A: the host impl (`FUN_0003ac20`) | Source B: the MCU dict |
|---|---|---|
| Field `ch` exists | `params['ch']` read at L43 | `ch=%c` |
| Field `len` exists | `params['len']` read at L72 | `len=%c` |
| Stream `ticks` exists | `unzip_data(params['ticks'])`, L139/L161 | `ticks=%.*s` |
| Stream `datas` exists | `unzip_data(params['datas'])`, L423/L444 | `datas=%.*s` |
| Stream `espds` exists | `unzip_data(params['espds'])`, L642 | `espds=%.*s` |
| **Exactly three streams** | three `unzip_data` blocks, no more | three `%.*s` fields, no more |

Every row agrees, and the *count* — the claim most at risk from a single reading — agrees
on both sides: three `unzip_data` blocks in the consumer, three `%.*s` streams in the
producer's interface. This is the moment a *reading* becomes a *spec*. The deliverable
makes exactly this cross-check explicit:

> "Matches the nozzle-MCU dict cmd `resault_prtouch_apax … ticks=%.*s datas=%.*s
> espds=%.*s` (`evidence/2026-05-28_noz_mcu_F008.dict.json`)."
> — `deliverables/prtouch_v3.md:685-687`

The MCU side also tells us *what each stream carries*, which the host impl alone could
not (the host just unzips opaque byte-strings): the findings doc, quoting the dict as
ground truth, records "3 parallel packed streams per channel: ticks, datas (load-cell
pressure), espds (extruder speeds)" (`workflow_findings_2026-05-28.md:249-253`). That
semantic — `datas` = pressure, `espds` = extruder speed — comes from the *producer*, and
it is why §6's per-channel buffers mean what they mean.

---

## 6. Landmark 3 — the three `extend` sites: per-channel accumulation, and the abort sink

The method's output is three buffers on `self`, indexed by channel, each `extend`-ed with
one converted stream. The three sites are again near-identical. Here is the first
(`apax_time`), shown with the subscript and the `extend` fetch:

```c
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4dc9;
        local_7c = 0x1c0;
        /* … null everything … */
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      /* … abort block elided (L1539–L1555) … */
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1519-1558`.

Read it: L1519 is `self.apax_time` (attr read), `FUN_0002e468(self.apax_time, local_64)`
at L1538 is the **subscript** `self.apax_time[ch]` (recall `local_64 = params['ch']` from
L43), and L1558 fetches its `.extend` method. So this block is
`self.apax_time[ch].extend(times)`. The other two are the same shape, at the other two
recovered attribute names:

```c
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1614`.

```c
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1709`.

Three `extend` sites — **`apax_time[ch]` (L1519), `apax_data[ch]` (L1614),
`apax_espd[ch]` (L1709)** — one per stream, each indexed by the same `ch`. In Python:

```python
self.apax_time[ch].extend(times)   # L1519
self.apax_data[ch].extend(datas)   # L1614
self.apax_espd[ch].extend(espds)   # L1709
```

Notice the **stream → buffer mapping is now pinned from both ends**: `ticks` →
`apax_time` (the time-converted stream), `datas` → `apax_data` (pressure, per the MCU
dict), `espds` → `apax_espd` (extruder speed). The host names the buffers; the MCU names
the streams; the order matches. (One more transform lives below: at L3169
`__Pyx_GetAttrStr(param_1, "per_step_mm")` — `self.per_step_mm` — converts the `espds`
e-speed *steps* to *mm* before storage, and an optional `APAX_CH%d_CHART` debug file is
written; `workflow_findings_2026-05-28.md:268-269`.)

### The abort sink — what the epilogue marks

Every one of those abort blocks ends `goto LAB_0003ae50`, and they all set two locals
first — `local_80` and `local_7c` — to hex constants (`0x4dc9`, `0x1c0`, …). Ch. 7
taught you what that sink is. Here it is:

```c
LAB_0003ae50:
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  /* … ~6 more Py_XDECREF(...) … */
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",local_80,local_7c,
               "klippy/extras/prtouch_v3_wrapper.py");
```

> Source: `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1026-1037`.

`FUN_00028ae4` is the `__Pyx_AddTraceback` helper (RE 301's error-epilogue landmark): it
takes the **qualname** `"extras.prtouch_v3_wrapper.PrtouchApax._handle_resault"`, the
source **filename**, and the source **line number** — and `local_7c` *is* that line
number, set differently at each abort site (`0x1ab` = 427, `0x1c0` = 448, `0x1c1` = 449,
`0x1c2` = 450). So every abort block stamps "I failed at Python source line N" into the
traceback. This does two things for the reader: it **confirms the function's identity a
third time** (the qualname literal is right there, matching the `PyMethodDef` name and the
`__pyx_pw` wrapper), and it gives you **free Python line numbers** — the `apax_time`
block aborts with line `0x1c0`=448, the `apax_data` block with `0x1c1`=449, the
`apax_espd` block with `0x1c2`=450, which is exactly the consecutive-lines structure of
the three `extend` statements in the original `.py`. The abort sink, in other words, is
not just cleanup — it is a **map back to the source line numbers** of the very statements
you just recovered.

---

## 7. The verified Python equivalent

Stack the four readings — data model (§2), unzip ×3 (§3), clock chain (§4), extend ×3
(§6) — and the method reads back as a complete Python function. This is the "Confirmed
body" the deliverable carries, with each line cited to its impl line(s):

```python
def _handle_resault(self, params):                 # py def L425; qualname @ L1036
    ch    = params['ch']                            # L43   (item read; MCU field ch=%c)
    times = self.unzip_data(params['ticks'])        # L139/L161  (unzip stream 1)
    datas = self.unzip_data(params['datas'])        # L423/L444  (unzip stream 2)
    espds = self.unzip_data(params['espds'])        # L642       (unzip stream 3)
    # MCU 32-bit tick -> 64-bit -> host print-time seconds:
    times = [self.mcu.clock_to_print_time(
                 self.mcu.clock32_to_clock64(t)) for t in times]   # L887/907/924/944/951
    self.apax_time[ch].extend(times)                # L1519  (py L448)
    self.apax_data[ch].extend(datas)                # L1614  (py L449)
    self.apax_espd[ch].extend(espds)                # L1709  (py L450)
    # + per_step_mm (L3169) e-speed steps->mm; optional APAX_CH%d_CHART debug rows
```

> Cross-check: this matches the deliverable's confirmed body
> (`workflow_findings_2026-05-28.md:255-270`) line-for-line, and the deliverable's
> one-line role summary (`prtouch_v3.md:681-687`).

**The role this fixes:** `_handle_resault` is a pure **stream-ingestion / accumulation
handler** — it unzips, time-converts, and per-channel buffers the three MCU streams.
There is no pressure-advance math here; the bisection search that *consumes*
`apax_time`/`apax_data`/`apax_espd` lives in `cmd_AUTO_APAX` (`FUN_0011a248`), the giant
of Ch. 1 §7 (`workflow_findings_2026-05-28.md:272-277`). And — the point of §8 of Ch. 8 —
because the streams are stored raw (no lossy in-place math in this handler), this method
**closes cleanly**: unlike `get_bst_time`, you can reproduce its exact output from its
input, because nothing is overwritten between read and store.

---

## 8. Diagram — the data flow of `_handle_resault`, MCU field to host buffer

```mermaid
flowchart TB
    subgraph MCU["nozzle MCU — resault_prtouch_apax (dict id 94)"]
      direction LR
      MO["oid=%c"]:::scratch
      MC["ch=%c"]
      ML["len=%c"]:::scratch
      MT["ticks=%.*s"]
      MD["datas=%.*s  (load-cell pressure)"]
      ME["espds=%.*s  (extruder speed)"]
    end

    subgraph IMPL["host PrtouchApax._handle_resault — FUN_0003ac20"]
      direction TB
      CH["ch = params['ch']  (L43)"]
      UT["unzip_data(params['ticks'])  (L139/L161)"]
      UD["unzip_data(params['datas'])  (L423/L444)"]
      UE["unzip_data(params['espds'])  (L642)"]
      CLK["per tick:<br/>mcu.clock32_to_clock64(t)  (L924)<br/>then mcu.clock_to_print_time(...)  (L887)"]
      ET["apax_time[ch].extend(times)  (L1519)"]
      ED["apax_data[ch].extend(datas)  (L1614)"]
      PSM["per_step_mm  (L3169)<br/>e-speed steps -> mm"]
      EE["apax_espd[ch].extend(espds)  (L1709)"]
    end

    MC  --> CH
    MT  --> UT --> CLK --> ET
    MD  --> UD --> ED
    ME  --> UE --> PSM --> EE
    CH  -. "indexes" .-> ET
    CH  -. "indexes" .-> ED
    CH  -. "indexes" .-> EE

    classDef scratch fill:#eee,stroke:#999,color:#666;
```

The diagram is the whole spec in one figure, and every arrow is a cross-checked claim:
the *left edge* (MCU fields) is **Source B** (the dict, §5); the *right edge* (host
buffers and conversions) is **Source A** (the impl, §2–6); and the three solid paths
through the middle are the three streams that *both* sources agree exist. `oid` and `len`
are greyed because the host impl does not route them into a per-channel buffer (`oid` is
consumed by the command layer; `len` gates the unpack) — noting *what a consumer ignores*
is as much a part of the spec as what it uses.

---

## 9. Recreate-anywhere recipe

The target (Cython `__pyx_pf`, ARM PIE, a Klipper MCU dict) fixes the specifics; the move
is universal: **read the consumer to a hypothesis, then confirm it against the producer's
interface spec.**

1. **Frame the impl** (Ch. 1). `wc -l` it; read header, entry shape, first real
   statements, the abort sink at the bottom. Skip the declaration wall. Confirm identity
   from the qualname literal in the traceback helper.
2. **Build the data model first** (Ch. 5). Every `GetAttrStr`/`GetItem` is one edge of the
   model: which attributes of `self`, which keys of the argument object, the method reads.
   Tabulate them — that table *is* the input/state surface.
3. **Find the structural backbone** (Ch. 7). Repeated near-identical blocks (here, three
   `unzip_data` fetch-and-call blocks) are the skeleton. Count them; the count is a claim.
4. **Read the load-bearing transform** (Ch. 5+6). The one chain that does real work — here
   the `clock32_to_clock64 → clock_to_print_time` composition — is where the math lives.
   Write it as one Python expression.
5. **Read the outputs** (Ch. 5+8). Where do results go? Three `extend` sites into three
   `self.*[ch]` buffers. Note whether storage is *raw* (closes cleanly) or *in-place
   mutated* (Ch. 8's reproduction limit).
6. **Write the Python**, citing every line to its impl line(s).
7. **Triangulate against an independent source.** Find the artifact the *producer* of this
   data publishes — a wire-format spec, a protocol IDL, a `.proto`, a struct header, an
   ABI doc, a data dictionary — and check it field-for-field against your reading.
   Agreement on the *count* and *names* of fields is the strongest single check.

What changes off-target: a different runtime changes the *accessor legend* (no `__Pyx_*`
on a hand-written C consumer — you read `obj->field` directly) but not the move. The
**second source** changes shape per domain: for a network parser it is the protocol RFC or
`.proto`; for a driver it is the device datasheet's register map; for a file-format reader
it is the format specification; for a syscall handler it is the kernel UAPI header. The
constant is: *the consumer's reading and the producer's interface are two independent
witnesses, and a spec cites both.*

---

## 10. Pitfalls

- **Reading one block and generalizing the count.** The three `unzip_data` blocks are
  near-identical; a hurried reader sees the first and writes a one-stream handler.
  *Symptom:* your Python has `ticks` but not `datas`/`espds`. *Fix:* count the repeated
  blocks (L139/L423/L642) *and* confirm the count against the producer (three `%.*s`
  fields). Two sources, never one.

- **Trusting field semantics you can only see in the consumer.** The impl unzips `datas`
  as an opaque byte-string — *nothing in the host binary says it is load-cell pressure.*
  That meaning comes only from the MCU dict / findings doc
  (`workflow_findings_2026-05-28.md:252`). *Symptom:* you assert "`datas` = pressure" with
  only the host as source. *Fix:* attribute the semantic to the producer source explicitly,
  or mark it INFERRED.

- **Mistaking the abort sink for algorithm.** Each stream block carries an 18-line
  null-everything-and-`goto LAB_0003ae50` tail (Ch. 7's epilogue). *Symptom:* you transcribe
  refcount cleanup as logic. *Fix:* recognize the `local_80=…; local_7c=…; … goto
  LAB_0003ae50;` shape on sight and read only the happy-path line above it.

- **Confusing `prtouch.unzip_data` with `self.unzip_data`.** The decompile shows
  `self.prtouch.unzip_data` (L119+L139); the deliverable's confirmed body writes
  `self.unzip_data`. *Symptom:* you think you found a discrepancy. *Fix:* it's the
  wrapper→core delegation (`self.prtouch` is the core object); the field names and stream
  count — the triangulated facts — are unaffected.

- **Over-reading the `undefined *` types or the reused `local_3c`.** `local_3c` is the
  `apax_time` attr at L1519, the `extend` method at L1558, and the `clock_to_print_time`
  base earlier — a reused scratch slot (Ch. 8). *Symptom:* you track `local_3c` as one
  object. *Fix:* track a *value's* lifetime between landmarks, not a slot name.

- **Calling it done without the second source.** A flawless idiom-by-idiom reading is
  still *one* source. *Symptom:* the deliverable says "the handler unpacks three streams"
  and cites only `FUN_0003ac20`. *Fix:* cite the impl **and** the MCU dict; if you cannot
  find a second source, mark the claim HYPOTHESIS (the §11 exercise makes you do exactly
  this labeling).

---

## 11. Exercise

You have the impl `evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c`
and the dict `evidence/2026-05-28_noz_mcu_F008.dict.json`.

1. **Write the verified Python body of `_handle_resault(self, params)`** from the impl
   excerpts in §2–§6 — then **label each line** `CONFIRMED (two sources)` or `INFERRED
   (one source)`. *Checkable result:* the field/stream existence lines (`params['ch']`,
   `params['ticks']`, `params['datas']`, `params['espds']`, and "exactly three streams")
   are CONFIRMED — each appears in **both** the impl (L43/L161/L444/L642) and the MCU dict
   (`ch=%c`, `ticks=%.*s`, `datas=%.*s`, `espds=%.*s`). The clock-conversion line, the
   `extend` targets, and `per_step_mm` are INFERRED-from-decompile-only — the dict says
   nothing about them.

2. **State the triangulation explicitly.** Write one sentence naming a fact that comes
   from the binary **and** the MCU dict (triangulated), and one fact that comes **only**
   from the decompile. *Expected:* "three streams named `ticks`/`datas`/`espds`" is
   triangulated (consumer reading + producer interface); "`apax_time[ch].extend(...)`
   stores the time-converted ticks" is decompile-only (the MCU has no opinion on the host's
   buffers). Then argue, in one more sentence, **why that distinction belongs in the
   deliverable** — because a triangulated claim is safe to build a port on, while a
   single-source claim must be carried as the kind of HYPOTHESIS that a future bench
   capture (or a host-side log) could still refute.

3. **Find a fact the consumer alone could *not* give you.** Open the dict's
   `start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u` line. Which parameter sets the
   acquisition tick rate that produces the `ticks` stream? Argue why the host impl you read
   in §2–6 could never have told you that (it consumes the response; it does not define the
   sampling), and why that makes the dict an *independent* source rather than a derived one.

4. **Generalize.** Take any decompiled function on your machine that parses a structured
   input (a packet handler, a file-header reader). Read it to a Python/pseudocode spec by
   the §9 recipe, then find the *producer's* spec for that input (an RFC, a `.proto`, a
   struct header) and build the two-column agreement table of §5. Mark every row that
   agrees CONFIRMED and every consumer-only field INFERRED.

> **Checkpoint:** you can now take a hidden `__pyx_pf` body, apply every Movement-B idiom
> in one pass to a Python-equivalent, and — the part that makes it a *spec* — confirm that
> equivalent against the producer's own interface definition, so the result rests on two
> agreeing witnesses. That is the bridge to RE Masters, where triangulation stops being a
> final check and becomes the *design* of the work: fan readings out, verify them
> adversarially, and re-implement only what two sources agree on.
