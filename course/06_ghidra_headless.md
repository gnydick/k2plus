> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 6 — Driving Ghidra headlessly

Ghidra is a free, open-source software reverse-engineering suite (NSA-released). It
loads a binary, disassembles it, runs auto-analysis, and — crucially for us — has a
**decompiler** that turns machine code back into readable C. It has a GUI, but for a
project like this you must drive it **headlessly** (from the command line, scripted).

## Why headless, always, for batch work

The CLAUDE.md rule for this project is blunt: *do not interact with the Ghidra GUI
for batch work, results are not reproducible.* Reasons:

- **Reproducibility.** A scripted run is a command you can re-run and a teammate (or
  future-you) gets identical output. GUI clicking is not a record.
- **Scale.** This `.so` has thousands of functions; some are 30,000+ lines decompiled.
  You are not reading those in a GUI scroll pane — you dump them to files and grep.
- **Automation.** Name recovery, thunk resolution, targeted re-decompiles — all are
  scripts (Chapters 7–8, 10).

## The wrapper

Headless mode is launched by `support/analyzeHeadless`. Ghidra ships *both* a
Unix launcher (`analyzeHeadless`, a bash script) and a Windows one
(`analyzeHeadless.bat`). The Unix launcher runs fine under **git-bash / MSYS2** on
Windows as long as a JDK is on `PATH` — so we drive everything from bash and never
touch PowerShell. We wrap it once so the install path lives in one place —
`scripts/ghidra_headless.sh`:

```bash
#!/usr/bin/env bash
set -euo pipefail
: "${GHIDRA_INSTALL_DIR:=/c/Users/you/Downloads/ghidra_11.4.2_PUBLIC}"
exec "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$@"
```

> **Path gotcha under git-bash:** the launcher hands your arguments to a Windows
> JVM. Pass paths as **drive + forward slashes** (`I:/eclipse-workspace/K2Plus/...`).
> The JVM accepts forward slashes on Windows, and MSYS won't mangle a path that
> doesn't start with `/`. (A leading-slash POSIX path like `/i/...` *would* be
> rewritten and confuse the JVM.)

Everything after that is standard headless syntax:

```bash
bash scripts/ghidra_headless.sh \
    <projectDir> <projectName> \
    -import <binary> \                 # first run: import + auto-analyze
    -scriptPath ghidra_scripts \
    -postScript <YourScript.java> [args...] \
    # add -deleteproject to discard; OMIT it to KEEP the project for re-use
```

When the redirect/quoting gets fiddly across shells, put the whole invocation —
including the `> log 2>&1` redirect — inside a tiny one-shot `.sh` driver and run
that. Then no `>` or quoted path has to survive a cross-shell call, which is a
classic source of silent no-op launches.

Two phases in practice:

1. **Import + analyze once.** `-import the.so` runs auto-analysis (minutes). *Keep*
   the project (don't `-deleteProject`) — analysis is expensive and you'll run many
   scripts against it.
2. **Re-run scripts against the saved project** with `-process` instead of `-import`.
   Each script is a `-postScript`.

Every run's invocation + output goes to `evidence/ghidra_<timestamp>_<purpose>.log`
so claims are traceable to a specific run.

## Writing a Ghidra script

Scripts are Java extending `GhidraScript`. The objects you'll use constantly:

- `currentProgram` — the loaded binary.
- `getFunctionManager()` — enumerate/lookup functions.
- `DecompInterface` — the decompiler; `ifc.decompileFunction(f, timeout, monitor)`
  returns C text via `res.getDecompiledFunction().getC()`.
- `currentProgram.getMemory().getInt(addr)` — read raw bytes (we use this in Ch. 13
  to read a function pointer out of a struct).

Our scripts in `ghidra_scripts/`:

| Script | Job | Chapter |
|---|---|---|
| `DecompileAllToFolder.java` | dump every function's C to a folder | 6 |
| `HeadlessDecompile.java` | decompile one function by addr/symbol | 6 |
| `ExtractCythonStringTab.java` | pull the `__pyx_string_tab` strings | 7 |
| `DumpThunksAndRetryDecomp.java` | dump PLT thunk table + retry the giant funcs | 8, 9 |
| `DecompileStringXrefs.java` | find a string, decompile what references it | 7 |
| `DecompileMethodDefs.java` | follow a `PyMethodDef`'s fn pointer + callees | 13 |
| `DecompileFuncAddr.java` | decompile by *raw entry address* (+callees), defining the function if Ghidra didn't | 13 |

## The decompiler buffer trap (a real bug we hit)

The decompiler caps how big a single function's output can get. The default
`maxPayloadMBytes` is **50 MB**. On the 32,592-line `cmd_BED_MESH_CALIBRATE`
function (`FUN_000ddc1c`) that cap overflowed, and the failure *looked like a
timeout* — sending us chasing the wrong problem. The fix, in
`DumpThunksAndRetryDecomp.java` and `DecompileMethodDefs.java`:

```java
DecompileOptions opts = new DecompileOptions();
opts.setMaxPayloadMBytes(512);   // 256–512 for monster Cython functions
ifc.setOptions(opts);
ifc.decompileFunction(f, 1800, monitor);   // also raise the timeout, in seconds
```

Lesson: when a decompile "times out" on a huge function, suspect the **payload cap**
before the clock. Raise both.

Next: [Chapter 7 — Recovering names from a stripped binary (`.rel.dyn`)](07_name_recovery.md)
