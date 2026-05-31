---
id: 0006
topic: high_low_temp_leveling
title: Residual B closed — the high_low block is reached unconditionally, NOT regional-gated
date: 2026-05-31
branch: re/highlow-residual-B
supersedes: 0005
status: superseded
confidence: dominator/CFG facts = FACT (first-party Ghidra structural analysis); the "evaluated-but-inert" synthesis = HYPOTHESIS (unchanged from 0004/0005, runtime effect still unobserved)
evidence:
  - ghidra_scripts/GuardOfBlock.java — dominator + reverse-reachability analysis (listing-level CFG, no decompile)
  - evidence/2026-05-31_ghidra_guard/guard_FUN_000ddc1c.txt — full report (2529 basic blocks)
  - evidence/2026-05-31_ghidra_guard.log — headless run log (Analysis succeeded; 137 guard(s); target loop=false)
  - "target block #397 @ 000e15d4 (high_low read @000e15f8), target in loop = FALSE"
  - "#241 reads isCalibrateFlg via bl 0x000265b0 = __Pyx_SetAttrStr → a WRITE (self.isCalibrateFlg=…), not a test"
  - "#242 reads regional_switch via GetAttrStr then subs r0,#0/bne → a NULL-check, not an IsTrue truth-test"
  - "~130 of 137 dominating guards escape into a regular exception-cleanup ladder 000ed5f4→000f4f18; the rest are NULL-checks / cmp→shared raise-handler 000e6cfc"
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 — residual B marked RESOLVED
  - scratch/transcriptions/workflow_findings_2026-05-28.md §5g
affected_course:
  - course/RE-PhD-ground-truth/12_honest-endpoints.qmd §7b — residual B closed line (verdict unchanged → no load-bearing rewrites)
course_grep: 'probe-traversal-ORDER toggle|serpentine raster orientation|X-major.*when (false|False)|two-temp(erature)? (path|branch|logic)'
---

## CLAIM (HEAD after UP)
**Residual B is closed.** A first-party Ghidra dominator + reverse-reachability analysis of
`FUN_000ddc1c` (`GuardOfBlock.java` over all 2529 basic blocks) shows the high_low read
(block #397 @ `000e15d4`, the `LAB_000e15d4` read of slot `0x0015cfbc` at `000e15f8`) is
**not in a loop** and is **NOT semantically gated** by `regional_prtouch_switch` or
`isCalibrateFlg`:
- For `regional_switch` to gate the read, its **IsTrue truth-test** would have to dominate the
  read with an escaping successor. It does not — the only `regional_switch` dominator (#242) is
  a **GetAttrStr + NULL-check** (`subs r0,#0; bne`), an exception check, not a truth-test. So
  **both** truth-arms of `regional_switch` reach the high_low read ⇒ its value does not gate it.
- The `isCalibrateFlg` dominator (#241) is a **`__Pyx_SetAttrStr` WRITE** (`self.isCalibrateFlg
  = …`, the "bracket-open" flag), not a gate at all.
- All 137 conditional branches that dominate the read are **error/exception checks**: ~130
  escape into a regular Cython exception-cleanup ladder (`000ed5f4`→`000f4f18`); the rest are
  NULL-checks or `cmp;b{eq,ne}` into a shared raise-handler (`000e6cfc`).
⇒ The high_low serpentine block is **reached unconditionally** on any `BED_MESH_CALIBRATE` run
that doesn't raise. Combined with 0004/0005: it is **evaluated every calibrate, yet its
constructed serpentine never reaches the probe order** (probe order == the spiral list the
helper is handed) — i.e. **evaluated-but-inert**, not "maybe never reached." The headline
verdict (observable runtime effect = HYPOTHESIS/UNOBSERVED) is **unchanged**; this only removes
the "is it even reached?" uncertainty. **Residual A** (exact in-`.so` spiral-generator site)
is untouched and remains narrowed per 0005.

## UP — install this understanding
- Deliverable §10 item 7: mark residual B RESOLVED with the dominator-analysis evidence.
- findings: add §5g (the GuardOfBlock method + result).
- PhD Ch.12 §7b: one line — residual B closed (reached unconditionally; not regional-gated).
- Commit `ghidra_scripts/GuardOfBlock.java` + the guard report/log as evidence; gitignore `ghidra/`.
- Flip 0005 `status: applied → superseded`.

## DOWN — revert to the prior understanding
Restore 0005 as head (residual B "open"): `git revert` the UP commit (or remove the §10
RESOLVED note, §5g, the §7b line), set 0006 `status: reverted`, 0005 `status: applied`,
regenerate STATE.md. The 0004/0005 verdict is unchanged, so the revert only re-opens residual B.

## WHY (trigger + evidence)
User asked to try a **structured re-decompile** to close residual B. A bigger decompile would
not de-goto irreducible control flow, so instead I ran a **listing-level dominator +
reachability** analysis (`GuardOfBlock.java`): the rigorous test for "is this read gated?" is
"which dominators have a successor that can no longer reach it" — separating real guards from
the textual `if`-nesting that misled §5d. Result: every gating branch is an error/exception
check, and the regional/isCalibrate values do **not** gate the read. Triangulated by: the CFG
analysis itself + the disasm of each candidate guard (SetAttrStr write; NULL-check; raise-
handler) + bench corroboration (standalone cal reaches and reads high_low regardless of
regional context). **Honest caveat:** a few `cmp a,b; b{eq,ne}` guard branches (#272→000e69dc,
#344-346→000e6cfc) were classed as type/identity/raise checks by structure (shared landing +
comparison pattern), not exhaustively proven non-semantic — but none is a regional/isCalibrate
truth-test, so none threatens the conclusion.

## RESIDUALS after 0006
- **A (open, narrowed):** the exact in-`.so` site/mechanism of the spiral reorder feeding the
  probe-points list (per 0005). Not addressed here; would need a separate guard/def-use trace.
- **B: CLOSED** — high_low read reached unconditionally on success; not regional-/isCalibrate-gated.
