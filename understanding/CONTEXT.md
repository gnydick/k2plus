# Operating context — portable memory (travels in git)

This file + `STATE.md` + `SKILL.md` are the **cross-machine memory** for this project. Claude's
per-machine `.claude/.../memory/` does NOT travel; on a fresh checkout on a new computer, read
**`SKILL.md` → `STATE.md` → this file** to re-establish full context with no local memory.
`STATE.md` = what we *believe* (findings, per topic). This file = how we *work* (user, conventions,
access, rules) — the durable equivalent of the machine-local memory's user/feedback/project/reference
facts. Keep dates absolute. Last updated: 2026-05-31.

## User
- `gnydick@nydick.net` — project owner. Reverse-engineering the Creality **K2 Plus** firmware to
  (a) produce evidence-anchored subsystem writeups, (b) port the behavior to **mainline Klipper**,
  and (c) maintain a zero-to-hero RE **course book**. Wants rigor over speed: triangulated claims,
  explicit HYPOTHESIS marking, no fabrication (see CLAUDE.md anti-fabrication rules).

## Working conventions (how the user wants work done)
- **Bash + Python, not PowerShell.** Tooling is bash + `py -3`; shell is git-bash **MINGW64**
  (paths under `/i/`). Ghidra runs headless via `analyzeHeadless` `.sh`. Do **not** put PowerShell
  in the course book or scripts.
- **Branch per effort; commit constantly.** Each new effort starts its own git branch; commit at
  logical checkpoints (instruction 2026-05-31). Don't accumulate uncommitted work.
- **Stack or merge immediately — never linger (instruction 2026-05-31).** A completed effort
  branch is merged into `main` right away (`git merge --no-ff`, grouped merge commit). A
  follow-up that depends on an unmerged effort is **stacked** on that branch, not branched off
  `main`. No long-lived parallel independent branches awaiting arbitrary-order merge (avoids
  O(n²) rebase churn and concurrent conflicts on the shared `understanding/STATE.md` index).
- **Understanding-migration discipline (this directory).** Every change to a belief is a reversible
  `migrations/NNNN_*` with UP/DOWN, and updates `STATE.md`. See `SKILL.md`. This is also how we keep
  the deliverable AND the course consistent — each migration lists `affected_docs`/`affected_course`
  + a `course_grep`.
- **HARD RULE — course book.** Maintain `course/` (the zero-to-hero RE book) and update it after
  **every** operation, keeping it consistent with the current beliefs (via the migration ledger).

## Printer access (reference)
- Read-only SSH **authorized**: host `k2plus`, user `root`, the standard default dropbear credentials
  for this machine type (same as already documented in CLAUDE.md "When to stop and ask"). Reading
  `klippy.log` + configs is fine. **Gcode execution and firmware flashing require explicit per-step
  approval.**
- dropbear has **no SFTP** → pull files with `scratch/catfetch.py`. The Allwinner A7 is too slow for
  server-side `grep` → transfer files local and scan locally.

## Build (course book)
- `quarto render course` (no `--to`) builds all three formats — HTML, PDF (~1940 pp), EPUB. Chapter
  inputs are `.qmd` (so executable ` ```{mermaid} ` cells rasterize for PDF). Exact tool paths
  (Quarto on D:, MiKTeX on I:, chromium) + the PDF gotchas (`.qmd`-for-mermaid, breakanywhere×microtype
  crash, two LaTeX escapers) live in **`course/BUILD.md`** — authoritative; don't duplicate here.

## Fresh-checkout setup (one-time, on a new computer)
- Enable the belief-ledger hook so `understanding/STATE.md` stays in sync with the migrations:
  `git config core.hooksPath .githooks` (this config is local and does not travel with the repo).
  Verify with `git config core.hooksPath` → `.githooks`. The hook needs `python`/`python3`/`py`.

## Authoritative file pointers (the rest of the portable state)
- `CLAUDE.md` — project skill/context + the "Current phase" resume block. Read first.
- `TARGETS.md` — current deliverable spec / stop conditions.
- `deliverables/prtouch_v3.md` — the subsystem writeup (HEAD for resolved topics).
- `deliverables/bench_validation_plan.md` — approval-gated bench plan (Tier 0 = fall_comp log capture).
- `understanding/STATE.md` — belief HEAD + migration ledger + doc/course consistency status.

> Note on secrets: the only credential referenced here (read-only printer SSH) is already documented
> in CLAUDE.md, so this file adds no new exposure. Do not add other secrets to git — reference a
> machine-local store instead.
