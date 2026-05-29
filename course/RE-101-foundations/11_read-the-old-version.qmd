# RE 101 · Chapter 11 — Read the Old Version: The Protection Split as a Rosetta Stone

> **Objective.** After this chapter you can exploit a vendor's habit of shipping
> *multiple generations of the same subsystem side by side* in one image. You will be
> able to (a) identify the lineage, (b) classify each generation's loader by how readable
> it is — plain source, a selector, or a thin shim to native code — (c) confirm which
> generation is *actually active* on your unit, and (d) mine the most-readable sibling as
> a **Rosetta Stone** for the structure of the opaque one. The command names, config
> keys, and object graph carry forward across generations, so the plain-Python old
> version tells you what the compiled new version is probably doing — a hypothesis you
> then hand to the later volumes to confirm on the binary.

---

## 1. Concept — generations leak through their loaders

The source note `course/03_python_host_side.md` stated the cardinal rule — **read the host
side first** — because the readable layer (Klipper's `klippy/extras/` Python) hands you the
public surface and the host↔MCU vocabulary for free, *before* you ever open a disassembler
(the rule deepened in Ch. 6). This chapter is the sharpest special case of that rule.

Here is the failure mode it defends against. You open the image, you find the subsystem
you care about, and it's a stripped, position-independent `.so` — every function is
`FUN_0001a2c4`, every global is `DAT_0014df9c`. That is the wall RE 301 spends a whole
volume scaling. But before you climb it, ask a cheaper question:

> **Did the vendor ship an *older* version of this exact subsystem in the same image —
> and is it less protected?**

Vendors do this constantly. They carry a "legacy" path for older hardware in the same
firmware build. They keep a versioned module (`foo`, `foo_v2`, `foo_v3`) so one image
boots a whole product line. They leave a debug build, a reference implementation, or a
fallback in the tree because deleting it is risk and keeping it is free. And the older
generations are *frequently* the readable ones — the new hotness gets compiled and
stripped to protect the current product's secret sauce, while the three-year-old version
nobody's protecting anymore sits right next to it in plain source.

The lever is **continuity**. A `_v3` module is not a rewrite from a blank page; it is the
`_v2` module with the algorithm moved, hardware swapped, and a few features added. So the
*names survive the generations*:

- **Command names** — `NOZZLE_CLEAR` is `NOZZLE_CLEAR` in v1 and in v3.
- **Config keys** — the parameters the user sets carry forward (often verbatim).
- **The object graph** — what talks to what (`toolhead`, `dirzctl`, the probe object).
- **The overall flow** — home, clear nozzle, probe, build mesh — the *shape* persists
  even when the implementation moves from host to MCU.

Read the readable sibling and you recover all of that *as plain text*. Then, when you do
climb the wall in RE 301, you are not decoding `FUN_00041f84` cold — you are *matching* it
against a structure you already understand. The old version is a Rosetta Stone: a known
text beside an unknown one, sharing enough vocabulary that the known decodes the unknown.

Three disciplines make this trick honest rather than wishful:

1. **Identify the lineage** — find *all* the generations, don't stop at the first hit.
2. **Confirm which one is active** — mining the wrong sibling wastes the whole effort.
3. **Keep the carry-forward as HYPOTHESIS** — "v1 does X, so v3 *probably* does X" is one
   source (the old code) for a claim about a *different* artifact (the new binary). Per
   the two-source rule of Chapter 1, that is a HYPOTHESIS until the binary confirms it.

> **A caution this chapter will earn the hard way (§4).** "Less protected" is a tendency,
> not a law. On *this* target the older generation's *loader* is readable plain Python —
> but two of the three generations dispatch into compiled `.so` wrappers anyway. The
> Rosetta Stone here is one specific file (`prtouch.py`), not "everything older." You
> have to look, not assume.

---

## 2. The three loaders, side by side

The K2 Plus ships **three generations** of Creality's `prtouch` load-cell bed-probe
subsystem in one image, in `rootfs/usr/share/klipper/klippy/extras/`. This is the same
nine-file family triaged by type in Ch. 5 §2; here we re-list it to read the *sizes* as
the first signal of the protection split — note them, since they classify the loaders:

```text
$ ls -la rootfs/usr/share/klipper/klippy/extras/ | grep -i prtouch
-rw-r--r-- 1 ... ...   46664 Dec 10 19:08 prtouch.py
-rw-r--r-- 1 ... ...   31110 Dec 10 19:08 prtouch.pyc
-rw-r--r-- 1 ... ... 1097640 Dec 10 19:08 prtouch_v1_wrapper.cpython-39.so
-rw-r--r-- 1 ... ...    1336 Dec 10 19:08 prtouch_v2.py
-rw-r--r-- 1 ... ...     581 Dec 10 19:08 prtouch_v2.pyc
-rw-r--r-- 1 ... ... 1069428 Dec 10 19:08 prtouch_v2_wrapper.cpython-39.so
-rw-r--r-- 1 ... ...     631 Dec 10 19:08 prtouch_v3.py
-rw-r--r-- 1 ... ...     466 Dec 10 19:08 prtouch_v3.pyc
-rw-r--r-- 1 ... ... 1298608 Dec 10 19:08 prtouch_v3_wrapper.cpython-39.so
```

Three `.py` loaders (`prtouch.py`, `prtouch_v2.py`, `prtouch_v3.py`) and three native
`*_wrapper.cpython-39.so`. The sizes already tell a story: `prtouch.py` is **46 KB** of
text; `prtouch_v2.py` and `prtouch_v3.py` are **~1 KB and ~600 bytes** — they are too
small to *contain* an algorithm. And the three `.so` are **~1 MB each**. Now read the
three loaders in full and classify each by readability. They are short; read them whole.

### 2a. v1 — `prtouch.py` — plain readable Python (the Rosetta Stone)

This is the **818-line** module (`wc -l` → `818 prtouch.py`). Its header and imports,
verbatim, `rootfs/usr/share/klipper/klippy/extras/prtouch.py:1-12`:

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

Stop on what this *is*. Plain Python — `import logging`, `import math`, `import random`,
`import socket`. That import list alone is a gift: `math` says there is real arithmetic
*in this file* (we'll find the contact math in §3a); `socket` says there is UDP
debug-streaming here in source; `mcu` says it talks to the chip directly from readable
host code. Nothing is hidden. This is the most-readable generation, and it is **818 lines
of it**. This file is the Rosetta Stone — everything later in the chapter mines it.

### 2b. v2 — `prtouch_v2.py` — the selector (readable dispatch, compiled targets)

`prtouch_v2.py` is **26 lines**. Here it is in full,
`rootfs/usr/share/klipper/klippy/extras/prtouch_v2.py:1-27`:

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


# /home/cc/moonraker-env/bin/python3.10 /home/cc/moonraker/moonraker/moonraker.py -d /home/cc/printer_data
# sudo service klipper stop
# /home/cc/klippy-env/bin/python3.10 /home/cc/klipper/klippy/klippy.py /home/cc/printer_data/config/printer.cfg -a /home/cc/printer_data/comms/klippy.sock -l /home/cc/printer_data/logs/klippy.log

# ./micropython /home/cc/klipper/klippy/klippy.py /home/cc/printer_data/config/printer.cfg -a /home/cc/printer_data/comms/klippy.sock -l /home/cc/printer_data/logs/klippy.log

# /home/cc/klippy-env/bin/python3.10 /home/cc/micropython_test/klipper/klippy/klippy.py /home/cc/printer_data/config/printer.cfg -a /home/cc/printer_data/comms/klippy.sock -l /home/cc/printer_data/logs/klippy.log
```

This is a **generation selector**, and it is the most instructive of the three. The
`load_config` function reads a config integer `pr_version` (`config.getint('pr_version',
default=1, …)`) and *dispatches*: `pr_version == 2` instantiates `prtouch_v2_wrapper`,
`pr_version == 1` instantiates `prtouch_v1_wrapper`. One file, two generations, switched
by a config key. **The vendor's own code is telling you the lineage exists** — you don't
have to infer it.

Two more things to harvest from this 26-line file before moving on:

- **The leftover dev-path comments (`:20-26`).** Those commented-out shell lines —
  `/home/cc/klippy-env/bin/python3.10 … klippy.py …`, a `sudo service klipper stop`, a
  `./micropython …` invocation — are a developer's scratch notes left in the shipped
  image. They are *free intelligence*: the developer's username (`cc`), the host layout
  (`/home/cc/printer_data/...`), the interpreter (`python3.10` on the dev box), and the
  fact that they experimented with a `micropython` build. None of it is load-bearing for
  the algorithm, but it is exactly the kind of un-scrubbed artifact a triage pass should
  log — it tells you *who* and *how*, and it confirms you're reading genuine vendor source
  and not a community re-host.
- **The selection targets are themselves compiled.** This is the §1 caution made
  concrete. `prtouch_v2.py` *selects between* `prtouch_v1_wrapper` and
  `prtouch_v2_wrapper` — and from the §2 listing, both of those are
  `*.cpython-39.so` (1,097,640 and 1,069,428 bytes), **not** `.py`. So the v2 *loader* is
  readable, but the implementations it dispatches to are native and stripped. Do not
  conflate "the loader is plain text" with "the generation is readable."

### 2c. v3 — `prtouch_v3.py` — the thin shim to native code (the protected target)

`prtouch_v3.py` is the **18-line** shim (631 bytes on disk; last content at line 17, file
ends at line 19 with the trailing `return`) — the same shim read in full in Ch. 3 §4a,
shown again here because classifying the v3 loader is this section's job
(`rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19`):

```python
# prtouch support
#
# Copyright (C) 2018-9999  Creality <wangyulong878@sina.com>
#
# This file may be distributed under the terms of the GNU GPLv3 license.


# PROBE PROBE_SPEED=5 LIFT_SPEED=5 SAMPLES=5 SAMPLE_RETRACT_DIST=3 SAMPLES_RESULT='median'
# SET_KINEMATIC_POSITION X=359 Y=-10

from . import prtouch_v3_wrapper
from . import probe as probes

def load_config(config):
    prtouch = prtouch_v3_wrapper.PRTouchEndstopWrapper(config)
    config.get_printer().add_object('axis_twist_compensation', prtouch)
    config.get_printer().add_object('probe', probes.PrinterProbe(config, prtouch))
    return prtouch
```

This is a **shim**. It does exactly three things: `import prtouch_v3_wrapper`, instantiate
its `PRTouchEndstopWrapper`, and register that object as both `probe` and
`axis_twist_compensation`. There is **no algorithm here** — no `math`, no probe loop, no
contact detection. All of that lives in `prtouch_v3_wrapper.cpython-39.so`. Confirm what
that file is:

```text
$ file rootfs/usr/share/klipper/klippy/extras/prtouch_v3_wrapper.cpython-39.so
... ELF 32-bit LSB shared object, ARM, EABI5 version 1 (SYSV), dynamically linked, stripped
```

**Stripped.** That word is the whole reason this chapter exists. The deliverable records
the same characterization: v3's host entry is a *"631-byte shim"* and *"All real host
logic is in `prtouch_v3_wrapper.cpython-39.so` (Cython, **stripped** ARM ELF)"*
(`deliverables/prtouch_v3.md:37`, `:40`). The 18 readable lines you just read are the
*only* readable part of the v3 host side. Everything else is the wall.

A small dating detail worth noticing: v3's copyright reads `2018-9999` (`prtouch_v3.py:3`)
versus v1's `2022-12-09` and v2's `2018-2021`. The `9999` sentinel is the vendor flagging
this as the *current, open-ended* generation — another small confirmation of which one is
the live target.

### 2d. The classification, and why it matters

| Gen | Loader | Lines | Loader readability | Implementation |
|---|---|---|---|---|
| **v1** | `prtouch.py` | 818 | **plain Python** — schema + math + commands all here | in-file (readable) |
| **v2** | `prtouch_v2.py` | 26 | **selector** — `pr_version` switch (readable) | `prtouch_v1_wrapper` / `prtouch_v2_wrapper` `.so` |
| **v3** | `prtouch_v3.py` | 18 | **shim** — instantiate + register (readable) | `prtouch_v3_wrapper.cpython-39.so` (stripped) |

The thing to internalize: **v1 is the only generation whose *implementation* is readable
plain text.** v2's loader is readable but it dispatches into native wrappers; v3's loader
is a near-empty shim to a stripped `.so`. So the Rosetta Stone is specifically
`prtouch.py` — 818 lines carrying the full config schema, the contact math, and every
command — and the target it decodes is `prtouch_v3_wrapper.cpython-39.so`. The source
notes stated the trick in one paragraph; here it is verbatim,
`course/03_python_host_side.md:42-46`:

```text
Creality shipped **three** generations side by side: `prtouch.py` (v1),
`prtouch_v2.py`, and `prtouch_v3.py`. v1/v2 are **readable Python**. v3's logic is
compiled. The older readable versions are a Rosetta Stone — the command names,
config keys, and overall flow carry forward, so v1's plain Python tells you what
v3's `.so` is probably doing. Always check for an older, less-protected sibling.
```

(The precise nuance §2b/§2c just established — that the v1/v2 *loaders* are readable but
their *wrappers* are compiled — refines this without contradicting it: the readable
*logic* is in `prtouch.py`. That refinement is exactly the kind of thing a triage pass
should write down, not gloss over.)

---

## 3. The carry-forward, proven: `NOZZLE_CLEAR` exists in both v1 (readable) and v3 (compiled)

The Rosetta Stone only works if a name in the readable text *also appears* in the opaque
binary. Here is one proven end to end.

### 3a. In v1 — `NOZZLE_CLEAR` is a fully readable command

`prtouch.py` registers the gcode command at line 115. Here is the registration block in
context, `rootfs/usr/share/klipper/klippy/extras/prtouch.py:113-117`:

```python
        self.obj.gcode.register_command('PRTOUCH_TEST', self.cmd_PRTOUCH_TEST, desc=self.cmd_PRTOUCH_TEST_help)
        self.obj.gcode.register_command('PRTOUCH_READY', self.cmd_PRTOUCH_READY, desc=self.cmd_PRTOUCH_READY_help)
        self.obj.gcode.register_command('NOZZLE_CLEAR', self.cmd_NOZZLE_CLEAR, desc=self.cmd_NOZZLE_CLEAR_help)
        self.obj.gcode.register_command('CHECK_BED_MESH', self.cmd_CHECK_BED_MESH, desc=self.cmd_CHECK_BED_MESH_help)
        self.obj.gcode.register_command('MEASURE_GAP_TEST', self.cmd_MEASURE_GAP_TEST, desc=self.cmd_MEASURE_GAP_TEST_help)
```

That is the *public surface* trick from Chapter 7 (`gcode.register_command(...)` is the
idiom, detailed in Ch. 7 and Ch. 8). The command's handler is a few hundred lines down,
`rootfs/usr/share/klipper/klippy/extras/prtouch.py:793-800`:

```python
    cmd_NOZZLE_CLEAR_help = "Clear the nozzle on bed."
    def cmd_NOZZLE_CLEAR(self, gcmd):
        hot_min_temp = gcmd.get_float('HOT_MIN_TEMP', self.cfg.hot_min_temp)
        hot_max_temp = gcmd.get_float('HOT_MAX_TEMP', self.cfg.hot_max_temp)
        bed_max_temp = gcmd.get_float('BED_MAX_TEMP', self.cfg.bed_max_temp)
        min_hold = gcmd.get_int('MIN_HOLD', self.cfg.min_hold)
        max_hold = gcmd.get_int('MAX_HOLD', self.cfg.max_hold)
        self.clear_nozzle(hot_min_temp, hot_max_temp, bed_max_temp, min_hold, max_hold)
```

So in plain text we learn: `NOZZLE_CLEAR` parses five gcode params (`HOT_MIN_TEMP`,
`HOT_MAX_TEMP`, `BED_MAX_TEMP`, `MIN_HOLD`, `MAX_HOLD`), each defaulting to a config value,
then delegates to `clear_nozzle(...)`. And `clear_nozzle` is *right there too*,
`rootfs/usr/share/klipper/klippy/extras/prtouch.py:353-378` (shown with its lead-in; the
body is the actual routine):

```python
    def clear_nozzle(self, hot_min_temp, hot_max_temp, bed_max_temp, min_hold, max_hold):
        min_x, min_y = self.cfg.clr_noz_start_x, self.cfg.clr_noz_start_y
        max_x, max_y = self.cfg.clr_noz_start_x + self.cfg.clr_noz_len_x, self.cfg.clr_noz_start_y + self.cfg.clr_noz_len_y
        self._set_bed_temps(temp=bed_max_temp, wait=False)
        self._set_hot_temps(temp=hot_min_temp, fan_spd=0, wait=False, err=10)
        self._ck_g28ed(False)
        random.seed(time.time())  
        cur_pos = self.obj.toolhead.get_position()
        src_pos = [min_x + random.uniform(0, self.cfg.clr_noz_len_x - self.cfg.pa_clr_dis_mm - 5), 
                   min_y + random.uniform(0, self.cfg.clr_noz_len_y), self.cfg.bed_max_err + 1, cur_pos[3]]
        end_pos = [src_pos[0] + self.cfg.pa_clr_dis_mm, src_pos[1], src_pos[2], src_pos[3]]
        self._set_hot_temps(temp=hot_min_temp, fan_spd=0, wait=True, err=10)   
        src_pos[2] = self._probe_times(3, [src_pos[0] - 5, src_pos[1], src_pos[2]], self.cfg.g29_speed, 10, 0.2, min_hold * 2, max_hold)
        self._set_hot_temps(temp=hot_min_temp + 40, fan_spd=0, wait=False, err=10)
        end_pos[2] = self._probe_times(3, [end_pos[0] - 5, end_pos[1], end_pos[2]], self.cfg.g29_speed, 10, 0.2, min_hold * 2, max_hold)     
        self._move(src_pos[:2] + [self.cfg.bed_max_err + 1], self.cfg.g29_xy_speed) 
        self._move(src_pos[:2] + [src_pos[2] + 0.2], self.cfg.g29_rdy_speed) 
        self._set_hot_temps(temp=hot_max_temp, fan_spd=0, wait=True, err=10)
        self._set_hot_temps(temp=hot_min_temp, fan_spd=0, wait=False)
        self._move(end_pos[:2] + [end_pos[2] + self.cfg.pa_clr_down_mm], self.cfg.g29_speed)
        self._set_hot_temps(temp=hot_min_temp, fan_spd=255, wait=True, err=5)
        self._move([end_pos[0] + 10, end_pos[1], end_pos[2] + 10], self.cfg.g29_speed)
        self._set_hot_temps(temp=hot_min_temp, fan_spd=0, wait=False) 
        self._set_bed_temps(temp=bed_max_temp, wait=True, err=5)

        self._move(self.val.home_xy + [10], self.cfg.g29_xy_speed)
        # self.obj.gcode.run_script_from_command('G28 Z')
        pass
```

Read it as prose and the *behavior* falls out plainly: set the bed to `bed_max_temp` and
the hotend to `hot_min_temp` (don't wait); confirm homing (`_ck_g28ed`); pick a
**randomized** start point inside the cleaning rectangle (`random.uniform(...)` seeded by
`time.time()`) so you don't wear a groove in one spot; probe down at two points
(`_probe_times(3, …)`) to find the bed; heat the nozzle hot (`hot_max_temp`) to ooze,
drag it `pa_clr_dis_mm` across the bed pressing `pa_clr_down_mm` into it, blast the part
fan (`fan_spd=255`) to freeze the ooze, lift, and return home. That is a *nozzle-wipe
routine*, in full, readable source. **This is what the Rosetta Stone gives you for free:**
the complete semantics of `NOZZLE_CLEAR`, with no disassembly.

### 3b. In v3 — `cmd_NOZZLE_CLEAR` survives only as a string literal

Now the opaque side. The v3 logic is the stripped `.so`. But — as RE 301's name-recovery
chapter shows in depth — a Cython `.so` is *forced* to keep its identifiers in an interned
string table, and we have already extracted that table to a TSV. Grep it for the same
name (`evidence/2026-05-27_prtouch_v3_so_strtab.tsv`):

```text
$ grep -i NOZZLE_CLEAR evidence/2026-05-27_prtouch_v3_so_strtab.tsv
0x0015df9c  0x0014df9c  0x0012d348  39  PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR
0x0015d808  0x0014d808  0x0012f745  17  cmd_NOZZLE_CLEAR
0x0015df94  0x0014df94  0x0012ee93  22  cmd_NOZZLE_CLEAR_help
```

There it is. The v3 binary contains the bare names `cmd_NOZZLE_CLEAR` (slot
`0x0015d808` / ELF `0x0014d808`), its `cmd_NOZZLE_CLEAR_help` doc-string handle, and the
fully-qualified `PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR`. But **only the names** — the
columns give an address and a length and a string, *not a line of logic*. The v3 binary
will not tell you that `NOZZLE_CLEAR` parses five params, randomizes a start point, probes
twice, and drags the nozzle. The *names* carried forward; the *meaning* was compiled away.

### 3c. The Rosetta read

Stack §3a and §3b and you have the technique's payoff in one stroke:

> **HYPOTHESIS (carry-forward from v1):** `prtouch_v3_wrapper.PRTouchEndstopWrapper.
> cmd_NOZZLE_CLEAR` — present in the v3 `.so` only as the name-only string literal at slot
> `0x0014d808` (`evidence/2026-05-27_prtouch_v3_so_strtab.tsv:525`) — performs the same
> nozzle-wipe behavior the *readable* v1 `cmd_NOZZLE_CLEAR` /`clear_nozzle` spells out in
> source (`rootfs/.../prtouch.py:794` and `:353`): parse `HOT_MIN_TEMP`/`HOT_MAX_TEMP`/
> `BED_MAX_TEMP`/`MIN_HOLD`/`MAX_HOLD`, randomize a start point in the cleaning rectangle,
> probe two points, heat-and-drag the nozzle, fan-cool, lift, return home.

Read the label out loud: this is **one source** (the v1 readable code) speaking about a
**different artifact** (the v3 binary). By Chapter 1's two-source rule it is a HYPOTHESIS,
not a fact — and the confirming second source is exactly what RE 301 (recover the v3
method's body from the `.so`) and RE 401 (read that body's giant decompiled function)
deliver. The Rosetta Stone gives you the *answer key*; the binary still has to be made to
agree with it. What the old version saves you is the *cold start*: when you finally open
`cmd_NOZZLE_CLEAR`'s decompiled body, you are checking a detailed hypothesis, not staring
at `FUN_` blind.

> **A second, deeper carry-forward, for completeness.** The contact math is the same
> story. v1's `_cal_min_z` (`rootfs/.../prtouch.py:583`) does the actual touch-detection
> arithmetic in readable Python — including a trig *de-rotation* of the sample curve
> (`angle = math.atan(...)`, `sin_angle = math.sin(-angle)`, then
> `vals_p[i] = (i - 0) * sin_angle + (vals_p[i] - 0) * cos_angle + 0`, picking the index
> of the minimum) at `:598-603`. The deliverable identifies the v3 MCU routine as the
> *"replacement for v1's host-side `_cal_min_z` (`[PY] prtouch.py:583`), removing the host
> from the loop"* (`deliverables/prtouch_v3.md:283`). v3 moved that math from readable
> host Python down onto the MCU and the `.so` — but v1 still spells out *what the math is*.
> (That de-rotation, recovered the hard way from the compiled side, is one of Chapter 1's
> five receipts: a routine first mis-summarized as "linear interpolation" turned out to be
> a "trigonometric de-rotation + arg-min" — exactly the v1 math above. The readable v1
> would have warned you.)

---

## 4. Confirm which generation is *active* — mine the right Rosetta Stone

Here is the step beginners skip, and it is the one that decides whether the whole effort
is aimed at the right target. The image ships **all three** generations; only one runs on
your unit. Mining v1 to understand v3 is correct only if **v3 is the active generation**.
If you'd mined v1 to understand a unit that actually boots v2, you'd be reading the wrong
Rosetta Stone for the wrong target.

Klipper selects a module by what the active `printer.cfg` `[section]` names. So grep the
shipped configs for which `prtouch` section each board profile loads:

```text
$ grep -rin 'prtouch_v3\|prtouch_v2\|pr_version' rootfs/usr/share/klipper/config/
rootfs/.../config/F008/printer.cfg:303:[prtouch_v3]
rootfs/.../config/F008_CR0CN240319C13/printer.cfg:324:[prtouch_v3]
rootfs/.../config/GS_03_CR0CN240319C13/printer.cfg:324:[prtouch_v3]
...
rootfs/.../config/K1C_CR4CU220812S12/printer.cfg:294:[prtouch_v2]  # K1
rootfs/.../config/K1C_CR4CU220812S12/printer.cfg:295:pr_version: 1
rootfs/.../config/K1_MAX_CR4CU220812S12/printer.cfg:298:[prtouch_v2]
rootfs/.../config/K1_MAX_CR4CU220812S12/printer.cfg:299:pr_version: 2
rootfs/.../config/GS_01_CR4CU220812S12/printer.cfg:298:[prtouch_v2]
rootfs/.../config/GS_01_CR4CU220812S12/printer.cfg:299:pr_version: 2
```

The pattern is unmistakable and it is the §2b selector *in the wild*:

- The **K1-family** profiles (`K1C_…`, `K1_MAX_…`, `GS_01_…`) load `[prtouch_v2]` and set
  `pr_version: 1` or `2` — i.e. they go through the v2 *selector*, which then dispatches to
  the v1 or v2 wrapper. That is exactly the `if pr_version == 2: … prtouch_v2_wrapper …`
  switch from `prtouch_v2.py:12-15`, fed by these config lines.
- The **K2-Plus-family / current** profiles (`F008…`, `GS_03_…`, `F012…`, `F021…`,
  `F025…`, `F037…`) load `[prtouch_v3]` directly — no `pr_version` key, because v3's
  shim doesn't have a selector.

Now pin *our* unit. The active K2 Plus profile is F008, and its `printer.cfg` loads
`[prtouch_v3]`, `rootfs/usr/share/klipper/config/F008/printer.cfg:303-309`:

```text
[prtouch_v3]
z_offset: 0
speed: 5
samples: 1
samples_result: average
samples_tolerance_retries: 5
samples_tolerance: 0.5
```

That is the confirmation: **the active generation on the K2 Plus is v3.** So v3's
`prtouch_v3_wrapper.cpython-39.so` is the *correct target*, and v1's `prtouch.py` is the
*correct Rosetta Stone* — the readable generation sharing v3's command names, config keys,
and flow. The deliverable records the same fact independently — v3's host entry is loaded
*"when `[prtouch_v3]` is present in `[CFG]`"* (`deliverables/prtouch_v3.md:39`), and the
Evidence key tags v1 `prtouch.py` as `[PY] = readable v1 host` precisely *because* it is
the reference (`deliverables/prtouch_v3.md:23`). Two independent sources (the shipped
config section + the deliverable's own framing) agree that v3 is active — so by Chapter
1's rule, "v3 is the target" is itself CONFIRMED, not a guess.

> The config grep also doubles as a free lineage map for the *whole product line*: K1 →
> v1/v2 (via the selector), K2 Plus / newer boards → v3. If you ever needed to understand
> the v2 wrapper instead, you now know which units to pull configs from and which Rosetta
> Stone (the v2 selector + whatever readable v2 source exists) to reach for.

---

## 5. Diagram — three lanes, identifiers carrying forward

```{mermaid}
flowchart LR
  subgraph V1["v1 — prtouch.py (818 lines, PLAIN PYTHON)"]
    direction TB
    V1S["config schema<br/>(PRTouchCFG: clr_noz_*, hot_*_temp, …)"]
    V1C["commands<br/>register_command('NOZZLE_CLEAR', …) :115"]
    V1M["contact math<br/>_cal_min_z :583 (trig de-rotation + arg-min)<br/>clear_nozzle :353 (probe + heat-drag + fan)"]
  end

  subgraph V2["v2 — prtouch_v2.py (26 lines, SELECTOR)"]
    direction TB
    V2SW["load_config: getint('pr_version')<br/>== 1 → prtouch_v1_wrapper.so<br/>== 2 → prtouch_v2_wrapper.so"]
  end

  subgraph V3["v3 — prtouch_v3.py (18 lines, SHIM)"]
    direction TB
    V3SH["load_config: instantiate<br/>prtouch_v3_wrapper.PRTouchEndstopWrapper<br/>register as probe + axis_twist_compensation"]
    V3SO["prtouch_v3_wrapper.cpython-39.so<br/>(ARM ELF, STRIPPED — logic hidden)<br/>names survive: cmd_NOZZLE_CLEAR @0x0014d808"]
    V3SH --> V3SO
  end

  V1C  ==>|"command name carries forward<br/>(NOZZLE_CLEAR → cmd_NOZZLE_CLEAR string)"| V3SO
  V1S  ==>|"config keys carry forward"| V3SO
  V1M  ==>|"behavior/flow carries forward<br/>(host math → MCU/.so)"| V3SO

  V1 -. "USE v1 TO READ v3<br/>(Rosetta Stone)" .-> V3SO

  CFG["F008/printer.cfg:303 → [prtouch_v3]<br/>(active generation = v3)"]
  CFG ==>|"confirms which Rosetta Stone<br/>decodes which target"| V3

  classDef readable fill:#e8f5e9,stroke:#2e7d32;
  classDef opaque fill:#ffebee,stroke:#c62828;
  class V1S,V1C,V1M,V2SW,V3SH readable;
  class V3SO opaque;
```

The three lanes are the three generations; green is readable, red is the stripped wall.
The thick horizontal arrows are the carry-forward — the command names, config keys, and
behavior flowing from readable v1 into the opaque v3 `.so`. The dotted "USE v1 TO READ v3"
edge is the entire chapter. And the bottom edge is §4: the active config (`[prtouch_v3]`)
is what tells you v3 is the lane to aim at, so you mine the *right* Rosetta Stone.

---

## 6. Recreate-anywhere recipe

The target was Klipper Python; the move is universal — it works on any product line with a
versioned module, a `legacy` fallback path, or a debug build left in the tree.

1. **Enumerate the generations.** In the unpacked image, list every file whose name shares
   a stem with your subsystem: `ls -la | grep -i <subsystem>`, then widen to `_v2`,
   `_v3`, `_legacy`, `_old`, `_compat`, `_debug`, `.bak`. Don't stop at the first match —
   vendors ship the whole family. (Here: three `prtouch*.py` loaders + three
   `*_wrapper.cpython-39.so`.)
2. **Classify each loader/entry by readability.** For each, ask: is it *plain source*
   (read it), a *selector* (it switches between implementations — harvest the switch key),
   or a *shim* (it just instantiates a native blob — note the blob)? Use `file` on every
   binary to get the truth (`ELF … stripped` vs text vs `.pyc`). File *size* is the
   first-pass tell: a ~600-byte loader cannot hold an algorithm; a 46-KB one can.
3. **Find the readable sibling and read it whole.** The generation whose *implementation*
   (not just its loader) is plain text is your Rosetta Stone. Map its public surface
   (commands, config schema) and its core algorithms in source. This is the cheap win.
4. **Confirm which generation is ACTIVE.** Find what selects the implementation at runtime
   — a config key (`pr_version`), a config `[section]` name, a feature flag, an
   `#ifdef`/build define, a registry value, a plugin manifest. Grep the shipped configs /
   manifests. Mining the wrong sibling is the expensive mistake; this step prevents it.
5. **Confirm the carry-forward by name.** Take a name from the readable sibling (a command,
   a config key, a function) and find it in the opaque target — in its symbol table, its
   strings, its interned-name table (Cython `__pyx_string_tab`, Go `pclntab`, .NET
   `#Strings`), or its imports. A shared name is the Rosetta Stone's first letter.
6. **Write the carry-forward as HYPOTHESIS.** "Readable-gen does X (cite the source line),
   so opaque-gen *probably* does X (cite the surviving name/string)." Label it HYPOTHESIS —
   it's one source about a different artifact — and name the later step that confirms it on
   the binary.

**What changes off-target.** *Not* Python? The selector might be a C `switch` on a
version byte, a `dlopen` of `libfoo.so.2` vs `.so.3`, a registry/plist key, or a build
`#ifdef LEGACY`. *No older sibling in this image?* Look in an *earlier firmware release*
of the same product (vendors keep them downloadable) — the old version need not be in the
*same* image, just *somewhere readable*. *Game/app?* The "old version" is often an earlier
patch on disk, a leftover demo/trial build, or the unobfuscated mod-SDK headers. *The
readable sibling is itself partly compiled?* (As here — v2's *wrappers* are `.so`.) Use
whichever generation's *implementation* is genuinely plain text; the readability of the
*loader* is not the readability of the *logic*.

---

## 7. Pitfalls

- **Assuming "older = readable" without checking.** The tendency is real; the guarantee is
  not. On this target v2's *loader* is readable plain Python but the wrappers it selects
  (`prtouch_v1_wrapper`, `prtouch_v2_wrapper`) are 1-MB stripped `.so` (§2b). Symptom: you
  declare "the v2 generation is my Rosetta Stone," open the wrapper, and hit a wall.
  Fix: `file` *every* candidate; the Rosetta Stone is the one whose *implementation* is
  text (here, only `prtouch.py`).
- **Mining the wrong (inactive) generation.** The image has all three; your unit runs one.
  Symptom: you reconstruct a beautiful model from v1 and it doesn't match the device's
  behavior — because the device runs v2, or a config key changed the dispatch. Fix: do §4
  *first* — grep the active `printer.cfg` for the `[section]` / selector key and pin the
  live generation before investing in any sibling.
- **Promoting the carry-forward to a fact.** "v1 does X, so v3 does X" *feels* like a fact
  because v1's code is right there in plain text. It is one source about a *different*
  binary. Symptom: a confident claim about v3's behavior citing only `prtouch.py`. Fix:
  label it HYPOTHESIS and name the binary-side confirmation (the surviving string is
  *existence* evidence, not *behavior* evidence).
- **Treating a surviving string as surviving logic.** §3b's TSV proves the *name*
  `cmd_NOZZLE_CLEAR` is in the v3 `.so`. It does **not** prove the v3 body does what v1's
  body does — only that the method exists by that name. Symptom: pasting the v1 algorithm
  into a v3 deliverable as if read from the `.so`. Fix: keep the name (existence) and the
  behavior (hypothesis-from-v1) as separate, separately-cited claims.
- **Ignoring the leftover dev notes.** The commented dev paths in `prtouch_v2.py:20-26`
  (and the `2018-9999` sentinel in `prtouch_v3.py:3`) are free intelligence about who
  built this and which generation is current. Symptom: deleting them as "noise." Fix: log
  un-scrubbed artifacts — usernames, host paths, dates, sentinels — during triage.

---

## 8. Exercise

Use only files already in this repo; do not flash or command the device.

1. **List and classify the three generations.** Run `ls -la
   rootfs/usr/share/klipper/klippy/extras/ | grep -i prtouch` and `file` each `.so`. For
   each of `prtouch.py`, `prtouch_v2.py`, `prtouch_v3.py`, write its line count (`wc -l`)
   and classify its loader as **plain Python / selector / shim-to-native**, and state where
   that generation's *implementation* actually lives. Confirm your table matches §2d.
2. **Trace one carry-forward command end to end.** Pick a command present in *both* v1
   (readable) and v3 (compiled, name-only) — `NOZZLE_CLEAR` is worked above; pick a
   *different* one (e.g. `PRTOUCH_TEST` or `CHECK_BED_MESH` from `prtouch.py:113-116`).
   (a) In v1, cite the `register_command` line and the handler/body lines, and summarize in
   2–3 sentences what the readable code *does*. (b) In the v3 `.so`, grep
   `evidence/2026-05-27_prtouch_v3_so_strtab.tsv` for the matching `cmd_<NAME>` string and
   cite the slot row. (c) Write the one-sentence HYPOTHESIS that v3 does the same, citing
   the v1 lines *and* the v3 string. (d) Name the later volume/step that must confirm it on
   the binary (RE 301 recovers the method body; RE 401 reads it).
3. **Confirm the active generation yourself.** Grep `rootfs/usr/share/klipper/config/` for
   `prtouch_v3` / `prtouch_v2` / `pr_version`. Identify (i) which `[section]` the F008 K2
   Plus profile loads, and (ii) one K1-family profile that goes through the v2 *selector* —
   and read its `pr_version` value to predict which wrapper (`prtouch_v1_wrapper` vs
   `prtouch_v2_wrapper`) that unit would instantiate via `prtouch_v2.py:12-15`.
4. **Generalize.** On any product on your machine with a versioned shared library (e.g.
   `ls -la /usr/lib | grep 'libssl\|libcrypto'` showing `.so.1.1` *and* `.so.3`), state:
   which selector decides the active version at link/load time, which version is the
   "Rosetta Stone" if one is unstripped (`file` them), and what a shared *exported* name
   (`readelf --dyn-syms`) would let you carry across versions — versus what stays hidden
   without the readable sibling.

> **Checkpoint.** You can now spot when a vendor shipped a whole *family* of one subsystem
> in a single image, classify each generation's loader (plain / selector / shim), confirm
> which one is *live* from the shipped config, and mine the readable sibling — here
> `prtouch.py`'s 818 lines — as a Rosetta Stone for the stripped one, with the carry-
> forward kept honestly as HYPOTHESIS. Turning that `cmd_NOZZLE_CLEAR` literal back into a
> function you can read is eventually RE 301's job — but first, two more RE-101 chapters
> close out the readable-layer pass: the silent first-contact gotchas (Ch. 12) and the
> synthesis map (Ch. 13). Next chapter: the two gotchas — address spaces and text encoding
> — that corrupt findings silently before we assemble the first-contact map.
