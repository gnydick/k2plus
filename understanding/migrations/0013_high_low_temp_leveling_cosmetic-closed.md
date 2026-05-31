---
id: 0013
topic: high_low_temp_leveling
title: Cosmetic ring-index transcription formally CLOSED-accepted (no port stake; behavior oracle-exact)
date: 2026-05-31
branch: re/cosmetic-closure
supersedes: 0008
status: applied
confidence: FACT (the decision); the behavior was already FACT via the oracle (0008)
evidence:
  - migration 0008 — visit order is center-out concentric Chebyshev rings, oracle-exact + reproducible
  - mainline_klipper/klippy/extras/high_low_temp_leveling.py — the port is a documented no-op shim (the flag is runtime-inert; migrations 0004-0006), so nothing in the port depends on the ring math
  - contrast: migration 0012 (fall_comp) — that cosmetic-looking residual HAD a port-correctness stake and hid a bug; this one does not
affected_docs:
  - deliverables/prtouch_v3.md §10 item 7 — cosmetic ring math marked CLOSED-accepted
affected_course: []
course_grep: 'literal Cython ring-index expression .* deliberately NOT transcribed'
---

## CLAIM (new HEAD this migration installs)
The high_low **probe-order behavior is fully resolved** (0008: center-out concentric Chebyshev
rings, oracle-exact and reproducible). The only remaining item — the **literal Cython ring-index
expression** inside `FUN_000ddc1c` — is now **formally CLOSED-accepted, not transcribed**, on a
decided basis (not a deferral):
- the behavior is already FACT from the device oracle, so the literal arithmetic adds **zero
  behavioral knowledge**;
- there is **no port-correctness stake**: high_low is runtime-inert (0004-0006) and its port is a
  documented no-op shim, so unlike fall_comp (0012) there is no port that could be wrong;
- transcribing would require a fresh fully-annotated 512 MB decompile of a 32k-line goto-soup
  function for no behavioral or correctness payoff — declined per the §5d discipline.
**high_low_temp_leveling has zero open items, cosmetic included.**

## UP — install this understanding
- Deliverable §10 item 7: change the cosmetic-floor wording to "CLOSED-accepted (no port stake;
  behavior oracle-exact)". Flip 0008 → superseded.

## DOWN — revert to the prior understanding
Restore 0008 (cosmetic item phrased as an un-pursued floor). `git revert` the UP commit; set 0013
`status: reverted`, 0008 `status: applied`; regenerate STATE.md. (No behavioral change either way.)

## WHY (trigger + evidence)
User: "take care of anything cosmetic." The fall_comp dig (0012) showed a cosmetic-looking residual
can hide a bug — *when it has a port-correctness stake*. This one does not (inert flag, no-op port,
behavior oracle-exact), so the disciplined action is an explicit accept-and-close with that
rationale, rather than a valueless goto-soup transcription. Decision recorded so it is closed, not
perpetually "deferred."

## RESIDUALS after 0013
- **high_low_temp_leveling: NONE** (behavioral and cosmetic both closed).
