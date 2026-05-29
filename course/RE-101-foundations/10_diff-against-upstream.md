# RE 101 · Chapter 10 — The Diff Against Upstream Is the Work

> **Objective.** After this chapter you can turn *"thousands of lines of proprietary
> firmware"* into a short, concrete list of behaviors you actually have to reverse, by
> opening the upstream original the vendor forked and triaging **every** difference into
> exactly four buckets: **kept identical** (ignore), **renamed-but-identical** (note the
> rename), **actually changed** (RE target), and **added-with-no-analog** (RE target).
> That triage is not busywork — it converts a 30k-line monster into a handful of named
> behaviors *and* it pre-structures the eventual re-implementation as one module per
> added/changed behavior.

---

## 1. Concept — why the delta is the whole job

Vendor firmware is almost never written from scratch. It is a **fork of an open-source
base** with proprietary changes layered on top. For a Klipper-based printer that base is
mainline Klipper; for an Android device it's AOSP; for a router it's OpenWrt; for a game
mod it's the original engine. The economically rational thing for the vendor to do — and
therefore the thing they almost always do — is to keep the upstream code that works and
only touch what their product needs to be different.

That has a profound consequence for the reverse engineer: **most of the binary is not
yours to reverse.** The unchanged parts are upstream behavior you can read in public
documentation and public source. Re-deriving them from the disassembly is wasted effort
and, worse, a fabrication risk (anti-fabrication rule #4 from Ch. 1: *don't mirror
upstream docs as if you derived them from the binary*). The part that is *yours* — the
part no public source describes — is the **proprietary delta**: what the vendor changed
and what they added.

So the technique is a triage. For every vendor module, open the upstream equivalent
side-by-side and sort each difference into one of four buckets:

1. **Kept identical.** Byte-for-byte the same logic. *Ignore it* — it's upstream behavior;
   read the public docs if you need it.
2. **Renamed but functionally identical.** Same logic, different identifier (`probe` →
   `prtouch`). *Note the rename and move on* — the rename map is useful for navigation,
   but there's no new behavior to recover.
3. **Actually changed.** Upstream had a function/command of this name and the vendor
   rewrote what it *does*. **This is an RE target** — and a sneaky one, because the name
   is familiar and invites you to assume upstream semantics.
4. **Added with no upstream analog.** A command, config key, or whole module that doesn't
   exist upstream at all. **This is an RE target** — the pure proprietary feature.

Buckets 1 and 2 are *closed* in minutes. Buckets 3 and 4 are the work. That single sort
is what turns *"I have 30,000 lines of decompiled firmware"* into *"I have seven specific
behaviors to understand."* And because each bucket-3/bucket-4 behavior is, by definition,
the thing that has no upstream implementation, the list it produces **is** the list of
modules your re-implementation will need — one module per added/changed behavior. The
diff structures both the analysis and the eventual port.

This chapter is the operationalization of the one-paragraph rule you already met in the
source-note layer. Verbatim from `course/03_python_host_side.md:48-65` — the "compare
against upstream" section, with the four buckets and the port structure it dictates:

```text
## Compare against upstream — the diff *is* the work

Creality's modules are forks of mainline Klipper. So for every Creality module, open
the upstream equivalent (`load_cell.py`, `load_cell_probe.py`,
[github.com/Klipper3d/klipper](https://github.com/Klipper3d/klipper/tree/master/klippy/extras))
and categorize every difference:

- **Kept identical** — ignore, it's upstream behavior.
- **Renamed but functionally identical** — note the rename, move on.
- **Actually changed** — *this is the RE target.*
- **Added with no mainline analog** — also the RE target (e.g. `fall_comp`,
  `AUTO_APAX`, the thermal compensation).

That triage is what turns "30,000 lines of proprietary firmware" into "six specific
behaviors I need to understand." We literally structured the port (`mainline_klipper/`)
as one module per *added/changed* behavior:
`bed_mesh_fall_comp.py`, `load_cell_thermal_comp.py`, `load_cell_outlier_check.py`,
`load_cell_pa_tune.py`, `load_cell_g28_precise.py`, `load_cell_nozzle_clean.py`, …
```

The rest of this chapter walks that exact play on prtouch_v3: where the upstream is, what
the fork lineage looks like, a real example of each of the four buckets, and the mapping
from the delta to concrete port modules. By the end you'll have done the triage yourself
in the Exercise.

---

## 2. First, find the upstream — and confirm it really is a fork

You cannot diff against an upstream you haven't located. Before triaging, answer two
questions: *what is the base project*, and *is this module a fork of it or a separate
lineage that merely solves the same problem?* The answer changes how you read the diff.

For prtouch_v3 the candidate upstreams are mainline Klipper's load-cell stack —
`load_cell.py` and `load_cell_probe.py` in
`github.com/Klipper3d/klipper/tree/master/klippy/extras`. The first surprise is that the
load-cell probing *itself* is **not** a fork. From the deliverable's diff section,
verbatim (`deliverables/prtouch_v3.md:312-322`):

```text
## 8. Diff vs mainline & vs v1

See `scratch/prtouch_diff_vs_mainline.md`. Summary:
- **vs mainline `load_cell`/`load_cell_probe`:** separate lineage, not a fork. Both trigger
  on-MCU with filtered samples, but mainline calibrates to **grams** (`counts_per_gram`,
  `trigger_force=75g`, `FRAC_GRAMS_CONV=32768`) and uses a biquad SOS filter chain
  (drift/buzz/notch); prtouch_v3 works in **raw counts** with `min/max/add_hold` and simple
  RC/EMA + despike. Mainline supports HX711/HX717/ADS1220/ADS131M0x — **not CS1237**.
  prtouch_v3 adds three custom MCU objects, a hardware swap-pin trigger, thermal/chamber
  compensation, bed-mesh fall comp, platform detect, outlier check, nozzle clean, apax —
  none of which have mainline analogs.
- **vs v1:** v1 = pure-Python host with generic `hx711s`+`dirzctl` oids, **host-side** trigger
  (slope-rotation), HX711. v3 = custom `prtouch_v3.o`, **MCU-side** trigger, CS1237, hardware
  swap-pin stop, plus compensation features. Filter math is ported v1→v3.
```

Read that carefully, because it teaches a subtlety: *"separate lineage, not a fork"* for
the **core probing**, but the *features bolted around it* still get triaged against
mainline — and almost all land in bucket 4 (*"none of which have mainline analogs"*).
This is the normal case. A vendor module is rarely a clean fork of exactly one upstream
file; it's a *fork-and-extend* where the core algorithm may be independent but each
surrounding feature is best understood as "does mainline have this, yes/no/changed?" The
triage still applies — the answer for the probing core is just "separate lineage" rather
than "kept/renamed/changed."

The *true* fork lineage that precedes the v3 delta is internal to Creality: there are
**three generations of prtouch shipped side by side**, and the older two are readable
Python (the read-the-old-version Rosetta Stone Ch. 11 mines in full). The loader that
selects between them is your first hard evidence of the fork chain — here for the lineage
it proves. Verbatim, the whole `prtouch_v2.py` loader (`rootfs/.../extras/prtouch_v2.py:1-17`):

```python
# prtouch support
#
# Copyright (C) 2018-2021  Creality <wangyulong878@sina.com>
#
# This file may be distributed under the terms of the GNU GPLv3 license.
from . import probe
from . import prtouch_v2_wrapper
from . import prtouch_v1_wrapper

def load_config(config):
    pr_version = config.getint('pr_version', default=1, minval=0, maxval=100)
    if pr_version == 2:
        vrt = prtouch_v2_wrapper.PRTouchEndstopWrapper(config)
    if pr_version == 1:
        vrt = prtouch_v1_wrapper.PRTouchEndstopWrapper(config)
    config.get_printer().add_object('probe', probe.PrinterProbe(config, vrt))
    return vrt
```

Three landmarks in seventeen lines, and each one feeds the triage:

1. **`from . import probe`** — the very first import is *mainline Klipper's own*
   `probe.PrinterProbe`. The vendor wraps an upstream object rather than replacing it.
   That `probe` is bucket-1 territory: upstream behavior they kept. You read
   `probe.py`'s docs, you don't reverse it.
2. **`pr_version` switch (`== 2`, `== 1`)** — explicit version dispatch between
   `prtouch_v1_wrapper` and `prtouch_v2_wrapper`. This is the *fork lineage made
   executable*: v1 → v2 → (the compiled v3). Both v1 and v2 are plain Python on disk, so
   they're a Rosetta Stone for whatever v3's `.so` does (the "read the old version" trick
   from Ch. 11). When you triage v3, your "upstream" is partly mainline and partly **v1/v2
   as the previous fork generation** — the renamed/changed/added sort works against both.
3. **`PRTouchEndstopWrapper(config)` registered as `'probe'`** — the wrapper is installed
   *under the upstream object name* `probe`. The vendor's class masquerades as the
   mainline probe object. That's the structural pattern that makes bucket-3 ("changed")
   possible: a familiar name with rewritten guts.

> The Copyright header — `2018-2021 Creality` on a `GNU GPLv3` file that imports mainline
> `probe` — is itself fork evidence. Klipper is GPLv3; a downstream fork inherits the
> license and the header lineage. Note it; it confirms *which* upstream you diff against.

With the upstream pinned (mainline load-cell stack + the v1/v2 readable generations) and
the fork relationship confirmed, the triage can begin.

---

## 3. The four buckets, one real example each

This is the heart of the chapter. We take the prtouch_v3 public surface (gcode commands
and config keys, recovered in earlier chapters) and place representative items in each of
the four buckets, with the real evidence for the placement.

The public surface comes from the deliverable's §2. The gcode command list, verbatim
(`deliverables/prtouch_v3.md:69-81`):

```text
**PRTouchEndstopWrapper:** `PRTOUCH_PLATFORM_DET`, `TEST_PRTOUCH`,
`PRTOUCH_MOVE`, `NOZZLE_CLEAR`, `SAFE_MOVE_Z`, `BED_MESH_CALIBRATE`
(overrides mainline), `BED_MESH_CAL_LOOP`, `BED_MESH_PROFILE`,
`NEXT_HOMEZ_NACCU`, `SET_TEMP_NOT_LINEAR`, `SET_CUMULATIVE_HEATING_TIME`,
`TEST_SWAP`, `TEST_REPROBE`, `TEST_BED_MESH_CAL`.

**PrtouchPres:** `TEST_PRES`, `READ_PRES`, `TEST_PRES_AMPLITUDE`,
`PRES_CHECK`.

**PrtouchApax:** `WAVE_APAX`, `TEST_APAX`, `AUTO_APAX`.

(v1 for reference `[PY]`: `PRTOUCH_TEST`/`PRTOUCH_READY`, `NOZZLE_CLEAR`,
`CHECK_BED_MESH`, `MEASURE_GAP_TEST`.)
```

Now sort.

### Bucket 1 — kept identical (ignore)

The `probe` object the loader imports (`from . import probe`, §2) and the standard probe
parameters are pure upstream. The deliverable's config table marks them as such, verbatim
(`deliverables/prtouch_v3.md:86-88`):

```text
| `z_offset` / `speed` / `samples` / `samples_result` | 0 / 5 / 1 / average | std probe params |
| `samples_tolerance` / `_retries` | 0.5 / 5 | std probe retry |
```

The note *"std probe params"* / *"std probe retry"* is the bucket-1 tell: these keys have
identical names, identical defaults-style, and identical meaning to mainline's
`probe.py`. **Action: none.** You do not reverse `z_offset` handling out of the `.so`;
you cite `klippy3d.org`'s probe docs. Reversing it would be wasted effort and, if you
wrote it up as a "finding," a violation of anti-fabrication rule #4.

### Bucket 2 — renamed but functionally identical (note the rename)

`NOZZLE_CLEAR` exists in **both** v1 and v3 (it's in the v1 reference list *and* the v3
`PRTouchEndstopWrapper` list above). Across the Creality generations the *name* is
stable; the surrounding object got renamed and recompiled, but "clean the nozzle on the
bed" is the same behavior. The string dump confirms the command's help text survives into
the v3 `.so` under the same name (`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:499`,
shown with its neighbors for bearings, `:497-505`):

```text
cmd_TEST_REPROBE_help
cmd_TEST_BED_MESH_CAL
cmd_NOZZLE_CLEAR_help
cmd_BED_MESH_CAL_LOOP
bed_mesh_center_point
PRTouchEndstopWrapper
PRES_DATA_CH%d_INFO
Detection status is %s
BOX_GO_TO_EXTRUDE_POS
```

`cmd_NOZZLE_CLEAR_help` is the help-string symbol for the same `NOZZLE_CLEAR` command v1
had. **Action: record the rename/lineage** (`prtouch.py:NOZZLE_CLEAR` →
`PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR`) in your diff notes and move on. *Caveat that
foreshadows bucket-3 danger:* a name surviving does **not** guarantee behavior survived —
`NOZZLE_CLEAR` happens to be load-cell-aware in v3 (it's a port target, §4), which is why
bucket-2 placement must be on *verified-identical logic*, not on a matching name alone.
When in doubt, demote to bucket 3 and check.

### Bucket 3 — actually changed (RE target): `BED_MESH_CALIBRATE`

This is the most important bucket to recognize because it is the trap. `BED_MESH_CALIBRATE`
is a **mainline Klipper command** — `bed_mesh.py` defines it, and every Klipper user knows
what it does. Creality kept the exact name and **rewrote what it does**. The deliverable
flags this explicitly in the command list — verbatim again, the relevant line
(`deliverables/prtouch_v3.md:70-71`):

```text
`PRTOUCH_MOVE`, `NOZZLE_CLEAR`, `SAFE_MOVE_Z`, `BED_MESH_CALIBRATE`
(overrides mainline), `BED_MESH_CAL_LOOP`, `BED_MESH_PROFILE`,
```

The parenthetical *"(overrides mainline)"* is the bucket-3 marker. The command name is
identical to upstream, so a careless reader assumes upstream semantics and never reverses
it. But the override means the vendor's `cmd_BED_MESH_CALIBRATE` is a *different function*
with extra behavior bolted into the calibrate path — exactly the kind of "familiar name,
foreign guts" that bucket 3 exists to catch.

How much extra behavior? The decomp of the override is enormous, and it is where several
proprietary features hang off. From the refutation arc you met in Ch. 1, the override is
the single consumer of `high_low_temp_leveling` and the host of the `fall_comp` gate —
verbatim (`scratch/transcriptions/workflow_findings_2026-05-28.md:328-338`, as quoted in
Ch. 1 §8):

```text
Ground truth: `high_low_temp_leveling` is referenced in only two places — the cdef
attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), where it is read once as a boolean at
**decomp L13010 / py source L1857**. Crucially, `cmd_BED_MESH_CALIBRATE` contains:
- **NO bed-temp-setting** — zero `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode
  and zero `heater.set_temp`/`set_temperature` calls; and
- **NO second mesh pass**.
It only *reads* `heater_bed.target_temp` (3×, tied to the log string
`[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s`) to feed the **fall_comp
gate**. So the real feature branches on the *current* bed target temperature
(high vs low) inside a single calibration — it never heats to two temps or re-meshes.
```

That is what a bucket-3 finding *looks like* fully worked: the command name is mainline's,
but the override (`FUN_000ddc1c`) adds a temperature-gated fall-comp path that upstream
has no concept of. **Action: this is an RE target** — and note how the triage already
points at the exact function (`FUN_000ddc1c`) and the exact added behaviors to chase
(the `fall_comp` gate, the `high_low_temp_leveling` branch). The diff didn't just say
"reverse it"; it scoped *what inside it* is the delta.

### Bucket 4 — added, no mainline analog (RE target): `fall_comp`, `AUTO_APAX`, thermal comp, `regional_prtouch`

These are the pure proprietary features — commands and config keys with no upstream
counterpart at all. The deliverable's diff line names them as a class (re-quoted from §2):
*"prtouch_v3 adds … thermal/chamber compensation, bed-mesh fall comp, platform detect,
outlier check, nozzle clean, apax — none of which have mainline analogs."*
(`deliverables/prtouch_v3.md:318-319`).

You can spot bucket-4 features directly in the strings dump: a name that exists in the
`.so` and **does not exist anywhere in mainline Klipper** is, by elimination, an addition.
A cluster of them, verbatim with neighbors for bearings
(`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:479-499`):

```text
reg_prtouch_percentage
homing:homing_move_end
high_low_temp_leveling
_handle_homing_move_end
get_max_accel_to_decel
enable_not_linear_comp
cmd_BED_MESH_CALIBRATE
TEST_PRES_AMPLITUDE_%d,
Pres acq_tkms:{} ded_tkms:{}
PR_ERR_CODE_REGION_G29
***************** Max - Min (Summary till %s) *****************
platform_board_status
homing:home_rails_end
_handle_home_rails_end
get_regional_cal_data
get_max_velocity_only
enable_bedmesh_offset
elevated_chamber_temp
cmd_TEST_REPROBE_help
cmd_TEST_BED_MESH_CAL
cmd_NOZZLE_CLEAR_help
```

Read it as a triage worksheet. `homing:homing_move_end`, `register_event_handler`,
`get_max_accel_to_decel`, `square_corner_velocity` (nearby at `:477`) are **mainline
Klipper hooks** — bucket 1, ignore. `cmd_BED_MESH_CALIBRATE` is the bucket-3 override
from above. And these have **no mainline analog** at all — bucket 4:

- **`high_low_temp_leveling`** (`:481`) — a named thermal-leveling feature.
- **`enable_not_linear_comp`** / `temp_non_linaer_a/b/c_list` (nearby at `:474-476`) —
  non-linear thermal compensation.
- **`elevated_chamber_temp`** (`:496`) — chamber-temperature awareness.
- **`get_regional_cal_data`** (`:493`) / **`reg_prtouch_percentage`** (`:479`) /
  `regional_prtouch_switch` (`:449`) / `regional_prtouch_percentage` (`:386`) — the
  regional gcode-aware mesh cluster.
- **`PR_ERR_CODE_REGION_G29`** (`:488`) — a region-specific G29 error code, more regional
  evidence.

Add the apax family (`AUTO_APAX`, `WAVE_APAX`, `TEST_APAX` from the command list) — the
dynamic Pressure-Advance feature the deliverable closes with *"No mainline analog."*
(`deliverables/prtouch_v3.md:258`) — and the bucket-4 list is the bulk of the RE target.

**Action for every bucket-4 item: it is an RE target**, and it's the *cleanest* kind,
because there's no upstream behavior to confuse it with. Whatever it does, the `.so`/`.o`
is the *only* source — there are no public docs to lean on (or to fool yourself with).

> **The string `high_low_temp_leveling` is the cautionary landmark of this whole series.**
> The diff *flags* it — it's a name with no mainline analog, so it lands in bucket 4 as a
> must-reverse feature. But the diff **cannot settle what it means**; a name is one source
> (anti-fabrication rule #3, Ch. 1 §2), and "the name sounds like two-temperature
> leveling" is exactly the single-source HYPOTHESIS that the binary later *refuted*. The
> bucket-4 placement is correct (it is an addition, it must be reversed); the *meaning* the
> name suggests is a guess that took a decomp **and** a bench A/B to bound. The
> as-shipped port module records the whole arc in its header
> (`mainline_klipper/klippy/extras/high_low_temp_leveling.py:1-19`):
>
> ```python
> # high_low_temp_leveling — SUPERSEDED. See [regional_bed_mesh].
> #
> # Copyright (C) 2025  K2 Plus mainline-integration project
> # Distributed under the terms of the GNU GPLv3 license.
> #
> # WHAT THIS FLAG ACTUALLY IS (reverse-engineered + bench-verified 2026-05-28):
> #   `high_low_temp_leveling` is a boolean Creality config flag (default True,
> #   set True on the K2 Plus, config F008_CR0CN240319C13:350). In the decompiled
> #   cmd_BED_MESH_CALIBRATE (FUN_000ddc1c) it has exactly ONE consumer, read once
> #   at py source L1857 / decomp L13010. When False the code calls a mesh routine
> #   parameterized by the configured Y-bounds (start_y/end_y); when True it skips
> #   that and takes a start_y/end_y + modulo branch.
> #
> #   ROLE UNDETERMINED. It has NO observable effect on bed meshing in any tested
> #   condition: standalone BED_MESH_CALIBRATE is identical True vs False (cold and
> #   hot), AND a real print with it set False STILL regional-restricted the mesh
> #   identically (2026-05-28 bench, findings §5a). So it is NOT the regional gate
> #   either — `regional_prtouch_switch` (default True) drives regional meshing.
> #   Whatever its decomp branch affects, it does not change the observable mesh.
> ```
>
> Notice the discipline the header models: the bucket-4 *placement* was right (it's a real
> added flag, it got reversed), but the meaning the **name** implied — "two-temperature
> double-mesh" — is marked `SUPERSEDED` / `NOT` / `ROLE UNDETERMINED`. The diff hands you
> the name; it does not get to hand you the meaning. That gap is the through-line all the
> way to Volume PhD's *refute → infer → refute → undetermined* arc. Bucket 4 says
> *"reverse this"*; it never says *"and here's what it does."*

> **UPDATE (2026-05-29): the meaning landed — and it was a *third* thing.** The
> `ROLE UNDETERMINED` endpoint above was the honest grade *at that endpoint*, not a claim
> the truth was unknowable. The one channel left unexhausted — a line-by-line read of
> **both arms** of the override (`FUN_000ddc1c`), not the mesh log — was finally walked,
> and `high_low_temp_leveling` resolved to a **probe-traversal-ORDER toggle**: it does not
> gate leveling and does not change *which* points are probed, only the serpentine raster
> *orientation*. False arm (`LAB_000e29a8`) runs a Y-major serpentine; the true arm reads
> `self.heater_bed.target_temp` and, *only if* `target_temp < 80` (`PyObject_RichCompare`
> with op `Py_LT` against `DAT_0015dbe0 = PyLong_FromLong(0x50)`, i.e. **80**, set at
> module-init `FUN_0001e2cc:161`), runs the **X-major** transpose; on a hot bed (`≥ 80`) it
> jumps straight back into the *identical false-arm code* (`L15141`). This sharpens — does
> not falsify — the bucket-4 lesson above. The diff was right to flag the name and right to
> refuse to settle its meaning: the real role matched **neither** story the name or the
> later inference proposed — not the "two-temperature double-mesh" (the model this very
> chapter's port table inherits, refuted earlier) and not a regional enable-gate (re-inferred
> then refuted). A serpentine and its transpose visit the **same** (x, y) set, so the grid
> and the regional snap are invariant to the flag and `klippy.log` had nothing to show —
> which is exactly *why* every bench A/B was blind, and exactly why an honest
> `UNDETERMINED` (refusing the guess) was what kept the slot open for the true answer
> instead of shipping a third fabrication. The honest grade was provisional **with respect
> to method**, not with respect to the truth. Full mechanism and the "honest endpoint
> reopens" lesson live in **PhD Ch.12 §7a** (which holds the verified excerpt — cross-link,
> don't re-paste); transcription in deliverable §10 item 7 and findings §5d.

---

## 4. From the delta to the port — one module per added/changed behavior

The payoff of the triage is that the bucket-3/bucket-4 list is *already* your
re-implementation plan. Each behavior that has no upstream implementation needs one in
your port — so you build one self-contained module per added/changed behavior. The
deliverable's §9 makes this literal: a feature→module table where the left column is the
RE finding (the delta) and the right column is the file that re-implements it.

Verbatim, the mapping table (`deliverables/prtouch_v3.md:359-378`):

```text
| Creality feature (RE source)                                         | Mainline-Klipper port (this project)            | Section |
|---|---|---|
| Load-cell ADC (`pres_csx_*`, §4)                                     | `klippy/extras/cs1237.py` + `src/cs1237.c`      | `[cs1237 …]` |
| MCU trigger + swap-pin output (`prtouch_pres_task`, §6)              | `klippy/extras/load_cell_swap_trigger.py`       | `[load_cell_swap_trigger]` |
| Step-side swap watch (`prtouch_step_task`, §6c)                      | mainline `trsync` (no port needed) + the same `step_swap_pin` declared as the Z endstop input | (declared on `[stepper_z]`) |
| Thermal Z compensation (`get_z_now_comp`, `prth_tmp_comp`, §5/§10)   | `klippy/extras/load_cell_thermal_comp.py`       | `[load_cell_thermal_comp]` |
| Non-linear thermal coeffs (`temp_non_linaer_a/b/c`, `cmd_SET_TEMP_NOT_LINEAR`) | same module, `temp_non_linear: True` + coefficients | `[load_cell_thermal_comp]` |
| Cumulative-heating-time buckets (`cmd_SET_CUMULATIVE_HEATING_TIME`)  | same module, `cumulative_heating_time:` + parallel lists | `[load_cell_thermal_comp]` |
| Bed-sag compensation (`bed_mesh_fall_comp_diagonal/axis`)            | `klippy/extras/bed_mesh_fall_comp.py`           | `[bed_mesh_fall_comp]` |
| Probe outlier reprobe (`probe_outlier_check.exten_matx`)             | `klippy/extras/load_cell_outlier_check.py`      | `[load_cell_outlier_check]` |
| Precise G28 Z (`prec_get_zeor_z`, retry loop)                        | `klippy/extras/load_cell_g28_precise.py`        | `[load_cell_g28_precise]` |
| Hardware swap-pin loopback test (`cmd_TEST_SWAP`)                    | `klippy/extras/load_cell_test_swap.py`          | `[load_cell_test_swap]` |
| Repeated mesh-cal logging (`cmd_BED_MESH_CAL_LOOP`)                  | `klippy/extras/bed_mesh_cal_loop.py`            | `[bed_mesh_cal_loop]` |
| Regional gcode-aware mesh (`get_regional_cal_data`)                  | `klippy/extras/regional_mesh.py`                | `[regional_mesh]` |
| Platform detection (`PRTOUCH_PLATFORM_DET`)                          | `klippy/extras/load_cell_platform_det.py`       | `[load_cell_platform_det]` |
| Two-temperature levelling (`high_low_temp_leveling`)                 | `klippy/extras/high_low_temp_leveling.py`       | `[high_low_temp_leveling]` |
| Load-cell-aware nozzle clean (`cmd_NOZZLE_CLEAR`)                    | `klippy/extras/load_cell_nozzle_clean.py`       | `[load_cell_nozzle_clean]` |
| Fan disturbance suppression (`disturb_ctl`, `prth_min_fans`)         | `klippy/extras/load_cell_fan_disturb.py`        | `[load_cell_fan_disturb]` |
| UDP wave-debug (`prth_dbg_ippt`)                                     | `klippy/extras/load_cell_wave_debug.py`         | `[load_cell_wave_debug]` |
| Dynamic Pressure Advance (`cmd_AUTO_APAX`, `apax_*`, §6b)            | `klippy/extras/load_cell_pa_tune.py` + `src/load_cell_apax.c` | `[load_cell_pa_tune]` |
```

Trace three rows back to their buckets and the structural claim becomes concrete:

- **`bed_mesh_fall_comp_diagonal/axis` → `bed_mesh_fall_comp.py`.** A bucket-4 config
  cluster (no mainline analog) becomes exactly one port module. And the module file proves
  the diff drove a *real* reverse — its header records that two earlier interpretations
  were refuted by decompiling the functions, verbatim
  (`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:14-25`):

  ```python
  #  1) `diagonal:` a comp vector. The probed matrix is rotated 90° (np.rot90),
  #     the vector is resized to the rotated width (pad with 0.0 / truncate),
  #     added as a per-column constant on the rotated matrix, then rotated
  #     back — so the correction follows the bed's diagonal sag axis.
  #     (FUN_000516f0; supersedes the earlier (i+j) mod N modulo-band guess.)
  #
  #  2) `axis:` a comp vector applied as a PER-COLUMN constant. The vector is
  #     resized to N columns (pad with 0.0 / truncate) and `z[:, j] += fit[j]`.
  #     The K2 Plus default 9-value axis maps 1:1 onto a 9-column mesh as an
  #     X-axis sag profile. (FUN_00054250; supersedes the earlier 3×3-grid
  #     interpretation, which a decompile of the function refuted.)
  ```

  The `(FUN_000516f0; supersedes …)` / `(FUN_00054250; supersedes …)` notes are the
  receipt that bucket-4 means *"reverse the actual function"* — not "guess from the
  config-key name." (Receipt 2 from Ch. 1 §7 — "3×3 vs per-column" — is *this exact*
  `FUN_00054250` correction.)

- **`cmd_AUTO_APAX` / `apax_*` → `load_cell_pa_tune.py` + `src/load_cell_apax.c`.** A
  bucket-4 feature (dynamic Pressure Advance, no mainline analog) becomes a host module
  *and* an MCU C file — because the delta spanned both the host `.so` and the MCU `.o`.
  One behavior, one (host+firmware) module pair.

- **`high_low_temp_leveling` → `high_low_temp_leveling.py`.** The bucket-4 *name* got its
  own module — and that module is now the `SUPERSEDED` / `ROLE UNDETERMINED` artifact from
  §3. This is the honest face of the delta→port mapping: even a behavior the diff flagged
  but couldn't settle gets a module, *labeled with what's still unknown*. The mapping is
  one-module-per-behavior even when the behavior turns out to be "a flag whose role we
  bounded but could not fully determine." **(UPDATE 2026-05-29: the "Two-temperature
  levelling" label in the port table above is the historical name-implied model and is now
  superseded — the resolved role is a probe-traversal-ORDER toggle in `FUN_000ddc1c`, not a
  two-temp re-mesh; see the §3 UPDATE and PhD Ch.12 §7a.)**

That is the whole thesis of the chapter, made mechanical: **the four-bucket triage of the
diff is simultaneously your analysis scope and your re-implementation manifest.** Buckets
1–2 are crossed off in minutes. Buckets 3–4 become the rows of a table; each row becomes a
module; each module cites the decompiled function it reverses.

---

## 5. Diagram — the funnel

The technique is a funnel: pour the whole module in the top, pass every difference through
the four-bucket sieve, and what falls out the bottom is a short RE-target list — each
target wired to a concrete port module.

```{mermaid}
flowchart TB
  WHOLE["Whole prtouch_v3 module<br/>(host .so + MCU .o,<br/>~tens of thousands of decompiled lines)"]
  WHOLE --> SIEVE{{"Four-bucket sieve<br/>diff each item vs upstream<br/>(mainline load_cell/load_cell_probe<br/>+ readable v1/v2)"}}

  SIEVE -->|"① kept identical"| B1["IGNORE — upstream behavior<br/>e.g. probe.PrinterProbe,<br/>z_offset/speed/samples,<br/>homing:* event hooks"]
  SIEVE -->|"② renamed-but-identical"| B2["NOTE THE RENAME<br/>e.g. NOZZLE_CLEAR name carried<br/>v1 → v3 (verify logic!)"]
  SIEVE -->|"③ actually changed"| B3["RE TARGET<br/>BED_MESH_CALIBRATE<br/>(overrides mainline; FUN_000ddc1c)"]
  SIEVE -->|"④ added, no analog"| B4["RE TARGET<br/>fall_comp · thermal/non-linear comp<br/>· outlier check · pa_tune (AUTO_APAX)<br/>· g28_precise · nozzle_clean · regional<br/>· high_low_temp_leveling"]

  B1 -. "minutes" .-> DONE["closed"]
  B2 -. "minutes" .-> DONE

  B3 --> LIST["Short RE-target list<br/>(the behaviors I must actually reverse)"]
  B4 --> LIST

  LIST --> M1["bed_mesh_fall_comp.py<br/>(FUN_000516f0 / FUN_00054250)"]
  LIST --> M2["load_cell_thermal_comp.py"]
  LIST --> M3["load_cell_outlier_check.py"]
  LIST --> M4["load_cell_pa_tune.py + src/load_cell_apax.c"]
  LIST --> M5["load_cell_g28_precise.py"]
  LIST --> M6["load_cell_nozzle_clean.py"]
  LIST --> M7["regional_mesh.py"]
  LIST --> M8["high_low_temp_leveling.py<br/>(SUPERSEDED / role UNDETERMINED)"]

  subgraph PORT["mainline_klipper/klippy/extras/  — one module per added/changed behavior"]
    M1
    M2
    M3
    M4
    M5
    M6
    M7
    M8
  end
```

The two dotted "minutes" edges are the point of the whole exercise: buckets 1 and 2 are
the *majority* of the lines and they cost you almost nothing. The funnel's narrow neck —
the short RE-target list — is everything you spend real time on, and it maps one-to-one
onto the port's module directory.

---

## 6. Recreate-anywhere recipe

The target was Klipper-on-firmware; the move is universal to any vendor fork.

1. **Identify the upstream base.** What open-source project did this fork from? License
   headers, copied file/dir layout, identical helper names, and version strings are the
   tells. (Here: GPLv3 header + `from . import probe` + mainline `klippy/extras/` layout.)
   If there are *internal* prior generations (v1/v2), they're a second, often-readable
   "upstream" — diff against them too.
2. **Confirm fork vs. parallel lineage.** Is the module a literal fork of an upstream file,
   or an independent solution to the same problem? (Here the *probing core* was *"separate
   lineage, not a fork"* but the *surrounding features* still triage cleanly.) The answer
   tells you whether "kept identical" even applies to the core.
3. **Enumerate the public surface of the vendor module** — its commands, config keys,
   exported symbols — from the strings dump (Ch. 5) and the registration idioms (Ch. 7).
4. **For each item, open the upstream equivalent and assign a bucket:**
   - identical logic → **bucket 1**, ignore (cite upstream docs, do not reverse);
   - same logic, new name → **bucket 2**, record the rename map;
   - upstream name, rewritten behavior → **bucket 3**, RE target (beware the familiar
     name);
   - no upstream counterpart → **bucket 4**, RE target (cleanest; only the binary
     describes it).
   When unsure between 2 and 3, **demote to 3 and verify the logic** — a matching name is
   not proof of matching behavior.
5. **Emit the short RE-target list** = bucket 3 ∪ bucket 4. This is your analysis scope.
6. **Turn the list into a module manifest** — one re-implementation module per
   added/changed behavior — and have each module cite the decompiled function it reverses
   (e.g. `# FUN_00054250`).

**What changes off-target.** *AOSP / Android vendor blob*: upstream is the matching AOSP
tag; the diff is the vendor HAL/`framework.jar` delta. *Router firmware*: upstream is the
OpenWrt/DD-WRT base; diff the vendor packages. *Game mod / total conversion*: upstream is
the base game's scripts/assets; the delta is the modded files. *Forked C library*: `git`
itself does the triage if you can find the fork point (`git log`/`diff` against the
upstream tag) — buckets 1–2 are literally the unchanged hunks. *No source upstream at
all* (proprietary base): you lose buckets 1/2 (nothing to compare against) and *everything*
becomes a bucket-3/4 RE target — which is why finding the upstream is worth real effort.

---

## 7. Pitfalls

- **Treating a bucket-3 "override" as upstream behavior.** The deadliest trap: a command
  named exactly like mainline (`BED_MESH_CALIBRATE`) that the vendor *overrode*. Symptom:
  you describe the command's behavior from the upstream docs and never open its decomp.
  Fix: the `(overrides mainline)` marker — *any* familiar name on a vendor object is
  guilty until you've confirmed the implementation is unchanged. Demote to bucket 3 and
  read `FUN_000ddc1c`.
- **Placing in bucket 2 on a name match alone.** `NOZZLE_CLEAR` kept its name across v1→v3
  but became *load-cell-aware* in v3 (it's a port target). Symptom: "renamed-but-identical"
  entries that you never actually diffed line-for-line. Fix: bucket 2 requires
  *verified-identical logic*, not just a matching identifier; when in doubt, bucket 3.
- **Reversing bucket-1 upstream code.** Spending hours decompiling `probe.py`'s
  `z_offset` handling out of the `.so`. Symptom: "findings" that are just restatements of
  public Klipper docs (and a fabrication-rule-#4 violation if you present them as derived).
  Fix: if it's byte-identical to upstream, cite the upstream doc and stop.
- **Letting the bucket-4 *name* settle the bucket-4 *meaning*.** The name
  `high_low_temp_leveling` *placed* the feature correctly (bucket 4, must reverse) but
  *implied* a meaning ("two-temperature double-mesh") that the binary refuted. Symptom: a
  finished-sounding feature description sourced only from what the identifier "obviously"
  means. Fix: the diff supplies the *name*; the *meaning* still needs the two-source rule
  (Ch. 1). Label the name-implied meaning HYPOTHESIS until the decomp/device confirms it.
  *(2026-05-29 epilogue: this exact discipline paid off — `high_low_temp_leveling`'s
  name-implied "two-temperature" meaning was eventually refuted by reading both arms of
  `FUN_000ddc1c`; the true role is a probe-traversal-ORDER toggle. Note the corollary:
  the HYPOTHESIS label, and later the `UNDETERMINED` grade, are themselves provisional with
  respect to method — reopen them when a channel you skipped, here an exhaustive
  transcription, becomes available. See the §3 UPDATE and PhD Ch.12 §7a.)*
- **Diffing against the wrong upstream version.** Klipper, AOSP, OpenWrt all move; a fork
  taken at tag X won't match `master` today. Symptom: "changed" buckets that are really
  just upstream churn between the fork point and the version you compared. Fix: find the
  fork point (version strings, dates, the `pr_version`/internal-version markers) and diff
  against *that* upstream revision.
- **Forgetting the internal prior generations.** For prtouch the most useful "upstream" is
  partly Creality's own readable `prtouch_v1.py`/`prtouch_v2.py`. Symptom: triaging only
  against mainline and missing that the filter math was *ported from v1* (bucket-2-ish) not
  invented for v3. Fix: diff against every prior generation you can read, not just the
  open-source base.

---

## 8. Exercise

Use only files already in this repo; do not flash or command the device.

1. **Triage the gcode surface.** Open the deliverable's public-interface list
   (`deliverables/prtouch_v3.md:69-81`) and the strings dump
   (`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt`). For **each** `PRTouchEndstopWrapper`
   command, decide its bucket *relative to mainline `load_cell_probe`/`bed_mesh`/`probe`*:
   **kept** (1), **renamed** (2), **changed** (3), or **added** (4). For the placement,
   cite your evidence: the `(overrides mainline)` note, a v1-reference name carried forward,
   or a string with no mainline counterpart. (Hints: `BED_MESH_CALIBRATE` is the worked
   bucket-3; `NOZZLE_CLEAR` is the worked bucket-2 caveat; `PRTOUCH_PLATFORM_DET`,
   `SET_TEMP_NOT_LINEAR`, `SET_CUMULATIVE_HEATING_TIME`, `TEST_SWAP` are candidate bucket-4s.)
2. **Produce the short list.** Write out bucket 3 ∪ bucket 4 as a plain list titled
   *"behaviors I must actually reverse."* Cross-check it against the port manifest
   (`deliverables/prtouch_v3.md:359-378`) — every behavior on your list should map to a
   module in `mainline_klipper/klippy/extras/`. If one of yours has no module, you either
   over-triaged (it was really bucket 1/2) or you found a behavior the port missed; say
   which.
3. **Hypothesize one bucket-4 feature from its name alone — and label it.** Pick an
   `added` feature you have *not* read the decomp for (e.g. `elevated_chamber_temp` at
   `strings:496`, or `get_regional_cal_data` at `:493`). Write the **one-line behavior its
   NAME suggests**, then tag it `HYPOTHESIS:` and state, in one sentence, the source that
   would confirm or refute it (which decompiled function to read, or which bench A/B to
   run). You are deliberately reproducing the `high_low_temp_leveling` setup from §3 — the
   name proposes, the binary disposes.

> **Checkpoint.** You can now open a vendor module beside its upstream, sort every
> difference into kept / renamed / changed / added, and emit a short list of the *specific*
> behaviors that are yours to reverse — which is also your re-implementation module
> manifest. You've seen each bucket on the real prtouch_v3 surface, including the
> `BED_MESH_CALIBRATE` override (changed) and the `fall_comp`/`AUTO_APAX`/thermal/regional
> additions (no analog) — and you've seen why a bucket-4 *name* (`high_low_temp_leveling`)
> can flag a feature without ever settling what it does. Next volume picks up those
> targets: RE 201 takes the MCU `.o` and reconstructs the CS1237 command protocol the diff
> sent us to find.
