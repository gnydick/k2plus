---
name: understanding-migrations
description: >
  Reversible, version-controlled ledger of what we believe about each firmware
  subsystem and WHY. Use it to upgrade/downgrade understanding across git branches,
  survive context compactions and new sessions, and keep the deliverables AND the
  course book consistent when a finding changes. Read STATE.md first every session.
---

# Understanding migrations — upgrade/downgrade your model of the firmware

This is a **database-migration discipline applied to knowledge**, not code. Each time our
understanding of a subsystem changes (a claim is made, refuted, refined, or downgraded),
we write one **migration** with an `UP` (the new belief + the edits that install it) and a
`DOWN` (how to revert to the previous belief). `STATE.md` is the **HEAD** — the current net
belief per topic, plus the consistency status of every place that belief is written down.

Why this exists (the three failure modes it prevents):
1. **Context compaction / new session / new machine.** Claude's `.claude/.../memory/` is
   machine-local and does not travel; long chats get summarized. This ledger is **in git**,
   so the reasoning trail survives. On resume, `STATE.md` re-establishes "what do we
   currently believe and how sure are we" in one read.
2. **Branch divergence.** Each *effort* gets its own branch (see CLAUDE.md). A migration is
   the unit of belief-change on that branch. Merging the branch applies the migration to
   HEAD; reverting the branch (or running its `DOWN`) downgrades the belief cleanly.
3. **Documentation drift.** A finding is usually written in *many* places: the deliverable,
   the scratch findings, a port module header, AND several course chapters. When the finding
   changes, those drift out of sync. Every migration **enumerates its touchpoints**
   (`affected_docs` + `affected_course`) and ships a **`grep` pattern** that locates stale
   copies, so "make the docs consistent" becomes a mechanical, checkable step.

## Layout

```
understanding/
├── SKILL.md                 # this file — the procedure
├── STATE.md                 # HEAD dashboard — GENERATED from migrations/ (do not hand-edit)
├── CONTEXT.md               # portable operating memory (user, conventions, access, rules)
├── gen_state.py             # regenerates STATE.md from the migration frontmatter + CLAIM
└── migrations/
    └── NNNN_<topic>_<slug>.md   # one belief-change, monotonic 4-digit id, never edited after commit
```

**The `migrations/NNNN_*.md` files are the single source of truth.** They are immutable
(append-only; the only post-commit edit is a one-line `status:` flip when superseded), so each
belief-change is one new, self-contained, diffable file — `git log -- understanding/migrations/`
is the changelog. `STATE.md` is a **derived artifact** rebuilt by `gen_state.py`; never edit it
by hand — edit the migration frontmatter/CLAIM and regenerate.

A repo-root **`.githooks/pre-commit`** hook regenerates `STATE.md` and stages it on every
commit, so the dashboard can never drift from the migrations. It is idempotent (no migration
change → no diff). `core.hooksPath` is local config and does not travel, so **enable it once on
a fresh checkout**: `git config core.hooksPath .githooks`. (Then `gen_state.py` rarely needs to
be run by hand — the hook does it.)

**This directory IS the project's portable memory.** Claude's per-machine
`.claude/.../memory/` does not travel across computers and is lost on compaction. On a fresh
checkout on a new machine, reading `SKILL.md` → `STATE.md` → `CONTEXT.md` (+ the latest
`migrations/` per topic) re-establishes full context — both *what we believe* (STATE) and
*how we work* (CONTEXT) — with zero local memory. Keep them current as part of every effort.

## Migration file schema

Frontmatter + four required sections. Keep it one belief-change per file.

```markdown
---
id: 0004
topic: high_low_temp_leveling        # the subsystem/feature this belief is about
title: <one line>
date: 2026-05-31                      # absolute date (never "today")
branch: re/highlow-order-reconcile    # the effort branch it was authored on
supersedes: 0003                      # the migration id this replaces (or "none")
status: applied                       # applied | superseded | reverted
confidence: HYPOTHESIS                # FACT | HYPOTHESIS | REFUTED  (per CLAUDE.md evidence rule)
evidence:                             # files that support the UP claim (the triangulation)
  - <path> — <what it shows>
affected_docs:                        # non-course places that state this belief
  - <path> §<section> — <what it says>
affected_course:                      # course chapters that state/teach this belief
  - course/<vol>/<chap>.qmd — <what it says + load-bearing? or narrative?>
course_grep: '<ripgrep pattern that finds stale statements of the OLD belief>'
---

## CLAIM (HEAD after UP)
The belief in one paragraph, with its confidence grade. This is what STATE.md quotes.

## UP — install this understanding
The concrete edits that move every touchpoint to CLAIM. Bullet per file/section. If the
edits were already committed, name the commit (e.g. "applied in 930a3f6").

## DOWN — revert to the prior understanding
The concrete edits to undo UP and restore the superseded migration's CLAIM. Always reach a
*known* prior state (the `supersedes:` migration). Name the commit to `git revert` if one-shot.

## WHY (trigger + evidence)
What forced the change, and the triangulated evidence (≥2 sources, per CLAUDE.md §6). Mark
single-source items HYPOTHESIS.
```

## Procedures

### On session start / after a compaction (ALWAYS)
1. Read `understanding/STATE.md` — the ledger + current net belief per topic.
2. For the topic you're touching, open the latest applied migration (highest id) to get the
   full UP/DOWN/WHY, then the `affected_docs` it points to.
3. Cross-check against CLAUDE.md's "Current phase" block (the portable resume anchor). If
   they disagree, STATE.md's latest applied migration wins for *beliefs*; reconcile and note it.

### When understanding changes (the core loop)
1. **Branch.** New effort ⇒ `git switch -c <area>/<slug>` (CLAUDE.md rule).
2. **Author a migration.** Next free `NNNN`. Set `supersedes` to the migration you're
   replacing and flip that one's `status:` to `superseded` (edit its frontmatter only — never
   rewrite its body; history is immutable).
3. **Write UP/DOWN/WHY** and fill `affected_docs`, `affected_course`, `course_grep`.
4. **Install UP** — edit the deliverable / findings / port headers.
5. **Propagate to the course (consistency step).** Run `course_grep` over `course/`; bring
   every hit to CLAIM (or add a forward-pointer if it's a deliberate historical receipt — see
   below). Update `affected_course` to match what you actually touched.
6. **Regenerate `STATE.md`** — run `py -3 understanding/gen_state.py` (it derives the ledger,
   per-topic belief, and consistency from the migration files). Never hand-edit `STATE.md`; if
   the dashboard looks wrong, fix the migration's frontmatter/CLAIM and regenerate.
7. **Commit** with a message naming the migration id and the RESOLVED→/→HYPOTHESIS transition.
8. **Land it (branch policy: stack or merge immediately).** When the effort is complete, merge
   it into `main` **right away** with `git merge --no-ff` (a grouped merge commit so the whole
   effort — and its migration — reverts in one `git revert -m 1 <merge>`, the git-level DOWN).
   Do **not** leave independent effort branches lingering to be merged later in arbitrary order:
   that re-introduces O(n²) rebase churn and, here, guaranteed conflicts on the shared
   `STATE.md` index. If a follow-up effort *depends* on one still in review, **stack** it
   (`git switch -c next off the open branch`) instead of branching off `main`. Net rule: every
   branch is either merged immediately on completion, or stacked on the branch it depends on —
   never a third lingering-and-parallel state. (This policy also keeps `gen_state.py` trivial:
   since efforts don't run concurrently, the regenerated `STATE.md` never collides — and even
   if it did, it's a derived artifact you'd just rebuild, not merge.)

### To upgrade (apply / re-apply a belief)
For a topic, the **latest `status: applied`** migration is truth. To verify a checkout is
consistent: read that migration's CLAIM, then confirm every `affected_docs` + `affected_course`
entry matches it and that `course_grep` returns no un-annotated stale hits.

### To downgrade (revert a belief)
Run the latest migration's **DOWN** section (or `git revert <its UP commit>`), set its
`status: reverted`, restore the `supersedes` migration to `status: applied`, and re-run that
prior migration's `course_grep` to re-sync the course. Then regenerate (`py -3 understanding/gen_state.py`).

## Keeping the COURSE BOOK consistent (why `affected_course` + `course_grep` are mandatory)

The course (`course/`, 72 chapters) teaches findings as worked examples, so a single belief
can appear in a dozen chapters. Two kinds of course mention, handled differently:

- **Load-bearing assertion** — the chapter states the finding as *current fact* ("X is a
  probe-order toggle"). These MUST be updated to the new CLAIM, or they teach a falsehood.
- **Historical receipt / narrative beat** — the chapter deliberately shows an *earlier* state
  of the arc to teach method (refutation, honest endpoints). These should NOT be rewritten to
  hide the history; instead add a dated forward-pointer ("…this verdict was later downgraded,
  see migration NNNN / findings §X") so the snapshot stays truthful-as-of-its-date.

`course_grep` finds both; judgement decides which treatment each hit gets. Record the call in
the migration's UP section so the next person can re-verify. A belief is "course-consistent"
when every load-bearing hit matches HEAD and every receipt carries a forward-pointer.

## Conventions
- One belief-change per migration; monotonic ids; never edit a committed migration's body.
- Absolute dates only (convert "today"/"last week").
- Confidence grade is mandatory and uses the CLAUDE.md evidence rule (FACT needs ≥2 sources).
- A migration that only *refines* (not reverses) still supersedes — set `supersedes` and say
  in WHY what survived vs changed (e.g. 0004 keeps 0003's branch read, drops its verdict).
- This ledger records BELIEFS and their provenance. It does not replace `evidence/` (raw tool
  output) or the deliverable (the polished writeup) — it links them and makes them reversible.
