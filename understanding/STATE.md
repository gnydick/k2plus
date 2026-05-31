# Understanding — HEAD state

**Read this first every session / after every compaction.** It is the current net belief per
topic, the migration ledger, and the doc/course consistency status. Procedure: `SKILL.md`.
Operating context (user, conventions, access, rules) is in `CONTEXT.md`. Together
`SKILL.md` + `STATE.md` + `CONTEXT.md` + `migrations/` **are the portable memory** — on a
fresh checkout on a new computer they re-establish full context with no machine-local memory.
This directory is in git and travels; Claude's `.claude/.../memory/` does not.

Last updated: 2026-05-31 (branch `re/highlow-order-reconcile`, migration 0004).

---

## Migration ledger

| id | topic | title | status | confidence | branch | date |
|----|-------|-------|--------|-----------|--------|------|
| 0001 | high_low_temp_leveling | Two-temperature double-mesh model (port assumption) | superseded | REFUTED | (pre-ledger) | 2026-05-27 |
| 0002 | high_low_temp_leveling | Two-temp REFUTED; role undetermined; not the regional gate | superseded | FACT (refutation) / UNDETERMINED (role) | (pre-ledger) | 2026-05-28 |
| 0003 | high_low_temp_leveling | Branch read: probe-traversal-ORDER toggle (claimed RESOLVED) | superseded | OVER-CLAIMED | (pre-ledger) | 2026-05-29 |
| 0004 | high_low_temp_leveling | Verdict downgraded → UNOBSERVED/HYPOTHESIS (branch read stands) | **applied** | branch-construction=FACT; runtime effect=HYPOTHESIS | re/highlow-order-reconcile | 2026-05-31 |

> Migrations 0001–0003 are **backfilled** from the deliverable/findings history so the arc is
> reversible from day one. Pre-ledger migrations have no `branch:` (they predate the
> branch-per-effort rule).

---

## Current net belief, per topic

### high_low_temp_leveling — **HYPOTHESIS** (latest applied: 0004)
The decompiled `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) branch at `if (iVar3==0)` (L13090)
**constructs** a serpentine raster: Y-major when the flag is False; when True it picks X-major
only if `heater_bed.target_temp < 80`, else `goto` the Y-major code. That branch read is
**FACT**. But its **runtime effect is UNOBSERVED**: the bench captured probe *order* and it is
an identical concentric **spiral** True-vs-False at cold AND hot (never a serpentine), and a
static grep of the full 32,592-line function finds **no** reorder (`sort|reverse|spiral|
hypot|sqrt|distance|argmin|nearest`) while `self.probe_points` is read at L9267 *before* the
branch (L13010). So the serpentine the branch builds is not the order actually probed; the
flag has no observed effect on point set, z-values, OR physical order. **Role = HYPOTHESIS.**
- **NOT**: two-temperature double-mesh (0001, refuted by decomp). **NOT**: the regional gate
  (`regional_prtouch_switch` drives that). **NOT**: a settled order-toggle (0003, downgraded).
- **Open (static, not bench):** identity of the spiral generator feeding `probe_points`;
  whether the L13010 serpentine block is reached at all (regional-only?). Bench cannot add more.
- Port: `mainline_klipper/klippy/extras/high_low_temp_leveling.py` is a documented no-op shim.

### other prtouch_v3 topics — authoritative source is the deliverable (not yet backfilled here)
`apax`/`CUT_CONT`, `bed_mesh_fall_comp`, `probe_outlier_check`, `prec_get_zeor_z`, CS1237,
the swap-pin trigger, etc. are RESOLVED/ported and documented in `deliverables/prtouch_v3.md`
§§4–10 and `scratch/transcriptions/workflow_findings_2026-05-28.md`. They predate this ledger;
**backfill is optional** and should happen the next time any of them changes. Until then, treat
the deliverable as their HEAD. (See CLAUDE.md "Current phase" for the portable one-paragraph state.)

---

## Documentation consistency status

A topic is *consistent* when every load-bearing statement of its belief matches the latest
applied migration's CLAIM, and every deliberate historical receipt carries a forward-pointer.

| topic | deliverable | findings | port header | course (load-bearing) | course (receipts) | verified |
|-------|-------------|----------|-------------|----------------------|-------------------|----------|
| high_low_temp_leveling | §10 item 7 ✓ (0004) | §5d flagged + §5e ✓ | shim header ✓ | RE-401/02 §4.2, RE-401/03 — updated to 0004 | RE-101/01, CURRICULUM, PhD honest-endpoints — forward-pointer to 0004 | 2026-05-31 |

`course_grep` for high_low staleness (run over `course/`; every hit must match 0004 or carry a
forward-pointer):

```
rg -n 'probe-traversal-ORDER toggle|X-major.*when (false|False)|two-temp(erature)? (path|branch|logic)' course/
```
