# RE 301 · Chapter 2 — Driving Ghidra Headlessly: Reproducible Batch Decompilation

> **Objective.** After this chapter you can stand up a *reproducible* headless Ghidra
> pipeline that **imports a binary once**, runs auto-analysis, **caches the project**,
> and then dumps every function's decompiled C to disk on demand — every run logged as
> evidence. You will also be able to tell a *decompiler timeout* apart from a
> *payload-buffer overflow*, which look identical from the outside and send most people
> chasing the wrong fix.

---

## 1. Concept

Chapter 1 ended at a wall: `prtouch_v3_wrapper.cpython-39.so` is `ELF … ARM … stripped`
native code, so no bytecode decompiler applies — it is a Ghidra job. The naive next move
is to open the GUI, double-click a function, and read the decompiler pane. For a toy
binary that's fine. For *this* one it is a dead end, for three reasons that generalize to
any serious target:

1. **A GUI session is not a record.** What you clicked, in what order, with which
   options, is gone the moment you close the window. A teammate (or future-you) cannot
   reproduce a claim that lives only in a screenshot. Reverse engineering is an evidence
   discipline; an un-rerunnable result is a rumor.
2. **Scale.** This `.so` has hundreds of functions and at least one that decompiles to
   **32,592 lines** of C. You do not read that in a scroll pane — you dump it to a file
   and `grep`. Batch work *must* be scripted.
3. **Resource limits bite the big ones.** The decompiler caps both how long it will work
   on one function (a **timeout**) and how large the resulting text may grow (a
   **payload buffer**). On a monster function the *default* caps fail — and the failure
   mode is the cruel one: it **looks like a timeout** when it is actually a buffer
   overflow. Diagnosing that correctly is the difference between a one-line fix and a day
   lost tuning the wrong knob.

The transferable skill is therefore not "use Ghidra" — it is **wrap a decompiler's
batch/headless entry point** so that (a) one import+analysis is cached and reused across
many extraction runs, (b) each run's exact invocation *and* output are captured as
evidence, and (c) per-function resource limits — **timeout AND output-buffer cap** — are
tuned so that even a 30k-line function returns its full body. Every decompiler with a
batch mode (Ghidra's `analyzeHeadless`, IDA's `idat -B`/IDAPython, Binary Ninja's
headless API, radare2's `r2 -q`) has the same shape; the names change, the moves don't.

> This is the workhorse chapter of Volume 301. Chapter 1 told you *which* road you're on
> (native, stripped). This chapter builds the *vehicle* you'll drive down it. Chapter 3's
> name recovery and Chapter 4's thunk resolution both consume the per-function `.c` files
> and the thunk table this pipeline produces.

---

## 2. The wrapper — one line that hides one real gotcha

Headless mode is launched by Ghidra's `support/analyzeHeadless` script. We wrap it once
so the install path lives in exactly one place and never leaks into a command line. Here
is the entire wrapper, verbatim (`scripts/ghidra_headless.sh:1-17`):

```bash
#!/usr/bin/env bash
# Headless Ghidra wrapper (bash). Forwards all args to Ghidra's analyzeHeadless
# launcher, which runs fine under git-bash / MSYS2 with a JDK on PATH.
#
# Pass paths as DRIVE + forward slashes (e.g. I:/eclipse-workspace/K2Plus/...):
# the JVM accepts forward slashes on Windows, and MSYS won't mangle a path that
# doesn't start with '/'.
#
# Usage:
#   scripts/ghidra_headless.sh <projectDir> <projectName> \
#       -import <bin> -scriptPath <scriptsDir> -postScript <Script.java> [args...]
#   scripts/ghidra_headless.sh <projectDir> <projectName> \
#       -process -scriptPath <scriptsDir> -postScript <Script.java> [args...]
set -euo pipefail
: "${GHIDRA_INSTALL_DIR:=/c/Users/Gabe E. Nydick/Downloads/ghidra_11.4.2_PUBLIC_20250826/ghidra_11.4.2_PUBLIC}"
exec "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$@"
```

Four things to read off this tiny file:

- **`set -euo pipefail`** — fail loudly. A silent no-op launch (a mistyped path, an
  unset variable) is the single most common way a headless run *appears* to succeed while
  producing nothing. `-u` turns an unset `GHIDRA_INSTALL_DIR` into an error instead of an
  empty string; `-e` aborts on the first failing command.
- **The `${VAR:=default}` form** lets you override the install dir from the environment
  but bakes in a working default — so the wrapper is portable without editing.
- **`exec "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$@"`** — the wrapper adds nothing
  but the path; *every* argument flows straight through to `analyzeHeadless`. That is the
  whole point: one place for the install path, full headless syntax for everything else.
- **The path gotcha**, called out in the wrapper's own comment and worth its own
  landmark below: pass paths as **drive + forward slashes** (`I:/eclipse-workspace/...`),
  never a leading-slash POSIX path.

The source notes state the doctrine the wrapper enforces (`course/06_ghidra_headless.md:9-18`,
verbatim):

```text
## Why headless, always, for batch work

The CLAUDE.md rule for this project is blunt: *do not interact with the Ghidra GUI
for batch work, results are not reproducible.* Reasons:

- **Reproducibility.** A scripted run is a command you can re-run and a teammate (or
  future-you) gets identical output. GUI clicking is not a record.
- **Scale.** This `.so` has thousands of functions; some are 30,000+ lines decompiled.
  You are not reading those in a GUI scroll pane — you dump them to files and grep.
- **Automation.** Name recovery, thunk resolution, targeted re-decompiles — all are
  scripts (Chapters 7–8, 10).
```

The parenthetical "(Chapters 7–8, 10)" in that quote is the **source-note** numbering
(`course/0X`), not this volume's. In published RE 301 terms it maps to **Chapter 3** (name
recovery), **Chapters 4–5** (thunk resolution and the helper bodies), **Chapter 6**
(targeted re-decompiles, the method-table chase), with the **Chapter 7** annotation
pipeline applying the maps and **Chapter 10** verifying them.

### Landmark — the forward-slash path gotcha under MSYS

The launcher hands your arguments to a **Windows JVM**, but you are typing them in
**git-bash / MSYS2**. MSYS has a "helpful" path-translation layer: an argument that looks
like a POSIX absolute path — `/i/eclipse-workspace/...` — gets rewritten into something
the JVM won't recognize. The fix, documented in both the wrapper and the source notes
(`course/06_ghidra_headless.md:36-40`, verbatim):

```text
> **Path gotcha under git-bash:** the launcher hands your arguments to a Windows
> JVM. Pass paths as **drive + forward slashes** (`I:/eclipse-workspace/K2Plus/...`).
> The JVM accepts forward slashes on Windows, and MSYS won't mangle a path that
> doesn't start with `/`. (A leading-slash POSIX path like `/i/...` *would* be
> rewritten and confuse the JVM.)
```

The rule generalizes beyond Ghidra: **whenever a Unix-ish shell feeds paths to a native
Windows tool, prefer `DRIVE:/with/forward/slashes`.** Forward slashes are accepted by
nearly every Windows API, and a non-leading-slash path is invisible to MSYS's rewriter.
You can *see* the translation worked in the import log — the very next chapter's evidence
shows Ghidra echoing the path back as a clean URL:
`IMPORTING: file:///I:/eclipse-workspace/K2Plus/binaries/prtouch_v3_wrapper.cpython-39.so`
(`evidence/2026-05-28_ghidra_full_thunks.log:47`). If MSYS had mangled it, that line
would name a garbage path or the run would have aborted under `set -e`.

---

## 3. The two-phase model: import once, process many

The expensive part of a headless run is **auto-analysis** — disassembly, function
discovery, constant propagation, the decompiler switch analysis. For this `.so` that is
~35 seconds *every time* (we'll read the exact breakdown in §6). You do not want to pay it
on every extraction. So the pipeline splits in two, exactly as the source notes prescribe
(`course/06_ghidra_headless.md:58-66`, verbatim):

```text
Two phases in practice:

1. **Import + analyze once.** `-import the.so` runs auto-analysis (minutes). *Keep*
   the project (don't `-deleteProject`) — analysis is expensive and you'll run many
   scripts against it.
2. **Re-run scripts against the saved project** with `-process` instead of `-import`.
   Each script is a `-postScript`.

Every run's invocation + output goes to `evidence/ghidra_<timestamp>_<purpose>.log`
so claims are traceable to a specific run.
```

The standard headless syntax the wrapper forwards (`course/06_ghidra_headless.md:44-51`,
verbatim):

```bash
bash scripts/ghidra_headless.sh \
    <projectDir> <projectName> \
    -import <binary> \                 # first run: import + auto-analyze
    -scriptPath ghidra_scripts \
    -postScript <YourScript.java> [args...] \
    # add -deleteproject to discard; OMIT it to KEEP the project for re-use
```

The load-bearing flags:

- **`-import <binary>`** — *first run only*. Imports the file, runs auto-analysis, and
  (because we do **not** pass `-deleteProject`) leaves a saved `.gpr` project on disk. The
  log proves the save: `REPORT: Save succeeded for: /prtouch_v3_wrapper.cpython-39.so`
  (`evidence/2026-05-28_ghidra_full_thunks.log:139`).
- **`-process`** — *every subsequent run*. Re-opens the **already-analyzed** project and
  runs your script against it. No re-analysis. This is the cache.
- **`-scriptPath ghidra_scripts`** — where your `.java` scripts live. In the run log you
  can see this directory injected into Ghidra's script search path
  (`evidence/2026-05-28_ghidra_full_thunks.log:26`).
- **`-postScript <Script.java> [args...]`** — the script to run after analysis, plus its
  arguments (passed to `getScriptArgs()` inside the script).

One practical refinement from the notes: when the redirect and quoting get fiddly across
shells, **wrap the whole invocation — including the `> log 2>&1` redirect — in a one-shot
`.sh` driver** and run that, so no `>` or quoted path has to survive a cross-shell call
(`course/06_ghidra_headless.md:53-56`). That is exactly how the evidence logs in this
chapter were produced: each begins with a hand-written `[start] … projectDir … import …`
banner and ends with `[end] …`, lines the driver script wrote around the Ghidra
invocation (`evidence/2026-05-28_ghidra_full_thunks.log:1-5,141`).

---

## 4. The scripts — what each one does

A headless run does nothing useful without a script to run *after* analysis. Scripts are
Java classes extending `GhidraScript`. The objects you reach for constantly
(`course/06_ghidra_headless.md:71-78`): `currentProgram` (the loaded binary),
`getFunctionManager()` (enumerate/lookup functions), and `DecompInterface`
(`ifc.decompileFunction(f, timeout, monitor)` → C text via
`res.getDecompiledFunction().getC()`).

The project's script table (`course/06_ghidra_headless.md:82-90`, verbatim):

```text
| Script | Job | Chapter |
|---|---|---|
| `DecompileAllToFolder.java` | dump every function's C to a folder | 6 |
| `HeadlessDecompile.java` | decompile one function by addr/symbol | 6 |
| `ExtractCythonStringTab.java` | pull the `__pyx_string_tab` strings | 7 |
| `DumpThunksAndRetryDecomp.java` | dump PLT thunk table + retry the giant funcs | 8, 9 |
| `DecompileStringXrefs.java` | find a string, decompile what references it | 7 |
| `DecompileMethodDefs.java` | follow a `PyMethodDef`'s fn pointer + callees | 13 |
| `DecompileFuncAddr.java` | decompile by *raw entry address* (+callees), defining the function if Ghidra didn't | 13 |
```

The "Chapter" column above is the **source-note** numbering (the `course/0X` draft), not
the published RE 301 numbering — RE 301 has only eleven chapters, so the `7`/`8, 9`/`13`
entries do not map to chapters in this volume. In published terms: `DecompileMethodDefs`,
`DecompileFuncAddr`, and `DecompileStringXrefs` are all walked in **Chapter 6** (the
method-table chase, §4–§6); `ExtractCythonStringTab` is the *failing* tool dissected in
**Chapter 8** (reloc-walk when Ghidra can't see the string table); and
`DumpThunksAndRetryDecomp` is used here in **Chapter 2** and again in Chapters 4 and 5.

This chapter teaches the two **dump-to-disk** scripts (`HeadlessDecompile`,
`DecompileAllToFolder`) and the **diagnose-the-monster** script
(`DumpThunksAndRetryDecomp`). Chapter 3 recovers names from the `__pyx_string_tab` (by the
structural reloc-walk, not by `ExtractCythonStringTab`, which Chapter 8 shows fails on this
binary); Chapter 4 uses the thunk half of `DumpThunksAndRetryDecomp`.

### 4a. `HeadlessDecompile.java` — one `.c` per function, dir as a script arg

The bulk-dumper that takes its output directory as a **script argument** (not a GUI
prompt — that's the whole difference from `DecompileAllToFolder`). Here it is in full
(`ghidra_scripts/HeadlessDecompile.java:1-52`, verbatim):

```java
// Headless decompiler: writes one .c per function to an output dir.
// Args: <outputDir> [funcNameSubstr1 funcNameSubstr2 ...]
// If name filters are given, only functions whose name contains any filter are emitted.
// Unlike DecompileAllToFolder.java this takes the dir as a script arg (no GUI prompt).
import java.io.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;

public class HeadlessDecompile extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) { printerr("usage: HeadlessDecompile <outDir> [nameFilter...]"); return; }
        File outDir = new File(args[0]);
        outDir.mkdirs();
        String[] filters = new String[Math.max(0, args.length - 1)];
        for (int i = 1; i < args.length; i++) filters[i-1] = args[i];

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);

        Listing listing = currentProgram.getListing();
        FunctionIterator funcs = listing.getFunctions(true);
        int count = 0, emitted = 0;
        while (funcs.hasNext()) {
            monitor.checkCanceled();
            Function f = funcs.next();
            count++;
            String name = f.getName();
            if (filters.length > 0) {
                boolean match = false;
                for (String flt : filters) if (name.contains(flt)) { match = true; break; }
                if (!match) continue;
            }
            File outFile = new File(outDir, name + "@" + f.getEntryPoint() + ".c");
            try (Writer w = new BufferedWriter(new OutputStreamWriter(new FileOutputStream(outFile), "UTF-8"))) {
                DecompileResults res = ifc.decompileFunction(f, 300, monitor);
                w.write("/* " + name + " @ " + f.getEntryPoint() + " */\n");
                if (!res.decompileCompleted()) {
                    w.write("/* decompile failed: " + res.getErrorMessage() + " */\n");
                } else {
                    w.write(res.getDecompiledFunction().getC());
                }
                emitted++;
            }
        }
        println("HeadlessDecompile: scanned " + count + " functions, emitted " + emitted + " to " + outDir.getAbsolutePath());
    }
}
```

Read the structure as a template you'll re-type for any decompiler:

1. **`getScriptArgs()`** — pull the output dir (and optional name filters) from the command
   line. This is what makes the run *reproducible*: the same args give the same output, and
   the args are right there in the run log.
2. **`new DecompInterface()` + `setOptions(new DecompileOptions())` + `openProgram(...)`** —
   construct the decompiler with **default options**. (Remember that word "default" — §7
   is about the moment it isn't enough.)
3. **`listing.getFunctions(true)`** — iterate every function the analysis discovered, in
   address order. `monitor.checkCanceled()` lets a long batch be interrupted cleanly.
4. **`outFile = name + "@" + entryPoint + ".c"`** — one file per function, named for both
   its symbol and its address (`FUN_000ddc1c@000ddc1c.c`). Address-in-the-filename is
   deliberate: even when the name is a meaningless `FUN_`, the address is a stable handle
   you can cross-reference against the thunk table and the string-tab map.
5. **`ifc.decompileFunction(f, 300, monitor)`** — decompile with a **300-second** timeout.
   Then the critical branch: if `!res.decompileCompleted()`, write the **error message**
   into the file instead of crashing the batch — so a single failed function never kills
   the run, and the failure is preserved *as evidence in the file itself*.

### 4b. `DecompileAllToFolder.java` — the dump-all variant

The earlier bulk dumper. Same skeleton, two instructive differences
(`ghidra_scripts/DecompileAllToFolder.java`, verbatim excerpts). It asks for the directory
**interactively** —

```java
        File outDir = askDirectory("Select output folder", "Choose");
        println("Writing decompilation to: " + outDir.getAbsolutePath());
```

— which is why `HeadlessDecompile` was written: `askDirectory` is a GUI prompt that
**stalls a truly headless run**. In headless mode prefer the script-arg form. Its per-
function timeout is also tighter:

```java
        // Timeout per function (seconds)
        int timeoutSeconds = 30;
```

and it sanitizes the fully-qualified name into a filesystem-safe one:

```java
    private static String sanitizeFileName(String s) {
        return s.replaceAll("[\\\\/:*?\"<>|\\s]+", "_");
    }
```

The two scripts bracket the timeout question nicely: 30 s here, 300 s in
`HeadlessDecompile`. Both are *fine for ordinary functions and both are wrong for the
monster* — which is the whole subject of the next two sections.

---

## 5. Running it — the import phase, with verbatim evidence

Here is the actual first-phase run that produced this chapter's evidence. The driver wrote
a banner, then invoked the wrapper with `-import` and the `DumpThunksAndRetryDecomp`
post-script. The log's head (`evidence/2026-05-28_ghidra_full_thunks.log:1-5`, verbatim):

```text
[start] 2026-05-28 11:30:16
projectDir: I:\eclipse-workspace\K2Plus\ghidra_proj
projectName: prtouch_v3_full
import: I:\eclipse-workspace\K2Plus\binaries\prtouch_v3_wrapper.cpython-39.so
retry order (helpers first, 000ddc1c last): 00026bb0 00027a8c 00026ad8 00027104 00027688 000265b0 00026af0 000299c8 0002d990 00030164 00026a6c 00030290 000269c4 000ddc1c
```

That banner *is* the reproducibility contract: project dir, project name, the exact input
binary, and the exact list of retry addresses — anyone can re-run this. Notice the retry
order is deliberate: thirteen small helper functions first, then `000ddc1c`
(`cmd_BED_MESH_CALIBRATE`) **last**, because it's the one expected to be slow.

Ghidra then loads the file and picks a language. The import block
(`evidence/2026-05-28_ghidra_full_thunks.log:47-49`, verbatim):

```text
INFO  IMPORTING: file:///I:/eclipse-workspace/K2Plus/binaries/prtouch_v3_wrapper.cpython-39.so (HeadlessAnalyzer)  
INFO  Using Loader: Executable and Linking Format (ELF) (AutoImporter)  
INFO  Using Language/Compiler: ARM:LE:32:v8:default (AutoImporter)  
```

Three confirmations in three lines, all matching Chapter 1's triage: it's loaded as
**ELF**, the language is **ARM little-endian 32-bit** (`ARM:LE:32`), and the path came
through clean as a `file:///I:/...` URL (the forward-slash gotcha, avoided). The
unresolved-imports block right after is expected and harmless — we didn't give Ghidra the
CPython shared libraries, so the `Py*` thunks resolve to names but not bodies
(`evidence/2026-05-28_ghidra_full_thunks.log:58-65`):

```text
Linking the External Programs of 'prtouch_v3_wrapper.cpython-39.so' to imported libraries...
  [librt.so.1] -> not found in project
  [libpthread.so.0] -> not found in project
  [libpython3.9.so.1.0] -> not found in project
  [libc.so.6] -> not found in project
------------------------------------------------

Resolving External Symbols of [/prtouch_v3_wrapper.cpython-39.so] - 145 unresolved symbols, no external libraries configured - skipping
```

(Those are the same `DT_NEEDED` libraries Chapter 1 read out of `strings`, and the 145
unresolved symbols are the `Py*`/`__Pyx_*` C-API imports — Chapter 4's thunk-resolution
target.)

---

## 6. The analysis breakdown and the Phase-1 result

Auto-analysis runs next, and the log prints a per-analyzer timing table. The total is the
cost you are *caching* by keeping the project (`evidence/2026-05-28_ghidra_full_thunks.log:71-102`,
verbatim excerpt — the long middle is the full analyzer list, shown trimmed for the two
landmarks):

```text
INFO  -----------------------------------------------------
    ARM Constant Reference Analyzer            9.313 secs
    ARM Symbol                                 0.001 secs
    ASCII Strings                              0.463 secs
/* … ~20 more analyzers elided … */
    Decompiler Switch Analysis                12.180 secs
/* … */
    Stack                                      7.164 secs
    Subroutine References                      0.139 secs
-----------------------------------------------------
     Total Time   35 secs
-----------------------------------------------------
```

Thirty-five seconds — paid **once**. The two heaviest analyzers, *Decompiler Switch
Analysis* (12 s) and the *ARM Constant Reference Analyzer* (9 s), are exactly the work you
do not want to repeat on every extraction. This is the entire argument for `-import` once,
`-process` thereafter.

Then the post-script runs. Phase 1 of `DumpThunksAndRetryDecomp` enumerates every function
and writes the thunk table (`evidence/2026-05-28_ghidra_full_thunks.log:106`, verbatim):

```text
INFO  DumpThunksAndRetryDecomp.java> Phase 1: scanned 557 functions, 284 thunks, 0 externals, 285 emitted -> I:\eclipse-workspace\K2Plus\evidence\2026-05-28_ghidra_full_thunks\plt_imports_full.tsv (GhidraScript)  
```

**557 functions, 284 of them thunks.** That single number reframes the binary: more than
half the "functions" are one-instruction PLT-style trampolines into the CPython C-API.
A sample of the emitted table (`evidence/2026-05-28_ghidra_bed_mesh_cal/plt_imports_full.tsv`,
the header plus the first rows, verbatim):

```text
entry_addr	resolved_name	is_thunk	is_external	notes
00018980	PyUnicode_FromFormat	true	false	thunks->EXTERNAL:00000001
0001898c	PyNumber_Negative	true	false	thunks->EXTERNAL:00000002
00018998	PyObject_SetItem	true	false	thunks->EXTERNAL:00000003
000189a4	PyList_New	true	false	thunks->EXTERNAL:00000004
000189b0	_PyUnicode_Ready	true	false	thunks->EXTERNAL:00000005
000189bc	PyDict_SetItemString	true	false	thunks->EXTERNAL:00000006
000189c8	PyDict_Size	true	false	thunks->EXTERNAL:00000007
```

That table is Chapter 4's raw material: it maps `FUN_00018998` → `PyObject_SetItem`, so
every call site to that trampoline can be re-labelled. For *this* chapter the table is just
proof that Phase 1 ran. The drama is in Phase 2.

---

## 7. The buffer trap: a FAILED@859s vs an OK@860s for the *same* function

Phase 2 re-decompiles the thirteen helpers and then `cmd_BED_MESH_CALIBRATE`
(`FUN_000ddc1c`) with a generous **1800-second** budget. The thirteen helpers fly through
in ~0 s each. Then the monster (`evidence/2026-05-28_ghidra_full_thunks.log:133-134`,
verbatim):

```text
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_000ddc1c @ 000ddc1c (budget 1800s)... (GhidraScript)  
INFO  DumpThunksAndRetryDecomp.java>   -> FAILED after 859s: Exception while decompiling 000ddc1c: Response buffer size exceeded for: prtouch_v3_wrapper.cpython-39.so
```

Look hard at that line, because it is the trap. It **failed after 859 seconds** — *well
under* the 1800-second budget. Every instinct says "it ran out of time, raise the
timeout." That instinct is **wrong**. The error text is not "timed out"; it is **`Response
buffer size exceeded`**. The decompiler did not run out of *clock* — it ran out of *output
buffer*. It worked for 859 seconds producing C text, the text outgrew the response buffer,
and the decompiler aborted. The 859 s is just how long it took to *fill* the buffer, not a
deadline it hit.

The file this wrote on disk is the whole story in three lines
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_000ddc1c@000ddc1c.c`, verbatim — the
entire 190-byte file):

```c
/* FUN_000ddc1c @ 000ddc1c — 1800s budget, took ~859s */
/* decompile failed: Exception while decompiling 000ddc1c: Response buffer size exceeded for: prtouch_v3_wrapper.cpython-39.so
 */
```

The fix is **not** a bigger timeout. It is a bigger *payload buffer*. Ghidra's
`DecompileOptions` defaults `maxPayloadMBytes` to **50 MB**, and a 32k-line function blows
past it. Raise the cap (and the timeout, for good measure) — the relevant code in the
script (`ghidra_scripts/DumpThunksAndRetryDecomp.java:103-114`, verbatim):

```java
        DecompInterface ifc = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        // Default max payload is 50 MB; cmd_BED_MESH_CALIBRATE (FUN_000ddc1c)
        // overflows it ("Response buffer size exceeded" after ~859s — a buffer
        // limit, not a timeout). Bump well past the largest function so the
        // decompiler can return the full body.
        opts.setMaxPayloadMBytes(512);
        ifc.setOptions(opts);
        ifc.openProgram(currentProgram);
        AddressFactory addrFactory = currentProgram.getAddressFactory();
        FunctionManager fm2 = currentProgram.getFunctionManager();
        int timeoutSec = 1800;
```

`setMaxPayloadMBytes(512)` raises the output cap from 50 MB to **512 MB** —
"256–512 for monster Cython functions" per the source notes
(`course/06_ghidra_headless.md:101-104`). With that one line changed, the *exact same
function* on the *exact same binary* was re-run. The result
(`evidence/2026-05-28_ghidra_bed_mesh_cal.log:1,103-104`, verbatim):

```text
[start] 2026-05-28 11:59:37 — cmd_BED_MESH_CALIBRATE (FUN_000ddc1c) @ 512MB payload
/* … import + 36s analysis, identical to §6 … */
INFO  DumpThunksAndRetryDecomp.java> Phase 2: decompiling FUN_000ddc1c @ 000ddc1c (budget 1800s)... (GhidraScript)  
INFO  DumpThunksAndRetryDecomp.java>   -> OK after 860s (32591 lines) (GhidraScript)  
```

This is the heart of the chapter — set the two runs side by side:

| | Phase-1 run (default cap) | bed_mesh_cal run (512 MB cap) |
|---|---|---|
| Function | `FUN_000ddc1c` | `FUN_000ddc1c` (identical) |
| `maxPayloadMBytes` | **50** (default) | **512** |
| timeout budget | 1800 s | 1800 s |
| wall time | **859 s** | **860 s** |
| result | **FAILED: Response buffer size exceeded** | **OK (32591 lines)** |
| evidence | `…_full_thunks.log:134` | `…_bed_mesh_cal.log:104` |

The two wall times are **one second apart** (859 vs 860). The clock was never the problem.
The decompiler did essentially the same ~860 s of work both times; the only difference was
whether the resulting text was *allowed* to land. Raise the buffer and the full body
appears. The source notes name the lesson exactly (`course/06_ghidra_headless.md:106-108`,
verbatim):

```text
Lesson: when a decompile "times out" on a huge function, suspect the **payload cap**
before the clock. Raise both.
```

And the recovered body is real and enormous. The script's own count said 32591 lines;
on disk the file is **2,586,231 bytes / 32,592 lines** (the off-by-one is just trailing-
newline counting — `body.split("\n").length` in the Java vs `wc -l`). Its head
(`evidence/2026-05-28_ghidra_bed_mesh_cal/RETRY_FUN_000ddc1c@000ddc1c.c:1-9`, verbatim):

```c
/* FUN_000ddc1c @ 000ddc1c — 1800s budget, took ~860s */

/* WARNING: Type propagation algorithm not settling */

undefined * FUN_000ddc1c(undefined4 param_1,undefined4 param_2)

{
  undefined4 *******pppppppuVar1;
  undefined4 *******pppppppuVar2;
```

The seven-star pointer types (`undefined4 *******pppppppuVar1`) and the *"Type propagation
algorithm not settling"* warning are themselves a landmark: this is a 32k-line Cython
function the decompiler can lift to text but not fully *type*. Reading a function like this
is the whole subject of Volume 401; the achievement *here* is that the pipeline got the
complete body onto disk at all, where it can be `grep`-ed, annotated (Chapter 3's name map,
Chapter 4's thunk map), and call-graphed (the orchestration sequence at the end of
`scratch/transcriptions/workflow_findings_2026-05-28.md`).

### Why "looks like a timeout" is the classic misdiagnosis

The trap is structural, not specific to Ghidra. A batch decompiler enforces *two*
independent limits on every function — **time** and **output size** — and on a normal
function you hit neither, so you never learn they're different. Only a genuine monster
trips one, and when it does, the symptom (a long-running decompile that ends without a
result) is the same regardless of *which* limit fired. The instinct is "slow ⇒ time," so
people raise the timeout, re-run, wait another 859 seconds, and fail identically — because
the buffer cap never moved. The discriminator is the **error string**, not the wall clock:
`Response buffer size exceeded` ≠ "timed out." Read the error text, not the elapsed time.

---

## 8. Diagram — the pipeline and the two-run comparison

```{mermaid}
flowchart TD
  subgraph DRIVER["one-shot .sh driver (writes [start]…[end] banner + > log 2>&1)"]
    W["scripts/ghidra_headless.sh<br/>(exec analyzeHeadless, DRIVE:/fwd/slashes)"]
  end

  W -->|"-import the.so<br/>(NO -deleteProject)"| AN["analyzeHeadless:<br/>auto-analyze (~35s)<br/>Decompiler Switch 12s + ARM Const 9s"]
  AN -->|"KEEP project"| GPR[("saved .gpr project<br/>(the cache)")]
  GPR -->|"later runs:<br/>-process (no re-analysis)"| PS

  W -->|"-postScript … -scriptPath ghidra_scripts"| PS["GhidraScript.run()"]

  PS --> P1["Phase 1: getFunctionManager()<br/>scan 557 fns → 284 thunks"]
  P1 --> TSV["plt_imports_full.tsv<br/>00018998 → PyObject_SetItem …"]

  PS --> DUMP["per-function dump:<br/>HeadlessDecompile / DecompileAllToFolder<br/>ifc.decompileFunction(f, t, monitor)<br/>→ name@addr.c"]
  DUMP --> CFILES["one .c per function on disk"]

  PS --> LOG["evidence/…_<purpose>.log<br/>(every claim ties to a run)"]

  subgraph TRAP["the SAME function FUN_000ddc1c, two runs"]
    direction LR
    R1["DEFAULT cap (50 MB)<br/>timeout 1800s<br/>→ FAILED @ 859s<br/>'Response buffer size exceeded'"]
    R2["setMaxPayloadMBytes(512)<br/>timeout 1800s<br/>→ OK @ 860s (32591 lines)<br/>2.5 MB .c on disk"]
    R1 -. "Δwall = 1s ⇒ NOT the clock;<br/>raise the BUFFER, not the timeout" .-> R2
  end

  DUMP -.->|"hits the cap on the monster"| R1
```

The inset is the lesson made visual: identical function, identical timeout, wall times one
second apart — the only knob that mattered was the payload cap.

---

## 9. Recreate-anywhere recipe

The decompiler changes; the pipeline shape does not.

1. **Find the headless/batch entry point.** Ghidra: `support/analyzeHeadless`. IDA:
   `idat -A -B` or an IDAPython script via `-S`. Binary Ninja: the `binaryninja` headless
   Python API (`open_view`, `update_analysis_and_wait`). radare2: `r2 -q -c '…'`. Each
   takes a binary, runs analysis, and runs a script.
2. **Wrap it once.** Put the install path in a single launcher (a `.sh`/`.bat`/Makefile
   target) that forwards all other args. Set `-euo pipefail` (or equivalent) so a
   mistyped path fails loudly instead of producing nothing.
3. **Split import from process.** Run analysis **once** and persist the project/database
   (Ghidra `.gpr`; IDA `.idb`/`.i64`; BN `.bndb`). Re-run scripts against the saved DB
   thereafter. Never re-analyze to run one more query.
4. **Write the dump-all script.** Enumerate functions; for each, call the decompiler with
   an explicit per-function **timeout**; on success write `name@addr.ext`, on failure write
   the **error message into the file** so a single bad function never kills the batch.
   Take the output dir as a *script argument*, never a GUI prompt (a prompt stalls a
   headless run — exactly why `HeadlessDecompile` exists alongside `DecompileAllToFolder`).
5. **Log every run as evidence.** Capture the full invocation + stdout/stderr to a
   timestamped file (`evidence/<date>_<purpose>.log`). Bracket it with a `[start]/[end]`
   banner naming the inputs so the run is reproducible from the log alone.
6. **Tune resource limits for the monsters — BOTH of them.** Raise the per-function timeout
   *and* the output/buffer cap. In Ghidra: `DecompileOptions.setMaxPayloadMBytes(512)` and
   a larger `decompileFunction(f, 1800, …)` timeout. Other tools have analogous caps (IDA's
   Hex-Rays has internal limits configurable via `MAX_FUNCSIZE`/decompiler config; BN has
   `analysis.limits.maxFunctionSize`). If a decompile dies *without* a result on a huge
   function, **read the error string** — distinguish a time limit from a size limit before
   you turn a knob.

What changes off-target: a **64-bit** binary doubles pointer widths in the output (and can
push you over a buffer cap sooner); a **different ISA** (x86-64, RISC-V) changes the
language/compiler spec you import with but not the pipeline; a **non-PIE/fixed-base** image
changes addresses but not the dump logic; an **obfuscated** target may defeat
auto-analysis (functions not discovered) — then you decompile by *raw entry address*
(this project's `DecompileFuncAddr.java`, Chapter 6) and accept partial coverage.

---

## 10. Pitfalls

- **Diagnosing a buffer overflow as a timeout.** *The* headline pitfall. Symptom: a
  decompile runs a long time and ends with no body, well under your timeout. Misfix: raise
  the timeout, wait, fail again. Real fix: read the error — `Response buffer size exceeded`
  means raise `maxPayloadMBytes` (and re-run). Proof it's the buffer and not the clock: the
  two runs in §7 are 859 s vs 860 s, one second apart (`…_full_thunks.log:134` vs
  `…_bed_mesh_cal.log:104`).
- **Re-importing on every run.** Symptom: every query costs the full ~35 s analysis again.
  Fix: `-import` once *without* `-deleteProject`, then `-process` the saved project. Verify
  the project saved: look for `REPORT: Save succeeded` in the log
  (`…_full_thunks.log:139`).
- **MSYS path mangling.** Symptom: a git-bash run aborts on a "file not found" for a path
  that *looks* right, or imports a garbage path. Fix: `DRIVE:/forward/slashes`, never a
  leading-slash POSIX path; confirm by reading the `IMPORTING: file:///…` line back
  (`…_full_thunks.log:47`).
- **A GUI prompt in a headless script.** Symptom: the run hangs forever with no output
  (`askDirectory` is waiting for a click that will never come). Fix: take inputs as
  `getScriptArgs()`, as `HeadlessDecompile` does; reserve `askDirectory` for interactive use.
- **A timeout too small for an ordinary big function.** `DecompileAllToFolder` uses 30 s;
  `HeadlessDecompile` uses 300 s. A function that needs 860 s will be reported FAILED by
  *both* even though nothing is wrong but the budget. Symptom: a mid-size function shows
  `decompile failed` with a timeout-flavored message. Fix: re-run just that address with a
  large budget (the Phase-2 retry pattern), and remember to raise the buffer too.
- **Trusting a silent success.** Symptom: the batch "finished" but the output dir is empty
  or half-full. Fix: `set -euo pipefail` in the wrapper; check the script's own tally line
  (`HeadlessDecompile: scanned N functions, emitted M …`) against the function count Ghidra
  reported (Phase 1's `scanned 557 functions`).

---

## 11. Exercise

You have `binaries/prtouch_v3_wrapper.cpython-39.so`, the wrapper
(`scripts/ghidra_headless.sh`), and the scripts in `ghidra_scripts/`.

1. **Stand up the cache.** Run the wrapper with `-import` and `-postScript
   HeadlessDecompile.java <outDir>` (no `-deleteProject`). Confirm from your log: (a) the
   `Using Language/Compiler: ARM:LE:32:v8` line, (b) the analysis `Total Time`, and (c)
   `REPORT: Save succeeded`. Then run a *second* extraction with `-process` against the
   saved project and confirm it does **not** re-print the 35-second analysis table — you're
   now paying zero analysis cost per query.
2. **Dump every function** and confirm the script's tally (`scanned … functions`) matches
   the Phase-1 count of **557**. Count how many output files exceed, say, 5,000 lines —
   those are your monsters.
3. **Induce the buffer trap deliberately.** Pick the largest function (`FUN_000ddc1c`).
   Edit a copy of `DumpThunksAndRetryDecomp.java` to set an **absurdly small** cap —
   `opts.setMaxPayloadMBytes(1)` — keep the 1800 s timeout, and re-run Phase 2 on
   `000ddc1c`. Observe the **`Response buffer size exceeded`** failure even though you're
   far under the timeout. Then set the cap back to `512` and confirm you recover the full
   ~32,591-line body.
4. **Write the rule you just proved.** In one sentence, state the symptom→fix you observed:
   *a long decompile that ends with no body and the error `Response buffer size exceeded`
   is a **buffer** limit, not a **time** limit — raise `maxPayloadMBytes`, not (only) the
   timeout.* You proved it by holding the timeout fixed at 1800 s and changing only the
   cap, with wall times one second apart.
5. **Generalize.** On your own machine, pick any large binary and your decompiler of choice
   (Hex-Rays, Binary Ninja, or Ghidra) and locate its two limits — the per-function time
   limit and the output/size limit. Argue in two sentences why a batch pipeline must expose
   *both* as tunables, citing the §7 evidence as the reason.

> **Checkpoint:** you can now import a binary once, cache the analysis, dump every
> function's decompiled C to disk reproducibly with every run logged as evidence, and —
> the part that separates a working pipeline from a frustrating one — correctly distinguish
> a decompiler timeout from a payload-buffer overflow. The per-function `.c` files and the
> `plt_imports_full.tsv` you produced here are the inputs to the next chapters: Chapter 3
> recovers the `DAT_` names from the `__pyx_string_tab`, and Chapter 4 resolves the `FUN_`
> thunks in that table back to their CPython C-API identities.
