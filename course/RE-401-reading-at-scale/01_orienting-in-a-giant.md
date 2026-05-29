# RE 401 · Chapter 1 — Standing Inside a 32,592-Line Function

> **Objective.** After this chapter you can open a decompiled function of *any* size —
> a 56-line helper or a 32,592-line monster — and within minutes establish where its
> **boundaries**, **prologue**, and **epilogue** are, and build a mental coordinate
> system so that a line number *means something*. You will learn to read a giant
> **structurally**, not linearly: to recognize at a glance which lines are signal and
> which are the compiler's scratch space, so you never try to "read it top to bottom"
> (you can't, and you don't need to).

---

## 1. Concept

In RE 301 you took stripped binaries and recovered names — turning `DAT_0015d314`
into `self`, `FUN_00026ad8` into `__Pyx_GetAttrStr`. That work assumed you could *find*
the line you wanted to annotate. At 401 scale, that assumption breaks. A single Python
method, after Cython inlines its world and Ghidra decompiles the result, can be **tens
of thousands of lines of C**. You cannot hold that in your head. You cannot scroll it.
Linear reading is not slow here — it is *impossible*, and worse, it is *misleading*,
because the same local variable is reused for ten different logical quantities across
the function's lifetime.

The transferable principle is this: **a compiled function has a skeleton, and the
skeleton is small.** Every function — in every language, on every architecture — has:

- a **boundary** (where it starts, where it ends),
- a **prologue** (set up the frame; on a high-level decompile, declare and zero the
  locals; parse arguments), and
- an **epilogue** (tear down; on a refcounted runtime, release everything; return).

These three regions are *structural* and *recognizable on sight*, independent of what
the function computes. The body in between is the only part that is genuinely large,
and you navigate *that* by landmarks (next chapter). But you cannot navigate a city
until you know where its edges are and which way is north. **This chapter is about
establishing north.**

The specific skill: separate the function's *coordinate frame* (boundary + prologue +
epilogue — fixed, cheap to find) from its *content* (the body — large, navigated
later). Once the frame is fixed, "line 6613" stops being a number in a void and becomes
"a few hundred lines into the body, in the begin-calibration setup" — a location you
can reason about and return to.

---

## 2. The target, and how big "big" really is

Our target is `FUN_000ddc1c` — the impl of `PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE`,
the bed-mesh-calibration orchestrator for the K2 Plus. Its identity is pinned from two
sides (the golden rule): the `__pyx_pw_` arg-parse wrapper `FUN_001025e4` parses
`self`+`gcmd`, emits the literal `"cmd_BED_MESH_CALIBRATE"` arg-count error string, then
tail-calls `FUN_000ddc1c(self, gcmd)` (deliverable `prtouch_v3.md:514-530`); and the
host registers `BED_MESH_CALIBRATE` as a gcode command whose arg parsing the function
performs (the `BED_MESH_CALIBRATE` gcode registration, deliverable `prtouch_v3.md`).
Two sources agree → it really is the calibrate handler.

How big is it? Measure, don't guess:

```text
$ wc -l evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c
  32592 .../RETRY_FUN_000ddc1c@000ddc1c.c
```

**32,592 lines.** For scale, the *second* biggest function we recovered,
`cmd_AUTO_APAX` (`FUN_0011a248`, the pressure-advance tuner), is 27,874 lines; even that
one decompiles fine at Ghidra's default 50 MB payload, whereas `cmd_BED_MESH_CALIBRATE`
fails with "Response buffer size exceeded" after ~859 s and had to be re-run with
`DecompileOptions.setMaxPayloadMBytes(512)` (deliverable `prtouch_v3.md:522-526`). The
header comment in the dump records exactly that re-run:

```c
/* FUN_000ddc1c @ 000ddc1c — 1800s budget, took ~860s */

/* WARNING: Type propagation algorithm not settling */
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:1-3`

That two-line header is your **first landmark and a meta-landmark** — see §4.1. Before
we walk landmarks, look at the raw thing so the scale is visceral.

---

## 3. What the top of a giant actually looks like

Here is the function exactly as Ghidra renders it, from the very first byte through the
first executable statement. This is the *whole prologue* — boundary, declaration wall,
and the start of the body — pasted verbatim so you can feel where the edges are. (The
declaration wall is L7–L106; I show all of it because its *bulk* is the point. The body
then runs ~32,480 more lines below L116, to the epilogue in §5.)

```c
/* FUN_000ddc1c @ 000ddc1c — 1800s budget, took ~860s */

/* WARNING: Type propagation algorithm not settling */

undefined * FUN_000ddc1c(undefined4 param_1,undefined4 param_2)

{
  undefined4 *******pppppppuVar1;
  undefined4 *******pppppppuVar2;
  int iVar3;
  undefined4 *******pppppppuVar4;
  undefined4 *******pppppppuVar5;
  undefined4 *******pppppppuVar6;
  undefined4 *******pppppppuVar7;
  undefined4 *******pppppppuVar8;
  int iVar9;
  undefined4 *****pppppuVar10;
  undefined4 *******pppppppuVar11;
  undefined4 *******pppppppuVar12;
  undefined4 uVar13;
  undefined4 *******pppppppuVar14;
  int extraout_r1;
  int extraout_r1_00;
  undefined4 extraout_r2;
  undefined4 *******extraout_r2_00;
  undefined4 ******extraout_r2_01;
  int extraout_r2_02;
  int extraout_r2_03;
  undefined4 ******ppppppuVar15;
  undefined4 *******extraout_r3;
  undefined *puVar16;
  undefined4 ******ppppppuVar17;
  undefined4 ******ppppppuVar18;
  int iVar19;
  char *pcVar20;
  undefined4 *****pppppuVar21;
  int iVar22;
  undefined4 *******pppppppuVar23;
  undefined8 uVar24;
  undefined4 *******local_158;
  undefined4 *******local_154;
  undefined4 *******local_150;
  undefined4 *******local_14c;
  undefined4 *******local_148;
  undefined4 local_144;
  undefined4 *******local_140;
  /* … ~50 more `undefined4 *******local_xxx;` declarations elided (L47–L105) … */
  undefined4 *******local_2c;
  
  pppppppuVar23 = (undefined4 *******)0x0;
  local_60 = (undefined4 *******)0x0;
  local_5c = (undefined4 *******)0x0;
  local_58 = (undefined4 *******)0x0;
  local_54 = (undefined4 *******)0x0;
  local_50 = (undefined4 *******)0x0;
  local_4c = (undefined4 *******)0x0;
  local_48 = (undefined4 *******)0x0;
  local_a0 = (undefined *)FUN_00027ffc(DAT_0015cc74,DAT_0015d10c,0);
  if (local_a0 == (undefined *)0x0) {
    pcVar20 = "";
    local_a0 = &_Py_NoneStruct;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
    local_144 = 0x6bf;
    pppppppuVar1 = (undefined4 *******)0x0;
    ppppppuVar15 = (undefined4 ******)0x0;
    local_14c = (undefined4 *******)0x0;
    local_138 = (undefined4 *******)0x0;
    /* … */
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:1-128`
> (declarations L47–L105 elided for length — they are all the same `undefined4 *******local_xxx;`
> shape as the ones shown; the verbatim full block is L7–L106).

Look at what that is. **One hundred lines, and almost none of it is your program.** It
is the function's *frame*: ~30 anonymous register/temporary variables (`pppppppuVar1`,
`iVar3`, `extraout_r1`…) followed by ~65 stack slots (`local_158` down to `local_2c`),
and then a run of `… = (undefined4 *******)0x0;` zero-initializations. The *actual
work* of the function — the first line that does anything — is at **L116**:

```c
  local_a0 = (undefined *)FUN_00027ffc(DAT_0015cc74,DAT_0015d10c,0);
```

Everything above L116 is bookkeeping the compiler emitted and Ghidra faithfully
reproduced. **You will not read it.** You note its *shape* and its *extent* (it ends at
L107's blank line; the body starts L108) and move on. That recognition — "this is the
declaration wall, skip to where the assignments stop being `= 0x0`" — is the single most
time-saving reflex at 401 scale.

---

## 4. Landmark walkthrough — the four signposts at the top

You orient in a giant the way you orient in an unfamiliar building: not by reading every
sign, but by finding the four or five that tell you where you are. Here are the ones at
the *top* of `FUN_000ddc1c`, each a real artifact at a real line.

### 4.1 The `Type propagation` banner (L3) — the decompiler confessing

```c
/* WARNING: Type propagation algorithm not settling */
```

> `RETRY_FUN_000ddc1c@000ddc1c.c:3`

This is a **meta-landmark**: the tool is telling you *its own output is unreliable*.
Ghidra's decompiler iterates a type-inference fixpoint; on a function this large with
this much pointer arithmetic, it **gave up before the types converged**. That is the
direct cause of the absurd `undefined4 *******` (seven-star) pointer types you see
below — they are not real C types, they are Ghidra's "I could not decide" placeholder
escalating each pass it failed to settle. **Treat every type in this function as
suspect.** A `local_50` declared `undefined4 *******` is, at the Python level, just a
`PyObject *` (one pointer); the six extra stars are propagation noise. Reading this
banner first saves you from trusting a type the tool already told you not to trust.

### 4.2 The 2-arg entry `(param_1, param_2)` (L5) — the calling convention *is* the identity

```c
undefined * FUN_000ddc1c(undefined4 param_1,undefined4 param_2)
```

> `RETRY_FUN_000ddc1c@000ddc1c.c:5`

Two arguments. In RE 301 you learned that a CPython C-method's fingerprint is its
argument shape. Here the wrapper has already unpacked the call, so the impl receives the
**Klipper gcode-command calling convention**: `(self, gcmd)` — `param_1` is the
`PRTouchEndstopWrapper` instance (`self`), `param_2` is the parsed gcode-command object
(`gcmd`). You know this *before reading a single body line*, because every
`cmd_<NAME>` handler in the module has exactly this 2-arg shape. Confirm it across the
prologue: the first thing the body does with an argument is pull attributes off it
(`FUN_00027ffc(DAT_0015cc74, …)` at L116 reaches through `self`). The `(self, gcmd)`
convention turns `param_1`/`param_2` from opaque integers into named, typed handles —
your first two coordinates.

### 4.3 The wall of `undefined4 *******local_xx;` (L8–L106) — a *depth* signal, not content

```c
  undefined4 *******pppppppuVar1;
  undefined4 *******pppppppuVar2;
  /* … */
  undefined4 *******local_30;
  undefined4 *******local_2c;
```

> `RETRY_FUN_000ddc1c@000ddc1c.c:8-9, 105-106`

Resist the urge to read these. They carry almost no information *individually* — but
**collectively they are a measurement**. The count of stack locals (`local_158` …
`local_2c` is roughly 65 slots) tells you the function juggles dozens of live Python
objects at once, which tells you to expect a long refcount-cleanup epilogue (§5) and
heavy in-place reuse of those slots across phases (the §7 pitfall). The seven-star
pointer depth tells you type inference failed (§4.1). So the wall is a *gauge* — read its
height, not its contents. When you do need a specific `local_xx`, you find it by
*following data flow from a landmark*, never by reading the declaration list.

### 4.4 The first executable statement (L108 → L116) — the true start of the body

The declarations end at the blank line (L107). The body begins at **L108**:

```c
  pppppppuVar23 = (undefined4 *******)0x0;
  local_60 = (undefined4 *******)0x0;
  /* … six more `= 0x0` zero-inits … */
  local_48 = (undefined4 *******)0x0;
  local_a0 = (undefined *)FUN_00027ffc(DAT_0015cc74,DAT_0015d10c,0);   // L116 — first real work
```

> `RETRY_FUN_000ddc1c@000ddc1c.c:108-116`

L108–L115 are still prologue in spirit (zero the locals so the cleanup epilogue can
safely `Py_XDECREF` them — `XDECREF` tolerates NULL, which is *why* every slot is nulled
first). **L116 is the first line that calls something with data.** That is your origin
point — "line 0" of the algorithm. From here on, line numbers index into real
computation, and the body runs ~32,480 lines down to the epilogue.

---

## 5. The other boundary — find the epilogue, and the frame is closed

A coordinate system needs both ends. Jump to the *bottom* of the file. The last ~30
lines are pure teardown — a wall of `Py_XDECREF` releasing every one of those stack
locals the prologue declared, then the single `return`:

```c
  FUN_00027104/*=Py_XDECREF*/(pppppppuVar5);
  FUN_00027104/*=Py_XDECREF*/(pppppppuVar4);
  FUN_00027104/*=Py_XDECREF*/(pppppppuVar6);
  FUN_00027104/*=Py_XDECREF*/(local_154);
  FUN_00027104/*=Py_XDECREF*/(local_14c);
  /* … ~20 more Py_XDECREF(local_xx) … */
  FUN_00027104/*=Py_XDECREF*/(local_104);
  FUN_00026bb0/*=Py_DECREF*/(local_a0);
  return puVar16;
}
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:32560-32591`

Now the frame is complete and you can state it precisely:

| Region | Lines | What it is |
|---|---|---|
| Header / banner | 1–3 | Re-run note + "type propagation not settling" warning |
| Entry | 5 | `FUN_000ddc1c(param_1=self, param_2=gcmd)` |
| Declaration wall | 7–106 | ~30 temporaries + ~65 stack locals (all `undefined4 *******`) |
| Local zero-init | 108–115 | null every slot so `Py_XDECREF` is NULL-safe |
| **Body** | **116 – ~32,559** | the actual algorithm (navigated by landmarks, Ch. 2) |
| Cleanup epilogue | ~32,560–32589 | `Py_XDECREF` every local, `Py_DECREF(local_a0)` |
| Return | 32590–32591 | `return puVar16; }` |

That table *is* the mental coordinate system. With it, "L6613" is no longer a number in
a void — it is "deep in the body, about 6,500 lines in." And the workflow notes tell us
exactly what lives there: `self.isCalibrateFlg = True` (begin-calibration), cited at
`workflow_findings_2026-05-28.md:186` as `L6613`. Read that span verbatim and the
annotation (from RE 301's name recovery) makes it legible:

```c
                                    iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)
                                                          (local_a0 + 0x10),
                                                         DAT_0015e5ac/*=isCalibrateFlg*/,
                                                         &_Py_TrueStruct);
```

> Source: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:6611-6614`

`__Pyx_SetAttrStr(self_obj, "isCalibrateFlg", True)` — i.e. `self.isCalibrateFlg = True`.
You located, oriented to, and read one meaningful statement out of 32,592 lines *without
reading the other 32,588*. That is the whole game.

---

## 6. Orientation before vs after name recovery — why §3–5 needed RE 301

We dumped this function **twice**: once raw, once after applying the RE 301 name-recovery
map (`DAT_ → identifier`) and the RE 301 thunk map (`FUN_ → __Pyx_*` / `Py_*`). The two
files are otherwise byte-identical (`wc -l` reports `32592` for both). The difference is
exactly the annotation comments — and it is the difference between orienting blind and
orienting with signposts. Same line, `L120`, in each twin:

Raw (`evidence/2026-05-28_ghidra_bed_mesh_cal/RETRY_FUN_000ddc1c@000ddc1c.c:120`):

```c
    FUN_00027a8c(&_Py_NoneStruct);
```

Annotated (`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:120`):

```c
    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
```

In the raw twin, `FUN_00027a8c` is just "a function" — to know it's a no-op refcount
bump you would have to go decompile *it*. In the annotated twin the comment tells you
instantly: this branch took the `local_a0 == NULL` path, substituted `None`, and bumped
its refcount. The **epilogue tells the same story even more starkly**: in the raw twin
the last 30 lines are 30 calls to `FUN_00027104` and one to `FUN_00026bb0` — a
meaningless wall; in the annotated twin every one is tagged `/*=Py_XDECREF*/` /
`/*=Py_DECREF*/`, and the wall instantly reads as "this is just cleanup, skip it."
**Orientation is cheap when the runtime calls are named.** Do RE 301's name + thunk
recovery *first*; then the frame-finding in this chapter is a 60-second skim instead of
an afternoon.

---

## 7. A second giant, for calibration — `cmd_AUTO_APAX`

To prove the frame technique is about *structure*, not about one lucky function, apply
it to a different giant. `FUN_0011a248` = `PrtouchApax.cmd_AUTO_APAX` (the pressure-advance
tuner, 27,874 lines — confirmed by its own qualname literal at L27827:
`FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax.cmd_AUTO_APAX",…)`). Same header,
same entry shape:

```c
/* FUN_0011a248 @ 0011a248 */

undefined * FUN_0011a248(undefined4 param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined4 *puVar2;
  /* … */
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:1-7`

Two things to notice by comparison:

1. **No `Type propagation` banner**, and the locals are plain `undefined4 *` — one star,
   not seven. This function's type inference *settled*. So the prologue here is cleaner:
   the declaration wall (L6–L88) is the same *kind* of region (temporaries then stack
   locals `local_138` … `local_34`), but the pointer noise is gone. Same skeleton,
   healthier types — the *shape* is what's invariant, the decompiler's confidence
   varies.
2. **The body starts the same way** — null the slots, then the first real call. Here the
   first real statement (L97) is already a *named* attribute fetch:

```c
  puVar17 = (undefined4 *)0x0;
  local_5c = (undefined4 *)0x0;
  /* … five more `= 0x0` … */
  local_48 = (undefined4 *)0x0;
  local_54 = (undefined4 *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (local_54 == (undefined4 *)0x0) {
```

> Source: `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:90-98`

Read L97 with the RE 301 annotations applied: `__Pyx_GetAttrStr(param_2, "get_int")` —
the function's very first act is to fetch the `get_int` *bound method* off `gcmd`,
because (per `workflow_findings_2026-05-28.md:20`) the next thing it does is
`gcmd.get_int('CUT_CONT', …)`. That instantly **confirms `param_2` is `gcmd`** here too,
exactly as the `(self, gcmd)` convention predicted in §4.2. The prologue's first
attribute fetch is a reliable "what is param_2?" probe in *any* of these handlers.

The lesson: the frame (boundary + declaration wall + null-init + first-real-call +
DECREF epilogue) is a **template** these functions are stamped from. Learn it once and
every giant in the module orients in minutes.

---

## 8. Diagram — the skyline of `FUN_000ddc1c`

A 32,592-line function drawn to (rough) scale, so the signal-to-scratch ratio is
visible. The declaration wall and epilogue are tiny slivers; the body is everything;
and the *only* lines that helped you orient are the handful marked.

```{mermaid}
flowchart TB
    subgraph SKY["FUN_000ddc1c — 32,592 lines (drawn ~to scale)"]
        direction TB
        H["L1–L3  header + /* WARNING: Type propagation algorithm not settling */<br/><i>meta-landmark: types are unreliable</i>"]
        E["L5  undefined * FUN_000ddc1c(param_1, param_2)<br/><i>= (self, gcmd) — gcode calling convention</i>"]
        D["L7–L106  declaration wall (~30 temps + ~65 locals, all undefined4 *******)<br/><i>a DEPTH gauge, not content — do not read</i>"]
        Z["L108–L115  null every local (so Py_XDECREF is NULL-safe)"]
        F0["L116  local_a0 = FUN_00027ffc(...)  ← FIRST REAL STATEMENT (origin / 'line 0')"]
        BODY["L116 – ~L32,559  THE BODY (≈99.6% of the file)<br/>navigated by landmarks, not read linearly (Ch. 2):<br/>• L6613 self.isCalibrateFlg = True<br/>• L18608 probe_outlier_check(...)<br/>• L20187/20304 bed_mesh_fall_comp_*<br/>• L29798 prec_get_zeor_z(...)"]
        EPI["~L32,560–32,589  Py_XDECREF wall (release ~30 locals) + Py_DECREF(local_a0)"]
        R["L32,590–32,591  return puVar16; }"]
        H --> E --> D --> Z --> F0 --> BODY --> EPI --> R
    end

    NOTE["SIGNAL you used to orient:<br/>~6 lines (header, entry, first-stmt, a few body landmarks, epilogue, return)<br/>SCRATCH you skipped: ~100-line decl wall + 32k unread body lines"]
    SKY -.-> NOTE
```

The diagram's point: of 32,592 lines, **the frame is six or so lines you actually read**.
Everything else is either scratch you skip (the wall, the null-inits, the DECREF wall) or
body you *navigate* (Ch. 2), never read end-to-end. The body landmarks shown (L6613,
L18608, …) come from `workflow_findings_2026-05-28.md:186-199` — they're the subject of
the next chapter; here they just illustrate that line numbers now *mean something*.

---

## 9. Recreate-anywhere recipe

The target's runtime (CPython/Cython, ARM PIE) determines the *specific* prologue/epilogue
shape; the *move* is universal. To orient in a giant on any target:

1. **Measure the boundary.** `wc -l` the dump (or note start/end addresses in the tool).
   Know the number — it sets your expectations and your scrolling strategy.
2. **Read the header/banner first.** Decompilers annotate their own failures
   (`Type propagation algorithm not settling`, `Could not recover jumptable`,
   `truncating`, payload/timeout notes). Believe them — they tell you which types and
   which control flow to *distrust*. (Ghidra here; IDA's Hex-Rays emits its own
   `// ...` warnings; Binary Ninja flags `undetermined` types.)
3. **Pin the entry / calling convention.** The arg list *is* a type. Match it against the
   conventions you know (CPython C-method `(self, args, kwargs)`; a registered-callback
   `(self, gcmd)`; a vtable method `(this, …)`; a syscall handler). One look at the
   signature often tells you what the function *is*.
4. **Find where declarations end and the body begins.** High-level decompilers front-load
   all locals; the body starts at the first statement that *isn't* `decl;` or `x = 0;`.
   In raw disassembly the analog is the **stack-frame setup** (`push {…}; sub sp, …` on
   ARM; `push rbp; mov rbp,rsp; sub rsp,…` on x86) — the prologue ends where the frame is
   established.
5. **Find the epilogue from the bottom.** Jump to the end. Refcounted runtimes emit a
   release wall (CPython `Py_XDECREF`/`Py_DECREF`; C++ destructor chains; Rust `drop`
   glue). Unmanaged code emits the **frame teardown** (`add sp,…; pop {…,pc}` /
   `leave; ret`). The last few lines pin the other boundary.
6. **Write the frame table** (header / entry / decl-wall / body-start / epilogue /
   return, with line or address ranges). *This is the deliverable of this chapter* — the
   coordinate system you'll navigate the body with next.
7. **Annotate first if you can.** If you've recovered names (RE 301), apply the map
   *before* you read — naming the runtime calls (`Py_XDECREF`, `__Pyx_GetAttrStr`) turns
   the cleanup wall and the body into something you can skim (§6).

What changes off-target: **non-PIE / native C** has no Cython interning so no
`__Pyx_*` thunks — your landmarks shift to libc calls and string xrefs. **64-bit**
widens pointers and stack offsets (`local_158` → 8-byte-aligned). **Go** front-loads no
declaration wall the same way but has a recognizable morestack prologue and a deferred-
call epilogue. **A healthy decompile** (like `cmd_AUTO_APAX`, §7) won't show the type-
propagation banner and won't escalate pointer stars — same frame, cleaner types.

---

## 10. Pitfalls

- **Trying to read the declaration wall.** It looks like content (100 lines of
  "variables!") but it's a gauge. Symptom: you've spent ten minutes and learned nothing.
  Fix: skim its *height and pointer-depth*, then jump to the first non-`= 0x0` statement.

- **Trusting the `undefined4 *******` types.** The seven stars are *propagation failure*,
  not real indirection (the L3 banner told you so). Symptom: you start theorizing about a
  pointer-to-pointer-to-pointer data structure that doesn't exist. Fix: read every
  `undefined4 *******` as "some `PyObject *`" and recover the *real* type from how it's
  used at a landmark, not from its declaration.

- **Treating a line number as an absolute address into the algorithm.** A local like
  `local_50` at L116 and at L6611 may be *different logical quantities* — these functions
  reuse stack slots across phases (this is exactly what defeated the numeric reproduction
  of `get_bst_time`; the slot-reuse / numeric-repro limit is taught in depth in Ch. 8,
  *In-Place Mutation Across Stages*, and recorded at
  `workflow_findings_2026-05-28.md:229-235`). Symptom: "but `local_50` was the mesh
  earlier!" Fix: track a *value's* lifetime between landmarks, not a *slot's* name across
  the whole function.

- **Reading the raw dump when an annotated dump exists.** You'll burn time re-deriving
  `FUN_00027104 == Py_XDECREF` that the annotated twin already states inline (§6).
  Symptom: you keep tab-switching to look up helper functions. Fix: always orient on the
  `_annotated/` file; keep the raw one only to confirm the annotation didn't alter code.

- **Assuming the first statement does the interesting work.** L116
  (`FUN_00027ffc(DAT_0015cc74,…)`) is setup, not algorithm; the begin-calibration flag
  isn't set until L6613. Symptom: you over-weight the prologue. Fix: the prologue's job is
  *orientation*; the algorithm is in the body, found by landmarks (Ch. 2).

---

## 11. Exercise

You have both dumps of `FUN_000ddc1c`
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/` and `…/2026-05-28_ghidra_bed_mesh_cal/`)
and the `cmd_AUTO_APAX` dump
(`evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c`).

1. **Build the frame table for `cmd_AUTO_APAX` yourself.** `wc -l` it (expect 27,874),
   then find: (a) the entry line and its arg shape, (b) the line where the declaration
   wall ends and the first non-`= 0x0` statement begins, (c) the epilogue — scroll to the
   bottom and find the `Py_XDECREF` wall + `return`. Produce a six-row table like §5's.
   *Checkable result:* your entry should be L3 (`(param_1, param_2)`), your first real
   statement L97 (`__Pyx_GetAttrStr(param_2, get_int)`), and the qualname literal
   confirming identity is at L27827.

2. **Prove the type-propagation difference.** Confirm `cmd_AUTO_APAX`'s locals are
   `undefined4 *` (one star) while `cmd_BED_MESH_CALIBRATE`'s are `undefined4 *******`
   (seven). Then locate the L3 banner in the *bigger* file and explain, in one sentence,
   the causal link between the banner and the star count.

3. **Use your coordinate system to read one statement.** Take the body landmark
   `workflow_findings_2026-05-28.md:191` ("`L18608 self.probe_outlier_check(...)`"). Open
   the annotated `cmd_BED_MESH_CALIBRATE` at that line, and read the ~10-line span around
   it. Identify (a) which recovered `DAT_` name is the method name and (b) which annotated
   `FUN_` thunk performs the attribute lookup. Confirm you did *not* need to read any
   other part of the 32,592 lines to answer.

4. **Generalize.** Take any large function in a binary on your own machine (compile
   something at `-O2` and decompile it, or grab a stripped `.so`). Write its frame table
   using steps 1–6 of §9. Argue why finding the epilogue from the *bottom* is faster than
   reading toward it from the top.

> **Checkpoint:** you can now open a decompiled function of any size, fix its boundary,
> prologue, and epilogue in minutes, and turn a bare line number into a located position
> in a coordinate system you control. You are no longer *inside* the giant lost — you are
> standing at its edge with a map. Next chapter: **navigating the body** — reading 30k
> lines by landmarks, building a table of contents from the function's string literals
> and its ordered set of recovered call names, instead of by brute force. (Loop backbones
> come later, in Ch. 7.)
