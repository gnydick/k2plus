# TARGET: filament-sync — slicer↔printer material/vendor definition sync (K2 Plus / F008)

Scaffolded 2026-06-05 on branch `re/filament-sync`. Deliverable spec (the *what*);
CLAUDE.md is the *how*. Deliverable file: `deliverables/filament_sync.md` (TBD).

## Goal

Produce an evidence-anchored writeup of how filament/material **definitions** flow from
the slicer (Creality Print / OrcaSlicer fork) into the K2 Plus and become the printer's
material database + the implied **vendor list**, sufficient to (a) safely modify the sync
so the slicer can push definitions and update *just the set of filament vendors*, and/or
(b) replace the proprietary path with an open one (Moonraker/Spoolman-style).

This is the **definition/DB leg**, distinct from the CFS RS485 box-hardware leg already
covered on `re/cfs-rs485-protocol`. Scope boundary: box_wrapper is in scope only for how
it *reads* the material DB (id → temp/speed/type), not the RS485 wire protocol.

Subsystem spans:
- Data: `…/defData/material/*.json` (defaults) + `/creality/userdata/box/*.json` (runtime).
- Transport: web-server libhv WebSocket (`ModeCode` RPC, `{code,msg,reqId,result}`).
- Daemons: `web-server` / `app-server` / `master-server` (protobuf-c IPC), `DataManager/multiColor`.
- Host: `box_wrapper.cpython-39.so` material-DB lookups (`get_material_target_temp`, …).

## Required deliverable sections

1. **Overview & role** — the slicer→printer definition path, the actors, and where the
   "vendor list" comes from (= distinct `base.brand`).
2. **Material DB data model** — full `base` (18 keys) + `kvParam` (94 OrcaSlicer keys)
   schema; the per-model DB files; defaults vs userdata copy; the `id`/`brand`/`name` keys.
3. **Transport & RPC** — the WebSocket/libhv channel, the `ModeCode` dispatch, the request/
   response envelope, and the material method set (SyncMaterial, ModifyMaterialInfo, …).
4. **Sync semantics** — for `SyncMaterial` (and `ModifyMaterialInfo`): replace vs merge vs
   upsert-by-id; defData vs userdata target; dedup key; what gets persisted where. THIS IS
   THE CORE RE QUESTION.
5. **Protobuf IPC** — field-by-field layout of `material_prefer` / `modify_material_info` /
   `material_box*` as carried between daemons; which daemon owns the file write.
6. **Host consumption** — how box_wrapper resolves a slot's material id to a DB record and
   uses temp/speed/type; the `BOX_MODIFY_TN_DATA` / `UPDATE_SAME_MATERIAL_LIST` paths.
7. **Vendor handling** — evidence that vendor is data-only (0 code refs); how the UI vendor
   list is derived; exactly why "update just the vendors" has no primitive today.
8. **Daemon-side implementation** — for each owning binary: the dispatch + DB read/write
   functions with real Ghidra addresses.
9. **Fix / replacement guidance** — the minimal change to let the slicer update vendors
   (e.g. a vendor-scoped op or a documented merge contract for SyncMaterial), and the
   open-source replacement shape (Moonraker DB / Spoolman + OrcaSlicer profile import).
10. **Unknowns** — MANDATORY, non-empty.

Each non-trivial claim: cite an `evidence/` file or readable path+line; exact
addresses/keys; single-source claims flagged `HYPOTHESIS:`.

## Stop conditions (deliverable is "done" when all hold)

- [ ] Material DB schema fully documented (base + kvParam) with the evidence log.
- [ ] Vendor-list derivation proven (distinct `base.brand`) + the 0-code-ref negative
      result for vendor/brand in the daemons, both cited.
- [ ] WebSocket transport + `ModeCode` material method set confirmed from ≥2 sources.
- [ ] `SyncMaterial` semantics (replace vs merge, target file, dedup key) resolved against
      decomp, or marked HYPOTHESIS with the exact decomp gap named.
- [ ] The `material_database.json` writer located in a daemon with a real Ghidra address,
      or a written blocker explaining why not.
- [ ] protobuf layout of ≥ `modify_material_info` recovered (fields+tags), or blocker.
- [ ] box_wrapper id→record lookup path described (≥1 real address or string-anchored).
- [ ] Live `/creality/userdata/box/*.json` captured (SSH read-only) and diffed vs defaults.
- [ ] Fix/replacement guidance written for the vendor-update goal.
- [ ] `Unknowns` section present and non-empty.
- [ ] `scratch/self_review.md` completed against CLAUDE.md step 8.

## Out of scope (this deliverable)

- The CFS RS485 wire protocol + box motor/RFID hardware (covered by `re/cfs-rs485-protocol`).
- prtouch / camera / motor subsystems.
- Full decompilation of the daemons — only the material-sync paths needed for stop conditions.
- Writing to / flashing the live printer (read-only SSH only, per CLAUDE.md).

## Known starting facts (see scratch/filament_sync_notes.md + evidence/2026-06-05_filament_sync/)

- Vendor list = distinct `base.brand`; no separate registry; F008 DB = Generic/Creality/
  Polymaker/eSUN. `kvParam` = verbatim OrcaSlicer filament keys. `printerIntName=F008`=K2 Plus.
- Host `box.py`/`filament_rack.py` are shims over Cython `.so`; logic compiled.
- Daemons share material vocab; transport = libhv WebSocket + protobuf-c; sync op =
  `SyncMaterial`, per-item = `ModifyMaterialInfo`; vendor/brand = 0 code refs.
- Runtime DB lives in `/creality/userdata/box/` (not in rootfs image; SSH to read live).
