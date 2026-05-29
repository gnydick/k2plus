# RE 101 · Chapter 3 — The Layered Firmware Image: From Blob to File Tree

> **Objective.** After this chapter you can take a vendor firmware blob you've never
> seen, **recognize its container layers**, locate the embedded read-only filesystem,
> and **unpack it into a browsable tree of files on your disk** with the matching tool.
> You'll do it on the K2 Plus image — turning a shipped blob into the `rootfs/` tree
> that every later chapter reads from — and you'll learn to treat that tree as a
> *derived, re-extractable artifact*, not something you commit. The transferable skill
> is the general move: **identify the container → locate the filesystem partition →
> extract with the matching tool → keep the result reproducible.**

---

## 1. Concept — you cannot RE what you cannot open

Chapter 1 gave you the discipline (the two-source rule, the anti-fabrication lines).
Chapter 2 named the artifacts and the first triage commands. This chapter does the
mechanical step those both assume has already happened: **getting files onto disk.**

A vendor ships you *one thing* — a firmware update file. It is opaque. Before you can
read a single line of host Python or disassemble a single MCU function, you have to turn
that one blob into a tree of ordinary files you can `ls`, `cat`, `grep`, and feed to a
decompiler. There is no RE before this step; there is only staring at a blob.

The blob is **layered**, and the layers are nearly universal across embedded Linux
devices (printers, routers, cameras, NAS boxes). A firmware update is a *packed image*:

- an outer **container** (a vendor `.img`/`.bin`/`.swu`, sometimes with a header,
  checksum, signature, or a partition table) that bundles several payloads;
- inside it, a **root filesystem** — the Linux userspace: the shell, the interpreters,
  the application code (here, Klipper and its Python `extras/`), and the config files.
  For embedded Linux this rootfs is *almost always* a **squashfs**: a read-only,
  compressed filesystem chosen precisely because the device's storage is read-only at
  runtime and space is tight;
- alongside it, one or more **MCU firmware** payloads — the raw `.bin`/`.elf`/`.o`
  binaries that run on the device's *microcontrollers* (a separate CPU from the Linux
  host), which you pull out for the disassembler in a parallel branch.

The general move, stated once so you can run it on *anything*:

1. **Identify the container** — what produced this blob, what layers it holds.
2. **Locate the filesystem partition** — find where the squashfs (or jffs2, or ubifs)
   actually begins inside the blob.
3. **Extract it with the matching tool** — `unsquashfs` for squashfs; a different
   unpacker per filesystem type.
4. **Keep the extracted tree as a reproducible derived artifact** — *not committed*,
   because it's huge and you can always re-extract it from the vendor image.

That last point is a discipline, not a convenience, and §6 makes the case for it.

---

## 2. The two-branch decomposition, stated exactly

Chapter 2 draws the layered image as a fork. Here is that model **verbatim** from
`course/02_getting_artifacts.md:1-26` — the whole top of the chapter, so you see the
layers diagram, the one extraction command, and the *derived/gitignored* note together
in the context they were written in:

```text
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
```

Three things in that excerpt are the whole chapter, and the rest of this page is
commentary on them:

- **The fork.** `firmware.img` splits into two branches: the `──►` branch
  (squashfs → `rootfs/`, the Linux userspace) and the `└─►` branch (`*.bin`/`*.o`, the
  MCU firmware). These are *different CPUs running different code*, and you treat them
  with different tools. Conflating them — trying to read the MCU `.o` as if it were
  Linux userspace, or `unsquashfs`-ing an MCU blob — is the classic beginner stall.
- **The one command.** `unsquashfs -d rootfs/ <the-squashfs-partition>` is the entire
  extraction. `-d rootfs/` names the **d**estination directory; the trailing argument
  is the squashfs *partition* (the bytes you located in step 2 of §1), not the whole
  `.img`. §3 dissects this command.
- **The discipline.** *"gitignored because it's huge and derived. You reproduce it by
  re-extracting the vendor image."* The extracted tree is **output**, not **source**.
  §6 is entirely about why this matters and what you commit instead.

> **A caution about this chapter's worked example.** The K2 Plus `rootfs/` tree in this
> repo was extracted by exactly the move above from Creality's shipped K2 Plus image.
> The *bytes of the original vendor `.img`* and its precise container header are not in
> this repo (they're the derived-not-committed source — see §6), so this chapter does
> **not** claim a specific byte offset or magic for *this* image's outer container. What
> it *does* show with first-hand evidence is the **result** of the extraction — the
> `rootfs/` tree and the two pulled-out MCU/host binaries — and the *general* container
> recognition that gets you there. Where a fact is image-specific and I can't read it
> from a file in this repo, I say so rather than invent an offset (anti-fabrication
> rule #1, Chapter 1 §3).

---

## 3. The extraction command, dissected

`unsquashfs` is the canonical squashfs extractor (part of `squashfs-tools`). The
chapter-2 invocation is minimal on purpose; here is each piece and what varies:

```bash
unsquashfs -d rootfs/ <the-squashfs-partition>
```

- **`unsquashfs`** — "un-squash-fs." It reads a squashfs image and writes out the file
  tree it contains, decompressing as it goes. Squashfs supports several compressors
  (gzip, xz, lzo, lz4, zstd); a modern `unsquashfs` detects the compressor from the
  superblock, so you rarely specify it.
- **`-d rootfs/`** — the **destination** directory. Everything inside the filesystem is
  recreated under `rootfs/`. (Without `-d`, `unsquashfs` writes to a default
  `squashfs-root/`.) Choosing `rootfs/` here is what makes every later path in the
  project — e.g. `rootfs/usr/share/klipper/...` — line up.
- **`<the-squashfs-partition>`** — the input. This is the **squashfs bytes you located**,
  not necessarily the whole vendor `.img`. If the squashfs is one partition inside a
  larger container, you first carve it out (e.g. with `dd if=firmware.img of=rootfs.sqfs
  bs=1 skip=<offset>`), or you point a container-aware tool at the `.img` and let it find
  the partitions. (`binwalk firmware.img` is the usual reconnaissance step — it scans the
  blob for embedded filesystem magics and prints their offsets; that is "locate the
  filesystem partition" from §1, step 2.)

Two things to verify *before* you trust the output, both classic triage from Chapter 2:

```bash
file rootfs.sqfs            # confirm it really is squashfs + the compressor/version
unsquashfs -s rootfs.sqfs   # -s: print the superblock (compressor, block size, inode count)
```

If `file` says `Squashfs filesystem, little endian, version 4.0, xz compressed` you've
located the right partition; if it says something else, you carved the wrong byte range.

---

## 4. Worked example — proof the extraction landed the real tree

Reconstructing the *exact* outer-container parse for this image is out of scope (its
bytes aren't in the repo — §2 caution). But the **payoff** of the extraction is fully
checkable, first-hand, from this repo: after `unsquashfs`, the `rootfs/` tree contains
the genuine Linux userspace at the *expected, predictable paths*. That predictability —
"Klipper host extensions land in `usr/share/klipper/klippy/extras/`; board configs land
in `usr/share/klipper/config/<MODEL_BOARD>/printer.cfg`" — is itself a landmark you
learn to expect on *every* Klipper-based printer, and finding it where you expect is how
you confirm the extraction worked.

### 4a. The host extension is at the canonical `klippy/extras/` path

The first proof the tree is real: the subsystem we care about, `prtouch_v3`, has its
host loader sitting exactly where a Klipper extension is supposed to live. Here is the
**whole file** as it exists in the unpacked tree, verbatim from
`rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19` (it's only 19 lines — a
loader, not the logic):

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

Read this for **bearings**, the way Chapter 1 taught you to orient before you analyze:

- **The path itself is a landmark.** The file is at
  `…/klippy/extras/prtouch_v3.py`. Klipper loads a config section named `[foo]` by
  importing `klippy/extras/foo.py` and calling its `load_config(config)`. So the mere
  *existence* of `prtouch_v3.py` at this path tells you, before reading a line, that the
  printer has a `[prtouch_v3]` config section and that this is its entry point. The
  predictable directory layout is doing reconnaissance for you.
- **The header is human-readable proof, not binary.** `# prtouch support`, the Creality
  copyright, the GPLv3 line — this is plain text in the extracted tree. The extraction
  succeeded: we are looking at source, not compressed bytes.
- **`load_config(config)` is the Klipper entry-point contract** (the function name
  Klipper calls). It instantiates `prtouch_v3_wrapper.PRTouchEndstopWrapper(config)` —
  and *that* import, `from . import prtouch_v3_wrapper`, is the hand-off from this
  readable loader to the **compiled** logic. `prtouch_v3_wrapper` is the
  `prtouch_v3_wrapper.cpython-39.so` from the glob in §4c: a native ELF, the subject of
  Volumes 301/401. So this 19-line file is the *map* — it points at where the real code
  went (a `.so`) and what its top-level class is (`PRTouchEndstopWrapper`).
- **The elision note:** there is nothing elided — this is the file in full. The logic
  you'd expect ("how does the probe actually work?") is deliberately *not here*; it was
  compiled into the `.so` the loader imports. Recognizing that a readable `.py` is a
  thin shim over a compiled `.so` is a Chapter-2 triage skill paying off.

### 4b. The board config is at the canonical `config/<MODEL_BOARD>/printer.cfg` path

The second proof: the *live board configuration* came through the extraction too, at the
other predictable Klipper path — `usr/share/klipper/config/<MODEL_BOARD>/printer.cfg`.
Here is the relevant span verbatim from
`rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:324-343`, shown with a
few lines of lead-in (the tail of the preceding resonance-tester section) so you can see
*where in the file you are* — this is the `[prtouch_v3]` section the loader in §4a
implies must exist:

```ini
min_freq: 20
max_freq: 120 
accel_per_hz: 100

[prtouch_v3]
z_offset: 0
speed: 5
quick_lift_speed:100
samples: 1
samples_result: average
samples_tolerance_retries: 5
samples_tolerance: 0.5
prth_clr_probe_pos:150,355
step_swap_pin: !PC7
pres_swap_pin: nozzle_mcu:PA15

prth_msg_show: True
#prth_dbg_ippt: 172.21.20.205

pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14
pres_tri_hold:4000, 10000, 500
# prth_tmp_comp: 26,300,0,0.135 #默认使用非线性温度补偿功能，26,300,0,0.11 使用2.5mm不削薄应变片+提高应变片激励电压方案 #26,300,0,0.135削薄应变片 
enable_not_linear_comp:True #是否使能温度非线性补偿功能，True使能 False不使能(使用线性补偿)
pres_cfg_regs:60 #60（1280/128）44（640/128）56（1280/64）
```

Landmarks in this span, and why each matters for the rest of the course:

- **The `[prtouch_v3]` section header closes the loop with §4a.** §4a said "a file named
  `prtouch_v3.py` at the extras path implies a `[prtouch_v3]` config section." Here it is.
  Loader file ⇄ config section: two halves of the same Klipper contract, both recovered
  intact from the blob. That is a *two-source* corroboration in the Chapter-1 sense — the
  filename and the config section independently agree that this subsystem exists.
- **The directory name `F008_CR0CN240319C13` is the `<MODEL_BOARD>` slot.** Klipper
  printers ship one config dir per board variant. The board id here (`CR0CN240319C13`) is
  the kind of string you cross-check against `etc/os-release` (Chapter 2 records the
  os-release board as `CR0CN240110C10` — a *different* variant, which is itself a finding
  worth flagging, not papering over).
- **`pres_cfg_regs:60`** — the CS1237 ADC config-register byte. The inline Chinese
  comment even documents the encoding: `60（1280/128）` means register value 60 selects
  1280 SPS sample rate and gain 128. This single config line becomes a *cross-check
  oracle* in Volumes 201/301 (Chapter-1 receipt #1: this very byte caught a wrong
  register bit-layout). You found it for free, just by extracting the image and reading
  the config at its expected path.
- **The non-ASCII bytes are intact.** The Chinese comments (`默认使用非线性温度补偿功能…`)
  survived extraction byte-for-byte. If the unpack had mangled encoding, these would be
  garbage; that they read cleanly is one more confirmation the extraction was faithful.
- **The elision note:** the `[prtouch_v3]` section continues past line 343 (more
  `prth_*`/`regional_*` keys follow); I've shown through `pres_cfg_regs` because that's
  the line the course returns to most. The lines before 324 are an unrelated
  `[resonance_tester]`-style block, included only as lead-in for bearings.

### 4c. The directory holds the full v1/v2/v3 family — and the MCU branch landed too

The extracted `klippy/extras/` directory doesn't just hold `prtouch_v3.py`; it holds the
whole prtouch lineage, in all three on-disk forms. Real output of listing the directory,
filtered to `prtouch`:

```text
$ ls rootfs/usr/share/klipper/klippy/extras/ | grep -i prtouch
prtouch.py
prtouch.pyc
prtouch_v1_wrapper.cpython-39.so
prtouch_v2.py
prtouch_v2.pyc
prtouch_v2_wrapper.cpython-39.so
prtouch_v3.py
prtouch_v3.pyc
prtouch_v3_wrapper.cpython-39.so
$ ls rootfs/usr/share/klipper/klippy/extras/ | grep -ic prtouch
9
```

**Nine files**, three per version: a loader `.py`, its compiled bytecode `.pyc`, and the
Cython native `.cpython-39.so`. (This is the exact set the §8 exercise asks you to find.)
The `.cpython-39` infix is the tell from Chapter 2 that the host interpreter is Python
**3.9** and that these `.so`s are *native ELF*, not bytecode — which decides the entire
RE approach (Ghidra, not a `.pyc` decompiler).

Now the **other branch of the fork** — the MCU firmware pulled out into `binaries/`.
Real `file` output on the two binaries that drive this subsystem:

```text
$ file binaries/prtouch_v3.o binaries/prtouch_v3_wrapper.cpython-39.so
binaries/prtouch_v3.o:                     ELF 32-bit LSB relocatable, ARM, EABI5 version 1 (SYSV), with debug_info, not stripped
binaries/prtouch_v3_wrapper.cpython-39.so: ELF 32-bit LSB shared object, ARM, EABI5 version 1 (SYSV), dynamically linked, stripped
```

This single command is where the fork's two branches become concrete, and the contrast
is the lesson:

- **`prtouch_v3.o`** — `ELF 32-bit LSB relocatable, ARM … with debug_info, not stripped`.
  This is the **MCU branch** (`└─►` in the diagram): the GD32 microcontroller code, a
  *relocatable object* (`.o`, pre-link). Crucially it is **`not stripped`** and carries
  **`debug_info`** — Creality left the symbols in. That is a gift (Volume 201 reads it
  with names intact).
- **`prtouch_v3_wrapper.cpython-39.so`** — `ELF 32-bit LSB shared object, ARM …
  dynamically linked, stripped`. This is the **host branch**: the Cython-compiled Python
  logic, a shared object loaded by the Python 3.9 interpreter on the T113. It is
  **`stripped`** — every function is `FUN_xxxxxxxx`. Recovering its names *despite*
  stripping is the entire subject of RE 301 (the exemplar chapter you read for this
  course's voice).

Same architecture (`ARM`), same bitness (`32-bit LSB`), but one is unstripped MCU object
and the other is a stripped host library. Telling them apart *at extraction time* — and
routing each to the right tool — is the skill this chapter installs.

---

## 5. Diagram — the layered extraction flow

The two-branch decomposition from §2, drawn as the flow you actually execute, with the
landmark paths from §4 marked on the squashfs branch and the `file`-output classification
on the MCU branch:

```mermaid
flowchart TB
  IMG["firmware.img<br/>(vendor blob — outer container)"]

  IMG -->|"container parse:<br/>binwalk / dd / vendor tool<br/>(locate the partition)"| SQFS["squashfs partition<br/>(read-only, compressed rootfs)"]
  IMG -->|"carve out MCU payloads"| MCU0["*.bin / *.o / *.elf<br/>(microcontroller firmware)"]

  SQFS -->|"unsquashfs -d rootfs/ &lt;partition&gt;"| ROOT["rootfs/  tree<br/>(Linux userspace — DERIVED, gitignored)"]

  ROOT --> EXTRAS["usr/share/klipper/klippy/extras/<br/>prtouch_v3.py (loader)<br/>prtouch_v3.pyc (bytecode)<br/>prtouch_v3_wrapper.cpython-39.so (logic)"]
  ROOT --> CFG["usr/share/klipper/config/&lt;MODEL_BOARD&gt;/printer.cfg<br/>[prtouch_v3] · pres_cfg_regs:60"]
  ROOT --> OSR["etc/os-release<br/>OpenWrt 21.02 · board CR0CN…"]

  MCU0 -->|"copied into binaries/"| BIN["binaries/<br/>prtouch_v3.o  (ARM, NOT stripped, debug_info)<br/>prtouch_v3_wrapper.cpython-39.so  (ARM, stripped)"]

  EXTRAS -. "loader imports →" .-> BIN
  EXTRAS -->|"read this first (RE 101 Ch.4)"| HOST["readable Python<br/>(public surface)"]
  BIN -->|"Ghidra (RE 201 / 301)"| DIS["disassembly / decomp"]

  classDef derived fill:#fff3cd,stroke:#b8860b;
  class ROOT,EXTRAS,CFG,OSR,BIN derived;
```

The shaded nodes are the **derived** artifacts — everything downstream of the extraction
arrows. None of them is committed; all of them are reproducible by re-running the two
arrows out of `firmware.img`. That is the discipline §6 formalizes.

---

## 6. The "derived, not committed" discipline

The chapter-2 excerpt's parenthetical is a rule, not a footnote: *"`rootfs/` — gitignored
because it's huge and derived. You reproduce it by re-extracting the vendor image."*
Internalize the distinction:

- **Source** = the smallest set of inputs from which everything else can be rebuilt: here,
  the **vendor `.img`** plus your **extraction commands/scripts**. This is what you keep
  (or keep a pointer to — see below).
- **Derived** = anything a tool *produces* from source: the entire `rootfs/` tree, the
  pulled-out `binaries/`, every Ghidra decomp dump. These are *output*. You can delete
  them and regenerate them.

Why this is non-negotiable in RE work specifically:

1. **Size.** An unpacked rootfs is hundreds of MB of files; committing it bloats history
   permanently. The K2 Plus `rootfs/` alone holds the full Klipper install plus the
   OpenWrt userspace.
2. **Reproducibility *is* the integrity check.** If `rootfs/` is derived-and-regenerable,
   then anyone can re-extract from the vendor image and get *byte-identical* files —
   which is the Chapter-1 two-source rule applied to your own pipeline (the §4 facts are
   only trustworthy because they survive re-extraction).
3. **Provenance & legality.** Vendor firmware has licensing constraints. Keeping the
   derived tree out of your repo, and recording instead *how to derive it* (the image
   version + the `unsquashfs` invocation), keeps the boundary clean.

What you commit *instead* of the tree: the **recipe**. The image identifier/version, the
container-parse step, and the exact `unsquashfs -d rootfs/ <partition>` line — enough that
a reader reproduces your `rootfs/` from the vendor blob. (This repo also commits the two
*specific* binaries it actively analyzes — `binaries/prtouch_v3.o` and the host `.so` —
because they're small, load-bearing inputs to tracked evidence; the bulk tree stays out.)

> The mechanical tell you've got this right: your `.gitignore` lists `rootfs/`, and a
> teammate who clones the repo gets the scripts and the evidence but *not* the tree —
> and can recreate the tree with one documented command.

---

## 7. Recreate-anywhere recipe

The K2 Plus image was a squashfs-in-a-vendor-`.img`. The *move* generalizes to any
embedded-Linux firmware; only the tools per layer change.

1. **Get the blob and identify the container.** Run `file firmware.img` and, more
   usefully, **`binwalk firmware.img`** to scan for embedded magics. Binwalk prints a
   table of offsets and what it found (`uImage header`, `Squashfs filesystem`, `JFFS2
   filesystem`, gzip/xz streams, etc.). That table *is* your layer map: it tells you the
   container format and where each partition starts.
2. **Locate the filesystem partition.** From the binwalk offset, carve the partition:
   `dd if=firmware.img of=rootfs.sqfs bs=1 skip=<offset>` (or let `binwalk -e` auto-extract,
   though hand-carving is more predictable). Confirm with `file rootfs.sqfs`.
3. **Identify the filesystem type — this picks your unpacker:**
   - **squashfs** → `unsquashfs -d rootfs/ rootfs.sqfs` (this chapter). Inspect first with
     `unsquashfs -s` for compressor/version.
   - **jffs2** → mount via `mtd`/`nandsim` + `jffs2dump`, or `jefferson` to extract.
   - **ubifs** → `ubireader_extract_files` (the `ubi_reader` toolkit), since UBIFS sits on
     top of UBI volumes on raw NAND.
   - **cramfs / romfs / ext{2,3,4} image** → `cramfsck -x`, `genromfs`-family tools, or
     loop-mount.
4. **Extract to a named destination** you'll standardize on (`rootfs/`), so every later
   path lines up across the project.
5. **Pull the MCU/other-CPU firmware into a parallel dir** (`binaries/`) and **triage each
   with `file`** (§4c). Route stripped vs. unstripped, and per-architecture, to the right
   disassembler.
6. **Orient in the rootfs** with the Chapter-2 first-three-commands (`os-release`,
   `openwrt_release`, the interpreter version) — this decides every downstream tool.
7. **Record the recipe, gitignore the tree** (§6): commit the image id + the exact
   extraction commands; do not commit the extracted bytes.

**What changes off-target.** A router image is often a `uImage`/TRX container with a
*jffs2* or *ubifs* rootfs instead of squashfs — same move, different step-3 tool. An
Android image is a sparse/`.img` with `ext4` (`simg2img` then loop-mount). A signed/
encrypted `.swu` (SWUpdate) is a CPIO archive you `cpio -idmv` first, *then* find the
squashfs inside. A camera/NVR may double-pack (a gzip stream that decompresses to a
squashfs). The constant is the four-step skeleton from §1; the variable is which tool
matches the container and the filesystem you find with binwalk.

---

## 8. Pitfalls

- **`unsquashfs`-ing the whole `.img` instead of the squashfs partition.** Symptom:
  `unsquashfs` errors with "Can't find a SQUASHFS superblock" even though the image
  *contains* one. Cause: the superblock isn't at offset 0 of the `.img` — it's after a
  header/other partitions. Fix: `binwalk` to find the squashfs offset, `dd … skip=<offset>`
  to carve it, then `unsquashfs` the carved file (§3).
- **Confusing the two branches of the fork.** Symptom: feeding `binaries/prtouch_v3.o`
  to a `.pyc` decompiler, or running `unsquashfs` on an MCU `.bin`. Cause: not classifying
  with `file` first. Fix: §4c — `file` *everything* before choosing a tool; MCU object vs.
  host library vs. filesystem image are three different worlds.
- **Mistaking a Cython `.cpython-3x.so` for Python bytecode.** Symptom: `decompyle3` /
  `uncompyle6` choke on `prtouch_v3_wrapper.cpython-39.so`. Cause: the `.cpython-39.so` is
  *native ELF*, not a `.pyc` (Chapter 2's fork-in-the-road). Fix: `file` it (you'll see
  `ELF … shared object … ARM`) and treat it as a Ghidra/`strings` target — RE 301.
- **Wrong compressor assumption.** Symptom: `unsquashfs` reports an unknown/unsupported
  compression. Cause: an old `unsquashfs` that lacks the image's compressor (e.g. zstd or
  lz4). Fix: check `unsquashfs -s` for the compressor, and use a `squashfs-tools` new
  enough to support it.
- **Committing the derived tree.** Symptom: repo balloons; history is unclonable; a
  teammate's `rootfs/` drifts from yours. Cause: treating extracted output as source.
  Fix: §6 — gitignore `rootfs/`, commit the extraction recipe, re-extract to verify.
- **Trusting an extraction you never spot-checked.** Symptom: subtle corruption (mangled
  encoding, truncated files) goes unnoticed for chapters. Fix: confirm landmarks landed
  at expected paths and read cleanly — the §4 checks (`prtouch_v3.py` header is readable
  text; the Chinese config comments aren't garbage) are exactly this spot-check.

---

## 9. Exercise

Use only files already in this repo unless a step explicitly says "a target of your own."
Do not flash or command the device.

1. **Find the prtouch family (the nine-file check).** In the provided `rootfs/`, locate
   the `klippy/extras/` directory and list every file whose name contains `prtouch`:
   ```bash
   ls rootfs/usr/share/klipper/klippy/extras/ | grep -i prtouch
   ```
   Confirm you get **nine** files — for *each* of v1/v2/v3, a loader `.py`, a `.pyc`
   bytecode, and a `.cpython-39.so` native library. (Note v1's loader is bare `prtouch.py`,
   not `prtouch_v1.py`.) Then classify the *type* of each with one `file` call on the v3
   trio (`prtouch_v3.py`, `prtouch_v3.pyc`, `prtouch_v3_wrapper.cpython-39.so`) and write,
   per file, which RE approach it dictates (read-as-text / `.pyc` decompiler / Ghidra).

2. **Verify the extraction landed both Klipper landmark paths.** Without re-reading this
   chapter's excerpts, *predict* where the `[prtouch_v3]` config section must live, then
   confirm it: open
   `rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg` and find the
   `[prtouch_v3]` header. State the two halves of the Klipper contract you've now seen
   agree (the loader filename and the config section) and why that's a Chapter-1
   two-source corroboration.

3. **Classify the two MCU/host binaries.** Run
   `file binaries/prtouch_v3.o binaries/prtouch_v3_wrapper.cpython-39.so` and, from the
   output alone, answer: which is the *MCU branch* and which is the *host branch* of the
   fork? Which is **stripped** (and what does that cost you later)? Which carries
   `debug_info` (and what does that buy you)? Tie each to a future volume.

4. **Generalize to a target of your own (filesystem-type recognition).** Download a router
   or printer firmware image you have the right to analyze. Run `binwalk firmware.img` and
   read the offset table. Identify whether its rootfs is **squashfs, jffs2, or ubifs**,
   and name the matching unpacker from §7 step 3. *Do not necessarily extract it* — the
   gradeable result is: the binwalk line that identifies the filesystem, the type, and the
   one tool you'd use. If it *is* squashfs, carve and `unsquashfs -d rootfs/` it, then run
   the Chapter-2 first-three-commands to identify its OS and interpreter.

> **Checkpoint.** You can now take a vendor firmware blob, recognize its container layers,
> locate the read-only filesystem partition, and unpack it into a browsable tree with the
> matching tool — keeping that tree as a derived, re-extractable artifact rather than
> committing it. You've seen the extraction's payoff first-hand: the K2 Plus host loader
> at the canonical `klippy/extras/` path, the `[prtouch_v3]` config at the canonical
> `config/<MODEL_BOARD>/` path, and the MCU/host binaries cleanly classified by `file`.
> Next chapter: **read the readable layer first** — open that host Python and map the
> public surface (gcode commands, config params, the host↔MCU command vocabulary) before
> touching a single binary.
