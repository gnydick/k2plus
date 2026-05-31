> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 9 — Reading 30,000-line functions

Cython inlines aggressively, so a single Python method like `cmd_BED_MESH_CALIBRATE`
becomes a **32,592-line** C function (`FUN_000ddc1c`) after decompilation. You cannot
read that top to bottom and keep it in your head. This chapter is the technique for
extracting the *algorithm* from a function far too big to hold.

## First: confirm what the function even is

Before reading a line, pin its identity from two sides:

1. **Name recovery (Ch. 7)** ties `FUN_000ddc1c` to the `cmd_BED_MESH_CALIBRATE`
   string via its `__pyx_pw_`/`__pyx_pf_` pair.
2. **The host registration** — Klipper registers `BED_MESH_CALIBRATE` as a gcode
   command. The arg parsing in the function (looking up `"METHOD"`, `"PROFILE"`, etc.)
   matches the documented command. Two sources → it really is the calibrate handler.

Other giants we identified the same way: `cmd_AUTO_APAX` (`FUN_0011a248`, 27,874
lines — the bisection pressure-advance tuner), `get_bst_time` (`FUN_0010d360` — the
waveform trigger extractor, Ch. 13).

## The landmark technique: don't read, *navigate*

Treat the decompiled function like an unfamiliar city — find landmarks, don't walk
every street. Landmarks, in priority order:

1. **String references.** Grep the function for quoted strings and recovered
   `DAT_` names. Error messages (`"Probe triggered prior to movement"`), gcode it
   emits (`G1 Z%.3f`), config keys, and log strings are signposts that tell you which
   *phase* of the algorithm you're in. Strings are the table of contents.
2. **Calls to named functions.** After Ch. 7–8 annotation, calls like
   `get_bst_time(...)`, `probe_outlier_check(...)`, `PyList_Append(...)` outline the
   control flow. The *sequence* of named calls is the algorithm skeleton.
3. **Loop structure.** Find the `while`/`for` backbones (Ghidra shows them as
   `do {} while` / labeled `goto`s). The probe loop, the per-point mesh loop, the
   bisection loop — each is a landmark.
4. **MCU command sends.** `lookup_command`/`send` calls mark the host↔chip
   interaction points and anchor you to the protocol you mapped in Ch. 4.

You reconstruct the algorithm as the **ordered list of landmarks**, then zoom in only
on the spans between landmarks that matter for your goal.

## Worked skeleton: `cmd_BED_MESH_CALIBRATE`

From landmark navigation, the orchestration sequence came out as (summary):

```
parse gcode args (METHOD/PROFILE/...) 
  → home / move to start
  → for each mesh point:
        precise approach
        get_bst_time()            # extract the contact time from the load-cell wave
        compute z = bst_pose - tri_pose      # the per-probe refinement
        probe_outlier_check()     # re-probe statistical outliers
        append to probed_matrix
  → bed_mesh_fall_comp_*()        # sag correction (print-path only; Ch. 11)
  → set_mesh() / save profile
```

Each arrow is a landmark we could cite to a specific span of `FUN_000ddc1c`. That's a
deliverable-grade understanding of a 32k-line function without having "read" it.

## Pitfalls specific to giant decompiled functions

- **In-place mutation across stages.** Variables get reused and mutated in place
  through multiple phases. A value named `local_1f8` at line 4000 is not the same
  logical quantity it was at line 800. This is exactly what defeated a *numeric*
  reproduction of `get_bst_time` (Ch. 13): the multi-stage in-place rewriting of the
  sample buffer is faithful only if you replay every stage in order.
- **Decompiler artifacts.** Huge functions produce spurious `unrecoverable` casts,
  fake `goto LAB_x` ladders for `switch`, and `undefined4` typing. Don't over-read
  these; they're decompiler noise, not algorithm.
- **Don't trust your own summary.** The single most important habit: when you write
  "this loop does X," that's a HYPOTHESIS until a second source agrees. A function I
  summarized as "3×3 grid correction" was actually a per-column correction — caught
  only by going back and reading the indexing math (Ch. 11). Summaries are where
  fabrication sneaks in.

## When the function is too big even to navigate alone

For the truly enormous ones (`cmd_AUTO_APAX`, `cmd_BED_MESH_CALIBRATE`), a single
pass by one reader is error-prone. The next chapter shows how we fanned the reading
out across multiple agents — each extracting a piece — and then ran an **adversarial
verification** pass that caught six concrete errors before they reached the
deliverable.

Next: [Chapter 10 — Scaling with multi-agent extraction + adversarial verification](10_multiagent.md)
