> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 2 — Getting the artifacts: from firmware blob to readable files

You can't RE what you can't open. Step one is always: turn the vendor's shipped blob
into a tree of files on your disk.

## The layers of a firmware image

A printer firmware update is usually a packed image containing a **root filesystem**
(the Linux userspace) plus **MCU firmware** binaries. For embedded Linux the rootfs
is almost always a **squashfs** (read-only compressed filesystem).

```
firmware.img  ──►  squashfs  ──►  rootfs/   (the Linux userspace: Python, Klipper, configs)
              └─►  *.bin / *.o  (the microcontroller firmware)
```

To unpack a squashfs:

```bash
unsquashfs -d rootfs/ <the-squashfs-partition>
```

(In this project the unpacked tree is at `rootfs/` — gitignored because it's huge
and derived. You reproduce it by re-extracting the vendor image.)

## Orient yourself in the rootfs

First three commands on any new rootfs — figure out *what OS and interpreter* you're
dealing with, because it changes every later tool choice:

```bash
cat rootfs/etc/os-release            # distro + version  -> OpenWrt 21.02
cat rootfs/etc/openwrt_release       # board id
ls  rootfs/usr/bin/python3.9         # which Python? -> 3.9
cat rootfs/usr/lib/opkg/info/python3-base.control   # exact version -> 3.9.12
```

Why this matters: the host interpreter version (3.9.12) dictates which decompiler
you'd use for `.pyc`, and the fact that it's a *Cython* `.so` (not bytecode) decides
the whole approach (Chapter 5). Getting this wrong wastes hours.

> **Pitfall caught here:** the board advertises OpenWrt, *not* "Tina Linux"
> (Allwinner's related distro). They're easy to confuse; check the actual files.

## Find the subsystem's files

Klipper host extensions live in a predictable place:

```bash
find rootfs -path '*klipper/klippy/extras/*' -name '*prtouch*'
# -> prtouch.py (v1, readable!), prtouch_v2.py, prtouch_v3.py (loaders)
#    prtouch_v3_wrapper.cpython-39.so   (the compiled logic)
#    prtouch.pyc / prtouch_v2.pyc / prtouch_v3.pyc (bytecode)
```

Identify the *type* of each before choosing a tool:

```bash
file rootfs/.../prtouch_v3_wrapper.cpython-39.so
# ELF 32-bit LSB shared object, ARM  -> a native library, NOT Python bytecode
```

This single `file` command is the fork in the road:
- `.pyc` → Python bytecode → decompile with `decompyle3` (Py3.9) / `uncompyle6` (≤3.8).
- `.cpython-3x.so` → **native ELF** → `decompyle3` does **not** apply; this is a
  Ghidra/`strings` job (Chapters 5+).

## Pull out the MCU firmware too

The MCU binaries (`.bin`/`.o`/`.elf`) go into `binaries/` for Ghidra. Confirm
architecture and whether you got lucky with an ELF (symbols!) vs a raw `.bin`:

```bash
file binaries/*.o binaries/*.bin
arm-none-eabi-readelf -h binaries/<x>.o    # if ELF
```

(Here we have `binaries/prtouch_v3.o` for the MCU side and
`binaries/prtouch_v3_wrapper.cpython-39.so` for the host side.)

## What you should have on disk after this chapter

- `rootfs/` — the full Linux userspace (configs, Python, Klipper).
- `binaries/` — the MCU `.o` and the host `.so`.
- A note of: OS (OpenWrt 21.02), interpreter (Python 3.9.12), CPUs (T113 host /
  GD32F303 MCUs), and the file *types* of each artifact.

Next: [Chapter 3 — Always read the host side first](03_python_host_side.md)
