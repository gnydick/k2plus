---
id: 0017
topic: host_blob_replacement
title: Direction set — replace the host Cython blob with open Python keeping stock MCU firmware; prtouch MCU protocol inventoried (feasibility gate ANSWERED)
date: 2026-06-01
branch: re/host-blob-replacement
supersedes: none
status: superseded
confidence: the DIRECTION = a decision (FACT); the prtouch MCU protocol surface = FACT (the nozzle MCU's own embedded command dict); feasibility of the Python sensing layer = HIGH/ANSWERED (raw SRC/FTR readback + a dedicated apax path both exist); the per-command behavioral notes + the Python reimplementation itself = HYPOTHESIS / UNBUILT
evidence:
  - evidence/2026-05-27_noz0_F008_klipper_dict.json — authoritative: 15 prtouch commands + 5 responses (config/start/read/stop_prtouch_{pres,apax,step})
  - scratch/prtouch_mcu_protocol_inventory.md — the extracted spec + host/MCU floor line + Python mapping
  - mainline_klipper/klippy/extras/cs1237.py:130-158 — the blob-free path currently assumes OUR flashed MCU driver (config_cs1237/query_cs1237); the new path swaps that bottom layer for prtouch-protocol-over-stock-firmware
  - rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py — 18-line glue; all logic is in prtouch_v3_wrapper.cpython-39.so (1.3 MB stripped ARM Cython) = the replacement target
affected_docs:
  - scratch/prtouch_mcu_protocol_inventory.md — the working protocol spec (near deliverable-grade; graduate after triangulation)
affected_course:
  - (deferred) — no new TAUGHT finding yet; the direction + protocol spec become course material once the Python sensing module exists. course_grep below will locate the strategy framing when it lands.
course_grep: 'replace the (compiled )?blob|host blob|keep.{0,15}Creality.{0,15}firmware|prtouch.{0,12}protocol'
---

## CLAIM (new HEAD this migration installs)
**Chosen direction (user, 2026-06-01): replace the host blob
`prtouch_v3_wrapper.cpython-39.so` with open Python in as many places as possible,
*keeping Creality's stock MCU firmware* (no GD32 flash).** This sidesteps the
migration-0016 GD32 build gate entirely. The work decomposes into three buckets with a
hard floor:

- **Feature algorithms** (fall_comp, outlier, precise-G28, PA-tune, thermal-comp, high_low,
  nozzle-clean, …) — pure host math, **already open Python** in `mainline_klipper/` (they
  consume the `load_cell`/`probe`/`bed_mesh` *interfaces*, so they retarget, not rewrite).
- **Sensing / probe core** — the blob's remaining locked logic: drive the prtouch MCU
  protocol, consume the waveforms, do `get_bst_time` refinement, tare, probe-session
  orchestration → **the new Python work** (`prtouch_load_cell.py` presenting a mainline-
  `load_cell`-shaped object; mainline `load_cell_probe` becomes the `probe`).
- **Real-time MCU acquisition** (CS1237 register I/O, the FTR filter, the trigger-hold
  comparator, buffering) — **the floor**; stays Creality's stock C on the GD32.

**The feasibility gate is ANSWERED favorably.** The nozzle MCU's command dict exposes raw +
filtered sample readback (`read_prtouch_pres is_src=…` → `resault_prtouch_pres ticks/datas`)
*and* a dedicated PA acquisition path (`start_prtouch_apax` → `resault_prtouch_apax
datas+espds`). The protocol surface is small — ~15 commands / 5 responses across three
families (`pres`/`apax`/`step`). So an open-Python host that retires the blob is **viable on
stock firmware**; only the timing-critical on-MCU acquisition stays closed (and it can't be
host Python regardless).

## UP — install this understanding
- Record the direction (this migration) + the protocol spec
  (`scratch/prtouch_mcu_protocol_inventory.md`) on branch `re/host-blob-replacement`.
- (Next, not in this migration) write `prtouch_load_cell.py`; retarget `load_cell_pa_tune.py`
  to the apax path; verify the 12 feature modules ride unchanged on the new `load_cell`.

## DOWN — revert to the prior understanding
New topic (`supersedes: none`). `git revert` the UP commit removes the direction record +
the inventory; the prior state is migration 0016's framing (deployment = flash-the-MCU-driver,
with the GD32 gate as the blocker), with no committed "keep-firmware / open-host" direction.

## WHY (trigger + evidence)
After 0016 surfaced the GD32 build gate, the user chose to pursue the host-blob replacement
keeping stock firmware (avoids the flash + the GD32-as-STM32 risk). The first step was a
read-only protocol inventory to decide how much of the blob can become Python — and it
resolved the feasibility gate using the MCU's *own* command dictionary (FACT, not inference):
the firmware already exposes the sample-readback + PA primitives a Python sensing layer needs.
The protocol surface being small (~20 format strings) makes the reimplementation tractable.

## RESIDUALS after 0017
- **The Python sensing core is UNBUILT** — `prtouch_load_cell.py` does not exist yet; this is
  the bulk of the remaining work.
- **Behavioral notes need triangulation before coding** — `get_bst_time` host-side; `cfg_regs`
  bit layout; `ticks`/`datas` encoding (`%.*s` blobs); `tri_chxs`/`expar`/`sta_swap` semantics
  (cross-check `deliverables/prtouch_v3.md` + the bench captures).
- **Inventory not yet graduated** to the deliverable (lives in scratch/).
- **Course-sync deferred** until the sensing module exists (then the direction + the
  host/MCU-floor framing become teachable; course_grep set to find the strategy framing).
- **Retarget vs rewrite of the 12 feature modules** is assumed interface-level (they use the
  `load_cell` object) — verify per module when the new `load_cell` backend lands.
