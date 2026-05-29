# RE 101 · Chapter 13 — Synthesis: The First-Contact Map and the Handoff to Static Analysis

> **Objective.** After this chapter you can take everything a readable-layer pass
> produced — the platform stack, the artifact inventory, the public surface, the
> host↔MCU vocabulary, the protection split — and assemble it into a single
> **first-contact map**: a citation-backed statement of *what is known*, plus a *ranked
> list of what must be reversed next*. You will be able to hand that map off as the
> **work order** the next volume (static analysis) executes against — it names the exact
> functions and commands a decompiler pass must go find, and what each should be called
> when it does.

---

## 1. Concept — the deliverable of first contact is a map, not a story

Volume 101 has been one long readable-layer pass. You unpacked the image, triaged file
types, read the plaintext Python host side, compared it against upstream, and identified
the compiled MCU and host artifacts. Each of those steps produced notes. **This chapter
is where the notes become a single artifact** — and the discipline is that the artifact
is a *map of the known*, not a narrative guess about behavior.

State it as a bright line: **first contact ends with a map, not a theory of operation.**
A map says "here is the surface; here is the vocabulary confirmed against the firmware
dictionary; here is the line that proves it; and here, ranked, are the five behaviors I
*could not* read from the surface and must now decompile." A theory of operation says
"the probe works by pressing the nozzle until the load cell triggers, then…" — which, at
the end of 101, is mostly *guessing*, because the algorithm lives in the compiled `.so`
and the MCU `.o` you have not yet opened in a decompiler. The first map records what the
*surface* told you and explicitly defers the rest. Confusing the two is the cardinal sin:
it smuggles unverified behavior claims into a document that is supposed to be the trusted
baseline everything downstream builds on.

A good first-contact map has **six sections**, and each one is the output of a chapter of
this volume:

| § | Map section | Produced by (this volume) | Answers |
|---|---|---|---|
| 1 | **Stack** | unpacking + file-type triage | OS / interpreter / CPU / ADC — what is this thing? |
| 2 | **Artifact inventory** | file-type triage | which files, what *type* each is, readable vs compiled |
| 3 | **Public surface** | "read the readable layer" | gcode commands + config keys a user/host can see |
| 4 | **Host↔MCU vocabulary** | "read the readable layer" + dict cross-check | the wire protocol, confirmed against the firmware dictionary |
| 5 | **Protection split** | compiled-vs-readable triage | which generation is plaintext, which is compiled (and how) |
| 6 | **RE-target list** | the four-bucket diff vs upstream | the ranked work order for static analysis |

Two properties make the map *load-bearing* rather than decorative, and both come straight
from Chapter 1's evidence discipline:

- **Every entry carries a source tag and a confidence.** A source tag (`[PY]`, `[CFG]`,
  `[STR]`, `[NOZ]`, …) resolves through the Evidence key to the exact file the claim came
  from; a confidence tag (`CONFIRMED` / `HYPOTHESIS`) records how many independent sources
  back it. An entry with neither is not on the map — it is a rumor.
- **The RE-target list is a *work order*, not a behavior claim.** Each target is phrased as
  "go find function/command *X*; it should turn out to do *Y*" — a falsifiable instruction
  to the next pass, not an assertion that *Y* is true. The next volume *grades itself*
  against this list: did it find *X*? was it *Y*?

> **The boundary, stated once and held.** Everything in this volume — and everything in
> this map — was read off the **surface**: plaintext Python, config files, embedded
> strings, the firmware command dictionary, a `file` listing. **Nothing here required a
> decompiler.** The first time you open Ghidra is Volume 201. The whole point of the map
> is to make that decompiler pass *cheap and directed* instead of a blind wander through
> 30,000 lines. The map is the difference between "decompile the `.so` and see what's in
> there" and "go to `cmd_BED_MESH_CALIBRATE`, confirm it overrides mainline, and recover
> the fall-comp call order."

---

## 2. Worked example — the real first-contact map for prtouch_v3

Here is what the assembled map *looks like* when it is done right. This is the head of the
actual prtouch_v3 deliverable — the model output of this volume — read verbatim. We will
take it section by section and show that each section is one of the six above, each entry
carrying its tag and confidence.

### 2a. The citation backbone — the Evidence key

A map whose entries cite `[PY]` and `[STR]` is useless unless `[PY]` and `[STR]` resolve to
real files. So the map *opens* with the key that makes every later tag a one-token
citation. Verbatim from `deliverables/prtouch_v3.md:14-26`:

```text
**Evidence key** (files under `evidence/` unless noted):
- `[GH]` first-party Ghidra decomp of `binaries/prtouch_v3.o` →
  `evidence/2026-05-27_ghidra_prtouch_v3/<fn>@<addr>.c` (run log: `..._ghidra_prtouch_v3.log`).
  Addresses are **offsets inside the relocatable `.o`** (Ghidra image base 0x10000), **not**
  absolute MCU flash addresses (the `.o` is pre-link).
- `[NOZ]`/`[MCU]` = inflated firmware dictionaries `2026-05-27_{noz0,mcu0}_F008_klipper_dict.json`.
- `[STR]` = `2026-05-27_prtouch_v3_wrapper_strings.txt` (strings of the host `.so`).
- `[SRC]` = Creality source shim `i:/k2_series_klipper/.../src/prtouch_v3_compile.c`.
- `[CFG]` = `rootfs/usr/share/klipper/config/F008/printer.cfg`.
- `[PY]` = readable v1 host `rootfs/.../klippy/extras/{prtouch.py,hx711s.py,dirzctl.py,filter.py}`.
- `[PRIOR]` = annotated decomp from prior project `i:/IdeaProjects/k2plus_re/re/decompiled/prtouch_v3_decompiled.c` (corroborating, author-annotated).
- `[DS]` = CS1237 datasheet (public).
```

This is exactly the device from Chapter 1 §5: a compact legend so every claim in a
600-line writeup cites its source as one tag. Note which tags are *surface* tags — the
ones a 101 pass can produce without a decompiler: `[STR]` (strings), `[CFG]` (the shipped
config), `[PY]` (the readable v1 host), `[NOZ]`/`[MCU]` (the firmware command
dictionaries), `[DS]` (the public datasheet), `[SRC]` (Creality's own source shim). The
two decompiler-only tags — `[GH]` and `[PRIOR]` — are *aspirational* at first-contact time:
they are the columns the **next** volume fills in. The first-contact map is built almost
entirely from the surface tags; `[GH]`/`[PRIOR]` appear once it's been to 201 and back.
(The deliverable you're reading is the *mature* version, after the 201 pass folded its
findings back in — which is why it already cites `[GH]`. Your first-contact map will have
those entries as `HYPOTHESIS` / "to be decompiled" placeholders.)

> **One drift to reconcile, since you'll cite `[CFG]` constantly.** The mature
> deliverable's Evidence key abbreviates `[CFG]` to the short path
> `rootfs/.../config/F008/printer.cfg`, but this volume's worked examples (Ch. 2 §2–3,
> Ch. 3 §4b, Ch. 7 §3) cite the board-*resolved* profile
> `config/F008_CR0CN240319C13/printer.cfg` as the one the live K2 Plus actually copies —
> traced through `/etc/init.d/klipper:copy_config()` (Ch. 2 §4). The two name the same
> active subsystem (`[prtouch_v3]`), but the **line numbers differ between the two files**:
> the deliverable's `[CFG]:303` and Ch. 11 §4's `:303-309` belong to the short `F008/`
> file, while the board-resolved profile puts `[prtouch_v3]` at `:324`. When you cite a
> pin or key by line, name *which* of the two files you read it from; the worked examples
> in this volume standardize on the board-resolved `F008_CR0CN240319C13/` as the active
> profile.

### 2b. Stack + inventory — §1 of the map

The first prose section pins the platform stack and the artifact inventory in one breath.
Verbatim from `deliverables/prtouch_v3.md:29-42`:

```text
## 1. Overview & role

prtouch_v3 is Creality's strain-gauge ("load cell") bed-probe subsystem for the K2 Plus.
The nozzle/toolhead is pressed into the bed; a load-cell ADC on the nozzle board detects
contact; the firmware reports the trigger and the exact tick of contact, from which the
host computes Z. It replaces a conventional Z endstop and drives G28 Z, G29 bed mesh, and
related routines.

- Host entry: `prtouch_v3.py` (631-byte shim) instantiates `prtouch_v3_wrapper.PRTouchEndstopWrapper`
  and registers it as both `probe` and `axis_twist_compensation`. Active on the K2 Plus:
  `[prtouch_v3]` is present in `[CFG]`.
- All real host logic is in `prtouch_v3_wrapper.cpython-39.so` (Cython, **stripped** ARM ELF).
- MCU logic is in `prtouch_v3.o` (GD32 firmware object; **not stripped**, has debug_info).
- Version: **`PRTOUCH_V3_VERSION = 71`** `[SRC]:19`.
```

This single block carries **two** map sections at once:

- **The artifact inventory (§2 of the map).** Three artifacts, each with its *file type*
  attached — and the file type is the load-bearing fact, because it dictates which tool
  you reach for next: `prtouch_v3.py` is a plaintext shim (read it); the host logic is a
  *"Cython, **stripped** ARM ELF"* `.so` (Ghidra + name recovery — Volume 301); the MCU
  logic is a *"GD32 firmware object; **not stripped**, has debug_info"* `.o` (Ghidra,
  *with* symbols — Volume 201). Notice the discipline: each artifact says whether it is
  stripped, because "stripped" vs "has debug_info" changes the entire static-analysis plan.
- **A foothold into the protection split (§5 of the map).** "All real host logic is in the
  `.so`" plus "the 631-byte shim" is the split in miniature: the readable layer is a thin
  registration shim; the *behavior* is compiled.

Every claim here resolves: the version is cited `[SRC]:19`; the `[prtouch_v3]` activation
is cited "present in `[CFG]`". The role sentence ("pressed into the bed; … reports the
trigger and the exact tick") is the one place to be careful — that is a *behavior*
sentence, and at true first contact it is `HYPOTHESIS` (read off command names and
upstream analogy, not yet off the decomp). The mature deliverable can state it flatly
because 201 confirmed it; your day-one map should tag it `HYPOTHESIS` and let the
RE-target list (§6) carry the burden of confirming it.

### 2c. Public surface — §3 of the map

The surface is what a user or the host can *see* without reverse engineering anything: the
gcode commands and the config keys. Verbatim from `deliverables/prtouch_v3.md:61-99`:

```text
## 2. Public interface

### gcode commands

All names verified via Cython traceback anchors in the decompiled `.so`
(`evidence/2026-05-27_ghidra_prtouch_v3_so_annotated/`). Each method's
implementation address is in `scratch/prtouch_v3_so_decomp_notes.md`.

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

```text
### `[prtouch_v3]` config keys (active values from `[CFG]:303`)
| key | active value | meaning |
|---|---|---|
| `z_offset` / `speed` / `samples` / `samples_result` | 0 / 5 / 1 / average | std probe params |
| `samples_tolerance` / `_retries` | 0.5 / 5 | std probe retry |
| `step_swap_pin` | `!PC7` (main MCU) | step-side swap/sync GPIO |
| `pres_swap_pin` | `nozzle_mcu:PA15` | pressure-side swap GPIO |
| `pres_cs0_pin` | `nozzle_mcu:PB13, PB14` | CS1237 ch0: clk_pin, sdo_pin |
| `pres_tri_hold` | `4000, 10000, 500` | → `min_hold, max_hold, add_hold` |
| `pres_cfg_regs` | `60` | CS1237 config register (rate/gain) |
| `prth_tmp_comp` | `26,300,0,0.0115` | temp-compensation curve |
```

Read the *structure* of this section, because it is the template for the surface section of
any map you build:

- It is **grouped by the object that owns each command** (`PRTouchEndstopWrapper`,
  `PrtouchPres`, `PrtouchApax`) — so the surface already hints at the three-object
  architecture you'll confirm in the protocol section.
- It carries the **upstream-diff annotations inline**: `BED_MESH_CALIBRATE (overrides
  mainline)` is the single most important annotation on the entire surface, because an
  override of a *standard* command is exactly the proprietary delta the RE-target list will
  rank #1. (This is the four-bucket diff from §2f doing its work, recorded right where it's
  discovered.)
- It **distinguishes active config from observed-but-inactive**, which is the honesty that
  keeps a surface map from over-claiming. The active table is *"active values from
  `[CFG]:303`"*; right below it the deliverable lists keys *"seen in `[STR]` but not in the
  active F008 file"* and tags them honestly — *"host-side, defaults unknown … Full
  enumeration requires the `.so` decomp (Unknowns)"* (`deliverables/prtouch_v3.md:101-104`).
  That is a `HYPOTHESIS`/deferred entry on the surface map: seen in `[STR]`, but not
  confirmed active, so it goes on the to-decompile list rather than the confirmed surface.

One caution to model for your own map. The gcode line says *"All names verified via Cython
traceback anchors in the decompiled `.so`."* At true first contact you have **not**
decompiled the `.so` yet — so on a day-one map these command names are `[STR]`-sourced
(you `strings`-ed them out of the binary) and tagged `CONFIRMED` *only if* the config or v1
Python corroborates them, else `HYPOTHESIS`. The deliverable can cite the decomp because it
is the mature artifact; the lesson is to be precise about *which* surface source you
actually had when you wrote each line.

### 2d. Host↔MCU vocabulary — §4 of the map

This is the section that separates a real map from a wishlist: the wire protocol, with
every command **cross-checked against the firmware command dictionary**. Verbatim from
`deliverables/prtouch_v3.md:106-134`:

```text
## 3. Host↔MCU protocol

Authoritative signatures from `[SRC]:21-32` (identical in `[NOZ]`/`[MCU]` dicts). Three MCU
sub-objects: **pres** (load cell), **step** (synchronised X/Y/Z), **apax** (extruder-related).

Commands (host→MCU):
```
```text
config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u
start_prtouch_pres  oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u \
                    min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u
stop_prtouch_pres   oid=%c sta_swap=%c
read_prtouch_pres   oid=%c is_src=%c ch=%c idx=%c len=%c
config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u
start_prtouch_step  oid=%c aqc_tick=%u
stop_prtouch_step   oid=%c
read_prtouch_step   oid=%c idx=%c len=%c
cont_prtouch_step   oid=%c
config_prtouch_apax oid=%c oid_estp=%c
start_prtouch_apax  oid=%c cfg_regs=%c acq_tick=%u
stop_prtouch_apax   oid=%c
```
```text
Responses (MCU→host) `[NOZ]`:
```
```text
ack_prtouch              oid=%c err=%c expar0=%u expar1=%u
resault_prtouch_pres     oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s
resault_prtouch_step     oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s
resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i
resault_prtouch_apax     oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s
```

Why this is the strongest section on the map: **the vocabulary is confirmed by two
independent sources at once.** The signatures come from `[SRC]` (Creality's own source
shim) *and* are *"identical in `[NOZ]`/`[MCU]` dicts"* — the firmware command dictionary
the MCU actually ships. That is the two-source rule from Chapter 1 satisfied right on the
map: a string in one artifact (`[SRC]`) and the firmware's own self-description (`[NOZ]`)
agreeing format-string for format-string. A command name like `start_prtouch_pres` with
its exact argument list (`cfg_regs`, `acq_tick`, `min_hold`, `max_hold`, …) is therefore
`CONFIRMED`, not `HYPOTHESIS` — and crucially, **none of this needed a decompiler**: the
Klipper data dictionary is plaintext (it's a JSON the firmware emits), and `[SRC]` is C
source. This is a pure surface-layer confirmation of a binary protocol.

Note also the *ownership* honesty (`deliverables/prtouch_v3.md:138-147`): the full command
set is compiled into **both** GD32 firmwares, so *"presence ≠ ownership"* — the map binds
each object to an MCU via its config pins (`pres → nozzle_mcu` because the `[CFG]` pins are
`nozzle_mcu:*`). That is a map entry that fuses two surface sources (the dict *and* the
config) to reach a `CONFIRMED` ownership claim a single source could not support.

### 2e. Protection split — §5 of the map

The protection split is not always its own prose heading; on this map it is distributed —
stated in the inventory (§2b) and reinforced wherever a compiled artifact is named. Collect
the entries and the split is unambiguous:

| Layer | Artifact | State | Tool / volume to crack it |
|---|---|---|---|
| Host registration | `prtouch_v3.py` (631 B shim) | **plaintext** Python | read it — done in 101 |
| Host logic | `prtouch_v3_wrapper.cpython-39.so` | **Cython, stripped ARM ELF** | Ghidra + name recovery — Vol 301 |
| MCU logic | `prtouch_v3.o` | GD32 object, **not stripped (has debug_info)** | Ghidra — Vol 201 (symbols survive) |
| Prior generation | v1 `prtouch.py`, `hx711s.py`, … `[PY]` | **plaintext** Python | read it — the readable analog |

The split is the *reason the RE-target list exists*: the readable layer (the v1 Python, the
shim, the config, the dict) gave you the surface; the compiled layer (the stripped `.so`,
the MCU `.o`) holds the behavior. Everything that fell on the compiled side of this split
and isn't explained by an upstream analog becomes a target.

### 2f. RE-target list — §6 of the map, the work order

This is the section the entire volume exists to produce, and it comes from the **four-bucket
diff** against upstream (CLAUDE.md step 3): for every Creality module, sort each behavior
into *kept identical*, *renamed but identical*, *actually changed*, or *added with no
upstream analog*. The first two buckets are not RE targets — they're "matches mainline
`load_cell.py:<line>`" and you stop. **Buckets 3 and 4 are the RE-target list.** On this
map, the four-bucket diff already shows through the surface in two places:

1. `BED_MESH_CALIBRATE (overrides mainline)` on the gcode surface (§2c) — bucket 3
   (*actually changed*: a standard command, overridden). This is the #1 target.
2. Commands with no mainline analog — `PRTOUCH_PLATFORM_DET`, `AUTO_APAX`, `WAVE_APAX`,
   `NOZZLE_CLEAR` — bucket 4 (*added*). Each is a target.

The mature deliverable carries its bucketed deltas in a port-divergence table; here is that
table, which is the *settled* form of the RE-target list — every row a behavior the static
passes had to go find, with the Creality side as the spec. Verbatim from
`scratch/transcriptions/workflow_findings_2026-05-28.md:162-174`:

```text
## Port-divergence summary (Creality vs mainline_klipper port)

| Feature | Creality (verified) | My port | Status |
|---|---|---|---|
| apax search | bisection `(a+b)/2`, up+down candidates, persist to `[prtouch default]` | linear sweep `pa+=step`, peak-vs-steady score | divergent — documented in `load_cell_pa_tune.py` NOTE, bench-validate |
| apax score | de-rotation residual (get_bst_time pipeline) | 95th-pct vs median | divergent — documented |
| PRES amplitude | `max-min` peak-to-peak + threshold-pass count | `max-min` percentile in `_score` | minor (sign confirmed) |
| **fall_comp_axis** | per-column `z[:,j] += fit(comp_value)[j]`, comp resized to N | ~~3×3 quantised grid~~ → **per-column resize-to-N** | **FIXED 2026-05-28** (`bed_mesh_fall_comp.py`) |
| **fall_comp_diagonal** | rot90 + per-column resize-to-N on rotated, rot90 back | ~~(i+j)%n modulo band~~ → **rot90 + per-column resize** | **FIXED 2026-05-28** (rotate-back dir + index validated-pending-bench) |
| outlier criterion | global mean±(err_vari·std), dead-band FLOOR | 3×3 neighbourhood, fixed threshold | divergent — documented in `load_cell_outlier_check.py` NOTE |
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
| precise G28 | `abs(median Z) <= g28_prec`; `delta<max_chps` outlier filter | spread `<= okthr`, no max_chps filter | divergent — documented in `load_cell_g28_precise.py` NOTE |
| STATE gate | `STATE==0 → preview` | `STATE==0 → preview` | matches |
```

At first contact you do **not** have the "Creality (verified)" column filled in — that
column is what 201/301/401 *produce*. What you have on day one is the **left edge**: the
*names* of the behaviors that must be reversed (`apax search`, `fall_comp_axis`,
`fall_comp_diagonal`, `outlier criterion`, `precise G28`) and the confidence that they are
*deltas* (the `STATE gate` row, by contrast, is bucket 1 — "matches" — and drops off the
target list immediately). The first-contact RE-target list is precisely this column of
behavior names, each pointing at the command (`AUTO_APAX`, `BED_MESH_CALIBRATE`) and the
class (`PrtouchApax`, `PRTouchEndstopWrapper`) the next pass must open.

---

## 3. Landmark walkthrough — the handoff target, and what static analysis builds from the map

The proof that the map is a *work order* and not a wish is that you can point at what the
next volume produced *from it*. The single best example is `cmd_BED_MESH_CALIBRATE` — RE
target #1 on the map (the one command marked *"overrides mainline"*). The first-contact map
said only: "this command exists, it's owned by `PRTouchEndstopWrapper`, it overrides the
standard, and it is therefore the proprietary delta — go reverse it." Here is what a
*downstream static pass* built from that one-line instruction. Verbatim from
`scratch/transcriptions/workflow_findings_2026-05-28.md:176-208`:

```text
## cmd_BED_MESH_CALIBRATE orchestration sequence (FUN_000ddc1c, 32,592 lines)

Recovered by call-site grep on the annotated decomp (the multi-agent extraction
of this fn failed — agents couldn't summarize 5.5k-line blind chunks — so this is
the solo line-ordered call graph; deep-nested-branch order may differ slightly).
Real method calls are attribute lookups (`__Pyx_GetAttrStr(self, "name")`), not
direct `FUN_` calls — only the nested-local closures call directly.

| line | step |
|---|---|
| L6613  | `self.isCalibrateFlg = True` (begin) |
| L8079  | `bed_mesh.set_mesh(...)` (clear/init) |
| L11489 | `get_regional_cal_data(...)` (nested local — regional-area filter) |
| L13010 | `self.high_low_temp_leveling` branch (two-temp logic; `chamber_temp`/`start_print_temp`) |
| L14692, L16719 | `probe_abnormal_retry(...)` (nested local — bad-point reprobe during grid) |
| L18608 | `self.probe_outlier_check(...)` (mesh outlier detect + reprobe) |
| L18990 | `[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s` log |
| L19483/19657/19795 | `build_mesh` / `set_mesh` (matrix assembled) |
| L20099 | `[BED_MESH_FALL_COMP] use comp mesh !!!` |
| L20187 | `self.bed_mesh_fall_comp_diagonal(matrix)` |
| L20304 | `self.bed_mesh_fall_comp_axis(matrix, comp_value)` |
| L25603 | `self.isCalibrateFlg` (end of cal region) |
| L29686 | `self.get_z_now_comp()` (thermal Z offset) |
| L29798 | `self.prec_get_zeor_z(...)` (precise final Z) |
```

This table is the **handoff in action** — read it as the answer the next volume returns to
the map's question. Several landmarks tie it back to the first-contact map exactly:

1. **The map's RE target became a precise coordinate.** The map said "find
   `BED_MESH_CALIBRATE`, it overrides mainline." The static pass returned
   `FUN_000ddc1c, 32,592 lines` — the exact decompiled address and size. The map named the
   *what*; static analysis supplied the *where*. That is the whole contract: 101 says which
   function to find and what to call it; 201+ finds it.

2. **The surface section's object names paid off.** The map grouped commands by class
   (§2c). Here the recovered calls are *"attribute lookups (`__Pyx_GetAttrStr(self,
   "name")`)"* on `self` — i.e. methods of the very `PRTouchEndstopWrapper` object the
   surface map had already attributed the command to. The map's grouping *predicted* the
   call structure the decomp confirmed.

3. **The sub-targets fell out as a call graph.** Every row that points at a *named method* —
   `probe_outlier_check` (L18608), `bed_mesh_fall_comp_diagonal` (L20187),
   `bed_mesh_fall_comp_axis` (L20304), `get_z_now_comp` (L29686), `prec_get_zeor_z`
   (L29798) — is itself a *next* RE target, discovered by reversing the #1 target. This is
   how a first-contact map *recurses*: reversing the top target reveals the next tier of
   targets, each now a named function with a line number.

4. **The ordering constraint is the spec the re-implementation must honor.** The note that
   `probe_outlier_check (L18608)` runs **before** `bed_mesh_fall_comp_* (L20187/20304)`,
   and *"diagonal runs before axis"* (`workflow_findings_2026-05-28.md:201-207`), is not a
   behavior *guess* — it is a line-ordered fact the re-implementation in Volume Masters had
   to reproduce. The map asked "what is this command?"; the answer is a *contract*.

5. **The honesty tags rode along.** The pass labels its own confidence: *"the multi-agent
   extraction of this fn failed … so this is the solo line-ordered call graph; deep-nested-
   branch order may differ slightly."* That `INFERRED`-grade caveat is the same discipline
   the map enforces — a recovered call order that is *probably* right but not branch-exact
   says so, out loud. The handoff target inherits the evidence rule.

> **UPDATE (2026-05-29):** the table above is a *historical snapshot*, and one of its
> parentheticals has since been overtaken — a worked illustration of point 5's own
> discipline. The `L13010` row's *"two-temp logic"* gloss on `self.high_low_temp_leveling`
> was the best reading at transcription time; a later exhaustive line-by-line read of
> `FUN_000ddc1c` (both arms of the branch, `LAB_000e29a8`) **resolved** it differently:
> `high_low_temp_leveling` is a **probe-traversal-ORDER toggle**. It does *not* gate
> leveling and does *not* change which points are probed — it picks the serpentine raster
> *orientation* (false arm = Y-major serpentine; true arm reads
> `self.heater_bed.target_temp` and only transposes to X-major when `target_temp < 80`,
> else it jumps to the identical false-arm code). The two-temperature story was never
> confirmed; it was an `INFERRED` gloss that the read corrected, and labelling it as such
> (rather than asserting it) is exactly what kept the slot open for the real answer — which
> matched *neither* of the rejected stories. Full verified mechanism and excerpt:
> **PhD Ch. 12 §7a**; deliverable `prtouch_v3.md` §10 item 7. The lesson for *this* chapter:
> a transcribed landmark inherits the confidence of its source, and an `INFERRED`-grade
> entry stays revisable — a terminal-looking gloss is provisional with respect to the read
> you have not yet done.

The lesson of this landmark: the value of a good first-contact map is measured by how
*directly* a later pass can execute it. "Go reverse `BED_MESH_CALIBRATE` (overrides
mainline)" → `FUN_000ddc1c` with a 14-row call graph and an ordering constraint. The map
was the work order; the table is the work.

---

## 4. The first-contact map as a dashboard (diagram)

One page, six panels. Top: the stack. Left: the artifact inventory with file types. Center:
the public surface. Right: the host↔MCU vocabulary. Bottom: the protection split feeding the
ranked RE-target list — which is the arrow into the next volume. Every box carries its
evidence tag and confidence.

```{mermaid}
flowchart TB
  subgraph STACK["① STACK  —  what is this thing?  (file-type triage)"]
    direction LR
    OS["OpenWrt 21.02<br/>(BusyBox) [CLAUDE.md] CONFIRMED"]
    PY["host: Python 3.9<br/>(.cpython-39) [STR] CONFIRMED"]
    CPU["T113 dual Cortex-A7<br/>[CLAUDE.md] CONFIRMED"]
    MCU["2× GD32F303 @120MHz<br/>[NOZ]/[MCU] CONFIRMED"]
    ADC["load cell: CS1237<br/>[CFG]+[DS] CONFIRMED"]
  end

  subgraph INV["② INVENTORY + file type  (the protection split, §5)"]
    direction TB
    A1["prtouch_v3.py — 631 B shim<br/>PLAINTEXT [PY] CONFIRMED"]
    A2["prtouch_v3_wrapper.cpython-39.so<br/>Cython, STRIPPED ARM ELF [STR]<br/>→ Vol 301 (name recovery)"]
    A3["prtouch_v3.o — GD32 obj<br/>NOT stripped, debug_info<br/>→ Vol 201 (symbols survive)"]
    A4["v1 prtouch.py / hx711s.py<br/>PLAINTEXT [PY] (readable analog)"]
  end

  subgraph SURF["③ PUBLIC SURFACE  ([STR]/[CFG], CONFIRMED)"]
    direction TB
    G["gcode (by owner class):<br/>EndstopWrapper: BED_MESH_CALIBRATE(*overrides*),<br/>NOZZLE_CLEAR, PRTOUCH_PLATFORM_DET…<br/>Pres: TEST_PRES, READ_PRES…<br/>Apax: AUTO_APAX, WAVE_APAX…"]
    K["[prtouch_v3] config keys [CFG]:303<br/>pres_cs0_pin, pres_cfg_regs:60,<br/>pres_tri_hold, bed_mesh_fall_comp_*"]
  end

  subgraph VOCAB["④ HOST↔MCU VOCABULARY  ([SRC] ∩ [NOZ]/[MCU] — TWO sources, CONFIRMED)"]
    direction TB
    CMD["host→MCU: config/start/stop/read_prtouch_{pres,step,apax}"]
    RSP["MCU→host: ack_prtouch, resault_prtouch_{pres,step,step_cnt,apax}"]
    OWN["ownership by [CFG] pins:<br/>pres→nozzle_mcu · step→main_mcu · apax→nozzle_mcu"]
  end

  STACK --> INV
  INV -->|"readable side"| SURF
  INV -->|"readable side"| VOCAB
  SURF -->|"4-bucket diff vs upstream"| DIFF
  INV -->|"compiled side = what's unknown"| DIFF

  subgraph DIFF["⑥ RE-TARGET LIST  (ranked work order → Vol 201+)"]
    direction TB
    T1["#1 cmd_BED_MESH_CALIBRATE — bucket 3 (overrides mainline)<br/>→ find FUN_000ddc1c; recover orchestration order"]
    T2["#2 fall_comp_diagonal / _axis — added, no analog<br/>→ find self.bed_mesh_fall_comp_{diagonal,axis}"]
    T3["#3 AUTO_APAX search+score — added<br/>→ find PrtouchApax; get_bst_time pipeline"]
    T4["#4 probe_outlier_check — changed vs upstream<br/>→ find self.probe_outlier_check"]
    T5["#5 precise G28 / get_z_now_comp — changed<br/>→ find prec_get_zeor_z, get_z_now_comp"]
    DROP["(bucket 1 — STATE gate 'matches' → NOT a target)"]
  end

  DIFF ==>|"the handoff: each target = a function to find + a name to give it"| NEXT["VOL 201 STATIC ANALYSIS<br/>opens the decompiler"]
```

The arrow at the bottom — `DIFF ==> NEXT` — is the entire point of the chapter. The map is
self-contained at the surface; the ranked target list is the *only* thing that crosses into
the decompiler.

---

## 5. Recreate-anywhere recipe

The target was firmware; the synthesis is universal. To assemble a first-contact map for
*any* artifact — a game, a driver, a protocol peer, a malware sample — run the same six-panel
assembly. This is the closing step of the standard workflow your whole volume followed
(CLAUDE.md steps 1–4: *read context → map the readable host side → compare upstream →
identify the compiled artifacts*) — the map is what you write when those four steps are done.

1. **Build the Evidence key first** (Chapter 1 §5; §2a here). One short tag per concrete
   artifact, the address space / version / capture conditions pinned in each tag's note,
   and primary-vs-corroborating marked. Every later map entry then costs one token.
2. **Fill §1 STACK** from file-type triage: OS, interpreter/runtime, CPU/ISA, and any
   peripheral whose identity you can read off the surface (here: the CS1237 from config +
   datasheet). Each box gets a tag + `CONFIRMED`/`HYPOTHESIS`.
3. **Fill §2 INVENTORY** — one row per artifact, **with its `file` type attached**, because
   the type dictates the tool: plaintext (read), stripped native (decompile + name
   recovery), symbol-bearing native (decompile directly), bytecode (decompile with the
   matching version tool). The inventory *is* the protection split (§5) in tabular form.
4. **Fill §3 SURFACE** — the public commands and config/parameters, **grouped by the object
   that owns them**, with upstream-diff annotations inline (`X (overrides standard)`), and
   active-vs-observed-but-inactive kept separate.
5. **Fill §4 VOCABULARY** — the wire protocol, and *cross-check every command against an
   independent self-description* (a protocol dictionary, an IDL, a `.proto`, the device's
   own capability dump). A command confirmed by two independent surface sources is
   `CONFIRMED`; one source is `HYPOTHESIS`. Record ownership/binding separately from
   presence.
6. **Run the four-bucket diff vs upstream** (CLAUDE.md step 3) to produce §6 the RE-TARGET
   LIST: *kept identical* and *renamed-identical* drop off (cite the upstream line and
   stop); *actually changed* and *added with no analog* become ranked targets. **Phrase each
   target as a work order** — "find function/command *X*; expect it to do *Y*" — and rank by
   proprietary-delta importance (an override of a standard command outranks a private test
   command).
7. **Tag every entry.** No box on the map lacks a source tag and a confidence. Behavior
   sentences you have not yet decompiled are `HYPOTHESIS` and belong in the target list, not
   the confirmed surface.

**What changes off-target.** The *six panels are constant*; the artifacts differ. No
upstream to diff against (closed, original software)? Step 6's buckets collapse to two —
*understood from the surface* vs *opaque* — and the target list is simply everything opaque,
ranked by how central it is. No protocol dictionary for step 5? Your vocabulary stays
`HYPOTHESIS` until a runtime trace (Chapter 1's oracle, class ④) confirms it on the wire.
A single fat binary instead of a host/MCU split? The protection split (§5) becomes
*within* one file — which sections are plaintext data vs stripped code — but the panel is
the same. The constant is the rule: **the map records only what the surface proved, and
hands the rest forward as a named, ranked list.**

---

## 6. Pitfalls

- **Smuggling behavior into the surface map.** The cardinal sin: writing "the probe presses
  until the load cell triggers, then computes Z" as a *fact* on a map that never opened the
  decompiler. Symptom: a behavior sentence with no `[GH]`/runtime citation, stated flat.
  Fix: tag it `HYPOTHESIS` and move the burden to the RE-target list ("find the trigger
  routine; expect press-until-threshold"). The map states what the *surface* proved; the
  algorithm is the next volume's job.
- **A target list that is behavior claims, not work orders.** "fall_comp does a per-column
  correction" on a day-one map is a guess wearing a fact's clothes — you haven't read
  `FUN_...` yet. Symptom: target rows that assert *Y* instead of instructing "find *X*,
  expect *Y*." Fix: phrase every target as a falsifiable instruction the next pass can pass
  or fail (the port-divergence table's "Creality (verified)" column is *filled in by* the
  next pass, not by the map).
- **Counting the dict as a second source when it isn't independent.** The host↔MCU
  vocabulary here is `CONFIRMED` because `[SRC]` *and* `[NOZ]`/`[MCU]` agree — two genuinely
  independent self-descriptions. If your "two sources" are the host Python *and* a dict the
  host Python generated, that's **one** source (Chapter 1 §10). Fix: confirm against a
  source that would *not* break on the same error — the firmware's own emitted dictionary,
  or a wire trace.
- **Inventory rows missing the file type.** An inventory that lists `prtouch_v3_wrapper.so`
  without *"Cython, stripped ARM ELF"* has thrown away the one fact that picks the tool.
  Symptom: a static-analysis pass that opens a stripped `.so` expecting symbols. Fix: every
  inventory row carries `file` output; stripped-vs-debug_info is mandatory.
- **Forgetting active-vs-observed on the surface.** Listing every config key found in
  `[STR]` as if it were active over-claims the surface (the deliverable keeps *"seen in
  `[STR]` but not in the active F008 file … defaults unknown"* separate —
  `deliverables/prtouch_v3.md:101-104`). Symptom: a config table the live printer doesn't
  match. Fix: split *active (`[CFG]`)* from *observed-but-inactive (`[STR]`)*; the latter is
  a deferred target.
- **Letting the map drift from a work order into a finished story.** A map that reads like a
  completed theory of operation has stopped being a map. Symptom: no Unknowns section, no
  ranked targets, every box `CONFIRMED`. Fix: the RE-target list (and the deliverable's
  mandatory Unknowns) must be **non-empty** at first contact — if it's empty, you've either
  finished the whole subsystem (rare) or you've fabricated the confident half.

---

## 7. Exercise

Use only files already in this repo; do not flash or command the device. This map **is** the
deliverable the volume capstone grades.

1. **Assemble a one-page first-contact map for prtouch_v3 with all six sections filled.**
   Use the §4 dashboard as the layout. Build it from the surface only — `[STR]`, `[CFG]`,
   `[PY]`, `[NOZ]`/`[MCU]`, `[DS]` — and write an Evidence key at the top (§2a). For each of
   the six panels (Stack / Inventory+file-types / Surface / Vocabulary / Protection-split /
   RE-target list), every entry must (a) cite a real file in this repo and (b) be tagged
   `CONFIRMED` or `HYPOTHESIS`. Defend each `CONFIRMED` by naming the *two* independent
   sources (the vocabulary section is your model — `[SRC]` ∩ `[NOZ]`).

2. **End with a ranked RE-target list of at least five behaviors.** For each target, give
   the exact **named function or command** a static-analysis pass should go find, and the
   one-line *expectation* it should verify. Seed from the port-divergence table
   (`workflow_findings_2026-05-28.md:162-174`) and the orchestration table (`:176-208`):
   - `#1 cmd_BED_MESH_CALIBRATE` → find `FUN_000ddc1c`; expect it to *override mainline* and
     run `probe_outlier_check` **before** `bed_mesh_fall_comp_*`.
   - `#2 bed_mesh_fall_comp_diagonal` / `_axis` → find `self.bed_mesh_fall_comp_diagonal`
     (L20187) / `_axis` (L20304); expect per-column resize-to-N (the row that was *FIXED
     2026-05-28*).
   - `#3 AUTO_APAX` → find `PrtouchApax`; expect a bisection search + `get_bst_time`
     de-rotation score.
   - `#4 probe_outlier_check` → find `self.probe_outlier_check` (L18608); expect a global
     mean±(err_vari·std) criterion with a dead-band floor.
   - `#5 precise G28` → find `prec_get_zeor_z` (L29798) / `get_z_now_comp` (L29686); expect
     a median-Z threshold and a thermal Z offset.

3. **Mark the boundary explicitly.** On your map, draw the line between what 101 proved
   (everything above the RE-target list) and what crosses into 201 (the list itself).
   Confirm that *nothing* above the line cites `[GH]` — i.e. that you assembled the whole
   surface without a decompiler. Any `[GH]` citation above the line is a boundary violation:
   relabel it `HYPOTHESIS` and push it down into the target list.

4. **Grade your own map against the handoff.** Take your `#1` target and check it against the
   real downstream result (`workflow_findings_2026-05-28.md:176-208`). Did your target name
   the right command? Did the static pass return a single function (`FUN_000ddc1c`) for it?
   Did your expectation ("overrides mainline; runs outlier-check before fall-comp") survive?
   Write one sentence per target: *passed*, *partially*, or *refuted* — exactly as the next
   volume will when it executes your work order.

> **Checkpoint.** You can now assemble a readable-layer pass into a single first-contact
> map — stack, inventory with file types, public surface, dict-confirmed vocabulary,
> protection split, and a ranked RE-target list — with every entry tagged and cited, and
> nothing above the line requiring a decompiler. You've seen one of those targets
> (`BED_MESH_CALIBRATE` → `FUN_000ddc1c`) executed by a later pass into a 14-row call
> graph, which is the whole reason the map exists. **This map is the capstone deliverable
> of Volume 101, and the work order Volume 201 opens with.** Next volume: static analysis —
> the first time you open the decompiler, pointed exactly where this map told you to look.
