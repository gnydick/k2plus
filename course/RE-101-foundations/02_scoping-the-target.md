# RE 101 · Chapter 2 — Scoping a Target: The Device, the Subsystem, the Goal

> **Objective.** After this chapter you can write a one-page **scope** for a reverse-
> engineering engagement: name the hardware layers and the division of labor between
> them, isolate **one** subsystem (not the whole firmware), and fix a **checkable
> end-state goal** — either *replicate the behavior on open source* or *understand it
> well enough to safely replace it*. You will do it on the real K2 Plus `prtouch_v3`
> subsystem, then on a target of your own.

---

## 1. Concept — bound the problem before you touch a tool

Chapter 1 gave you the discipline that keeps a finding honest: the two-source rule and
the anti-fabrication bright lines. That discipline tells you *how to not fool yourself*.
This chapter is the step *before* you produce a single finding — **deciding what you are
even looking at, and how far you intend to go.**

The novice failure here is the mirror image of Chapter 1's quiet-error trap. It is the
*loud* trap: you open the firmware, see ten thousand files, fire up a disassembler on the
biggest binary, and three days later you have a wall of `FUN_` names and no idea whether
any of them matter. You never decided what "done" means, so you can't be done. RE without
a scope is not research; it is wandering.

A scope has exactly three parts, and you write all three *before* the first `unsquashfs`:

1. **The layers.** Modern devices are not "a chip." They are a stack of computers, each
   running different code at a different cadence, talking over some bus. The single most
   important early question in embedded RE is: **which computer does the thing I care
   about?** A planning decision (where to move) lives on a different processor, in a
   different language, than the real-time decision (when exactly the pin went high). Get
   the split wrong and you will spend days disassembling the chip that *doesn't* do the
   thing.

2. **The subsystem.** Firmware is a hundred features. You scope **one** — a single,
   bounded behavior with a name, a public interface, and a clear edge where it stops and
   the next feature starts. "Reverse the firmware" is not a scope. "Reverse the load-cell
   bed-probe path from the gcode command down to the ADC" is.

3. **The goal, with a checkable end-state.** "Understand it" is not checkable — you can
   always understand it *more*. A real goal has a stopping condition someone else could
   verify. There are two canonical end-states for subsystem RE, and you pick one up front
   because they demand different depth:
   - **Replicate** the behavior on an open-source base, so the device runs free firmware.
   - **Safely replace** it — understand it well enough to swap or disable it without
     bricking the device.

The rest of this chapter walks each of the three on `prtouch_v3`, then gives you the
recipe to write your own.

---

## 2. The layers — read the three-computer model, verbatim

You do not guess the layers; you read them off the device. The K2 Plus target was scoped
in the project's own Chapter 1 notes. Here is the **device model in full**, verbatim from
`course/01_target_and_goal.md:1-18` — read it once before we dissect it:

```text
# Chapter 1 — The target and the goal

## The device

The Creality K2 Plus is a CoreXY 3D printer. Internally it's three computers:

- **The host SBC** — an Allwinner **T113** (dual Cortex-A7) running **OpenWrt
  21.02** (BusyBox userspace), with **Python 3.9.12** running a fork of **Klipper**
  (the open-source 3D-printer firmware host). Confirmed from `/etc/os-release` and
  the opkg manifests in the unpacked rootfs.
- **Two+ microcontrollers** — separate **GD32F303** parts (120 MHz ARM Cortex-M),
  one on the main board, one on the toolhead ("nozzle") board. These run the
  Klipper *MCU* firmware. They talk to the host over UART (`/dev/ttyS2` main,
  `/dev/ttyS3` nozzle — we confirm this on hardware in Ch. 12).

Klipper's architecture matters: the **host** (Python) does all the planning and
math; the **MCUs** do real-time I/O. They speak a compact binary command protocol.
Keep this split in your head — half of RE is figuring out *which side* does a thing.
```

That last line — *"half of RE is figuring out which side does a thing"* — is the entire
point of step 1 of a scope. Three landmarks in that text define the layers:

- **The host SBC: Allwinner T113, dual Cortex-A7, OpenWrt, Python 3.9.** This is the
  *planning and math* computer. It runs a full Linux userspace and an interpreted
  language. Anything that involves trajectory planning, mesh interpolation, calibration
  math, or config is here — and it is shipped as Python (some readable, some compiled to
  a native `.so`, which is the whole back half of this book).
- **The MCUs: separate GD32F303 parts, 120 MHz Cortex-M, one per board.** These are the
  *real-time I/O* computers. There is no Linux here; there is bare-metal C compiled to a
  flash image. Anything that must happen at a deterministic microsecond — toggling a step
  pin, reading an ADC bit-by-bit, latching the exact tick a pin changed — is here.
- **The bus between them: UART, a compact binary command protocol.** The host and the
  MCUs are *not* the same program; they are peers exchanging messages. This seam is where
  half your RE work lives, because a feature is split *across* it: the host decides and
  asks, the MCU does and reports.

The project's charter (`CLAUDE.md`) records the same hardware facts as a CONFIRMED finding
— note this is feeder class ⑤ (an independent reference) agreeing with the device model
above, exactly the two-source discipline from Chapter 1. Verbatim from `CLAUDE.md:144`:

```text
- **Linux userspace**: CONFIRMED (2026-05-27) via `/etc/os-release`: the K2 Plus runs **OpenWrt 21.02-SNAPSHOT** (BusyBox userspace) on an **Allwinner T113** (`arm_cortex-a7_neon`, dual Cortex-A7), board `t113_i-CR0CN240110C10` — NOT "Tina Linux" (Tina is the related Allwinner distro; this image is OpenWrt-branded). Standard tools may behave subtly differently. Check `/etc/os-release` and `/etc/openwrt_release`. The MCUs are separate **GD32F303** parts (120 MHz), not the T113.
```

And the charter spells out the consequence for scoping — that a feature can dispatch to a
*specific* MCU by name, so you must map ownership early. Verbatim from `CLAUDE.md:145`:

```text
- **Multi-MCU**: The K2 Plus has a main MCU plus a nozzle board MCU plus possibly a CFS MCU. Commands may dispatch to specific MCUs by name (`mcu.send` with an mcu parameter). Map which MCU owns which command early.
```

*"Map which MCU owns which command early"* is a scoping instruction. You don't need to
read any firmware to do it — the shipped config declares the MCUs by name. Verbatim from
the K2 Plus runtime config `rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:16-24`:

```ini
[mcu]
serial: /dev/ttyS2
baud: 230400
restart_method: command

[mcu nozzle_mcu]
serial: /dev/ttyS3
baud: 230400
restart_method: command
```

There they are, named: the **main MCU** (`[mcu]`, the default, on `/dev/ttyS2`) and the
**nozzle MCU** (`[mcu nozzle_mcu]`, on `/dev/ttyS3`) — the exact two UARTs the device
model predicted. Any pin written `nozzle_mcu:PB13` is owned by the toolhead MCU; a bare
`PC7` is owned by the main MCU. That prefix is the ownership map, and you'll see it pay off
in §3. (There is also a third `[mcu rpi]` on `/tmp/klipper_host_mcu` — a *host-process*
MCU, not a separate chip; we note it so the "three computers" count isn't confused by a
fourth `[mcu]` stanza that is really the host talking to itself.)

> **Why this matters for scope, not just trivia.** Your toolchain choices fork on the
> layer. The host `.so` is a stripped ARM **Cortex-A7** PIE shared object you open with a
> Python-aware lens (Cython metadata; Volume 301). The MCU object is a **Cortex-M**
> bare-metal `.o` you read against a datasheet and a linker map (Volume 201). Picking the
> wrong lens for the layer wastes the most time of any early mistake. The scope's "layers"
> section is what stops that.

---

## 3. The subsystem — isolate one bounded behavior

With the layers named, you pick **one** subsystem. For this book it is `prtouch_v3`.
Here is its scope, verbatim from `course/01_target_and_goal.md:20-33`:

```text
## The subsystem

**prtouch_v3** is Creality's load-cell bed-probing system. Instead of an inductive
probe, the nozzle physically taps the bed and a **load cell** (strain gauge) detects
the contact force. The ADC reading the load cell is a Chipsea **CS1237** (24-bit,
2-wire). prtouch_v3 also bundles a lot more: thermal Z compensation, bed-sag (fall)
compensation, mesh outlier re-probing, a "precise G28" homing, nozzle cleaning,
dynamic pressure-advance tuning (`AUTO_APAX`), and a hardware inter-MCU trigger pin.

Creality ships this as:
- `prtouch_v3.py` — a thin loader (readable).
- `prtouch_v3_wrapper.cpython-39.so` — a **Cython-compiled** native library holding
  the real host-side logic (the hard part — Chapters 5–13).
- `prtouch_v3.o` — the MCU-side object code.
```

Two things make this a *good* subsystem scope, and both are lessons you carry to your own
targets.

**First, it has a sharp boundary.** prtouch_v3 is "the load-cell bed-probe path and the
features bundled with it" — load-cell probe + thermal Z compensation + bed-sag (fall)
compensation + mesh outlier re-probing + precise G28 homing + nozzle cleaning + dynamic
pressure-advance (`AUTO_APAX`) + the hardware inter-MCU trigger pin. That is a list with
an *end*. Trajectory planning, the LCD UI, the filament system, the camera — all
explicitly **out of scope**. You can say in one breath what is in and what is out. If you
can't draw that line, you haven't scoped a subsystem; you've gestured at the firmware.

**Second, it spans every layer** — which is exactly why it's the teaching spine. The
"shipped as" list maps one artifact per layer:

| Artifact | Layer | What it holds | Volume |
|---|---|---|---|
| `prtouch_v3.py` | host (readable) | the thin loader / entry point | 101 (this) |
| `prtouch_v3_wrapper.cpython-39.so` | host (compiled) | the real host-side logic, math, protocol | 301–401 |
| `prtouch_v3.o` | nozzle MCU | real-time bit-bang driver, trigger latch | 201 |
| (the **CS1237** ADC) | silicon | a documented chip with a public datasheet | 201 |

Chapter 1 of *this* volume already named why that breadth is the right teaching choice,
verbatim from `course/01_target_and_goal.md:44-49`:

```text
## Why a load-cell probe is a good teaching target

It touches every layer: a documented ADC chip (datasheet to cross-check), an MCU
bit-bang driver (C), a host protocol (Python ↔ MCU commands), heavy host-side DSP
(the compiled `.so`), and observable runtime behavior (you can watch it probe). That
breadth is exactly why it makes a good zero-to-hero spine.
```

A first target that touches **a documented chip, an MCU driver, a host protocol,
host-side math, and observable runtime behavior** teaches skills that *generalize*,
because you exercise every move once. Pick a first target that lives in only one layer and
you learn one move; pick this one and you learn the whole stack.

**The subsystem boundary touches the layer ownership from §2.** Recall the config: the
load cell's chip-select pin is declared `nozzle_mcu:PB13`. Verbatim from
`rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:333-339`:

```ini
step_swap_pin: !PC7
pres_swap_pin: nozzle_mcu:PA15

prth_msg_show: True
#prth_dbg_ippt: 172.21.20.205

pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14
```

Read those prefixes against the ownership map: `pres_cs0_pin` (the CS1237 chip-selects) and
`pres_swap_pin` are `nozzle_mcu:` — the **toolhead** MCU owns the ADC and the trigger. But
`step_swap_pin: !PC7` is *bare* — the **main** MCU owns that pin. So the subsystem's
"hardware inter-MCU trigger pin" from the §3 description is literally visible in the config:
one half lives on the nozzle MCU, the other on the main MCU, and the feature spans the
UART seam between them. You learned that — which chip is on which MCU — *from config text,
before opening a binary.* That is the payoff of doing layers first.

---

## 4. The goal — pick a checkable end-state, then read the proof of the entry point

The third part of the scope is the goal. Verbatim from `course/01_target_and_goal.md:35-42`:

```text
## The goal (there are two valid end-states)

1. **Replicate** the behavior on stock open-source Klipper (so the printer runs
   fully open firmware). This is what we actually built (`mainline_klipper/`).
2. **Safely replace** it — understand it well enough to swap it out without bricking.

Either way the deliverable is **evidence-anchored understanding**: every claim about
what the firmware does is tied to a file you can point at.
```

This project chose end-state **(1), replicate** — and the choice is *checkable*: the
deliverable is a working mainline-Klipper port in `mainline_klipper/`. "Done" means "the
ported module reproduces the firmware's observable behavior on stock Klipper," which
someone else can run and check. That is what separates a goal from a wish. (Note the last
line restates Chapter 1's evidence rule: the *output* is replicated behavior, but the
*currency* throughout is evidence-anchored understanding — every claim tied to a file.)

Now the landmark that proves the host-side entry point exists and is small enough to
scope around. The entire readable host loader is the **~18-line loader** the deliverable
counts (its last content is at line 17; the file ends at line 19 with the trailing
`return`). Verbatim, the whole file
`rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py`:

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

This tiny file is a scoping goldmine. Walk it line by line:

- **`load_config(config)` (line 14)** — Klipper's standard plugin entry point. When the
  config contains `[prtouch_v3]`, Klipper imports this module and calls `load_config`.
  This is *the* host-side door into the whole subsystem. Finding the entry point is half
  of scoping the host layer, and here it's handed to you in plain text.
- **`prtouch = prtouch_v3_wrapper.PRTouchEndstopWrapper(config)` (line 15)** — the class
  that *is* the subsystem on the host side. Note the import on line 11:
  `from . import prtouch_v3_wrapper`. The real logic isn't in this file — it's in the
  `prtouch_v3_wrapper` module, which on disk is the compiled `.so`. **This ~18-line file is
  the proof that the readable layer is a shell and the work is behind a Cython wall.** That
  single observation sets up the entire back half of the book (Volumes 301–401), and you
  derived it from the loader, not by staring at the binary.
- **`config.get_printer().add_object('axis_twist_compensation', prtouch)` (line 16)** and
  **`add_object('probe', probes.PrinterProbe(config, prtouch))` (line 17)** — the same
  instance is registered under **two** printer-object names. To the rest of Klipper,
  `prtouch` *is* the printer's `probe` (so `PROBE`, `G28 Z`, `BED_MESH_CALIBRATE` route to
  it) **and** *is* the `axis_twist_compensation` object. Registering as two roles is how a
  bundled subsystem hooks into multiple parts of the host with one class. Spot it here and
  you already know two of the host's integration points before reading any compiled code.

The commented-out `PROBE …` / `SET_KINEMATIC_POSITION …` lines (8–9) are the author's own
manual-test scratch — a free hint about the public gcode surface (`PROBE` with
`PROBE_SPEED`/`SAMPLES`/`SAMPLES_RESULT`). Read comments; they leak intent.

The subsystem deliverable records the same entry point and roles as a CONFIRMED finding —
again, an independent source (the writeup) agreeing with the source file, per Chapter 1's
rule. Verbatim from `deliverables/prtouch_v3.md:37-42`:

```text
- Host entry: `prtouch_v3.py` (631-byte shim) instantiates `prtouch_v3_wrapper.PRTouchEndstopWrapper`
  and registers it as both `probe` and `axis_twist_compensation`. Active on the K2 Plus:
  `[prtouch_v3]` is present in `[CFG]`.
- All real host logic is in `prtouch_v3_wrapper.cpython-39.so` (Cython, **stripped** ARM ELF).
- MCU logic is in `prtouch_v3.o` (GD32 firmware object; **not stripped**, has debug_info).
- Version: **`PRTOUCH_V3_VERSION = 71`** `[SRC]:19`.
```

One more scoping fact worth lifting from the deliverable: knowing *which config the device
actually runs* is itself a scoping decision, and it took evidence to pin down. Verbatim
from `deliverables/prtouch_v3.md:44-48`:

```text
**F008 = K2 Plus, confirmed.** `/etc/init.d/klipper:copy_config()` does
`case $model in "F008") …` where `$model` comes from EEPROM via
`get_sn_mac.sh model` (which reads via `keybox`). The script then selects
the printer-config sub-directory based on board id + structure version:
- model=F008 + board=`CR0CN240110C10` + struct_ver=0 → `F008_CR0CN240319C13`
```

That is why §2–3 cited `config/F008_CR0CN240319C13/printer.cfg` specifically and not the
plain `F008/printer.cfg` fallback: the startup script proves which directory the live K2
Plus copies. Scoping the *right config* is part of scoping the target — cite the one the
device actually loads, not a sibling that merely looks plausible.

---

## 5. Diagram — the three-computer architecture, with the subsystem highlighted

This is the scope as a picture: the layers (§2), the one subsystem spanning them (§3), and
the entry point that proves where the host work begins (§4). The `prtouch_v3` artifacts
are marked `((…))`; everything else is the surrounding device.

```{mermaid}
flowchart TB
  subgraph HOST["HOST SBC — Allwinner T113 (dual Cortex-A7) · OpenWrt 21.02 · Python 3.9 · Klipper host"]
    direction TB
    LOADER(("prtouch_v3.py<br/>19-line loader · load_config()")):::sub
    SO(("prtouch_v3_wrapper.cpython-39.so<br/>Cython, stripped ARM PIE<br/>PRTouchEndstopWrapper + the real logic")):::sub
    PROBEOBJ["printer object 'probe'<br/>(PROBE / G28 Z / BED_MESH_CALIBRATE)"]
    ATC["printer object<br/>'axis_twist_compensation'"]
    OTHER["rest of Klipper host<br/>(planning, kinematics, UI) — OUT OF SCOPE"]
    LOADER -->|"add_object('probe', …)"| PROBEOBJ
    LOADER -->|"add_object('axis_twist_compensation', …)"| ATC
    LOADER -->|"PRTouchEndstopWrapper(config)"| SO
  end

  subgraph MAIN["MAIN MCU — GD32F303 (Cortex-M, 120 MHz) · [mcu] /dev/ttyS2"]
    MAINIO["steppers, heaters, fans…<br/>step_swap_pin = bare PC7"]
  end

  subgraph NOZ["NOZZLE MCU — GD32F303 (Cortex-M, 120 MHz) · [mcu nozzle_mcu] /dev/ttyS3"]
    OBJ(("prtouch_v3.o<br/>real-time load-cell driver<br/>not stripped, has debug_info")):::sub
    CS(("CS1237 ADC<br/>24-bit 2-wire load cell<br/>pres_cs0_pin = nozzle_mcu:PB13")):::sub
    OBJ -->|"bit-bang clock/data"| CS
  end

  SO ==>|"UART · compact binary cmd protocol<br/>(host asks)"| MAINIO
  SO ==>|"UART · compact binary cmd protocol<br/>(host asks)"| OBJ
  OBJ -.->|"reports trigger + exact tick<br/>(MCU answers)"| SO

  classDef sub fill:#fde68a,stroke:#b45309,stroke-width:2px,color:#1f2937;
```

The highlighted nodes are the scope. Notice the subsystem `((…))` cuts straight through
all three computers and the UART seam between them — host loader, host `.so`, the UART
protocol, the nozzle-MCU `.o`, and the CS1237 silicon — while the dashed arrow shows the
*answer* direction (MCU reports the trigger tick the host can't observe directly). That
crossing is the subsystem; everything un-highlighted is context you deliberately leave out.

---

## 6. Recreate-anywhere recipe — write a one-page scope for any target

The target was a printer; the procedure is universal. Run it on a router, a game console,
a car ECU, a drone, a smart speaker, a malware sample. Produce a one-pager with these
sections, **before** any deep tooling.

1. **Enumerate the compute layers.** Don't guess — read them off the device.
   - On Linux-class targets: `/etc/os-release`, `/proc/cpuinfo`, `uname -a`, the package
     manifest (opkg/dpkg/rpm), the boot config. (How the K2 Plus host layer was
     CONFIRMED: `/etc/os-release` + opkg manifests, `course/01_target_and_goal.md:11`.)
   - For the real-time/MCU layers: the schematic, FCC-ID teardown photos, chip markings,
     the bootloader/linker config, or a `file`/`readelf` on each firmware blob.
   - For each layer write: **part / arch / OS-or-bare-metal / language / cadence**
     (planning vs. real-time) **/ what bus connects it to its neighbor.**
2. **Map the division of labor and the seam.** State, in one line per layer, *which kind
   of decision lives there* (planning & math vs. deterministic I/O), and **name the bus**
   between them. Find where features dispatch by name across the seam (here: the
   `nozzle_mcu:` pin prefix and `[mcu nozzle_mcu]` config stanza — *"map which MCU owns
   which command early,"* `CLAUDE.md:145`).
3. **Pick exactly one subsystem and draw its boundary.** Write the **in-scope** list and
   the **out-of-scope** list explicitly. The test: can you say in one breath what's in and
   what's out? Prefer a subsystem that **touches several layers** if you're learning —
   breadth-per-target is how the skills generalize (`course/01_target_and_goal.md:44-49`).
4. **List the artifacts, one per layer.** Name the concrete files/chips and tag each with
   its layer and the tooling lens it needs (readable script / stripped PIE / bare-metal
   `.o` / a datasheet'd chip). Confirm you cited the artifact the device *actually loads*,
   not a look-alike sibling (the F008 config selection, `deliverables/prtouch_v3.md:44`).
5. **Find the entry point and prove it's a shell or the real thing.** The readable loader
   tells you where the host work *starts* and whether the logic is in front of you or
   behind a compiled wall (the ~18-line `prtouch_v3.py` proving the work is in the `.so`).
6. **Fix one goal with a checkable end-state.** Choose **replicate** (re-implement on an
   open base; done = behavior reproduced and verifiable) or **safely replace** (understand
   enough to swap/disable without bricking; done = the swap criteria are met). Write the
   stopping condition a third party could check.

**What changes off-target.** A single-chip toy has *one* layer — steps 1–2 collapse, but
you still pick one subsystem (step 3). A phone app is host-only — the "MCU layer" becomes a
remote *server* you can't see, so the seam is the network and your oracle is a packet
capture, not a logic analyzer. A pure desktop binary may have no config-declared "entry
point" — step 5 becomes finding `main`/exports instead of a `load_config`. The three scope
parts — **layers, one subsystem, a checkable goal** — never change.

---

## 7. Pitfalls

- **"Reverse the firmware" as a scope.** Symptom: you can't say when you'd be done,
  because there's no boundary. Fix: name one subsystem with an explicit in/out list (§3).
  If your in-list has no end, it's not a subsystem.
- **Disassembling the wrong layer.** Symptom: days into a Cortex-M `.o` for behavior that
  turns out to be host-side math in the `.so` (or vice versa). Fix: do step 1–2 first —
  decide *which computer* does the thing. Planning/math → host; deterministic microsecond
  I/O → MCU. The split is *"half of RE"* (`course/01_target_and_goal.md:18`).
- **Wrong tooling lens for the layer.** Symptom: running a `.pyc` decompiler on a Cython
  `.so`, or `uncompyle6` on bare-metal `.o`. Fix: tag each artifact with its lens in the
  scope (step 4). A Cython `.so` is a *stripped native ELF*, not bytecode — its layer
  dictates Ghidra + the Volume 301 method, not a Python decompiler.
- **Mistaking the loader for the logic.** Symptom: you read the ~18-line `prtouch_v3.py`,
  see `add_object`, and think you understand the subsystem. Fix: the loader proves *where*
  the logic is (`prtouch_v3_wrapper`), not *what* it does. Treat a thin loader as a signpost
  to the compiled wall, not the destination.
- **An uncheckable goal.** Symptom: the goal is "understand prtouch_v3" with no stopping
  condition. Fix: pick replicate *or* safely-replace and state the third-party-checkable
  end-state (a working port in `mainline_klipper/`; a swap that doesn't brick).
- **Scoping a config that isn't the one the device loads.** Symptom: you cite
  `F008/printer.cfg` and your pin numbers don't match the running printer. Fix: trace the
  startup script's config selection (`deliverables/prtouch_v3.md:44-48`) and cite the
  directory the device actually copies (`F008_CR0CN240319C13`).
- **Counting the host-process `[mcu rpi]` as a fourth chip.** Symptom: your layer count
  is off by one. Fix: `serial: /tmp/klipper_host_mcu` is a *unix socket*, not a UART — it's
  the host talking to its own simulated-MCU process, not a separate processor.

---

## 8. Exercise

Use only files already in the repo; do not flash or command the device.

1. **Read the loader and name three things.** Open
   `rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py` and answer with **line
   citations**:
   - (a) Which **class** is instantiated, and on which line?
   - (b) The instance is added to the printer under **two object names** — name both and
     cite the two lines.
   - (c) Which **readable file is the real subsystem logic NOT in**, and which module name
     on which line tells you so? (Hint: the `from . import …` on line 11, and the
     deliverable's note that *"All real host logic is in `prtouch_v3_wrapper.cpython-39.so`"*,
     `deliverables/prtouch_v3.md:40`.)
2. **Confirm the layer ownership from config.** In
   `config/F008_CR0CN240319C13/printer.cfg`, find one pin owned by the **nozzle** MCU and
   one owned by the **main** MCU, citing the line and explaining how the prefix told you
   (`nozzle_mcu:` vs. bare). Then name the two MCUs' UART devices (`:16-24`).
3. **Write a 5-line scope for a different subsystem on a device you own.** Pick any device
   (a router, a webcam, a game, a phone app, a USB gadget). In exactly five lines, write:
   - line 1 — the **compute layers** (part / OS-or-bare-metal / language each);
   - line 2 — the **bus/seam** between them and which side does planning vs. real-time;
   - line 3 — the **one subsystem** you'd scope (with one in-scope and one out-of-scope
     item);
   - line 4 — the **artifacts**, one per layer, with the tooling lens each needs;
   - line 5 — your **goal** as a checkable end-state (replicate *or* safely-replace) and
     the stopping condition a third party could verify.

> **Checkpoint.** You can now write a one-page scope that names the hardware layers and
> their division of labor, isolates a single bounded subsystem, lists one artifact per
> layer with the right tooling lens, and fixes a checkable goal. You proved the host entry
> point from an ~18-line loader and read MCU ownership straight out of config text — both
> *before* opening a binary. Next chapter: unpacking the firmware image into a browsable
> file tree (file-type triage follows in Ch. 5).
