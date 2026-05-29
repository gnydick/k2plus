# RE 101 · Chapter 4 — Orienting in the Rootfs: OS, Interpreter, and CPU

> **Objective.** After this chapter you can, from a freshly unpacked rootfs and *before*
> you open a single binary, fix the three facts that govern every later tool choice:
> the **distro and version**, the **exact language-interpreter version**, and the
> **CPU/architecture**. You'll read them out of the files the build system was forced to
> leave behind, you'll learn which line on this very target *looks* like it says "Tina
> Linux" (and the file that corrects it), and you'll be able to explain why a 32-bit
> little-endian ARM answer pre-decides your Ghidra and `readelf` flags four chapters from
> now.

---

## 1. Concept — the three facts that pre-decide every tool

Chapter 3 got you a tree of files on disk: an unpacked rootfs and the MCU binaries pulled
out into `binaries/`. That is raw material, not orientation. Before you reach for a
disassembler you have to answer one compound question: **what OS and interpreter am I
dealing with, on what CPU?** Three facts, and each one forks the road downstream:

1. **The distro + version.** This tells you which package manager and which release-file
   conventions apply, where the standard library lives, and — crucially — which *related*
   distro you might be confusing it with. Embedded vendors fork each other's images; a
   one-word misread here ("Tina Linux" vs "OpenWrt") sends you to the wrong source tree,
   the wrong toolchain feed, and the wrong community writeups.
2. **The exact interpreter version.** For a Python-driven device this decides whether a
   `.pyc` is even decompilable and *with which tool* (`uncompyle6` for ≤3.8, `decompyle3`
   for 3.9), which C-API ABI a native extension was built against, and which standard-
   library quirks (dict ordering, f-string opcodes, `match` statements) you may encounter.
   "Python 3" is not an answer; "3.9.12" is.
3. **The CPU / architecture string.** Bitness (32 vs 64), endianness (LE vs BE), and ISA
   (ARM / AArch64 / MIPS / x86) decide the disassembler's processor module, the
   `readelf`/`objdump` target, the **image base** Ghidra will assume for a raw `.bin`, and
   the width and byte-order of every integer you'll later read out of a struct by hand.

The good news: a well-behaved Linux image *hands you all three for free*. It is not a
reverse-engineering problem — it is a **reading** problem. The build system writes a
machine-readable release file (`/etc/os-release`, a freedesktop standard) and the distro
usually writes its own (`/etc/openwrt_release` here). The interpreter ships a package
manifest with an exact version. The architecture is a literal string in both release
files. The skill is knowing *which* files, reading *all* of them (not the first one that
looks right), and noticing when two fields tempt two different conclusions.

This is the same evidence discipline from Chapter 1, applied to the cheapest possible
findings: each of the three facts is recoverable from **two** independent files, so each
can be `CONFIRMED` in the Chapter-1 sense without ever touching a decompiler. We will do
exactly that — and we will watch one field (`DISTRIB_INFO='tina.…'`) try to refute the
distro fact, and lose to a second file.

---

## 2. The three commands, and the files they read

The project's own field notes state the move in one breath. Verbatim from
`course/02_getting_artifacts.md:26-40` — the "orient yourself" block plus the *why* and
the pitfall it ends on:

```text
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
```

And the pitfall, immediately after (`course/02_getting_artifacts.md:42-44`):

```text
> **Pitfall caught here:** the board advertises OpenWrt, *not* "Tina Linux"
> (Allwinner's related distro). They're easy to confuse; check the actual files.
```

The rest of this chapter is the *deep* version of those four lines: we read each file in
full, point at the landmark fields, watch the Tina trap spring, and trace each fact to
the downstream flag it sets.

---

## 3. Worked example — read `/etc/os-release` in full

`/etc/os-release` is a freedesktop standard: a flat list of `KEY="value"` shell-style
assignments that any tool can `source`. OpenWrt extends it with `OPENWRT_*` keys. Here is
the **entire file**, verbatim, exactly as it sits in the unpacked rootfs
(`rootfs/etc/os-release:1-19`):

```text
NAME="OpenWrt"
VERSION="21.02-SNAPSHOT"
ID="openwrt"
ID_LIKE="lede openwrt"
PRETTY_NAME="OpenWrt 21.02-SNAPSHOT"
VERSION_ID="21.02-snapshot"
HOME_URL="https://openwrt.org/"
BUG_URL="https://bugs.openwrt.org/"
SUPPORT_URL="https://forum.openwrt.org/"
BUILD_ID="r0-bdf710c83"
OPENWRT_BOARD="t113_i-CR0CN240110C10/generic"
OPENWRT_ARCH="arm_cortex-a7_neon"
OPENWRT_TAINTS="no-all glibc busybox"
OPENWRT_DEVICE_MANUFACTURER="OpenWrt"
OPENWRT_DEVICE_MANUFACTURER_URL="https://openwrt.org/"
OPENWRT_DEVICE_PRODUCT="Generic"
OPENWRT_DEVICE_REVISION="v0"
OPENWRT_RELEASE="OpenWrt 21.02-SNAPSHOT 5.0"
```

Nineteen lines, and four of them answer two of our three questions outright. Walk the
landmarks — each is a field a downstream chapter will lean on:

1. **`NAME="OpenWrt"`** + **`ID="openwrt"`** (lines 1, 3). The distro is **OpenWrt**, full
   stop. `NAME` is the display string; `ID` is the lowercase machine token you'd switch on
   in a script. `ID_LIKE="lede openwrt"` (line 4) records OpenWrt's lineage from the LEDE
   fork — useful trivia, *not* a sign you're on a different distro.
2. **`VERSION="21.02-SNAPSHOT"`** + **`VERSION_ID="21.02-snapshot"`** (lines 2, 6). The
   release is the **21.02** branch, a *snapshot* (a rolling build off that branch, not a
   tagged point release). `PRETTY_NAME` (line 5) concatenates the two for humans. This
   pins which OpenWrt feeds, kernel, and BusyBox era you're looking at.
3. **`OPENWRT_BOARD="t113_i-CR0CN240110C10/generic"`** (line 11). The **board id**. The
   left half, `t113_i`, names the SoC family (Allwinner **T113**); the right half,
   `CR0CN240110C10`, is Creality's board revision code. You will see this exact token again
   when you go to pick the matching printer config — Creality ships per-board config dirs
   keyed off this string. Remember it now; it saves a search later.
4. **`OPENWRT_ARCH="arm_cortex-a7_neon"`** (line 12). The **architecture**. `arm` (not
   `aarch64`) means **32-bit ARM**; `cortex-a7` is the core; `neon` is the SIMD feature
   level. 32-bit ARM on a Cortex-A7 is little-endian — that fact (LE) is the one you'll
   bake into every `u32` read in RE 301. (Confirm endianness from the binaries themselves
   in §6; never *assume* it from the core name alone, even when you'd be right.)
5. **`OPENWRT_TAINTS="no-all glibc busybox"`** (line 13). The **userspace** marker. The
   `busybox` taint says the coreutils are BusyBox applets, not GNU — so `grep`, `sed`,
   `find`, `awk`, even `ls` may differ subtly in flags and output from what your muscle
   memory expects on a desktop. (This is exactly why the project's SSH-review rule
   transfers files to the local host before scanning them, rather than grepping
   server-side on the A7.) The `glibc` taint, conversely, tells you the C library is glibc,
   not musl — relevant the moment you go to read shared-library imports.

From this one file we already have **distro = OpenWrt 21.02-SNAPSHOT**, **board =
t113_i-CR0CN240110C10**, **arch = arm_cortex-a7_neon (32-bit ARM)**, and **userspace =
BusyBox**. Two of our three facts are done, and the third (the interpreter) is a different
file (§5).

This matches the project charter's CONFIRMED statement word for word. From
`CLAUDE.md:144`:

```text
- **Linux userspace**: CONFIRMED (2026-05-27) via `/etc/os-release`: the K2 Plus runs **OpenWrt 21.02-SNAPSHOT** (BusyBox userspace) on an **Allwinner T113** (`arm_cortex-a7_neon`, dual Cortex-A7), board `t113_i-CR0CN240110C10` — NOT "Tina Linux" (Tina is the related Allwinner distro; this image is OpenWrt-branded). Standard tools may behave subtly differently. Check `/etc/os-release` and `/etc/openwrt_release`. The MCUs are separate **GD32F303** parts (120 MHz), not the T113.
```

Two things in that charter line are doing real work and you should not skim them. First,
*"Check `/etc/os-release` **and** `/etc/openwrt_release`"* — two files, on purpose, which
is the Chapter-1 two-source rule applied to orientation. Second, the closing clause: *"The
MCUs are separate **GD32F303** parts (120 MHz), not the T113."* The CPU you just read
(`arm_cortex-a7_neon`, the T113) is the **host** processor that runs Python and Klipper.
The actual motion/sensor microcontrollers are a *different* chip on a *different*
architecture. Getting the host arch right does **not** mean you know the MCU arch — that's
a separate orientation pass on `binaries/*.o`, and it has a different answer. Conflating
the two is how people try to load an MCU `.bin` into Ghidra with the host's image base and
get garbage.

---

## 4. Landmark walkthrough — the `tina.*` trap, sprung and corrected

Now the second release file, and the pitfall the charter warned about. Read
`/etc/openwrt_release` in full, verbatim (`rootfs/etc/openwrt_release:1-9`):

```text
DISTRIB_ID='OpenWrt'
DISTRIB_RELEASE='21.02-SNAPSHOT'
DISTRIB_REVISION='r0-bdf710c83'
DISTRIB_TARGET='t113_i-CR0CN240110C10/generic'
DISTRIB_ARCH='arm_cortex-a7_neon'
DISTRIB_DESCRIPTION='OpenWrt 21.02-SNAPSHOT'
DISTRIB_TAINTS='no-all glibc busybox'
DISTRIB_INFO='tina.112052.20260508.032147'
TINA_VERSION='5.0'
```

Most of this is a faithful echo of `/etc/os-release` under OpenWrt's older `DISTRIB_*`
key names — and that redundancy is the point: it's your **second independent source** for
the same three facts.

- `DISTRIB_ID='OpenWrt'` (line 1) — re-confirms **distro = OpenWrt**.
- `DISTRIB_RELEASE='21.02-SNAPSHOT'` (line 2) — re-confirms **version = 21.02-SNAPSHOT**.
- `DISTRIB_TARGET='t113_i-CR0CN240110C10/generic'` (line 4) — re-confirms the **board id**,
  here under the name `DISTRIB_TARGET` (same value as `OPENWRT_BOARD`). When you later go
  to select a config, this is the field you match against.
- `DISTRIB_ARCH='arm_cortex-a7_neon'` (line 5) — re-confirms the **arch**.
- `DISTRIB_TAINTS='no-all glibc busybox'` (line 7) — re-confirms **BusyBox userspace**.

Two files, five fields, all agreeing. By the Chapter-1 rule, distro + version + board +
arch + userspace are each now **CONFIRMED** (two independent sources, both cited). Cheapest
CONFIRMED you will ever earn.

**Then line 8 springs the trap:**

```text
DISTRIB_INFO='tina.112052.20260508.032147'
TINA_VERSION='5.0'
```

`DISTRIB_INFO` literally starts with the string **`tina.`**, and the very next line is
**`TINA_VERSION='5.0'`**. A tired reader writes "the device runs **Tina Linux**" in their
notes and moves on. That is wrong, and it is exactly the misread the charter calls out
(`CLAUDE.md:144`): *"NOT 'Tina Linux' (Tina is the related Allwinner distro; this image is
OpenWrt-branded)."*

Why is it wrong, and how do you *know*? Trace the evidence, don't trust the suggestive
substring:

- **Tina is real, and it is adjacent.** Tina Linux is Allwinner's own OpenWrt-derived BSP
  distribution for their SoCs (the T113 is an Allwinner part). So the `tina.*` build stamp
  and `TINA_VERSION` are genuine — they record that this image was *built from* Allwinner's
  Tina SDK / build feeds. That is provenance, not identity. `DISTRIB_INFO` is a build
  fingerprint (`tina.<build#>.<date>.<time>`), not a distro name field.
- **Every *identity* field disagrees with "Tina."** `NAME`, `ID`, `PRETTY_NAME` in
  os-release and `DISTRIB_ID`, `DISTRIB_DESCRIPTION` here all say **OpenWrt**. The fields
  whose *job* is to name the distro unanimously say OpenWrt; the only field that says
  "tina" is a build-info string whose job is to record *which build feed produced the
  image*.
- **The decisive correction is the other file.** This is the §3↔§4 two-source pairing
  paying off: the `tina.*` line lives in `/etc/openwrt_release`, and the file that corrects
  the misread is **`/etc/os-release`** (line 1, `NAME="OpenWrt"`; line 5,
  `PRETTY_NAME="OpenWrt 21.02-SNAPSHOT"`). When a build-info field and the canonical
  identity file disagree about "what distro is this," the identity file wins, and you cite
  it.

So the correct note is: **OpenWrt 21.02-SNAPSHOT, built from Allwinner's Tina SDK (build
`tina.112052.20260508.032147`, `TINA_VERSION 5.0`)** — *not* "Tina Linux." The cost of the
wrong note is not cosmetic: it would point you at Allwinner's Tina source tree and forums
instead of mainline OpenWrt's, and at the wrong package-feed conventions, for the rest of
the project. One substring, hours lost.

> **Lesson generalized.** A field that *contains* a name is not a field whose *job* is to
> assert that name. Always read the field whose semantics are "the distro is X"
> (`NAME`/`ID`/`DISTRIB_ID`) over a field whose semantics are "this was built by/from X"
> (`DISTRIB_INFO`, `BUILD_ID`). When in doubt, the freedesktop-standard `/etc/os-release`
> identity fields are authoritative; vendor `*_INFO` strings are provenance.

---

## 5. Worked example — pin the exact interpreter version

Distro and CPU come from the release files. The **interpreter version** does not — it
comes from the interpreter's own package manifest. "Python 3" is visible everywhere; the
question is *3.9-what*, because that exact number picks your `.pyc` decompiler and your
native-extension ABI.

Two steps. First, **which Python binary even exists?** A glob of `rootfs/usr/bin/python3*`
returns exactly two entries:

```text
rootfs/usr/bin/python3
rootfs/usr/bin/python3.9
```

The versioned name `python3.9` already narrows you to the 3.9 *series* (the unversioned
`python3` is the generic launcher name for the same interpreter). But the series is not the
patch level, and `.pyc` decompilers and C-API ABIs can care about the patch level. For the
exact version, read the package manifest OpenWrt's `opkg` left behind. Verbatim, the whole
control file (`rootfs/usr/lib/opkg/info/python3-base.control:1-16`):

```text
Package: python3-base
Version: 3.9.12-1
Depends: libc, librt, libpthread, libpthread, zlib, libpython3-3.9
Source: /data2/112052/code/SDK/jenkins_test/kl_C4408_V2/openwrt/package/feeds/lang/python/python3
SourceName: python3-base
License: Python/2.0
LicenseFiles: LICENSE Doc/copyright.rst Doc/license.rst Modules/_ctypes/darwin/LICENSE Modules/_ctypes/libffi_osx/LICENSE Modules/expat/COPYING
Section: lang
SourceDateEpoch: 1722154739
CPE-ID: cpe:/a:python:python
Maintainer: Jeffery To <jeffery.to@gmail.com>
Architecture: arm_cortex-a7_neon
Installed-Size: 137540
Description:  This package contains only the interpreter and the bare minimum
 for the interpreter to start.
```

Landmarks in this manifest:

1. **`Version: 3.9.12-1`** (line 2). There it is — the **exact interpreter version is
   3.9.12** (the `-1` is the OpenWrt package revision, not part of the Python version). This
   is the number that matters: 3.9 puts you in `decompyle3` territory for `.pyc` (not
   `uncompyle6`, which tops out at 3.8), and 3.9's C-API ABI is what any native extension on
   this device was compiled against.
2. **`Depends: … libpython3-3.9`** (line 3) — cross-confirms the 3.9 *series* from a second
   field in the same file (the shared-library package is named for the minor version).
3. **`Architecture: arm_cortex-a7_neon`** (line 12) — and here is your *third* independent
   sighting of the arch string, now stamped on the interpreter package itself. The Python
   that runs Klipper was built for `arm_cortex-a7_neon`, consistent with §3 and §4.
4. **`Source: /data2/.../jenkins_test/kl_C4408_V2/openwrt/package/feeds/lang/python/…`**
   (line 4) — provenance: built on Creality's Jenkins, from the OpenWrt `lang/python` feed.
   Note `openwrt` in the path, not `tina` — another quiet corroboration of §4's verdict.

The companion `rootfs/usr/lib/opkg/info/python3.control:1-3` carries the same version on
the umbrella package, for completeness:

```text
Package: python3
Version: 3.9.12-1
Depends: libc, librt, libpthread, python3-light, python3-unittest, python3-ncurses, python3-ctypes, python3-pydoc, python3-decimal, python3-multiprocessing, python3-urllib, python3-readline, python3-gdbm, python3-xml, python3-sqlite3, python3-logging, python3-distutils, python3-codecs, python3-email, python3-openssl, python3-cgi, python3-cgitb, python3-dbm, python3-lzma, python3-asyncio
```

So the interpreter fact is **CONFIRMED**: the versioned binary name `python3.9` (source ①,
the filesystem) and `Version: 3.9.12-1` in *two* manifests (source ②, the package
database) agree on **Python 3.9.12**. This matches the charter's *"The K2 Plus host
interpreter is **Python 3.9**"* (`CLAUDE.md:143`).

One more orientation reflex while we're here: confirm the *binary* is what the manifest
claims, with `file`. The exact tool output, verbatim:

```text
$ file rootfs/usr/bin/python3.9 rootfs/usr/bin/python3
rootfs/usr/bin/python3.9: ELF 32-bit LSB executable, ARM, EABI5 version 1 (SYSV), dynamically linked, interpreter /lib/ld-linux-armhf.so.3, for GNU/Linux 3.2.0, stripped
rootfs/usr/bin/python3:   ELF 32-bit LSB executable, ARM, EABI5 version 1 (SYSV), dynamically linked, interpreter /lib/ld-linux-armhf.so.3, for GNU/Linux 3.2.0, stripped
```

Read it as your fourth, *self-contained* confirmation of the architecture — and your first
hard evidence of **endianness**: `ELF 32-bit **LSB**` = Least-Significant-Byte-first =
**little-endian**, and `ARM` (not `AArch64`) = **32-bit**. The dynamic-linker path
`/lib/ld-linux-armhf.so.3` (`armhf` = ARM hard-float) and the glibc-style loader line are
consistent with the `glibc` taint from §3. This is the moment you *stop assuming*
little-endian from the core name and *know* it from the file header — exactly the u32
byte-order assumption you will rely on in RE 301's table-reading.

> **Note on what's NOT here.** On the live device `python3` is a symlink to `python3.9`.
> In this unpacked-on-Windows tree both names came out as identical 5480-byte regular
> files (symlinks don't survive that extraction), which is why `file` reports the same ELF
> for both. The *fact* — one interpreter, version 3.9.12, 32-bit LE ARM — is unchanged;
> only the symlink representation is lost. Knowing your *extraction host* can mangle
> symlinks/permissions is itself part of orienting (it's why the project keeps the rootfs
> gitignored and re-derivable rather than trusting the on-disk metadata).

---

## 6. How the three facts fan out into tool choices (diagram)

You now hold three CONFIRMED facts: **OpenWrt 21.02-SNAPSHOT / board t113_i-CR0CN240110C10**,
**Python 3.9.12**, **32-bit little-endian ARM (host)**. Their entire purpose is to
pre-decide the next tool. Two more `file` outputs make the artifact-type branch concrete —
captured verbatim for the two binaries Chapter 3 pulled into `binaries/`:

```text
$ file binaries/prtouch_v3_wrapper.cpython-39.so binaries/prtouch_v3.o
binaries/prtouch_v3_wrapper.cpython-39.so: ELF 32-bit LSB shared object, ARM, EABI5 version 1 (SYSV), dynamically linked, stripped
binaries/prtouch_v3.o:                     ELF 32-bit LSB relocatable, ARM, EABI5 version 1 (SYSV), with debug_info, not stripped
```

Three things to read straight off those two lines, *because* you did §3–§5 first: both are
`32-bit LSB ARM` — exactly the host arch you confirmed, so the host `.so` will load in
Ghidra with the **ARM:LE:32** processor and `u32`s are little-endian; the `.so` is
`stripped` (RE 301's whole name-recovery problem) while the MCU `.o` is `not stripped, with
debug_info` (RE 201 gets symbols for free). The decision tree:

```{mermaid}
flowchart TB
  START["Freshly unpacked rootfs<br/>(Ch.2 done)"]

  START --> OSR["read /etc/os-release<br/>+ /etc/openwrt_release"]
  OSR --> DISTRO["distro+version: OpenWrt 21.02-SNAPSHOT<br/>(NOT Tina — see DISTRIB_INFO trap)"]
  OSR --> BOARD["OPENWRT_BOARD / DISTRIB_TARGET<br/>= t113_i-CR0CN240110C10<br/>(host CPU = Allwinner T113)"]
  OSR --> ARCH["OPENWRT_ARCH / DISTRIB_ARCH<br/>= arm_cortex-a7_neon<br/>⇒ 32-bit ARM, little-endian"]
  OSR --> TAINT["OPENWRT_TAINTS = busybox<br/>⇒ BusyBox applets, GNU flags differ"]

  START --> MAN["read interpreter manifest<br/>python3-base.control"]
  MAN --> PY["interpreter = Python 3.9.12<br/>(binary name python3.9 confirms series)"]

  BOARD -. "config selection later" .-> CFGSEL["match board id to<br/>Creality per-board printer.cfg"]

  ARCH --> FT{"file &lt;artifact&gt;<br/>— what TYPE?"}
  PY --> FT

  FT -->|".pyc bytecode"| DEC["Py3.9 ⇒ decompyle3<br/>(uncompyle6 only ≤3.8)"]
  FT -->|".cpython-39.so<br/>native ELF, stripped"| GH["Ghidra ARM:LE:32<br/>+ strings; name recovery (RE 301)"]
  FT -->|".o / .elf<br/>ARM, not stripped"| RE["readelf -h / Ghidra<br/>ARM:LE:32; symbols present (RE 201)"]

  TAINT -. "subtle tool-behavior differences" .-> GH
  TAINT -. "transfer-then-scan locally" .-> RE
```

The dotted edges are the deferred payoffs: the **board id** is the key you'll match when
you pick the right `printer.cfg`, and the **BusyBox taint** is the standing warning that
on-device tooling behaves subtly differently (so you scan locally). The solid spine is the
forced sequence: *os-release → arch+interpreter → `file` the artifact → the one correct
tool.* Note the architecture answer feeds **all three** artifact branches — it is the most
reused of the three facts, which is why getting its endianness and bitness right (from the
ELF header, §5) is non-negotiable.

---

## 7. Recreate-anywhere recipe

The target was an OpenWrt/Allwinner print head; the *move* is the same on any unpacked
Linux (or Linux-ish) image — router firmware, a phone system partition, a Docker image, a
car-infotainment rootfs.

1. **Read the OS identity, from two files.** Always `/etc/os-release` first (freedesktop
   standard; `NAME`/`ID`/`VERSION_ID` are authoritative). Then the distro's *own* release
   file if it has one (`/etc/openwrt_release`, `/etc/lsb-release`, `/etc/redhat-release`,
   `/etc/debian_version`, `/etc/alpine-release`). Two files agreeing = CONFIRMED distro +
   version, for free.
2. **Read the architecture string, then confirm it from a binary.** Take `OPENWRT_ARCH` /
   `DISTRIB_ARCH` (or infer from the package arch on other distros: `armhf`, `aarch64`,
   `x86_64`, `mips`), then *verify* bitness and **endianness** from an actual ELF header
   (`file <bin>` → `32-bit LSB`/`64-bit MSB`; or `readelf -h`). Never assume endianness from
   a core name.
3. **Find the board / SoC id.** `OPENWRT_BOARD`/`DISTRIB_TARGET` here; elsewhere a device
   tree (`/proc/device-tree/model`, `/sys/firmware/devicetree/...`), `/proc/cpuinfo`, or a
   U-Boot env. You need this for config selection and for any later raw-`.bin` image base.
4. **Pin the exact interpreter version from its manifest, not its name.** Identify the
   runtime that drives the device (Python, Node, Lua, a JVM, a Go binary), find the
   versioned binary *and* its package manifest (`opkg` control files,
   `dpkg -s`/`/var/lib/dpkg/status`, `rpm -q`, `apk info`), and record the patch level. For
   Python this picks the `.pyc` decompiler (`decompyle3` ≥3.9, `uncompyle6` ≤3.8) and the
   C-API ABI.
5. **Note the userspace flavor.** BusyBox vs GNU coreutils vs musl-vs-glibc changes tool
   flags and library imports. The `OPENWRT_TAINTS`/`DISTRIB_TAINTS` line states it here;
   elsewhere check `ls -l /bin/sh`, `ldd --version`, or the presence of `busybox`.
6. **Write the four facts down before opening a disassembler.** Distro+version, board/SoC,
   arch (with bitness+endianness), interpreter version — plus the file *type* of each
   artifact (`file *`). This four-line note is the contract every later chapter reads.

**What changes off-target.** No `/etc/os-release` (very old or very minimal image)? Fall
back to `/etc/issue`, the package DB, or kernel strings. Not Linux at all (an RTOS / bare
firmware)? There's no release file — you orient from the *binary*: `file`/`readelf` for
arch and bitness, the reset vector / vector table for the image base, and embedded version
strings. 64-bit target? Your later struct reads use 8-byte pointers and `u64`. Big-endian
(some MIPS/PowerPC gear)? Flip every multi-byte read — which is precisely why step 2
*verifies* endianness instead of guessing it.

---

## 8. Pitfalls

- **The `tina.*` misread (the headline trap).** `DISTRIB_INFO='tina.112052.20260508.032147'`
  and `TINA_VERSION='5.0'` in `/etc/openwrt_release:8-9` tempt you to write "Tina Linux."
  *Symptom:* notes say a distro that no `NAME`/`ID`/`DISTRIB_ID` field supports. *Fix:* read
  the identity fields (`/etc/os-release:1`, `:5` → `OpenWrt`); a `*_INFO`/build-stamp field
  is *provenance* (built from the Tina SDK), not identity. Record "OpenWrt 21.02-SNAPSHOT,
  built from Tina SDK," never "Tina Linux."
- **Stopping at "Python 3."** The series isn't the version. *Symptom:* you reach for
  `uncompyle6` on a 3.9 `.pyc` and it chokes. *Fix:* read the manifest — `Version: 3.9.12-1`
  (`python3-base.control:2`) — and pick `decompyle3`.
- **Trusting the file *name* over the file *type*.** `prtouch_v3_wrapper.cpython-39.so`
  *looks* like a Python thing; it is a stripped native ARM ELF (`file` says `ELF … shared
  object … stripped`), so no `.pyc` decompiler touches it — it's a Ghidra job. *Fix:* always
  `file` the artifact; the type, not the extension, picks the tool (the Chapter-2 fork).
- **Assuming endianness from the core name.** "Cortex-A7 is little-endian" is true *here*
  but is a habit that bites you on a BE MIPS box. *Symptom:* every `u32` you read is
  byte-swapped garbage. *Fix:* confirm `LSB`/`MSB` from the ELF header (`file`/`readelf -h`)
  before reading any integer (§5).
- **Confusing the host CPU with the MCU CPU.** The arch you read
  (`arm_cortex-a7_neon`, the T113) is the *host*. The motion/sensor MCUs are **GD32F303**
  (`CLAUDE.md:144`) — a different chip needing its own arch/image-base orientation on
  `binaries/*.o`. *Symptom:* you load an MCU `.bin` at the host's base and decode noise.
  *Fix:* orient host and MCU separately; never carry one's arch/base to the other.
- **Forgetting the userspace is BusyBox.** *Symptom:* a `grep`/`find`/`ls` flag that works
  on your desktop fails or behaves differently on-device. *Fix:* note the `busybox` taint;
  prefer transferring files to your host and scanning them locally (the project's standing
  SSH rule).

---

## 9. Exercise

Use only files already in this repo; do not flash or command the device.

1. **The four-line orientation note.** From `rootfs/etc/os-release` *alone*, write down
   four values: distro, version, board id, and arch. (Answers: OpenWrt; 21.02-SNAPSHOT;
   `t113_i-CR0CN240110C10`; `arm_cortex-a7_neon` — lines 1/5, 2/6, 11, 12.) Then add the
   fifth, the interpreter version, and name which *other* file you had to open to get it
   and why os-release couldn't give it to you.
2. **Why arch is load-bearing — one sentence.** Explain, in a single sentence, why
   `arm_cortex-a7_neon` *plus* "32-bit, little-endian" matters for (a) the **image base /
   processor module** you'll set when you load the `.so` in Ghidra and (b) the **u32
   byte-order assumption** you'll make when you read string-tab entries by hand in RE 301.
   (Hint: the answer to both is the same word — *little-endian, 32-bit* — and it's the
   reason the §6 arch node feeds all three artifact branches.)
3. **Pitfall drill — spring and disarm the Tina trap.** Cite the **exact line** (file +
   line number) that could mislead you into writing "Tina Linux," then cite the **exact
   line** (file + line number) that corrects it, and state in one sentence the general rule
   that distinguishes the two fields. (Mislead: `rootfs/etc/openwrt_release:8`. Correct:
   `rootfs/etc/os-release:1` and/or `:5`. Rule: an identity field outranks a build-info
   field.)
4. **Generalize to a binary on your own machine.** Run `cat /etc/os-release` and
   `file $(command -v python3)` (or your nearest interpreter) on any Linux box you have.
   Write the same four-line note. Then state which of the three facts you got from
   *which* file, and identify one field on *your* machine that is a build/provenance string
   that a careless reader could mistake for the distro identity.

> **Checkpoint.** You can now stand up a freshly unpacked rootfs and, before touching a
> disassembler, fix the distro+version, the board/SoC, the host CPU (with bitness and
> endianness), and the exact interpreter version — each CONFIRMED from two independent
> files — and you can explain how each fact forks the downstream toolchain. You've also
> seen the single substring (`tina.*`) that derails this orientation and the one line that
> disarms it. Next: read the readable layer first — the host-side Python that defines the
> subsystem's public surface before any binary is opened.
