> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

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

## The goal (there are two valid end-states)

1. **Replicate** the behavior on stock open-source Klipper (so the printer runs
   fully open firmware). This is what we actually built (`mainline_klipper/`).
2. **Safely replace** it — understand it well enough to swap it out without bricking.

Either way the deliverable is **evidence-anchored understanding**: every claim about
what the firmware does is tied to a file you can point at.

## Why a load-cell probe is a good teaching target

It touches every layer: a documented ADC chip (datasheet to cross-check), an MCU
bit-bang driver (C), a host protocol (Python ↔ MCU commands), heavy host-side DSP
(the compiled `.so`), and observable runtime behavior (you can watch it probe). That
breadth is exactly why it makes a good zero-to-hero spine.

Next: [Chapter 2 — Getting the artifacts](02_getting_artifacts.md)
