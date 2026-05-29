# RE 101 · Chapter 6 — Read the Readable Layer First (Host Python)

> **Objective.** After this chapter you instinctively reach for the *human-readable*
> source before opening any disassembler, and you can extract two things from it that the
> binary would make you fight for: the **algorithm shape** (what the code computes, in
> what order, from what inputs) and the **object graph** (which objects hold which state
> and how they were wired together). You'll do it on Creality's v1 `prtouch.py` — the
> readable ancestor of the compiled `prtouch_v3` `.so` — and reconstruct, from that one
> plain-text file alone, a map you would otherwise have to recover painfully from
> stripped ARM.

---

## 1. Concept — the cardinal mistake, and the layered alternative

The single most common error a new reverse engineer makes is **opening the disassembler
first.** It feels like the "real" work, so it's where the instinct points. It is exactly
backwards. The compiled binary is the *hardest* source you have and the *last* one you
should need. It has thrown away names, types, comments, and structure; it has folded your
clean control flow into a mat of `goto`s; and it forces you to recover, line by stripped
line, things that may be sitting in plain text one directory over.

The discipline is **layered reading**: start with whatever is already human-readable, and
use it to write yourself a *map* for the hard stuff. Almost every real target has a
readable layer somewhere — a config file, a header, a script that drives the binary, an
older un-protected version, an SDK sample, a log format. The readable layer rarely
contains the *secret*, but it almost always contains the **scaffolding around** the
secret: the names, the inputs, the outputs, the call order. That scaffolding is exactly
the map you need before the binary becomes tractable.

For a Klipper-based 3D printer the readable layer is the **host Python** in
`klippy/extras/`. The printer's brain is a Linux host (here an Allwinner T113 running
OpenWrt) that runs Python; that Python talks to small microcontrollers (here GD32F303
parts) over a serial protocol. Even when a vendor compiles the *juicy* logic into a native
`.so`, the host side still hands you, in plain text:

- the **loaders** (which `.so` gets imported, and how it's registered),
- the **config schema** (every tunable, its default, its allowed range),
- the **object graph** (which helper objects the module looks up and wires together), and
- very often, an **older, fully-readable version of the same module**.

This chapter is the deep version of the project's source note 03
(`course/03_python_host_side.md`), which states the rule and the central trick. Verbatim
from `course/03_python_host_side.md:1-11`:

```text
# Chapter 3 — Always read the host side first (Python)

The cardinal mistake of a new reverse engineer is to open the disassembler first.
Don't. The compiled binary is the *hardest* source and the *last* you should need.
Start with whatever is already human-readable, and use it to write yourself a map of
what to look for in the hard stuff.

For a Klipper-based printer, the readable layer is the **host Python** in
`klippy/extras/`. Even when the juicy logic is compiled (our `.so`), the *loaders*,
the *config schema*, and often older versions of the same module are plain text.
```

And the trick that makes this target unusually generous — the *old version* is shipped
right next to the new one. Verbatim from `course/03_python_host_side.md:41-46`:

```text
## The "read the old version" trick

Creality shipped **three** generations side by side: `prtouch.py` (v1),
`prtouch_v2.py`, and `prtouch_v3.py`. v1/v2 are **readable Python**. v3's logic is
compiled. The older readable versions are a Rosetta Stone — the command names,
config keys, and overall flow carry forward, so v1's plain Python tells you what
v3's `.so` is probably doing. Always check for an older, less-protected sibling.
```

The deliverable confirms this is not a hope but a fact about *this* codebase: the v3 `.so`
"is essentially v1's `.py` with K2-Plus-specific extensions," because "Cython preserves
function names + control flow" (`deliverables/prtouch_v3.md:629-631`). So reading v1
`prtouch.py` is not a warm-up — it is *directly* reconstructing the skeleton of the
compiled v3 module.

> **Where this sits in the arc.** Chapter 1 gave you the evidence rule: a claim needs two
> independent sources. The host Python is **feeder class ③** in that scheme — "the
> host-side calling pattern (how the Python that talks to the chip uses it)"
> (`course/RE-101-foundations/01_why-re-and-the-evidence-rule.md:59`). This chapter is
> about *mining* class ③ for everything it freely gives, so that when you finally open the
> binary (Volumes 201/301/401) you arrive with the map already drawn — and with a second
> independent source ready to corroborate or refute what the decompiler shows you.

The discipline of this stage is just as important as the reading: you are collecting
**search terms and hypotheses**, not writing the deliverable. Save notes to
`scratch/<subsystem>_python_notes.md` as you go; do not polish them yet. Most of what you
jot down the binary will later confirm or kill, and a premature deliverable freezes guesses
into facts (the §10 pitfall).

---

## 2. The file, and how to orient in it before reading a line

The readable layer for our target is one file:

```text
rootfs/usr/share/klipper/klippy/extras/prtouch.py   # 818 lines (wc -l), ~46.6 KB
```

Before reading top to bottom, do the cheap thing that tells you the *shape* of a Python
module: list its classes and `def`s. A `grep` for `^class ` / `^    def ` (or your tool's
outline view) is the readable-layer equivalent of dumping a binary's symbol table — except
here the symbols are *real names the author wrote*, not `FUN_0001a2c4`. For `prtouch.py`
the top-level classes are `PRTouchCFG`, `PRTouchVAL`, `PRTouchOBJ`, and
`PRTouchEndstopWrapper`. Four classes, and three of them are named with the suffixes
**CFG / VAL / OBJ** — a dead giveaway of a deliberate split: configuration, mutable state,
and the object graph, each in its own class, composed by a fourth. That naming convention
*is* the architecture, handed to you for free in the first 110 lines.

The module header even tells you the lineage and date, verbatim from
`rootfs/usr/share/klipper/klippy/extras/prtouch.py:1-12`:

```python
# Support for button detection and callbacks
#
# Copyright (C) 2022-12-09  CC <wangyulong878@sina.com>
#
# This file may be distributed under the terms of the GNU GPLv3 license.
import logging
import math
import random
from . import probe
import mcu
import time
import socket
```

Two things to note already, with zero analysis: the imports `import math` (the algorithms
will use floating-point math, not just integer bookkeeping) and `from . import probe`
(this module plugs into Klipper's probe framework — it *is* a probe endstop). The header
comment "button detection and callbacks" is the GPL boilerplate Creality forked from
upstream and never updated; ignore the prose, trust the code.

---

## 3. Landmark — `PRTouchCFG.__init__`: the entire config schema, free

The first class is the **config schema**, and it is the single highest-value thing the
readable layer hands you, because it is *exactly* the surface a user (or you, on the bench)
can poke. Every line is one tunable: its name, its type, its default, and — crucially — its
**valid range**. Here is the schema in full, verbatim from
`rootfs/usr/share/klipper/klippy/extras/prtouch.py:14-61`. Read it as a table, not as code:

```python
class PRTouchCFG:
    def __init__(self, config):
        self.base_count = config.getint('base_count', default=40, minval=10, maxval=100)
        self.pi_count = config.getint('pi_count', default=32, minval=16, maxval=128)
        self.min_hold = config.getint('min_hold', default=3000, minval=100, maxval=50000)
        self.max_hold = config.getint('max_hold', default=50000, minval=100, maxval=100000)
        self.hot_min_temp = config.getfloat('s_hot_min_temp', default=140, minval=80, maxval=200)
        self.hot_max_temp = config.getfloat('s_hot_max_temp', default=200, minval=180, maxval=300)
        self.bed_max_temp = config.getfloat('s_bed_max_temp', default=60, minval=45, maxval=100)
        self.pa_fil_len_mm = config.getint('pa_fil_len_mm', default=2, minval=2, maxval=100)
        self.pa_fil_dis_mm = config.getint('pa_fil_dis_mm', default=30, minval=2, maxval=100)
        self.pa_clr_dis_mm = config.getint('pa_clr_dis_mm', default=20, minval=2, maxval=100)
        self.pa_clr_down_mm = config.getfloat('pa_clr_down_mm', default=-0.1, minval=-1, maxval=1)
        self.clr_noz_start_x = config.getfloat('clr_noz_start_x', default=0, minval=0, maxval=1000)
        self.clr_noz_start_y = config.getfloat('clr_noz_start_y', default=0, minval=0, maxval=1000)
        self.clr_noz_len_x = config.getfloat('clr_noz_len_x', default=0, minval=self.pa_clr_dis_mm + 6, maxval=1000)
        self.clr_noz_len_y = config.getfloat('clr_noz_len_y', default=0, minval=0, maxval=1000)
        self.bed_max_err = config.getint('bed_max_err', default=2, minval=2, maxval=10)
        self.max_z = config.getsection('stepper_z').getfloat('position_max', default=300, minval=100, maxval=500)
        self.g29_xy_speed = config.getfloat('g29_xy_speed', default=150, minval=10, maxval=1000)
        self.fix_z_offset = config.getfloat('fix_z_offset', default=0.0, minval=-1, maxval=1)
        self.max_dis_bef_g28 = config.getfloat('max_dis_bef_g28', default=10, minval=0, maxval=50)
        self.dead_zone_bef_g28 = config.getfloat('dead_zone_bef_g28', default=self.max_dis_bef_g28 / 2, minval=0, maxval=50) 
        self.g28_sta0_speed = config.getfloat('g28_sta0_speed', default=2.0, minval=0.1, maxval=10)
        self.g28_sta1_speed = config.getfloat('g28_sta1_speed', default=2.5, minval=0.1, maxval=10)
        self.g29_rdy_speed = config.getfloat('g29_rdy_speed', default=2.5, minval=0.1, maxval=10)
        self.g29_speed = config.getfloat('g29_speed', default=2.0, minval=0.1, maxval=10)
        self.show_msg = config.getboolean('show_msg', default=False)
        self.best_above_z = config.getfloat('best_above_z', default=1.5, minval=0.5, maxval=10)
        self.g28_wait_cool_down = config.getboolean('g28_wait_cool_down', default=False)
        self.shake_cnt = config.getint('shake_cnt', default=4, minval=1, maxval=512)
        self.shake_range = config.getint('shake_range', default=0.5, minval=0.1, maxval=2)
        self.shake_max_velocity = config.getfloat('shake_max_velocity', default=100, minval=1, maxval=5000)
        self.shake_max_accel = config.getfloat('shake_max_accel', default=1000, minval=1, maxval=50000)
        self.g28_sta0_min_hold = config.getint('g28_sta0_min_hold', default=self.min_hold * 2, minval=100, maxval=100000)
        self.need_measure_gap = config.getboolean('need_measure_gap', default=True)
        self.gap_dis_range = config.getfloat('gap_dis_range', default=0.6, minval=0.2, maxval=2)
        self.z_gap_00 = config.getfloat('z_gap_00', default=0, minval=-1, maxval=1)
        self.z_gap_01 = config.getfloat('z_gap_01', default=0, minval=-1, maxval=1)
        self.z_gap_10 = config.getfloat('z_gap_10', default=0, minval=-1, maxval=1)
        self.z_gap_11 = config.getfloat('z_gap_11', default=0, minval=-1, maxval=1)
        self.check_bed_mesh_max_err = config.getfloat('check_bed_mesh_max_err', default=0.2, minval=0.01, maxval=1)
        self.tri_wave_ip    = config.get('tri_wave_ip', None)
        self.self_z_offset = config.getfloat('self_z_offset', default=0.0, minval=-2, maxval=2)

        self.stored_profs = config.get_prefix_sections('prtouch')
        self.stored_profs = self.stored_profs[1] if (len(self.stored_profs) == 2 and self.need_measure_gap) else None
        pass
```

This single method is a *complete data dictionary* you did not have to reverse-engineer.
What it tells you, read like a forensic exhibit:

1. **The vocabulary of the subsystem.** `base_count`, `pi_count`, `min_hold`/`max_hold`,
   `pa_*` (pressure-advance), `clr_noz_*` (nozzle clear), `g28_*`/`g29_*` (homing / bed
   mesh), `shake_*`, `z_gap_*`. Every one of those tokens is a **string you will later
   grep for** in the v3 `.so` and in the MCU dictionary. The author wrote your search list.
2. **Types and physical units, from the accessor + suffix.** `config.getint` vs
   `getfloat` vs `getboolean` tells you the storage type; the `_mm`, `_temp`, `_speed`
   suffixes tell you the physical dimension. `hot_min_temp` defaulting to `140` with
   `minval=80, maxval=200` is plainly **degrees C of a hotend** — no datasheet needed.
3. **Defaults and ranges are a *behavior oracle*.** `pi_count` default `32`, range 16–128:
   this is a sample-count for the probe waveform. `min_hold=3000`/`max_hold=50000`: load
   thresholds (raw ADC counts) for trigger detection. When you later see a constant `32`
   or a `3000` baked into the v3 decomp, the schema tells you what it *means*.
4. **Cross-field dependencies reveal structure.** Two defaults are *computed from other
   fields*: `clr_noz_len_x`'s `minval` is `self.pa_clr_dis_mm + 6`, and
   `dead_zone_bef_g28` defaults to `self.max_dis_bef_g28 / 2`, and `g28_sta0_min_hold`
   defaults to `self.min_hold * 2`. Those relationships are real algorithm facts: the
   nozzle-clear stroke must be at least the PA-clear distance plus a 6 mm margin; the
   pre-G28 dead-zone is half the pre-G28 travel. You'd sweat to recover that from
   assembly; here it's a one-liner.
5. **`getsection('stepper_z').getfloat('position_max', …)`** — the module reaches into
   *another* config section to learn the Z axis travel. That is your first edge of the
   object graph: `PRTouchCFG` depends on `stepper_z`.
6. **`get_prefix_sections('prtouch')`** at the end loads *saved profiles* — the
   `[prtouch …]` stored-calibration sections. The `need_measure_gap` gate beside it says
   gap measurement is conditional on having exactly one stored profile.

Two notes on discipline. First, this is **class ③ evidence**, not class ① — it tells you
what the *host* believes the knobs are, which is a hypothesis about the firmware until a
second source (the MCU dictionary, the decomp) agrees. Second, **copy this whole schema
into your `scratch` notes verbatim**; it is the cheapest, densest map you will get all
project, and you will return to it every time a magic constant shows up downstream.

---

## 4. Landmark — `PRTouchVAL` and `PRTouchOBJ.find_objs`: the object graph

If `PRTouchCFG` is the *static* data, the next two classes are the *dynamic* picture:
mutable state, and the wiring to the rest of Klipper.

`PRTouchVAL` is the mutable run-state, verbatim from `:64-74`:

```python
class PRTouchVAL:
    def __init__(self, config):
        self.out_index = 0
        self.out_val_mm = 0.
        self.rdy_pos = [[0., 0., 0.] * 4]
        self.gap_pos = None
        self.g29_cnt = int(0)
        self.re_probe_cnt = 0
        self.home_xy = None
        self.jump_probe_ready = False
        pass
```

Read this as "the variables that change during a probe." `out_index` and `out_val_mm` are
clearly *outputs* of some calculation (we'll meet them in §6 — they are the contact
sample-index and the contact Z in mm). `rdy_pos`/`gap_pos`/`home_xy` are geometry the
module will fill in once it learns the bed dimensions. `re_probe_cnt` is a retry counter.
Spotting which fields are *outputs* of the core algorithm (`out_*`) versus *inputs/geometry*
(`*_pos`, `home_xy`) tells you where the interesting math writes its answer.

`PRTouchOBJ` is the **object graph** — the heart of this section. Its `__init__` just
declares the slots as `None`; the real wiring is in `find_objs`. Verbatim from `:77-103`:

```python
class PRTouchOBJ:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.toolhead = None
        self.hx711s = None
        self.pheaters = None
        self.heater_hot = None
        self.heater_bed = None
        self.bed_mesh = None
        self.mcu = None
        self.dirzctl = None
        self.kin = None
        self.gcode = self.printer.lookup_object('gcode')
        pass

    def find_objs(self):
        self.toolhead = self.printer.lookup_object('toolhead')
        self.hx711s = self.printer.lookup_object('hx711s')
        self.pheaters = self.printer.lookup_object('heaters')
        self.heater_hot = self.printer.lookup_object('extruder').heater
        self.heater_bed = self.printer.lookup_object('heater_bed').heater
        self.bed_mesh = self.printer.lookup_object('bed_mesh')
        self.dirzctl = self.printer.lookup_object('dirzctl')
        self.mcu = self.hx711s.mcu
        self.filter = self.printer.lookup_object('filter')
        self.kin = self.toolhead.get_kinematics()
        pass
```

`find_objs` is the **edge list of the object graph**, written for you. Each
`lookup_object('name')` is an arrow from `PRTouchOBJ` to a named Klipper object, and the
name is the object's registered type. Walk it once and you have the whole graph:

- **`hx711s`** — the load-cell sampler (in v1, an HX711 ADC; the K2 Plus moved to the
  CS1237, per `CLAUDE.md`). This is the object that supplies the **force waveform**. Note
  the two derived edges: `self.mcu = self.hx711s.mcu` (the probe's MCU *is* the load
  cell's MCU — telling you which chip owns the protocol), and the load cell is reached
  *through* `hx711s`, never directly.
- **`dirzctl`** — "direct Z control," the helper that steps the Z motor and reports back
  step counts and tick timestamps. This is the object that supplies the **position/time
  stream**.
- **`filter`** — a signal-filter helper (looked up but, notably, not even declared in
  `__init__` — a hint it was bolted on later).
- **`bed_mesh`** — the mesh subsystem; §5 reads bed dimensions out of it.
- **`heater_hot` / `heater_bed`** (via `extruder.heater` / `heater_bed.heater`) and
  **`pheaters`** — the heaters, for the temperature-gated nozzle-clear / probe-warm logic.
- **`toolhead`**, **`kin`** (`toolhead.get_kinematics()`) — motion and kinematic limits.
- **`gcode`** — the command bus (looked up early, in `__init__`, because commands register
  before identify).

The **load-bearing observation** for the whole subsystem: the probe **does not touch the
ADC or the stepper directly.** It talks to the load cell through `hx711s` and to the motor
through `dirzctl`. That indirection is the single most important structural fact in the
module, because it is exactly the seam where the host hands work to the MCU — and it
survives into v3. When you later read the giant v3 functions, every "where does the force
data come from / where does the Z position come from" question resolves to these two helper
objects. (We see the payoff in §6: `_cal_min_z` reads its two input streams from precisely
`hx711s` and `dirzctl`.)

---

## 5. Landmark — `_handle_mcu_identify`: geometry derived from the mesh bounds

`PRTouchEndstopWrapper` is the class Klipper actually instantiates; its `__init__` composes
the other three and registers the public commands, verbatim from `:106-118`:

```python
class PRTouchEndstopWrapper:
    def __init__(self, config):
        self.cfg = PRTouchCFG(config)
        self.val = PRTouchVAL(config)
        self.obj = PRTouchOBJ(config)

        self.obj.printer.register_event_handler('klippy:mcu_identify', self._handle_mcu_identify)
        self.obj.gcode.register_command('PRTOUCH_TEST', self.cmd_PRTOUCH_TEST, desc=self.cmd_PRTOUCH_TEST_help)
        self.obj.gcode.register_command('PRTOUCH_READY', self.cmd_PRTOUCH_READY, desc=self.cmd_PRTOUCH_READY_help)
        self.obj.gcode.register_command('NOZZLE_CLEAR', self.cmd_NOZZLE_CLEAR, desc=self.cmd_NOZZLE_CLEAR_help)
        self.obj.gcode.register_command('CHECK_BED_MESH', self.cmd_CHECK_BED_MESH, desc=self.cmd_CHECK_BED_MESH_help)
        self.obj.gcode.register_command('MEASURE_GAP_TEST', self.cmd_MEASURE_GAP_TEST, desc=self.cmd_MEASURE_GAP_TEST_help)
        pass
```

Those five `register_command` lines are the module's **public gcode surface** — the
mapping from a command a user types (`NOZZLE_CLEAR`) to the method that runs it
(`cmd_NOZZLE_CLEAR`). That mapping is the subject of the next chapter (finding the public
surface); note for now that `NOZZLE_CLEAR` survives verbatim into the v3 `.so` — RE 301's
name-recovery chapter pulls `PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR` straight out of the
stripped binary's string table (`course/RE-301-compiled-protections/03_name-recovery.md:304`).
The readable layer told you the name first; the binary later confirmed it. Two independent
sources — that is the evidence rule from Chapter 1 doing its job.

The interesting computation is the `klippy:mcu_identify` handler. This runs once, after the
MCUs announce themselves, and its job is to turn the bed's *mesh bounds* into the concrete
probe geometry the rest of the module uses. Verbatim from `:120-138`:

```python
    def _handle_mcu_identify(self):
        self.obj.find_objs()
        min_x, min_y = self.obj.bed_mesh.bmc.mesh_min
        max_x, max_y = self.obj.bed_mesh.bmc.mesh_max
        self.val.rdy_pos = [[min_x, min_y, self.cfg.bed_max_err + 1.],
                            [min_x, max_y, self.cfg.bed_max_err + 1.],
                            [max_x, max_y, self.cfg.bed_max_err + 1.],
                            [max_x, min_y, self.cfg.bed_max_err + 1.]]
        self.val.gap_pos = [[min_x + 1., min_y + 1., self.cfg.z_gap_00], # if self.cfg.stored_profs is None else self.cfg.stored_profs.getfloat('z_gap_00', default=self.cfg.z_gap_00, minval=0, maxval=1)],
                            [min_x + 1., max_y - 1., self.cfg.z_gap_01], # if self.cfg.stored_profs is None else self.cfg.stored_profs.getfloat('z_gap_01', default=self.cfg.z_gap_01, minval=0, maxval=1)],
                            [max_x - 1., max_y - 1., self.cfg.z_gap_11], # if self.cfg.stored_profs is None else self.cfg.stored_profs.getfloat('z_gap_11', default=self.cfg.z_gap_11, minval=0, maxval=1)],
                            [max_x - 1., min_y + 1., self.cfg.z_gap_10]] # if self.cfg.stored_profs is None else self.cfg.stored_profs.getfloat('z_gap_10', default=self.cfg.z_gap_10, minval=0, maxval=1)]]
        if self.cfg.clr_noz_start_x <= 0 or self.cfg.clr_noz_start_y <= 0 or self.cfg.clr_noz_len_x <= 0 or self.cfg.clr_noz_len_y <= 0:
            self.cfg.clr_noz_start_x = (max_x - min_x) * 1 / 3 + min_x
            self.cfg.clr_noz_start_y = max_y - 6
            self.cfg.clr_noz_len_x = (max_x - min_x) * 1 / 3
            self.cfg.clr_noz_len_y = 5
        self.val.home_xy = [(max_x - min_x) / 2 + min_x, (max_y - min_y) / 2 + min_y]
        pass
```

Walk the landmarks:

1. **`find_objs()` first.** The handler's *first* line resolves the entire object graph
   from §4. Everything after it can assume `bed_mesh`, `hx711s`, etc. are live. This is why
   identify is the right hook — it's the earliest point all peer objects exist.
2. **`mesh_min` / `mesh_max` are the geometry source.**
   `self.obj.bed_mesh.bmc.mesh_min` and `.mesh_max` are the bed-mesh corner coordinates.
   *(`mesh_min` is, incidentally, one of the very identifiers RE 301 recovers from the v3
   `.so`'s string table — `course/RE-301-compiled-protections/03_name-recovery.md:152-156`
   walks `DAT_0015e42c → mesh_min`. Again: readable layer first, binary confirms.)*
3. **`rdy_pos` = the four corners, at probe-ready height.** Four `[x, y, z]` triples at
   `(min,min)`, `(min,max)`, `(max,max)`, `(max,min)` — i.e. the bed corners — each with
   `z = bed_max_err + 1.`. So the "ready pose" is *hover over each corner at a safe height
   one mm above the max permissible bed error*. That `bed_max_err` came straight from the
   §3 schema (default 2 → ready height 3 mm).
4. **`gap_pos` = the four corners inset by 1 mm, carrying the `z_gap_*` calibration.**
   Same corners, pulled in by `±1.`, each tagged with its per-corner `z_gap_00/01/10/11`
   offset from the schema. (The commented-out tails show the *intended* per-profile
   override that was disabled — a free hint about an abandoned feature.)
5. **Nozzle-clear fallback geometry.** If any `clr_noz_*` is unset (≤ 0), derive a cleaning
   zone in the back third of the bed (`max_y - 6`, a 5 mm-deep strip one-third of bed width).
   This is the geometry `cmd_NOZZLE_CLEAR` will sweep.
6. **`home_xy` = bed center.** Plain midpoint of the mesh bounds.

The transferable point: a *handler* like this is where a module converts abstract config
into concrete coordinates. Reading it, you learn the **coordinate conventions** of the
whole subsystem (corners, insets, hover heights) in readable arithmetic — conventions you
would otherwise have to infer from float constants in the disassembly.

---

## 6. Landmark — `_cal_min_z`: the contact math the v3 `.so` later hides

Now the payoff. `_cal_min_z` is the **core contact-detection calculation**: given a probe
run, it computes *how far the nozzle had moved at the instant it touched the bed*. In v3
this exact computation is compiled into a 10,144-line Cython monster
(`PrtouchPres.get_bst_time`, `deliverables/prtouch_v3.md:548`) that you would have to fight
through a decompiler to read. In v1 it is **27 readable lines**. Verbatim from
`rootfs/usr/share/klipper/klippy/extras/prtouch.py:583-617`:

```python
    def _cal_min_z(self, start_z, hx711_vals):
        hx711_params, hx711_start_tick = self.obj.hx711s.get_params()
        dirzctl_params, dirzctl_start_tick = self.obj.dirzctl.get_params()
        if dirzctl_params is None or len(dirzctl_params) != 2:     
            raise self.obj.printer.command_error("""{"code":"key502", "msg":"probe_by_step: Can not recv stepper-z status."}""")
        if len(hx711_vals) < self.cfg.pi_count or len(hx711_params) < self.cfg.pi_count:
            up_all_cnt = dirzctl_params[0]['step'] - dirzctl_params[1]['step'] + 1
            return up_all_cnt, up_all_cnt, False
        del hx711_params[0:(len(hx711_params) - self.cfg.pi_count)]

        vals_p = [x for x in hx711_vals]
        max_val = max(vals_p)
        min_val = min(vals_p)
        for i in range(len(vals_p)):
            vals_p[i] = (vals_p[i] - min_val) / (max_val - min_val)
        angle = math.atan((vals_p[-1] - vals_p[0]) / len(vals_p))
        sin_angle = math.sin(-angle)
        cos_angle = math.cos(-angle)
        for i in range(len(vals_p)):
            vals_p[i] = (i - 0) * sin_angle + (vals_p[i] - 0) * cos_angle + 0
        self.val.out_index = vals_p.index(min(vals_p))

        dirzctl_params[0]['tick'] = (dirzctl_params[0]['tick'] - dirzctl_start_tick) / self.obj.dirzctl.mcu_freq
        dirzctl_params[1]['tick'] = ((4294967296 if dirzctl_params[1]['tick'] < dirzctl_start_tick else 0) + dirzctl_params[1]['tick'] - dirzctl_start_tick) / self.obj.dirzctl.mcu_freq
        dirzctl_params[0]['z'] = start_z
        dirzctl_params[1]['z'] = start_z - (dirzctl_params[0]['step'] - dirzctl_params[1]['step'] + 1) * (self.obj.dirzctl.steppers[0].get_step_dist() * self.obj.dirzctl.step_base)
        tick_p = ((4294967296 if hx711_params[self.val.out_index]['nt'] < hx711_start_tick else 0) + hx711_params[self.val.out_index]['nt'] - hx711_start_tick) / self.obj.hx711s.mcu_freq
        self.val.out_val_mm = self._get_linear2([dirzctl_params[0]['tick'], 0, dirzctl_params[0]['z']], [dirzctl_params[1]['tick'], 0, dirzctl_params[1]['z']], [tick_p, 0, 0], True)[2]
        self.pnt_msg('call_min_z, re_probe_cnt=%d, out_index=%d, out_val_mm=%.2f' % (self.val.re_probe_cnt, self.val.out_index, self.val.out_val_mm))
        up_min_cnt = int((self.val.out_val_mm - dirzctl_params[1]['z']) / (self.obj.dirzctl.steppers[0].get_step_dist() * self.obj.dirzctl.step_base))
        up_all_cnt = dirzctl_params[0]['step'] - dirzctl_params[1]['step'] + 1
        limt_up_cnt = int(10 / (self.obj.dirzctl.steppers[0].get_step_dist() * self.obj.dirzctl.step_base))
        up_min_cnt = up_min_cnt if up_min_cnt < limt_up_cnt else limt_up_cnt  
        up_all_cnt = up_all_cnt if up_all_cnt < limt_up_cnt else limt_up_cnt
        return (up_min_cnt if up_min_cnt >= 0 else 0), up_all_cnt, True
```

This is the algorithm shape you came for. Walk it:

1. **Two input streams, from the two helper objects (§4's payoff).** The first two lines
   fetch `hx711_params, hx711_start_tick = self.obj.hx711s.get_params()` — the **force
   waveform** with MCU timestamps — and `dirzctl_params, dirzctl_start_tick =
   self.obj.dirzctl.get_params()` — the **Z step/time endpoints**. The function's two
   inputs come from exactly the two helper objects we identified in the object graph: the
   load cell (`hx711s`) supplies force, the Z controller (`dirzctl`) supplies position. The
   `len(dirzctl_params) != 2` guard and the `key502` error confirm `dirzctl` reports a
   *start* and an *end* sample (two entries).
2. **Guard / short-circuit.** If too few samples arrived (`< self.cfg.pi_count` — the
   schema constant from §3!), it bails out returning `(up_all_cnt, up_all_cnt, False)`. The
   trailing `False` is "no valid contact found." So the third return element is a
   success flag — readable in two lines.
3. **The waveform de-rotation + argmin — the actual contact detector.** This middle block
   is the heart, and it is *not* a linear interpolation (an easy first-glance misread — see
   the §10 pitfall):
   - **min-max normalize** the force samples to `[0,1]`:
     `vals_p[i] = (vals_p[i] - min_val) / (max_val - min_val)`.
   - compute the overall tilt of the waveform as an angle:
     `angle = math.atan((vals_p[-1] - vals_p[0]) / len(vals_p))`.
   - **de-rotate** every sample by `-angle` (flatten the slope):
     `vals_p[i] = i*sin(-angle) + vals_p[i]*cos(-angle)`.
   - take the **argmin** of the de-rotated waveform:
     `self.val.out_index = vals_p.index(min(vals_p))`.
   In words: scale the force curve, tilt-correct it so its baseline is flat, and pick the
   sample index of the lowest point — that index is the **moment of contact**.
4. **Tick→Z linear conversion (`_get_linear2`).** Having found *which sample* is contact
   (`out_index`), it converts that sample's MCU **tick** to a **Z height in mm** via
   `_get_linear2` — the 6-line two-point line-fit primitive at `:185-191`. It builds the
   line through the two `dirzctl` endpoints `(tick, z)` and evaluates it at the contact
   tick `tick_p`. The result lands in `self.val.out_val_mm` — the output field we flagged
   back in `PRTouchVAL` (§4). The `4294967296` (`2^32`) terms are 32-bit tick-counter
   wraparound handling — a recognizable idiom worth noting.
5. **Convert mm back to step counts and clamp.** The tail computes `up_min_cnt` /
   `up_all_cnt` (steps to retract), clamps both to a 10 mm `limt_up_cnt` ceiling, and
   returns `(up_min_cnt, up_all_cnt, True)` — the `True` mirroring the early `False`.

**The two-stream summary you write in your notes:** `_cal_min_z` computes the **Z height
(mm) at the instant the nozzle contacts the bed**, from two synchronized input streams —
the **force waveform** (from `hx711s`, the load cell) and the **Z position-vs-time**
endpoints (from `dirzctl`, the stepper controller) — by finding the contact sample via an
atan de-rotation + argmin on the force curve, then linearly mapping that sample's timestamp
onto the position line.

This is *exactly* the bridge to the binary work in later volumes. The deliverable, after
fully transcribing the v3 `.so`, states the correspondence in both directions. First, the
*correction* that `_get_linear2` is the small tick→Z primitive, **not** the whole
contact-finder (`deliverables/prtouch_v3.md:652-660`):

```text
   - **`get_bst_time` is NOT a tick→Z linear interpolation** (corrects §10.5's
     residual and the earlier `_get_linear2` analogy). It is a force-waveform
     **trigger-point extractor**: min-max feature scaling → atan **de-rotation**
     (`val = round(mean,0)*sin(-θ) + round(p,0)*cos(-θ)`, sin/cos verifier-corrected)
     → sliding-window **min-filter** (`pd[i]=min(pd[i:i+cal_fter[0]])`) → **trimmed-mean
     baseline** (`sum(sorted(pd)[n//3:2n//3])/len`) → **argmin** to pick the contact
     index/time. `tri_time` is a literal `0` (not `pres_time[-1]`). `cal_fter` =
     filter config (`[0]`=window, `[2]`=gain). It is the v3 analog of v1's
     `_cal_min_z`/`_check_trigger`, host-side.
```

Compare that v3 pipeline — *min-max scale → atan de-rotation → argmin* — against the v1
block you just read (`(vals - min)/(max-min)` → `atan(...)` → `vals.index(min(...))`). They
are the **same algorithm**; v3 only adds a min-filter and a trimmed-mean baseline around
it. The workflow-findings file says it outright (`workflow_findings_2026-05-28.md:84`):
*"the v3 analog of v1's `_cal_min_z`/`_check_trigger`, not a Z interpolator."* You learned
the algorithm's *shape* — feature-scale, de-rotate, argmin — from 27 lines of plain Python.
When you later open the 10,144-line decomp, you are not discovering the algorithm; you are
*confirming* it and reading off the extra constants. That is the entire value proposition of
reading the readable layer first.

---

## 7. Diagram — the object graph, reconstructed from `prtouch.py` alone

Every edge below was read directly out of `find_objs` / `__init__` (§4–5); each arrow is
annotated with the line that establishes it. Nothing here required the binary.

```{mermaid}
flowchart TB
  W["PRTouchEndstopWrapper<br/>(:106 — the registered module)"]

  W -->|"self.cfg = PRTouchCFG(config)  (:108)"| CFG["PRTouchCFG<br/>config schema (:14)<br/>base_count, pi_count,<br/>min_hold/max_hold,<br/>z_gap_*, clr_noz_*, …"]
  W -->|"self.val = PRTouchVAL(config)  (:109)"| VAL["PRTouchVAL<br/>run-state (:64)<br/>out_index, out_val_mm,<br/>rdy_pos, gap_pos, home_xy"]
  W -->|"self.obj = PRTouchOBJ(config)  (:110)"| OBJ["PRTouchOBJ<br/>object graph (:77)"]

  OBJ -->|"lookup_object('hx711s')  (:94)"| HX["hx711s<br/>load-cell sampler<br/>→ FORCE waveform"]
  OBJ -->|"lookup_object('dirzctl')  (:99)"| DZ["dirzctl<br/>Z step controller<br/>→ POSITION vs TIME"]
  OBJ -->|"lookup_object('filter')  (:101)"| FT["filter<br/>signal filter"]
  OBJ -->|"lookup_object('bed_mesh')  (:98)"| BM["bed_mesh<br/>.bmc.mesh_min / mesh_max"]
  OBJ -->|"lookup_object('extruder').heater  (:96)"| HH["heater_hot"]
  OBJ -->|"lookup_object('heater_bed').heater  (:97)"| HB["heater_bed"]
  OBJ -->|"lookup_object('toolhead')  (:93)"| TH["toolhead"]
  OBJ -->|"toolhead.get_kinematics()  (:102)"| KIN["kin (limits[2])"]
  OBJ -->|"self.hx711s.mcu  (:100)"| MCU["mcu<br/>(== load-cell MCU)"]
  OBJ -->|"lookup_object('gcode')  (:89)"| GC["gcode<br/>command bus"]

  HX -. "get_params() → force+ticks" .-> CMZ["_cal_min_z (:583)<br/>contact-Z calc"]
  DZ -. "get_params() → step+ticks" .-> CMZ
  CMZ -->|"writes out_index, out_val_mm"| VAL
  BM -. "mesh_min/max → rdy_pos, gap_pos, home_xy<br/>(_handle_mcu_identify :120)" .-> VAL
```

---

## 8. Recreate-anywhere recipe

The target was a Klipper module; the *move* — read the readable layer first, mine it for
algorithm shape and object graph — generalizes to any artifact.

1. **Locate the readable layer.** Ask: what part of this system ships as source, script,
   config, or text? Examples by target type:
   - **Embedded firmware** → host-side driver / SDK, device tree, config files, and any
     interpreted plugins (Python/Lua/JS) on the device.
   - **A game** → config/INI, Lua/Python mod scripts, shader source, asset manifests.
   - **A network service** → the *client* (often the readable peer), protobuf/`.proto` or
     OpenAPI schemas, the config file.
   - **Malware** → the dropper script, the packer's config, any embedded
     script/macro before the native payload.
2. **Outline it before reading it.** Dump classes/functions (`grep '^class\|^\s*def'`, or
   your editor's symbol outline). The names are the architecture; note any deliberate
   split (here: CFG / VAL / OBJ).
3. **Extract the config schema verbatim.** Every tunable with its default, type, and range
   is a data dictionary and a *list of search terms* for the binary. Copy it whole into
   `scratch`. Flag cross-field dependencies — they are algorithm facts.
4. **Reconstruct the object graph.** Find the wiring idiom (here `lookup_object('name')`;
   elsewhere a service locator, DI container, `dlopen`/`GetProcAddress`, or `require`/
   `import`). Each lookup is an edge; annotate every edge with the line that creates it.
   Identify the **indirection seams** — the helper objects through which the module reaches
   hardware/IO. Those seams are where the secret is delegated.
5. **Find the core algorithm in readable form.** Look for the function whose outputs land
   in the state object's `out_*`/result fields. Read it for *shape*: its inputs (which came
   from which helper), its math (scale? rotate? argmin? interpolate?), its outputs. Write a
   two-sentence "what physical/abstract quantity, from which streams" summary.
6. **Check for an older/less-protected version** (the Rosetta Stone). Vendors ship `v1`
   next to `v3`; libraries ship a pure-Python fallback beside the C extension; games ship a
   debug build. The readable sibling tells you what the compiled one does.
7. **Save search terms + hypotheses to `scratch`, do not write the deliverable.** You are
   building the map, not the territory. The binary work (later volumes) confirms or kills
   each hypothesis; only then does it earn a place in the deliverable.

**What changes off-target.** No interpreted host layer at all (pure C firmware)? Then the
"readable layer" is the *strings*, the config blob, and any datasheet — still read those
before the disassembler (Volume 201). Source-available fork? Upstream becomes a powerful
readable layer for the unchanged parts — but cite the upstream line, never claim you
derived it (Chapter 1, anti-fabrication rule #4). Obfuscated scripts? Deobfuscate the
script layer first; it is *still* easier than the native payload.

---

## 9. Pitfalls

- **Opening the disassembler first.** The headline mistake. Symptom: hours lost recovering
  a constant or a name that was sitting in a config file or an older `.py`. Fix: before any
  binary tool, exhaust the readable layer — config, loaders, object graph, old version.
- **Trusting the file's *prose* over its *code*.** `prtouch.py`'s header comment says
  "button detection and callbacks"; the code is a load-cell bed probe. Stale comments and
  forked boilerplate lie; the code does not. Symptom: a wrong mental model seeded by a
  comment. Fix: read the code; treat comments as weak hints only.
- **Misreading the algorithm shape — "it's a linear interpolation."** `_cal_min_z` *does*
  end with a linear `_get_linear2` call, so a fast skim reads "linear interp." But the
  contact detector is the **atan de-rotation + argmin** block before it; the linear step is
  only the tick→Z unit conversion. The deliverable had to *correct* exactly this — the
  "earlier `_get_linear2` analogy" for `get_bst_time` was wrong
  (`deliverables/prtouch_v3.md:652-654`). Fix: read the whole function for which step
  produces the *decision* (the `out_index`/argmin), not just the last arithmetic line.
- **Polishing notes into a deliverable too early.** At this stage every reading is a
  *hypothesis* (class ③ only). Promoting it to a deliverable freezes guesses as facts and
  invites the load-bearing-error failure from Chapter 1. Fix: keep it in
  `scratch/<subsystem>_python_notes.md`; promote only after a second source agrees.
- **Counting the readable layer as two sources.** The config schema and the object graph
  both come from the same `prtouch.py` — that is **one** source (class ③), not two. It maps
  the binary; it does not *confirm* the binary. Fix: treat the host read as the map you
  carry into class-① (decomp) and class-② (strings) work; confirmation needs a *different*
  class (Chapter 1, §2).
- **Assuming the readable version and the compiled version are identical.** v1 `prtouch.py`
  is the *ancestor* of v3, not v3. v3 added apax, a hardware swap-pin, and extra filtering
  (`deliverables/prtouch_v3.md:622-631`); the contact pipeline gained a min-filter and a
  trimmed-mean baseline (§6). Fix: use the old version for *shape*, expect *additions*, and
  verify the deltas against the binary.

---

## 10. Exercise

Use only `rootfs/usr/share/klipper/klippy/extras/prtouch.py`. **Do not run anything; do not
open a disassembler.** This is a pure readable-layer drill.

1. **Draw the object graph.** From `PRTouchOBJ.__init__` and `find_objs` (`:77-103`),
   reproduce the diagram in §7: every `lookup_object`/derived edge, annotated with its line
   number. Confirm you found all of them (there are ten edges, plus the two derived ones,
   `self.mcu = self.hx711s.mcu` and `kin = toolhead.get_kinematics()`).
2. **Build the config dictionary.** From `PRTouchCFG.__init__` (`:14-61`), list every
   config key with its accessor type and default. Flag the **three** keys whose default is
   computed from another key (answer: `clr_noz_len_x`'s `minval`, `dead_zone_bef_g28`,
   `g28_sta0_min_hold` — find the lines). These dependencies are real algorithm facts.
3. **State what `_cal_min_z` computes, in two sentences, without running anything.** Locate
   it (`:583`). Name (a) the **physical quantity** it produces and where it stores it, and
   (b) the **two input streams** and **which helper object supplies each**. *(Check
   yourself against §6: the contact Z in mm → `self.val.out_val_mm`; force waveform from
   `hx711s`, position-vs-time from `dirzctl`.)* Then, in one more sentence, name the step
   that actually *detects* contact (not the linear step) — and explain why calling it a
   "linear interpolation" is the §9 pitfall.
4. **Predict three search terms for the binary.** From your config dictionary, pick three
   keys you expect to survive into the compiled v3 `.so` as string literals. (You can later
   check yourself against RE 301: `cmd_NOZZLE_CLEAR`, `pres_cfg_regs`,
   `high_low_temp_leveling`, and `mesh_min` are all recovered there —
   `course/RE-301-compiled-protections/03_name-recovery.md:304-306,152-156`.)

> **Checkpoint.** You can now take an unfamiliar subsystem and, *before* touching a
> disassembler, extract from its readable layer (1) the full config/data dictionary, (2)
> the object graph with annotated edges, and (3) the shape of the core algorithm and which
> streams feed it — i.e. the map you carry into every later volume. You've seen that map
> pay off concretely: the algorithm you read in 27 lines of v1 Python is the same one
> hidden in 10,144 lines of v3 Cython. Next chapter: finding the *public surface* — turning
> those `register_command` lines into the complete gcode/command attack surface.
