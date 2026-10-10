# Reverse-engineering plugin

## Architecture profile contract

Dictated 2026-10-09 (Gabe). Replaces the partial text dictated earlier the same day.

### The two layers

- Capability layer.
  - One unit per capability: triage, function map, decompile, callers, string xrefs, data xrefs, thunk map, guard analysis, immediate scan, relocation-table recovery, entry seeding, annotation.
  - Each declares its inputs, its outputs and its steps.
  - It contains no ARM, x86 or RISC-V knowledge.
- Architecture layer.
  - One profile per architecture.
  - Every profile answers the same fixed list of questions.
  - The list, taken from where ARM is hard-wired today:
    - Ghidra language ID and analyzer options.
    - Pointer size and endianness.
    - ELF class, and REL or RELA.
    - Relative-relocation type.
    - Code-address normalization. On ARM that is the Thumb bit.
    - Default image base.
    - Raw-image entry seeding.
    - Calling convention.
- The contract between them.
  - A capability may ask only questions on that list.
  - A profile that cannot answer says "unsupported". The capability then stops and reports it.
  - It never falls back to a guess.

### The function-map example, in this design

- Capability "function map": import the binary, run one Ghidra script, write name and address pairs.
- The profile supplies the language ID, the analyzer options and the address normalization.
- The script and the steps are the same for x86-64, ARM and ARM64. Only the profile differs.

### What this buys

- Adding an architecture touches the architecture layer only.
- Adding a capability touches the capability layer only.
- The test grid is capabilities across architectures. Every cell is either a passing fixture test or a recorded "unsupported".

## What the plugin contains

Dictated 2026-10-09 (Gabe).

- Home. `I:\eclipse-workspace\..` is not touched. The plugin is `I:\IdeaProjects\ai-skills\plugins\reverse-engineering`.
- Skills. One per capability family. These are the orchestration.
  - binary-analysis: triage, Ghidra headless, annotation, string and relocation recovery.
  - native-module-recovery: method tables and string tables in compiled language-runtime modules.
  - vocabulary-recovery: command vocabulary from a firmware image.
  - protocol-recovery: frame, addressing and command catalog from a dispatcher.
  - device-capture: read-only capture from a live device.
  - evidence-discipline: triangulation, HYPOTHESIS marking, anti-fabrication, self-review, deliverable template.
  - belief-ledger: the migration ledger and its generator.
- Architecture profiles. One data file per architecture. Eight files.
- Ghidra scripts. One set. They read the loaded program and the profile.
- Python tools. One set. Standard library only.
- Fixtures. One C source. Eight committed binaries. One Zig build script.
- Tests. The capability-by-architecture grid.

Notes:

- No skill loads another architecture's profile. Only the target's.
- device-capture takes host, user and password from the environment. It stores none.
- Containers are all supported types.

## Tests, fixtures and failure

Dictated 2026-10-09 (Gabe).

- Fixture source.
  - One small C program.
  - It holds what the capabilities look for: named functions, a call chain, a string table of pointers, a function-pointer table, a compressed blob, a switch dispatcher on byte constants.
  - Each fixture builds twice: as a shared object, and as a raw image with a vector or reset entry.
- Fixture truth.
  - The build writes an answer file per binary: every function name with its address, every table slot, every string.
  - It comes from the compiler's own symbol output, before stripping.
  - Tests compare a capability's output against that file.
- The grid.
  - One test per capability per architecture.
  - A cell passes, or it holds a recorded "unsupported" with the reason.
  - An empty cell fails the suite.
- Failure behaviour.
  - Missing Ghidra, missing profile answer or an unreadable container stops the capability.
  - It prints what is missing. It writes no partial output.
- Where tests run.
  - Python tool tests need nothing but Python.
  - Ghidra tests need Ghidra 11.4.2 and a JDK. They are skipped with a printed notice when Ghidra is absent, and the notice says the grid is incomplete.
  - Rebuilding fixtures needs Zig. Running tests does not.

## Guided setup and tool installation

Dictated 2026-10-09 (Gabe).

- The plugin walks the user through questions.
- The questions cover what the user wants to support: features, languages, architectures, and so on.
- The plugin then fetches the tools for them.
- The plugin installs those tools for them.
- The install location is isolated.
- The plugin asks the user for that location.
