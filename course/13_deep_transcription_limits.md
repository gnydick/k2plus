> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 13 — Deep transcription and the limits of static RE

The final skill is knowing where static RE *stops*. Some things you can read out of
the binary exactly; some you can characterize but not reproduce numerically; and some
require techniques beyond reading decompiled C. This chapter is about the honest edge
of the work — and the most interesting function in the project, `get_bst_time`.

## `get_bst_time`: the waveform trigger extractor

`get_bst_time` (`FUN_0010d360`) takes the raw load-cell sample waveform from a probe
tap and extracts the precise *contact time* — the moment the nozzle touched the bed.
Its output drives the per-probe Z refinement (`bst_zoft = bst_pose − tri_pose`, the
`z_compensation` we validated in Ch. 12).

My first characterization called it "a linear interpolation" (by analogy to v1's
`_get_linear2` two-point interp). **Wrong.** Reading the actual math revealed a
**trigonometric de-rotation followed by an arg-min**: the sample series is rotated in
a (time, force) plane to flatten its baseline slope, then the trigger index is the
*minimum* of the de-rotated signal — not a linear crossing. The adversarial verify
pass (Ch. 10) is what flagged it, having caught **swapped sin/cos** in the first
extraction. A "linear interpolation" and a "rotate-then-argmin" produce different
trigger points; shipping the wrong one would have biased every probe.

**Lesson:** "it's probably like the simple older version" is a HYPOTHESIS, and a
seductive one. The math in front of you outranks the analogy in your head.

## When you can read the algorithm but can't reproduce the numbers

I could describe `get_bst_time`'s algorithm (de-rotate, arg-min, edge handling) and
cite the lines — but a *numeric* reproduction (feed it a sample array, get the same
trigger index the firmware would) plateaued: first ~51% agreement, then 2 of 380
probes matching. The root cause is the Chapter 9 pitfall in its purest form:
**multi-stage in-place mutation of the sample buffer.** The function rewrites the same
array through several passes (smoothing, baseline removal, rotation, search), and the
result is faithful *only* if you replay every stage in the exact order with the exact
intermediate state. Miss one in-place rewrite and the numbers drift.

I made the honest call: **the algorithm shape is recovered and cited; the
bit-exact numeric reproduction is deferred** and marked as such. That's not failure —
it's the difference between "I understand what it does" (true, evidenced) and "I can
reproduce it to the LSB" (not yet, and pretending otherwise would be fabrication).
The deliverable says exactly this in §10.

## A second-source win: closing `bst_zoft`

The flip side: where the live printer *can* close a gap, use it. We couldn't
reproduce `get_bst_time` numerically, but the printer's logs record the *output*
(`z_compensation`) for every probe. Comparing logged `z_compensation` against
`bst_pose − tri_pose` matched **100%** — so the *meaning* of the output was confirmed
even though the internal numeric path wasn't reproduced. Different sources close
different gaps; reach for the one that fits.

## When direct decompilation isn't enough: following method tables

Some methods don't show up in a string-xref-driven decompile at all. Cython stores a
class's methods in a `PyMethodDef` table (name + C function pointer), reached through
*relocated* table entries rather than a direct reference to the method's name string.
`PrtouchApax._handle_resault` — the handler that ingests the apax `(tick, pres, espd)`
sample streams from the MCU — is one of these, invisible to `DecompileStringXrefs`.

**Hop 1 — find the method def.** Read the module-init function (Cython emits one big
`__pyx_pymod_exec_*` that builds every type and registers its methods); the
`PyMethodDef` pointers sit next to the recovered method-name strings from Chapter 7.
For us, module-init `FUN_0001ed38` line 1921 reads `FUN_…(&DAT_001559f4,
DAT_…/*=PrtouchApax._handle_resault*/, …)` — so `0x1559f4` is the method def.

**Hop 2 — def → ml_meth → the `pw` wrapper** (`ghidra_scripts/DecompileMethodDefs.java`):
read the `ml_meth` function pointer at **struct+4** (32-bit LE), clear the ARM-Thumb
low bit, decompile that:

```java
int ptr   = currentProgram.getMemory().getInt(mdef.add(4)); // ml_meth at +4
long entry = (((long)ptr) & 0xffffffffL) & ~1L;             // clear thumb bit
dump(getFunctionManager().getFunctionAt(fa), 2);            // wrapper + callees
```

That gave `FUN_00041f84` — but it's only the tiny **`__pyx_pw_` wrapper**: it unpacks
the args (2 of them, source def `prtouch_v3_wrapper.py:425`) and *tail-calls the real
body* at a **computed address** `func_0x0003ac20`. The depth-2 callee walk doesn't
follow a computed call, so the body looked missing.

**Hop 3 — wrapper → the `pf` impl by raw address.** When a tail-call target shows up
as `func_0xXXXXXXXX`, Ghidra never defined a function there. `DecompileFuncAddr.java`
defines one at that address and decompiles it (+callees):

```bash
bash scripts/ghidra_headless.sh PROJ NAME -process the.so \
   -scriptPath ghidra_scripts -postScript DecompileFuncAddr.java OUT 2 3ac20
```

That recovered the real `__pyx_pf` impl at `0x0003ac20` — **189 KB, 5595 lines**.
Annotated with the Ch. 7/8 maps, its algorithm reads cleanly:

```python
def _handle_resault(self, params):              # py L425
    ch    = params['ch']
    times = self.unzip_data(params['ticks'])     # L139   (unzip_data x3)
    datas = self.unzip_data(params['datas'])     # L423
    espds = self.unzip_data(params['espds'])     # L642
    times = [self.mcu.clock_to_print_time(       # L887/924/944/951 (py L427)
                 self.mcu.clock32_to_clock64(t)) for t in times]
    self.apax_time[ch].extend(times)             # L1519-1558 (per channel; py L448)
    self.apax_data[ch].extend(datas)             # L1614-1653
    self.apax_espd[ch].extend(espds)             # L1709-1748
```

It's a **stream-ingestion** handler: unzip the 3 packed streams, convert MCU ticks to
host print-time, buffer per channel. The PA bisection that *consumes* these buffers
is in `cmd_AUTO_APAX`. Two sources agree: the nozzle-MCU data dictionary's
`resault_prtouch_apax … ticks=%.*s datas=%.*s espds=%.*s` is exactly the 3 streams the
host unpacks. The lesson of the three hops: **a "missing" function is often present
but reached through an indirection** — a relocated method table, then a computed
tail-call. Follow the pointer, define the function, decompile again.

## A port can be built on a model the binary refutes

The sharpest version of the Chapter 0 failure mode isn't a wrong address — it's a
wrong *story*. Our port had a module, `high_low_temp_leveling.py`, implementing a
clean, plausible idea: probe the bed mesh cold, probe it hot, fold the per-cell delta
in. Reasonable. Also **not what the firmware does.**

The check was cheap once asked: `high_low_temp_leveling` has exactly one consumer in
the binary, `cmd_BED_MESH_CALIBRATE`, where it's read *once* as a boolean. And that
32k-line function contains **no bed-temp-setting at all** — no `M190`/`M140`/
`SET_HEATER`/`TEMPERATURE_WAIT`, no `heater.set_temp` — and no second mesh pass. It
only *reads* `heater_bed.target_temp` to feed the fall-comp gate. So the real feature
branches on the *current* bed temperature inside a single calibration; it never heats
to two temperatures or re-meshes. The port's whole two-pass premise was a
reconstruction with one source: my own head.

The fix wasn't to delete the module — it was to **label it honestly** (a prominent
`MODEL UNVERIFIED` header pointing at the decomp evidence) and drop it to
HYPOTHESIS-grade. A grep for temperature-setting gcode — thirty seconds — was enough to
refute a model that *looked* finished. Always ask the binary whether your tidy story is
true.

Then comes the *constructive* half: once you've refuted the wrong story, bound the
right one. Two cheap sources did most of the work. (1) **The shipped config**: the key
is a boolean, default `True`, set `True` on the K2 Plus, sitting in the
thermal/region-leveling cluster right next to `bed_mesh_fall_comp_*` and
`regional_prtouch_*` — so it's a *leveling mode*, not a heating routine. (2) **Source
line numbers in the decomp**: the error-reporting calls embed the `.py` line, so even
through 700 lines of cleanup noise you can see the conditional is a ~10-line block (py
1857→1864→1866) that touches the mesh Y-bounds (`start_y`/`end_y`) and a modulo
(`x % CONST` — probe-row/region selection). That's enough to state what the feature
*is* (a single-pass probe-region mode flag) and what it *isn't* (a two-temperature
mesh), and to write down the one clean way left to nail the exact branch: a **bench
A/B** — flip the flag, re-run calibrate, diff the probed points in the log. Refute,
then bound, then name the experiment that closes it. That sequence — not a confident
guess — is the honest end state when static RE runs out.

**And then we ran the experiment.** Two cold `BED_MESH_CALIBRATE`s on the live
printer — flag `True`, then `False` (verified in the config, read-only, after a
restart) — captured from `klippy.log` and diffed locally. The answer: **no observable
difference.** Identical 81-point grid, identical center-out probe order, statistically
identical compensation (mean 0.01863 vs 0.01817 mm — 0.46 µm apart, with the per-point
direction balanced, i.e. run-to-run noise), identical log structure. The flag is
*inert* in a cold standalone calibration; whatever its branch gates needs a condition
not present here (bed at print temp, or the regional switch enabled). So we pulled the
next lever — a **heated** A/B (bed at 100 then 110 °C). Same answer: identical probe
grid, identical probe order, and the only compensation difference (+1.7 µm) was a
uniform shift with *no spatial clustering* — i.e. the 10 °C bed delta between the runs,
not a region-selection effect. The flag is inert for standalone meshing cold *and* hot;
the lone untested gate is `regional_prtouch_switch`. The discipline that mattered there:
when a heated run shows a difference, ask whether it *clusters* (a real region/feature
effect) or is *uniform* (a confound like temperature) before crediting it to your
variable. Two lessons:
(1) a feature that's loud in the config can be silent in behavior — *measure it.*
(2) The transfer-then-grep discipline mattered: server-side `grep` on the printer's
little A7 crawled, but `cat`-ing the last 20 MB of log to the workstation took **6.7
seconds**, after which every diff was instant. When the device is slow, pull the bytes
and think locally — never make the embedded CPU do your searching.

## The taxonomy of "unknown"

A mature deliverable distinguishes *kinds* of not-knowing, and the `Unknowns` section
is mandatory and non-empty unless the subsystem is genuinely fully mapped:

- **Recovered + verified** — algorithm read, two sources agree. (most of the port;
  `PrtouchApax._handle_resault` — host decomp + MCU dict agree on the 3 streams;
  `get_regional_cal_data` — parses slicer `; MINX/…` to region-bound the mesh;
  `cmd_NOZZLE_CLEAR` — heat-bracket + randomized brush, cross-checked against the port.)
- **Recovered shape, numeric repro deferred** — `get_bst_time`. Honest, bounded.
- **Characterized, pending bench** — the `fall_comp` chamber gate; `pa_tune`,
  `outlier_check`, `g28_precise`, and `nozzle_clean` (brush pattern) divergences. Need
  a flashed build to confirm.
- **Role still undetermined after three bench tests — and that's the honest answer** —
  `high_low_temp_leveling`: the binary disproved the two-temperature story; I then
  inferred (decomp + standalone-inert) that it was the *enable gate* for the region-aware
  path. Three experiments said no: standalone cold and hot → inert; and a print with it
  set **False** → regional meshing *still happened identically* (`[5,3,6,4]`), so it
  doesn't gate regional either (`regional_prtouch_switch` does). It has **no observable
  effect on bed meshing in any condition we could create**. Its decomp branch is real but
  affects something we never made visible. The arc: looked-known (two-temp) → refuted →
  re-inferred (gate) → **refuted again** → undetermined. Sometimes the truthful endpoint
  isn't "here's what it does" — it's "here is exactly what it is *not*, and the evidence
  for each." A confident wrong answer would have been worse than this honest one.
- **Located but not yet transcribed** — *(emptied this round; the methodtable→pf
  technique above closes these on demand once you have the project loaded.)*
- **Out of static reach** — absolute flash load addresses for the MCU image; other
  K2-family profiles we don't have firmware for.

Writing the unknown down precisely, with what would resolve it, is the last
anti-fabrication rule (Ch. 0): *if blocked, write the blocker — don't guess to fill
space.* A precise unknown is a contribution; a confident fabrication is damage.

---

That's the arc, end to end: artifacts → host code → MCU/ADC → the Cython wall →
Ghidra automation → name recovery → helper resolution → giant functions →
multi-agent verification → re-implementation → live validation → and an honest map of
what's left. The method is the product. Disprove your own readings, cite everything,
and the result is firmware understanding you can actually trust.
