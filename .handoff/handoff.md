# Handoff: reverse-engineering plugin

Written 2026-10-09 by the session rooted in `I:\eclipse-workspace\K2Plus`.
Resume in a new session rooted in `I:\IdeaProjects\ai-skills`.

## Goal

- Turn this project's reverse-engineering capability into a Claude Code plugin.
- Every capability works across all architectures, containers and languages in scope.
- Plugin home: `I:\IdeaProjects\ai-skills\plugins\reverse-engineering`.
- It becomes the third plugin in the `ai-skills` marketplace (`.claude-plugin/marketplace.json`).

## First steps for the resuming session

1. Get the owner's go again, directly. The go on 2026-10-09 was given to the K2Plus session. A relayed go does not count.
2. Create the worktree with EnterWorktree from the `ai-skills` root. It does not exist yet. Name it `reverse-engineering-plugin`.
3. Reset it onto the newer of local `main` and `origin/main`. Both were `68769ac` on 2026-10-09.
4. Move this handoff to `<that worktree>/.handoff/handoff.md`.
5. Read the dictated spec: `I:\eclipse-workspace\K2Plus\docs\dictated-specs\re-plugin.md`.
6. Resume the `superpowers:brainstorming` architectural path at "write design doc", for piece 1 only.
7. Design doc path: `docs/superpowers/specs/2026-10-09-reverse-engineering-foundation-design.md` in the worktree.
8. Owner reviews the written spec. Then `superpowers:writing-plans`. No code before that.

## State of the process

- Path: architectural.
- Done: context exploration, clarifying questions, approach choice, design sections 1 to 4 presented.
- Sections 1, 2, 3 and the setup requirement are dictated and filed.
- Not done: design doc, spec self-review, owner review of the spec, plan.
- Nothing has been built. No tool has been installed.

## Decisions the owner dictated (filed, authoritative)

File: `I:\eclipse-workspace\K2Plus\docs\dictated-specs\re-plugin.md`, branch `feature/cfs`.

- § Architecture profile contract. Commit `9427523`.
- § What the plugin contains. Commit `fdbb716`.
- § Tests, fixtures and failure. Commit `18da6f7`.
- § Guided setup and tool installation. Commit `63a9d84`.

Read the file. Do not work from this summary of it.

## Decisions the owner made in chat (no marker, so not filed)

- A capability counts for an architecture only when a fixture test passes there.
- Architectures: ARM32, Thumb/Cortex-M, AArch64, x86, x86-64, RISC-V 32, RISC-V 64, MIPS.
- Zig cross-compiles the fixtures. Built fixtures are committed.
- Capability families 1 to 10 go in, all generalized. Course generation stays out.
- Nothing in the plugin names Klipper, Creality or the K2 Plus. This was the session's reading; the owner did not object.
- Orchestration is separate from architecture specifics. This became the filed contract.
- Containers: "every container type supported". See open questions.
- Languages: runtimes whose compiled modules get recovered, and source languages whose compiled output gets read.
- Language rows with tested fixtures in the first version: C, Cython on CPython, C++, Rust, Go.
- That choice approves the Rust and Go compilers as fixture-build dependencies.
- Work happens in an `ai-skills` session, in one new worktree.

## Known conflicts between the filed text and later rulings

The design doc must resolve each one and mark it as a deviation. An amending `SPEC:` from the owner is the clean fix.

- Filed: "ELF class, and REL or RELA" and "relative-relocation type" sit in the architecture profile. Later ruling makes container a layer, so they belong in a container profile.
- Filed: "Eight committed binaries." Later rulings need one per valid architecture, container and language combination.
- Filed: "The capability-by-architecture grid." Later rulings add container and language axes.
- Filed: no "Container profiles" line and no "Language profiles" line.
- Filed: seven skills. Guided setup adds an eighth, `setup`.

## The split into pieces

Each piece gets its own spec, plan and build. The owner saw this split and gave the go without objecting to it.

1. Foundation: the four layer contracts, guided setup, tool manifest, isolated install, fixture build, test grid. Proven on one cell: ARM32, ELF, C.
2. Architecture breadth: the other seven architectures.
3. Container breadth: PE, Mach-O, raw image, then Intel HEX and S-record.
4. Cython on CPython.
5. C++.
6. Rust.
7. Go.
8. Architecture-neutral skills: `vocabulary-recovery`, `protocol-recovery`, `device-capture`, `evidence-discipline`, `belief-ledger`.

- After piece 1 the rest are independent.
- Pieces 5, 6 and 7 are new knowledge. Nothing in K2Plus tests them.

## Design section 4 as presented (not dictated beyond the filed requirement)

- A `setup` skill runs first. Every other skill depends on what it records.
- Questions, one at a time: capability families, architectures, containers, languages, install location.
- No default install location is used without the user's answer.
- Tool manifest: one data file. Each row holds what requires the tool, a pinned version, the publisher's download address, a checksum, the unpack step.
- Setup installs only the rows the answers require.
- Nothing is added to PATH. No registry or system setting changes.
- Setup writes one record file in the install location: each tool, version, checksum, path.
- Capabilities find tools through that record only.
- A checksum mismatch stops setup and deletes the download.
- A capability whose tool is not in the record stops and names the setup command.
- Running setup again adds tools. It removes nothing without asking.

## Open questions for the owner

- "Containers are all supported types": supported by what? Session's reading, unconfirmed: every container Ghidra loads is in scope, and one without a fixture is a recorded "unsupported".
- Approval of a Python SSH library for `device-capture`. It is an external dependency. The K2Plus helpers use `paramiko`.
- Where the setup record of the install location lives: per user or per project.
- Whether piece 8 should go second, to have something usable early.

## Measured on this machine, 2026-10-09

- `command -v` finds none of: `zig`, `clang`, `gcc`, `arm-none-eabi-gcc`, `readelf`, `objdump`, `docker`. It sees PATH only.
- Present: Python 3.12, `py`, `wsl`. `wsl -l -q` printed no distro.
- Java: `C:\Program Files\Eclipse Adoptium\jdk-21.0.8.9-hotspot`.
- Ghidra is not at the path the K2Plus scripts use: `C:\Users\Gabe E. Nydick\Downloads\ghidra_11.4.2_PUBLIC_20250826\ghidra_11.4.2_PUBLIC`.
- `find` on C:, D: and I:, four levels deep, for `ghidra_*` returned nothing. Deeper folders and other drives were not searched.

## Believed, not verified

- Zig's bundled targets cover all eight architectures.
- Zig can build ELF, PE, Mach-O and a raw image with a reset entry.
- Ghidra 11.4.2 ships a language for each of the eight architectures.
- Verify each one right after setup installs the tool, before a spec relies on it.

## Source material in K2Plus

These come from an inventory agent's report. They were read from files by that agent and not re-checked. Re-read each file before relying on a line number.

### Branches

- `feature/cfs` is checked out and lacks part of the tooling.
- `re/cfs-rs485-protocol` also holds: `ghidra_scripts/SeedCortexMVectors.java`, `ScanImmediates.java`, `FindCallers.java`, `scripts/extract_methoddefs.py`, `scratch/catpush.py`, `scratch/klipper_api.py`, `scratch/klipper_help.py`.
- Read those with `git show re/cfs-rs485-protocol:<path>`.

### What was ever analyzed

- Only 32-bit little-endian ARM.
- Ghidra languages used: `ARM:LE:32:v8:default` (auto), `ARM:LE:32:v7` (explicit), `ARM:LE:32:Cortex:default` (raw image).
- No test exists for any script in `scripts/` or `ghidra_scripts/`.

### Capability catalog

- Triage: `scripts/elf_anatomy.py`.
- Headless wrapper: `scripts/ghidra_headless.sh`. Pattern: import once, then `-process <name> -noanalysis`.
- Bulk decompile: `ghidra_scripts/HeadlessDecompile.java`, `DecompileAllToFolder.java`.
- Decompile by address with callee recursion: `DecompileFuncAddr.java`.
- Decompile by string xref: `DecompileStringXrefs.java`.
- Decompile by data xref: `DecompileDataXrefs.java`.
- Callers: `CallersOf.java`, `FindCallers.java`.
- Thunk map and long-budget retry: `DumpThunksAndRetryDecomp.java`.
- Guard and dominator analysis: `GuardOfBlock.java`.
- Raw-image entry seeding: `SeedCortexMVectors.java`.
- Immediate-constant scan: `ScanImmediates.java`.
- Annotation: `scripts/annotate_decomp.py`, `scripts/annotate_thunks.py`.
- Table recovery by relocation walk: `scripts/extract_strtab_relocs.py`.
- Method-table recovery: `scripts/extract_methoddefs.py`, `ghidra_scripts/DecompileMethodDefs.java`.
- String-table recovery in Ghidra: `ExtractCythonStringTab.java`.
- Attribute-slot read or write classification: `SlotRefs.java`.
- Embedded zlib carve: `scripts/extract_klipper_dict.py`.
- Device capture: `scratch/ssh_ro.py`, `catfetch.py`, `scp_ro.py`, `tailf.py`, `catpush.py`.
- Belief ledger: `understanding/SKILL.md`, `understanding/gen_state.py`, `.githooks/pre-commit`.
- Evidence rules and workflow: `CLAUDE.md`, `evidence/README.md`, `TARGETS.md`, `scratch/self_review.md`.
- Extract-then-verify agent pattern: `scratch/apax_extract_workflow.js`, `scratch/bedmesh_extract_workflow.js`.
- Protocol recovery has no generic script. It exists as prose in `deliverables/cfs_rs485.md` on the cfs branch.

### Where ARM is hard-wired

- ELF32 little-endian fixed offsets: `elf_anatomy.py:31,57,83,89`; `extract_strtab_relocs.py:33,41-44,66-70`; `extract_methoddefs.py:26-27,65-68`.
- REL entries of 8 bytes, ARM types 23 and 2: `extract_strtab_relocs.py:82,109,115-116`; `extract_methoddefs.py:68`.
- Pointer stride 4: `extract_strtab_relocs.py:148,152,159`; `ExtractCythonStringTab.java:65,67,75`; `DecompileMethodDefs.java:63-64`.
- Ghidra image base `+0x10000`: `extract_strtab_relocs.py:169`; `extract_methoddefs.py:101`.
- Thumb bit `& ~1`: `DecompileFuncAddr.java:58`; `DecompileMethodDefs.java:66-67`; `CallersOf.java:26`; `FindCallers.java:14`; `SeedCortexMVectors.java:26`; `extract_methoddefs.py:92`.
- 8-hex-digit label patterns: `annotate_decomp.py:31,36`; `annotate_thunks.py:33,41`.
- Vector seeding is Cortex-M only: `SeedCortexMVectors.java:13-41`.

### Project-specific values that must become parameters

- `SlotRefs.java:19` holds two function addresses from one binary.
- `DumpThunksAndRetryDecomp.java:81-87` filters on CPython and Cython name prefixes.
- `GuardOfBlock.java:176` prints project names in its verdict.
- `extract_klipper_dict.py:39` filters on a Klipper-shaped predicate.
- `annotate_thunks.py:28` skips a header starting `fun_addr`. The thunk dump writes one starting `entry_addr`.

## Do not

- Do not copy anything from `scratch/` wholesale. `scratch/.ssh_pw` and `scratch/_k2_pass` hold credentials. A device password literal sits in `scratch/filament_sync_book_notes.md`.
- Do not port K2Plus scripts line by line as "reference code from another project" without the owner's word. The owner owns both repos, so ask once how the extraction should be credited.
- Do not change anything in `I:\eclipse-workspace\K2Plus`. The plugin work touches `ai-skills` only.
- Do not install any tool before the owner approves the written spec.

## Loose ends in K2Plus

- `.gitignore` has one uncommitted line ignoring `.claude/machinery/observations.json`. The K2Plus session did not write it.
- This `.handoff/` folder is untracked.
- The output filter asked the K2Plus session to teach it the answer line of one `ls` run. The run had no summary line, so none was named.
