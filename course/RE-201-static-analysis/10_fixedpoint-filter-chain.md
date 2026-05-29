# RE 201 · Chapter 10 — Filters in Fixed Point: Reading the On-MCU Signal Chain

> **Objective.** After this chapter you can read a fixed-point / integer DSP pipeline in
> decompiled C and name each stage by its *shape*: a **running-sum window** (subtract the
> leaving sample, add the entering one) is a moving-average / high-pass; a **"pick the
> sample of minimum absolute difference from its neighbor"** loop is a despike; and
> `out = a*(1-k) + b*k` is an **EMA low-pass**. You can recover the stages' coefficients
> and their *gating* (enable flags, dead-zones), and — crucially — you can read floating-
> point math on an integer-register ISA, where the multiplies and adds appear as
> `__aeabi_fmul` / `__aeabi_fadd` / `__aeabi_f2iz` *calls* and the float constants show up
> as hex (`0x3f800000` = `1.0f`). Reading the math *is* reading the runtime-call sequence.

---

## 1. Concept

Chapter 2 established the ABI fact that makes this chapter necessary: this object was
built `-mfloat-abi=soft` (Ch. 2 §2), so there is no FPU. Every floating-point operation is
a **library helper call** — `__aeabi_fadd`, `__aeabi_fmul`, `__aeabi_f2d`, … — and those
helpers are imported husks in this `.o` (Ch. 2 showed `__aeabi_f2d` decompiles to a bare
`halt_baddata()`). Chapter 3 then taught how to read the *typeless* body of
`pres_tri_check` — the ring-buffer shift, the `field[ch]` arrays, the struct offsets — and
rebuild the `pr_pres` record.

This chapter takes the next step: **reading the arithmetic those two chapters set up.**
Chapter 9 read the *downstream* end of `pres_tri_check` — the monotonic-rise trigger gate
that decides contact and asserts `swp_pin`. This chapter reads what feeds that gate: the
body of `pres_tri_check` is, between the ring-buffer bookkeeping, a three-stage signal
processing chain. On a desktop you'd see `y = a*(1-k) + b*k` as one readable line. Here it
is five consecutive function calls into the soft-float runtime, with the constant `1.0f`
written as `0x3f800000`. The transferable skill is recognizing the *canonical DSP shapes*
through that disguise.

**The canonical shapes — learn to see these in any decompiler output:**

- **Running-sum moving average / high-pass.** A windowed sum maintained incrementally:
  on each new sample, `sum += entering − leaving`, then the output uses `sum` (or
  `sum >> log2(window)` for the average). You'll see a shift loop that moves the window,
  one add of the entering sample, one subtract of the leaving sample, and an arithmetic
  shift to divide. Subtracting the moving *average* from the raw sample turns it into a
  **high-pass** (it removes the slow baseline drift, keeping the fast contact transient).

- **Min-|Δ| despike.** A loop that, over a short window, computes `|sample[i] − reference|`
  for each `i`, tracks the index of the *minimum* absolute difference, and writes that
  sample back. It throws away the sample that jumped furthest from its neighbor — a
  glitch / single-sample outlier rejector.

- **EMA (exponential moving average) low-pass / IIR.** The one-line recurrence
  `out = prev*(1−k) + cur*k` for a coefficient `0 < k < 1`. Small `k` = heavy smoothing;
  `k = 1` = passthrough. On soft-float it is exactly the `i2f → fsub(1.0f, k) → fmul →
  fmul → fadd → f2iz` sequence we decode below.

- **Soft-float idioms.** Float multiply/add/subtract are `__aeabi_fmul` / `__aeabi_fadd` /
  `__aeabi_fsub`; int→float is `__aeabi_i2f` (signed) or `__aeabi_ui2f` (unsigned); float→
  int (truncating) is `__aeabi_f2iz`; float→double (for a wider compare) is `__aeabi_f2d`;
  the double-precision *compare* helpers are `__aeabi_dcmpgt` / `dcmplt` / `dcmpeq`. A
  bare hex like `0x3f800000` passed to one of these is an **IEEE-754 float literal** — you
  decode it, you don't read it as an integer.

- **Gating.** Real DSP runs *conditionally*: an enable flag per stage, a dead-zone that
  skips a stage when its coefficient is negligible, a warm-up count that suppresses output
  until the buffer has filled. The gates decide which stages run — read them as carefully
  as the math, because a stage that's gated off contributes nothing and chasing its
  coefficients is wasted effort.

Our worked example is the same function chapters 3 covered from the struct angle:
`pres_tri_check@00010be0` (`evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c`),
plus its despike helper `pres_hftr_cal@00010b78` and the initializer
`command_start_prtouch_pres@0001087c` that supplies the coefficients. The deliverable's
one-paragraph answer key for this section is `deliverables/prtouch_v3.md:187-212`, and it
records the punchline up front: these three stages are a direct on-MCU port of v1's
host-side `filter.py` — `RCHFilter` (RC high-pass), `RCTFilter` (despike), `RCLFilter`
(EMA) (`deliverables/prtouch_v3.md:198-199`). We will *derive* that from the bytes.

---

## 2. Where the math lives in the function

Chapter 3 read the top of `pres_tri_check` — the FIFO shift that moves every channel's
`{buf_tick, buf_data, ftr_data}` ring down one slot and writes the newest sample at index
`0x3f`. The DSP chain is the *next* ~35 lines, gated stage by stage. Here is the span,
verbatim, with the lead-in (the new sample landing at `0x3f`) for bearings:

```c
  pr_pres.buf_pres.buf_indx[ch] = pr_pres.buf_pres.buf_indx[ch] + 1;
  pr_pres.buf_pres.buf_tick[ch][0x3f] = tick;
  pr_pres.buf_pres.buf_data[ch][0x3f] = data;
  pr_pres.buf_pres.ftr_data[ch][0x3f] = data;
  paiVar15 = pr_pres.buf_pres.ftr_data + ch;
  if (uVar2 != 0) {
    iVar17 = pr_pres.buf_pres.sum_hftr[ch];
    iVar7 = pr_pres.buf_pres.buf_hftr[ch][0];
    paiVar10 = pr_pres.buf_pres.buf_hftr + ch;
    do {
      piVar12 = *paiVar10;
      (*paiVar10)[0] = (*paiVar10)[1];
      paiVar10 = (int32_t (*) [21])(piVar12 + 1);
    } while ((int32_t (*) [21])(piVar12 + 1) !=
             (int32_t (*) [21])(pr_pres.buf_pres.buf_hftr[ch] + 0x14));
    iVar11 = pr_pres.buf_pres.buf_hftr[ch][0xf];
    pr_pres.buf_pres.buf_hftr[ch][0x14] = pr_pres.buf_pres.buf_data[ch][0x14];
    pr_pres.buf_pres.sum_hftr[ch] = iVar11 + (iVar17 - iVar7);
    pres_hftr_cal(pr_pres.buf_pres.buf_hftr[ch] + 0x10,5);
    iVar7 = pr_pres.buf_pres.sum_hftr[ch];
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xf;
    }
    pr_pres.buf_pres.ftr_data[ch][0x3f] = pr_pres.buf_pres.ftr_data[ch][0x3f] - (iVar7 >> 4);
  }
  if (pr_pres.ned_tftr != 0) {
    pres_hftr_cal(pr_pres.buf_pres.ftr_data[ch] + 0x3b,5);
  }
  fVar3 = pr_pres.ned_lftr;
  uVar18 = __aeabi_f2d(ABS(pr_pres.ned_lftr));
  iVar7 = __aeabi_dcmpgt((int)uVar18,(int)((ulonglong)uVar18 >> 0x20),0xd2f1a9fc,0x3f50624d);
  if ((iVar7 != 0) && (5 < pr_pres.buf_pres.buf_indx[ch])) {
    uVar5 = __aeabi_i2f(pr_pres.buf_pres.ftr_data[ch][0x3a]);
    uVar6 = __aeabi_fsub(0x3f800000,fVar3);
    uVar5 = __aeabi_fmul(uVar5,uVar6);
    uVar6 = __aeabi_i2f(pr_pres.buf_pres.ftr_data[ch][0x3b]);
    uVar6 = __aeabi_fmul(uVar6,fVar3);
    __aeabi_fadd(uVar5,uVar6);
    iVar13 = __aeabi_f2iz();
    pr_pres.buf_pres.ftr_data[ch][0x3b] = iVar13;
  }
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:40-80`)*

Three stages, each behind its own gate:

| Stage | Gate (line) | Shape | Touches |
|---|---|---|---|
| `ned_hftr` high-pass | `if (uVar2 != 0)` — `:45` | 21-wide running sum, subtract `sum>>4` | `buf_hftr`, `sum_hftr`, `ftr_data[…][0x3f]` |
| `ned_tftr` despike | `if (pr_pres.ned_tftr != 0)` — `:65` | `pres_hftr_cal(…,5)` min-\|Δ\| | `ftr_data[…][0x3b]` |
| `ned_lftr` EMA | `if ((iVar7 != 0) && (5 < buf_indx))` — `:71` | soft-float `a*(1−k)+b*k` | `ftr_data[…][0x3a..0x3b]` |

`uVar2` in the first gate is `pr_pres.ned_hftr`, loaded a few lines earlier in the FIFO
shift loop (`uVar2 = pr_pres.ned_hftr;`,
`evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:36`). The decompiler
hoisted the load into the loop and reused the register, which is why the high-pass gate
reads `uVar2` instead of the field name — a common compiler/decompiler artifact. We trace
it back to `ned_hftr` and move on. The next three sub-sections read each stage in turn.

---

## 3. Stage 1 — the 21-wide running-sum high-pass (`ned_hftr`)

The whole stage is the block at `:45-64`. Read it as four moves:

**(a) Shift the high-pass window.** `buf_hftr[ch]` is a `[21]` array (chapter 3's struct
rebuild: "`buf_hftr[ch]` is `[21]`", `course/RE-201-static-analysis/03_reading-decomp-struct-offsets.md:438`).
The `do { … } while` at `:49-54` slides every element down one slot, the same FIFO-shift
idiom chapter 3 named — the loop ends when the cursor reaches `buf_hftr[ch] + 0x14` (index
20, the last of 21). The new sample enters at the top: `:56` copies
`buf_data[ch][0x14] → buf_hftr[ch][0x14]`.

**(b) Update the running sum incrementally — this is the landmark.** Look at `:46-47` and
`:55-57` together:

```c
    iVar17 = pr_pres.buf_pres.sum_hftr[ch];          // sum before update
    iVar7 = pr_pres.buf_pres.buf_hftr[ch][0];         // the sample about to LEAVE the window
    /* … shift loop … */
    iVar11 = pr_pres.buf_pres.buf_hftr[ch][0xf];      // a sample ENTERING the sum
    pr_pres.buf_pres.buf_hftr[ch][0x14] = pr_pres.buf_pres.buf_data[ch][0x14];
    pr_pres.buf_pres.sum_hftr[ch] = iVar11 + (iVar17 - iVar7);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:46-57`)*

The decisive line is `:57`: **`sum_hftr = entering + (old_sum − leaving)`**. That is the
textbook incremental moving-sum: you never re-add the whole window, you just take the old
sum, subtract the sample that fell off the front (`buf_hftr[ch][0]`, captured *before* the
shift into `iVar7`), and add the one that entered (`buf_hftr[ch][0xf]` = index 15, captured
*after* into `iVar11`). Recognizing `sum += entering − leaving` is recognizing a
moving-average accumulator without reading a comment. (The two indices — leaving at `[0]`,
entering at `[0xf]` rather than `[0x14]` — say the *summed* window is the 16 samples
`[0..0xf]`, while the full `[21]` array carries lead-in context; see the landmark notes.)

**(c) Despike the freshly-entered tail.** `:58` calls `pres_hftr_cal(buf_hftr[ch]+0x10, 5)`
— the min-|Δ| helper of §5, run over the last 5 entries of the high-pass window before they
feed the sum on the *next* sample.

**(d) Subtract the average → high-pass.** `:59-63`:

```c
    iVar7 = pr_pres.buf_pres.sum_hftr[ch];
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xf;
    }
    pr_pres.buf_pres.ftr_data[ch][0x3f] = pr_pres.buf_pres.ftr_data[ch][0x3f] - (iVar7 >> 4);
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:59-63`)*

`iVar7 >> 4` is `sum / 16` — the **moving average** of the 16-sample window (`>> 4` = divide
by `2^4 = 16`). Subtracting that average from the newest filtered sample
(`ftr_data[ch][0x3f] -= sum>>4`) is precisely what turns a moving average into a **high-pass
filter**: the slow baseline (the average) is removed, leaving the fast deviation. The
`if (iVar7 < 0) iVar7 += 0xf;` on `:60-61` is the compiler's **signed-division rounding
fix-up**: an arithmetic `>>4` rounds toward negative infinity, so for negative sums GCC adds
`(2^4 − 1) = 0xf` first to make the shift round toward zero, matching C's `/16`. Spotting
the `+ (divisor−1)` before a shift tells you "this is `signed / 2^n`, not a bit hack."

This stage is the on-MCU realization of v1's `RCHFilter` (the RC high-pass) noted in the
deliverable (`deliverables/prtouch_v3.md:191,198-199`).

> **Landmark recap (Stage 1).** (1) the shift loop `:49-54` — window slide; (2)
> `sum = entering + (old − leaving)` at `:57` — the incremental running sum, *the*
> signature of a moving average; (3) the `if (<0) += 0xf` at `:60-61` — signed-`/16`
> rounding; (4) `ftr[0x3f] -= sum>>4` at `:63` — raw minus average = high-pass.

---

## 4. Stage 2 — the despike (`ned_tftr`)

The middle stage is a single guarded call:

```c
  if (pr_pres.ned_tftr != 0) {
    pres_hftr_cal(pr_pres.buf_pres.ftr_data[ch] + 0x3b,5);
  }
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:65-67`)*

When `ned_tftr` is enabled, it runs `pres_hftr_cal` over a 5-sample window anchored at
`ftr_data[ch] + 0x3b` — i.e. the last few filtered samples, ending at the newest at `0x3f`.
The deliverable names this the despike / min-|Δ| de-glitch (`deliverables/prtouch_v3.md:193,197`),
a port of v1's `RCTFilter`. To know *what* `pres_hftr_cal` actually does, we read it in §5
— note this is the **same helper** the high-pass stage already called at `:58`, just with a
different anchor. One routine, two roles: it cleans the high-pass window, and it is the
despike stage. Recognizing a shared helper saves you from reverse-engineering it twice.

---

## 5. The despike helper, read whole — `pres_hftr_cal@00010b78`

The helper is short enough to show entirely. This is the routine both filter stages call:

```c
/* pres_hftr_cal @ 00010b78 */

/* WARNING: Unknown calling convention */

void pres_hftr_cal(int32_t *ftr_data,int32_t ftr_len)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int32_t *piVar4;
  int iVar6;
  int iVar7;
  int32_t abs_data [5];
  int32_t *piVar5;

  abs_data[0] = 0;
  abs_data[1] = 0;
  abs_data[2] = 0;
  abs_data[3] = 0;
  abs_data[4] = 0;
  piVar4 = ftr_data;
  if (0 < ftr_len) {
    iVar7 = ftr_data[-1];
    piVar1 = abs_data;
    do {
      piVar5 = piVar4 + 1;
      iVar2 = *piVar4 - iVar7;
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      *piVar1 = iVar2;
      piVar4 = piVar5;
      piVar1 = piVar1 + 1;
    } while (ftr_data + ftr_len != piVar5);
    iVar3 = 0;
    iVar2 = 0;
    iVar7 = 0xffffff;
    piVar1 = abs_data;
    do {
      iVar6 = *piVar1;
      if (iVar6 < iVar7) {
        iVar2 = iVar3;
      }
      iVar3 = iVar3 + 1;
      if (iVar6 <= iVar7) {
        iVar7 = iVar6;
      }
      piVar1 = piVar1 + 1;
    } while (ftr_len != iVar3);
    piVar4 = ftr_data + iVar2;
  }
  *ftr_data = *piVar4;
  return;
}
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_hftr_cal@00010b78.c:1-55`)*

Read it as two loops plus a write-back:

1. **Build the absolute-difference table (`:26-35`).** `iVar7 = ftr_data[-1]` is the
   sample *before* the window — the reference / previous value. The loop walks
   `ftr_data[0 .. ftr_len-1]`, computes `iVar2 = ftr_data[i] − reference`, and the
   `if (iVar2 < 0) iVar2 = -iVar2;` (`:29-31`) is an **inline absolute value** (`abs` open-
   coded as "negate if negative" — a soft-int idiom worth memorizing). The result lands in
   `abs_data[i]`. So `abs_data[i] = |ftr_data[i] − ftr_data[-1]|`.

2. **Find the index of the minimum |Δ| (`:36-50`).** `iVar7 = 0xffffff` is the running
   minimum seeded high; `iVar2` is the index-of-min; `iVar3` is the loop counter. On each
   element, `if (iVar6 < iVar7) iVar2 = iVar3;` records the *position* of a new minimum,
   and `if (iVar6 <= iVar7) iVar7 = iVar6;` updates the minimum value. This is a standard
   argmin loop. (The split between `<` for the index and `<=` for the value is a tie-break
   detail: on equal values the index is *not* updated but the running min still tracks — so
   the **earliest** minimum wins.)

3. **Write the chosen sample back over the anchor (`:51-53`).** `piVar4 = ftr_data + iVar2`
   points at the min-|Δ| sample, and `*ftr_data = *piVar4;` overwrites `ftr_data[0]` with
   it. The sample that deviated *least* from the previous value replaces the anchor —
   exactly a single-sample **glitch rejector**: a spike (large |Δ|) can never be selected,
   so it is discarded in favor of the most baseline-consistent sample in the window.

This matches the deliverable's one-liner — "pick the sample of minimum |difference| from
the previous (de-glitch)" (`deliverables/prtouch_v3.md:197`) — and the MCU notes tie it to
v1: "pick min-|Δ| sample = exactly v1 `filter.py RCTFilter.ftr_val`"
(`scratch/prtouch_v3_mcu_notes.md:60-61`). Two sources, one fact.

> **Landmark recap (despike).** `ftr_data[-1]` = the previous-sample reference; the
> negate-if-negative `abs`; the `<` / `<=` argmin; and the `*ftr_data = *piVar4` write-back
> = "replace the anchor with its least-deviating neighbor."

---

## 6. Stage 3 — the EMA low-pass in soft float (`ned_lftr`)

This is the heart of the chapter: the same `out = prev*(1−k) + cur*k` you'd write in one
line, expanded into a soft-float call sequence, **behind a two-part gate**.

### 6.1 The gate — a double-precision dead-zone *and* a warm-up count

```c
  fVar3 = pr_pres.ned_lftr;
  uVar18 = __aeabi_f2d(ABS(pr_pres.ned_lftr));
  iVar7 = __aeabi_dcmpgt((int)uVar18,(int)((ulonglong)uVar18 >> 0x20),0xd2f1a9fc,0x3f50624d);
  if ((iVar7 != 0) && (5 < pr_pres.buf_pres.buf_indx[ch])) {
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:68-71`)*

Two conditions must both hold for the EMA to run:

- **`iVar7 != 0` — the coefficient is above a dead-zone.** Read it inside-out. `fVar3` is
  the EMA coefficient `k` (the field `ned_lftr`). `__aeabi_f2d(ABS(ned_lftr))` widens
  `|k|` from `float` to `double` (chapter 2: `f2d` = float→double, returned in the
  register *pair* `r0:r1`, `course/RE-201-static-analysis/02_isa-and-calling-convention.md:419-423`).
  The decompiler exposes that pair as the 64-bit `uVar18`, and then splits it back into low
  and high words for the compare: `(int)uVar18` is the low word, `(int)(uVar18 >> 0x20)` is
  the high word (`0x20` = 32 bits). `__aeabi_dcmpgt(lo, hi, 0xd2f1a9fc, 0x3f50624d)` is the
  **double "greater-than"** helper comparing `|k|` against the constant assembled from the
  other two args. That constant is a 64-bit double, high word `0x3f50624d`, low word
  `0xd2f1a9fc` → `0x3f50624dd2f1a9fc`, which decodes to **`0.001`** (§8 shows the decode).
  So the gate is **`|k| > 0.001`** — a dead-zone that skips the EMA entirely when the
  configured coefficient is effectively zero (filter disabled).

- **`5 < buf_indx[ch]` — a warm-up count.** `buf_indx[ch]` is the per-channel sample
  counter (incremented at `:40`). The EMA only runs once at least 6 samples have arrived, so
  the recurrence isn't seeded from an empty/garbage buffer. The deliverable records exactly
  this: "gated on `buf_indx>5`" (`deliverables/prtouch_v3.md:194-195`).

### 6.2 The recurrence — five soft-float calls

```c
    uVar5 = __aeabi_i2f(pr_pres.buf_pres.ftr_data[ch][0x3a]);
    uVar6 = __aeabi_fsub(0x3f800000,fVar3);
    uVar5 = __aeabi_fmul(uVar5,uVar6);
    uVar6 = __aeabi_i2f(pr_pres.buf_pres.ftr_data[ch][0x3b]);
    uVar6 = __aeabi_fmul(uVar6,fVar3);
    __aeabi_fadd(uVar5,uVar6);
    iVar13 = __aeabi_f2iz();
    pr_pres.buf_pres.ftr_data[ch][0x3b] = iVar13;
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:72-79`)*

Read the calls in order and reconstruct the expression — this is the whole technique in
miniature, *the math is the call sequence*:

| Line | Call | Computes | In algebra |
|---|---|---|---|
| `:72` | `__aeabi_i2f(ftr_data[ch][0x3a])` | int→float of the **previous** filtered sample | `a = (float)ftr[0x3a]` |
| `:73` | `__aeabi_fsub(0x3f800000, fVar3)` | `1.0f − k` | `(1 − k)` |
| `:74` | `__aeabi_fmul(uVar5, uVar6)` | `a * (1−k)` | `a·(1−k)` |
| `:75` | `__aeabi_i2f(ftr_data[ch][0x3b])` | int→float of the **current** sample | `b = (float)ftr[0x3b]` |
| `:76` | `__aeabi_fmul(uVar6, fVar3)` | `b * k` | `b·k` |
| `:77` | `__aeabi_fadd(uVar5, uVar6)` | `a·(1−k) + b·k` | the EMA |
| `:78` | `__aeabi_f2iz()` | float→int (truncate) of that sum | `(int)(…)` |
| `:79` | store into `ftr_data[ch][0x3b]` | write back the smoothed current | `ftr[0x3b] = …` |

So, with `k = ned_lftr`, the stage computes:

```text
ftr[0x3b] = (int)( ftr[0x3a]*(1 − k) + ftr[0x3b]*k )
```

which is the EMA low-pass exactly as the deliverable states it —
`ftr = ftr[0x3a]*(1-k) + ftr[0x3b]*k` (`deliverables/prtouch_v3.md:194`) — and the port of
v1's `RCLFilter` IIR (`scratch/prtouch_v3_mcu_notes.md:62`, "`filt = prev*(1-α) + cur*α` =
v1 `RCLFilter`"). `0x3a` is the previous filtered sample, `0x3b` the current one (adjacent
slots near the top of the 64-deep `ftr_data` ring), and the result overwrites the current
sample in place.

**Two decompiler artifacts to not be tripped by:**
- `__aeabi_fadd(uVar5,uVar6)` on `:77` appears to discard its return value, and
  `__aeabi_f2iz()` on `:78` appears to take *no* argument. Neither is real. Under the
  soft-float ABI the float result of `fadd` comes back in `r0`, and `f2iz` consumes `r0` as
  its argument — the decompiler simply failed to thread the `r0` dataflow across the two
  calls. Read it as `iVar13 = __aeabi_f2iz(__aeabi_fadd(uVar5, uVar6));`. Recognizing a
  "returnless call immediately followed by an argumentless call" as a dropped-`r0` chain is
  a core soft-float reading skill (chapter 2, the `r0`/`r0:r1` return rules).
- `0x3f800000` is **not** an integer argument to `fsub`; it is the IEEE-754 encoding of
  `1.0f`. Any bare hex handed to an `__aeabi_f*` helper is a float literal — decode it (§8).

> **Landmark recap (EMA).** the `f2d` + `dcmpgt` dead-zone gate (`|k| > 0.001`); the
> `buf_indx > 5` warm-up; `fsub(0x3f800000, k)` = `(1−k)`; the two `fmul`s; the `fadd`; the
> `f2iz` truncation; and the dropped-`r0` chain between `fadd` and `f2iz`.

---

## 7. Where the EMA coefficient comes from — `command_start_prtouch_pres`

The EMA coefficient `k` (`ned_lftr`) is not a constant in the firmware; the host sends it.
Chapter 3 read this initializer for its struct-zeroing loops; here we read **one line** of
it for the coefficient scaling:

```c
  pr_pres.cfg_regs = args[1];
  pr_pres.acq_tick = args[2];
  pr_pres.ned_tftr = args[3];
  pr_pres.ned_hftr = args[4];
  uVar1 = __aeabi_ui2f(args[5]);
  pr_pres.ned_lftr = (float)__aeabi_fdiv(uVar1,0x447a0000);
  pr_pres.min_hold = args[6];
```

*(verbatim, `evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:15-21`)*

The coefficient is `ned_lftr = (float)args[5] / 0x447a0000` — the `args[5] / 1000.0`
fixed-point unpack derived in Ch. 5 §5, here read for its *filter-coefficient* meaning
rather than its protocol meaning. Two soft-float idioms: `__aeabi_ui2f(args[5])` converts
the *unsigned* host argument to float (note `ui2f`, not `i2f` — the arg is unsigned), and
`__aeabi_fdiv(…, 0x447a0000)` divides by the float literal `0x447a0000`, which decodes to
**`1000.0f`** (§8). So:

```text
k = ned_lftr = args[5] / 1000.0
```

The host sends `k × 1000` as an integer. This is confirmed by the MCU command's own format
string in the Klipper data dictionary (chapter 4's artifact) — the `ned_lftr` field is
typed `%u`, an unsigned int, and is the 6th parameter (`args[5]`, 0-based):

```text
start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u
```

*(verbatim, `start_prtouch_pres` command string, `evidence/2026-05-28_noz_mcu_F008.dict.json`)*

Lining the format string up with the `args[]` indices closes the loop: `oid`=args[0],
`cfg_regs`=args[1], `acq_tick`=args[2], `ned_tftr`=args[3], `ned_hftr`=args[4],
**`ned_lftr`=args[5]** (`%u`), `min_hold`=args[6], `max_hold`=args[7], `add_hold`=args[8],
`lmt_dead`=args[9]. The deliverable's filter map records the same scaling: "ned_lftr
(args[5]/1000.0)" (Ch. 3 §5; `deliverables/prtouch_v3.md:194`). So a host config of, say,
`ned_lftr=200` yields
`k = 0.2`. And it clarifies the dead-zone of §6.1: `|k| > 0.001` means any host value
`args[5] >= 2` enables the EMA (since `1/1000 = 0.001` is *not* strictly greater than
`0.001`), while `0` or `1` leaves it gated off.

---

## 8. Decoding the float/double constants

Three hex constants drove the math; none can be read as integers. The IEEE-754 decode (a
two-line Python check; this workstation's interpreter is the `py` launcher, chapter 1):

```text
$ py -3 -c "import struct
for h in [0x3f800000,0x447a0000]:
    print(hex(h),'->',struct.unpack('<f',struct.pack('<I',h))[0])
print('double 0x3f50624dd2f1a9fc ->',
      struct.unpack('<d',struct.pack('<II',0xd2f1a9fc,0x3f50624d))[0])"
0x3f800000 -> 1.0
0x447a0000 -> 1000.0
double 0x3f50624dd2f1a9fc -> 0.001
```

*(verbatim output of the `py -3` one-liner above)*

How to do the `0x3f800000` decode *by hand*, so you trust the tool: IEEE-754 single
precision is `[sign:1][exponent:8][mantissa:23]`. `0x3f800000 = 0011 1111 1000 0000 …`:
sign `0`, exponent `0111 1111` = `127` → unbiased `127 − 127 = 0`, mantissa all zeros →
`1.0 × 2^0 = 1.0`. `0x3f800000 = 1.0f` is the single most common float literal you will see
in decompiled code — memorize it. `0x447a0000`: exponent `1000 1000` = `136` → `136 − 127 =
9`, mantissa `1111 0100…` → `1.953125 × 2^9 = 1000.0`.

The double `0x3f50624dd2f1a9fc` is the dead-zone threshold; double precision is
`[sign:1][exp:11][mantissa:52]`, and it works out to `0.001`. The `dcmpgt` helper takes its
two double operands as **four** 32-bit words — `(lo₁, hi₁, lo₂, hi₂)` — which is why the
threshold appears in the source as the *pair* `0xd2f1a9fc, 0x3f50624d` (low word then high
word). Re-assemble `hi:lo = 0x3f50624d : 0xd2f1a9fc` before decoding.

> **The single-vs-double trap (read this).** It is tempting to glance at `0x3f50624d` alone
> and decode it as a *single* float — which gives `0.814`. **That is wrong here.** The call
> is `__aeabi_dcmpgt`, a *double* compare, and `0x3f50624d` is only the **high word** of a
> 64-bit double whose low word is the *adjacent* argument `0xd2f1a9fc`. The full double is
> `0.001`. Decoding half of a double as a float silently fabricates a plausible-but-false
> constant (`0.814` even looks like a believable filter coefficient). **Rule: match the
> constant's width to the helper that consumes it** — `dcmpgt`/`f2d`/`fdiv`-to-double take
> doubles (two words each); `fmul`/`fadd`/`fsub`/`i2f`/`f2iz` take singles (one word). The
> helper name tells you how many words to gather before you decode.

---

## 9. Diagram — the on-MCU signal chain

```{mermaid}
flowchart TB
  RAW["new sample 'data'<br/>written to ftr_data[ch][0x3f]  (:43)"]

  subgraph HP["Stage 1 — ned_hftr high-pass  (gate :45 ned_hftr != 0)"]
    direction TB
    SHIFT["slide 21-wide buf_hftr (:49-54)<br/>new sample enters at [0x14] (:56)"]
    SUM["running sum (:57)<br/>sum_hftr = entering[0xf] + (old_sum - leaving[0])"]
    DESPK1["pres_hftr_cal(buf_hftr+0x10, 5)  (:58)<br/>despike the tail"]
    AVG["signed sum/16: if(sum<0) sum+=0xf (:60-61)<br/>then sum >> 4 (:63)"]
    SUBA["ftr[0x3f] -= sum>>4  (:63)<br/>raw - average = HIGH-PASS"]
    SHIFT --> SUM --> DESPK1 --> AVG --> SUBA
  end

  subgraph DESP["Stage 2 — ned_tftr despike  (gate :65 ned_tftr != 0)"]
    DCALL["pres_hftr_cal(ftr_data+0x3b, 5)  (:66)<br/>min-|Δ| de-glitch over last 5 (see §5)"]
  end

  subgraph EMA["Stage 3 — ned_lftr EMA low-pass  (gate :71)"]
    direction TB
    GATE["gate: |k| &gt; 0.001  AND  buf_indx &gt; 5<br/>f2d(|k|) -&gt; dcmpgt(.., 0x3f50624dd2f1a9fc) (:69-70)"]
    KCALC["k = ned_lftr = args[5] / 1000.0<br/>ui2f(args[5]) / 0x447a0000  (start_prtouch_pres :19-20)"]
    REC["i2f(ftr[0x3a]) ; fsub(0x3f800000=1.0f, k) ; fmul<br/>i2f(ftr[0x3b]) ; fmul(.,k) ; fadd ; f2iz (:72-78)"]
    OUT["ftr[0x3b] = (int)( ftr[0x3a]*(1-k) + ftr[0x3b]*k )  (:79)"]
    KCALC -.->|supplies k| GATE
    GATE -->|both true| REC --> OUT
  end

  RAW --> HP --> DESP --> EMA --> TRIG["trigger gate<br/>(buf_indx &ge; lmt_dead → §pres_tri_check tail)"]

  NOTE["soft-float: every * + - is an __aeabi_f* CALL;<br/>float consts are hex (0x3f800000 = 1.0f)"]
  EMA -.-> NOTE
```

The figure encodes the chapter's claim: raw sample in at `0x3f`, three optionally-gated
stages in series (high-pass → despike → EMA), result feeding the trigger gate — and every
arithmetic op in the EMA stage is a runtime call, not an instruction.

---

## 10. Recreate-anywhere recipe

The constants and helper names change per toolchain; the *shapes* do not.

1. **Find the per-sample function.** It's the routine that runs once per ADC read — usually
   a ring-buffer shift (chapter 3) followed by arithmetic. The DSP lives *between* the
   bookkeeping and the decision/trigger.
2. **Segment by gate.** Each `if (enable_flag) { … }` or `if (|coeff| > eps) { … }` is one
   stage. Tabulate them before reading the math, so you know which stages can even run for a
   given config.
3. **Classify each stage by shape, not by reading every line:**
   - `sum += entering − leaving` (+ optional `>> log2(N)`) → **moving average / high-pass**
     (high-pass if the average is then *subtracted* from the raw sample).
   - argmin over `|x[i] − ref|` then write the winner back → **min-|Δ| despike**.
   - `prev*(1−k) + cur*k` → **EMA low-pass** (small `k` = heavy smoothing).
   - `(in − prev_out) * k + prev_out`, biquad coefficient sets, etc. → other IIR/FIR forms.
4. **Read soft-float as a call sequence.** On a no-FPU build (`-mfloat-abi=soft`) the math
   is `__aeabi_f*` calls; line them up left-to-right and transcribe to algebra (§6.2 table).
   Watch for the decompiler dropping the `r0` dataflow between a value-producing call and
   its consumer (the "returnless call → argumentless call" pattern).
5. **Decode every bare-hex float constant** by IEEE-754, matching width to the consuming
   helper (single = one word; double = two words, high:low). `0x3f800000 = 1.0f` is your
   anchor.
6. **Trace coefficients to their source.** A coefficient set in an init/config handler from
   a host argument (here `args[5] / 1000.0`) — confirm the scaling against the host side and
   the command's format string (chapter 4's data dictionary).

What changes off-target: **a hardware-FPU build** (`-mfloat-abi=hard`/VFP, or x86 SSE) has
**no `__aeabi_*` calls** — the multiplies/adds are inline `VMUL.F32`/`mulss` instructions and
constants are loaded from a literal pool; you read the math as instructions, not calls, but
the *shapes* (running sum, argmin, EMA) are identical. **Pure fixed-point** firmware (no
floats at all) does the EMA as `prev + ((cur − prev) * k) >> SHIFT` with an integer `k` and
a right shift instead of `/`; the shape is the same, the soft-float calls vanish.
**Big-endian** flips the word order of the double-constant pair. **64-bit** doesn't change
single-float encodings but the `f2d`/`dcmp*` pairs may collapse to a single register.

---

## 11. Pitfalls

- **Decoding half a double as a float.** Symptom: you read `__aeabi_dcmpgt(…, 0xd2f1a9fc,
  0x3f50624d)` and decode `0x3f50624d` as a single → `0.814`, a *plausible* coefficient, and
  write it down. Fix: the helper is `dcmpgt` (double), so the constant is the **pair**
  `0x3f50624dd2f1a9fc = 0.001`. Match constant width to the helper (§8). This one bites
  silently because the wrong answer looks reasonable.
- **Reading a float literal as an integer.** Symptom: `__aeabi_fsub(0x3f800000, fVar3)` looks
  like "subtract a big integer." Fix: any hex passed to an `__aeabi_f*` helper is IEEE-754;
  `0x3f800000 = 1.0f`, so the line is `(1.0f − k)`.
- **Losing the `r0` chain.** Symptom: `__aeabi_fadd(...)` "returns nothing" and
  `__aeabi_f2iz()` "takes nothing," so you conclude the sum is dropped. Fix: soft-float
  results flow in `r0`; the decompiler lost the edge. Read it as
  `f2iz(fadd(...))` (§6.2).
- **Believing the gate's register name.** Symptom: the high-pass gate reads `if (uVar2 !=
  0)` with no field name. Fix: `uVar2 = pr_pres.ned_hftr` was hoisted into the prior loop
  (`pres_tri_check@00010be0.c:36`); trace the SSA value back to its load. Don't assume an
  un-named gate is un-knowable.
- **Forgetting signed-division rounding.** Symptom: `if (iVar7 < 0) iVar7 += 0xf;` before a
  `>> 4` looks like a magic correction. Fix: it's GCC's `signed / 16` — add `(2^n − 1)`
  before an arithmetic shift so negatives round toward zero. The `>> 4` is the division; the
  `+0xf` makes it match C semantics.
- **Mistaking the despike's two callers for two algorithms.** Symptom: `pres_hftr_cal` is
  called at `:58` (inside the high-pass) and `:66` (the despike stage) and you analyze it
  twice. Fix: it's one routine (§5) with two anchors — read it once.
- **Chasing a gated-off stage's coefficients.** Symptom: you spend an hour deriving the EMA
  math for a config where `ned_lftr=0`. Fix: read the gate first — `|k| > 0.001` means
  `args[5] < 2` disables the stage entirely; it never runs.

---

## 12. Exercise

You have `evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c`,
`evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c`, and a Python
interpreter (`py -3`).

1. **Transcribe the EMA from the calls.** Using only `pres_tri_check@00010be0.c:72-79`,
   identify each `__aeabi_*` call and reconstruct
   `ftr[0x3b] = ftr[0x3a]*(1-k) + ftr[0x3b]*k`. State **which** AEABI call computes `(1−k)`
   and **which** two values it subtracts. (Answer: `__aeabi_fsub(0x3f800000, fVar3)` at
   `:73`, i.e. `1.0f − k`.)
2. **Decode `0x3f800000` by hand.** Split it into sign/exponent/mantissa and show it is
   `1.0f`. Then confirm with `py -3 -c "import struct; print(struct.unpack('<f',
   struct.pack('<I',0x3f800000))[0])"`.
3. **Find the two gating conditions for the EMA (`:71`)** and state what each enforces. One
   is a numeric dead-zone (decode its threshold the *right* way — it's a `dcmpgt` double,
   `0x3f50624dd2f1a9fc`; what value, and what does it gate?), the other a warm-up count
   (which counter, and why does the recurrence need it?).
4. **Trace `ned_lftr` to the host.** In `command_start_prtouch_pres@0001087c.c`, find the
   line that sets `pr_pres.ned_lftr`, decode the divisor `0x447a0000`, and state the scaling
   from the host argument. Then cross-check the argument index against the
   `start_prtouch_pres` format string (`evidence/2026-05-28_noz_mcu_F008.dict.json`): which
   `args[]` index is `ned_lftr`, and what host integer value would make `k = 0.5`?
5. **Generalize.** Pick the high-pass stage (`:46-63`) and write the equivalent C in one or
   two readable lines (`sum += new − old; ftr -= sum/16;`). Then argue what a *hardware-FPU*
   build of the same EMA stage would look like instead of the `__aeabi_*` calls — name the
   instruction family and where the `1.0f` constant would come from.

> **Checkpoint:** you can now read a fixed-point/soft-float DSP pipeline in decompiled C —
> name each stage by its shape (running-sum high-pass, min-|Δ| despike, EMA low-pass),
> recover its coefficients and gating, decode IEEE-754 hex constants to the correct width,
> and read float math as the `__aeabi_*` call sequence it compiles to. The trigger-decision
> logic that consumes this filtered signal — `pres_tri_check`'s staged monotonic-rise gate —
> you already read in Ch. 9 §4. Next chapter (Ch. 11) closes the volume with the discipline
> that turns every constant and shape you've recovered into a *defensible* claim: grading
> each one CONFIRMED / INFERRED / HYPOTHESIS by the two-independent-sources rule.
