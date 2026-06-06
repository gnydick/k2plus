# Filament/Vendor Sync on the K2 Plus — running notes for the book

Purpose: narrative + technical notes for a future course-book chapter on "how a filament
definition / vendor travels from the slicer to the printer's screen." Kept as we RE it live
(2026-06-05). Companion to the technical working notes `scratch/filament_sync_notes.md` and
evidence under `evidence/2026-06-05_filament_sync/`.

## The teaching arc (the story so far)

1. **The user's goal / pain.** Slicer can define a custom filament (vendor "SUNLU"/"Foobar"),
   but getting it to appear & be usable on the *printer* is unreliable. Symptom history:
   "1–2 sync then error 429"; and "SUNLU used to show in the on-screen vendor dropdown, but
   after a factory reset it doesn't anymore."

2. **Three transports, don't conflate them** (evidence: strings + live logs):
   - **MQTT** (paho, ThingsBoard topics `v1/devices/me/attributes`, `SUB_RPC_TOPIC`):
     printer ↔ Creality Cloud. Carries telemetry + the *sync trigger* (cloud pushes an RPC).
   - **HTTPS REST** (`cloudCurl`/libcurl → `api.crealitycloud.com`, `file2-cdn.creality.com`):
     the actual material fetch.
   - **WebSocket** (libhv, `web-server`): LOCAL slicer/UI ↔ printer (box state, SyncMaterial).

3. **Two material stores on the printer** (this is the crux):
   - `material_database.json` — the **official catalog** (live: 103 entries, brands only
     Creality/Generic/Polymaker/eSUN). Read by ALL servers incl. `display-server`.
   - `usrMaterial/userMaterial.json` + per-id profile files — the **user presets** (SUNLU,
     Foo, …). Referenced ONLY by `app-server` + `libcrealitycloud.so`.
   - PLUS box-state files: `material_box_info.json`, `material_modify_info.json`,
     `tn_data.json`, `remain_material_data.json`.

4. **The cloud sync mechanism** (app-server.log, thread-per-event):
   - Trigger = cloud MQTT RPC (`onConnect`/`set jwtToken`) → `reqMaterials`.
   - Official: `GET …/official/material/printerParameter` (BATCHED).
   - User: `GET …/user/listJwt` (manifest) → per-id `GET file2-cdn/<zip>` (one at a time,
     NO backoff in libcrealitycloud.so → the theoretical 429 source).
   - Writes `userMaterial.json` + the per-id profile files; (re)writes `material_database.json`.

5. **Key correction #1 (the 429):** the *printer* has NEVER logged a 429 — months of archives,
   111 downloads, 0×429 (only 2 network timeouts, httpcode:0). So the printer-side per-zip-429
   theory is refuted on this hardware. "Stuck" state is a TRIGGER gap, not a throttle. The 429
   the user saw is on the slicer/app→cloud side (unconfirmed which call).

6. **Key correction #2 (the counts):** "cloud 36 vs printer 17 = 19 missing" was wrong — 36 =
   TOTAL presets (filament+process); filament-only cloud count = 18. 3-way reconciliation:
   - cloud filament = 18; printer = 17 (missing only **Foo PLA** `6a239917`, created after the
     last 18:51 sync); this-PC slicer-local = 14 (missing 6 that are on printer/cloud; has 2
     local-only "Polymaker PPS GF20" not in cloud).
   - So the printer is essentially current; one preset pending a trigger.

7. **THE REAL PROBLEM (this chapter's payoff, under active RE):** even when a user material
   IS on the printer (in `userMaterial/`), it is NOT in `material_database.json` /
   `material_modify_info.json` / `material_box_info.json` / `tn_data.json` (all 0×SUNLU).
   The display reads those shared files, NOT `userMaterial/`. So user presets are *delivered*
   but *stranded* — invisible to the screen's vendor dropdown.
   - BUT the user has seen SUNLU in the on-screen **vendor dropdown** before, appearing
     **automatically after a send or send+print**, pre-factory-reset. So a merge/registration
     step EXISTS, was cleared by the factory reset (which wipes `/mnt/UDISK/creality/userdata`),
     and is NOT rebuilt by the cloud re-sync.
   - Touchscreen UI = **LVGL** (`display-server` / `lvgl_klipper` package).

## Open question driving the current dig
**How does a `userMaterial/` preset get merged into the display-visible store and into the
on-screen vendor dropdown — and what triggers it (the "after send/print" path)?**
`userMaterial` is only handled by `app-server`, so app-server must write the merge into a
shared file the display reads. Find: the merge code, its trigger, and the dropdown's data source.

## Component → material-file reference map (evidence: grep over rootfs/usr/bin, /usr/lib)
- `userMaterial` → **app-server**, **libcrealitycloud.so** ONLY.
- `material_database.json`, `material_modify_info`, `material_box_info`, `tn_data.json` →
  app/master/web/display/audio/burn/upgrade/wifi-server + Monitor (shared static lib; active
  consumers are app-server [cloud], web-server [UI/slicer], master-server [orchestration],
  display-server [screen]).
- Touchscreen UI bundle = `lvgl_klipper` (LVGL); `display-server` renders.

## THE MECHANISM — RESOLVED end-to-end via Ghidra (2026-06-05, agents 1 & 2)
Detailed decomp in `scratch/_k2_dig/app-server_merge.md` + `display-server_dropdown.md`;
evidence under `evidence/2026-06-05_filament_sync/appserver_merge_decomp/` + `scratch/_k2_dig/decomp/`.

**READ path (display-server / LVGL touchscreen):**
- On-screen vendor dropdown ← `material_option.json` (a DERIVED CACHE).
- display-server `FUN_00136f1c` (`ui_screen_multi_color_common.c:1857`) builds `material_option.json`
  from `material_database.json` as `{ base.brand : { base.meterialType : "name1\nname2…" } }`.
- Dropdown = the top-level keys = the distinct **`base.brand`** values. Readers:
  `getBrandOptionsFromFile FUN_00136d14 (:1815)` → brand list; `:1759` → type; `:1715` → name.
- Builder `FUN_0012c734` (`ui_screen_material_info.c:1154`) fills LVGL rollers; hardcoded fallback
  `"Creality\nGeneric"` only if the cache is empty.
- Cache is **regenerated from material_database.json every time the material screen opens**
  (constructor `FUN_001cc410` → `FUN_00136f1c`). NOT box-state files, NOT protobuf/IPC.

**WRITE path (app-server — the ONLY writer of material_database.json):**
- `reqMaterials::getMaterialList FUN_0005ab5c`, triggered by **cloud refresh only** (no send/print path).
- Path const `DAT_000b4fe8` = `/mnt/UDISK/creality/userdata/box/material_database.json`.
- Merge `FUN_0005d8b8` (`reqMaterials.h:367 "merge userMaterial origcount,addcount"`): re-injects
  every old-DB entry carrying a non-empty `userMaterial` field into the fresh official list →
  **non-clobbering** (official re-sync preserves already-present user entries).
- Add new user preset `FUN_0005bff4`: emits it ONLY if its `inherits` resolves to an existing
  OFFICIAL material (name-keyed `"<name> @Creality <model> <nozzle> nozzle"`, `FUN_0005b034`).
- `setBase FUN_0005b578` maps density/diameter/min|maxTemp/meterialType — **NO filament_vendor→base.brand**.

**THE BUG (why SUNLU is absent now):**
1. SUNLU's `inherits` points to itself / a non-Creality base not in the catalog → lookup fails →
   `reqMaterials.h:197 "user inherits nofind in system materials"` → **dropped, never written**.
2. Even if written, `base.brand` would be the inherited base's brand, not "SUNLU" (no vendor→brand map).
→ no `base.brand:"SUNLU"` row in material_database.json → no SUNLU key in material_option.json →
no SUNLU in the dropdown.

**FACTORY RESET:** wiped material_database.json back to default (no SUNLU). Pre-reset the DB *did*
hold a SUNLU brand row (added by some path — see open Q), preserved across syncs by the
non-clobbering merge; the reset wiped it and the inherits gate prevents re-adding.

**FIX (validated by both agents):** ensure a `base.brand:"SUNLU"` entry exists in
material_database.json, then reopen the material screen (or delete material_option.json to force
regen). Implementations: (a) local-write the entry [JSON-only, no binary patch]; (b) patch
app-server merge to map filament_vendor→base.brand + relax the inherits gate.

## NON-CLOUD WRITE PATHS — none (agent 3) + factory-reset CORRECTION
Detail in `scratch/_k2_dig/noncloud_write_path.md`.
- **No non-cloud writer of `base.brand` rows.** The cloud `reqMaterials` consolidation
  (app-server `FUN_0005ab5c`) is the ONLY writer of brand rows.
- **On-screen material ADD/EDIT save** → protobuf `modify_material_info` (`ServerMessage.c:8799`,
  display `FUN_0026599c` case 0x65) → master-server persists to **`material_modify_info.json`**
  (per-slot CFS box inventory; `FUN_00049a80`) + emits `BOX_MODIFY_TN_DATA`/`FILAMENT_RACK_MODIFY`
  gcode. Updates per-slot tiles, **NOT the brand catalog**. The "Unknown filament → set filament
  information" prompt routes here (per-slot), so no catalog auto-add of an unknown print material.
- **Send/print:** `; filament_type/vendor` parsing (`FUN_00064e90`) only feeds flow-calibration
  (speed/PA). "Manager Sync Print Save Para" (web-server `FUN_000d7a28`, msg code **0x70f**) is
  distinct from material-sync (**0x734**) — print-save does NOT register materials. No DB write.
- **FACTORY-RESET CORRECTION:** `wipe_data` "all" (`FUN_00010a00`) PRUNES `/mnt/UDISK/creality`
  from its `find … -exec rm`, so `material_database.json`, `material_modify_info.json`,
  color-match, and `usrMaterial/` **SURVIVE** a factory reset. It deletes only `system_config.json`
  + `user_print_refer.json` + everything OUTSIDE `creality/`. master-server reseeds the DB from
  `defData/material` ONLY when it's missing or `count != len(list)` (`FUN_00049e14`, boot).
- ⇒ Leading explanation for the user's pre-reset sighting: SUNLU's brand row entered
  material_database.json via a PAST cloud consolidation (when the preset's `inherits` resolved to
  a system material, OR the cloud response carried `base.brand="SUNLU"`); "after send/print" was a
  coincidental cloud refresh. Post-reset it was lost via a DB reseed-on-inconsistency and/or a
  fresh cloud sync that now drops SUNLU at the inherits gate. Exact first-entry not provable from
  statics — needs the historical app-server.log / a cloud-response capture.

## THE FIX (concrete, JSON-only — no binary patch)
To make a user vendor (SUNLU/Foo/…) show on the printer's vendor dropdown:
1. Ensure `material_database.json` `result.list[]` has an entry with `base.brand:"<vendor>"`
   (+ meterialType/name/temps). 2. Reopen the material screen (or delete `material_option.json`)
   → display-server regenerates the cache → the vendor appears.
Caveat: a later cloud consolidation re-runs; it's non-clobbering for entries carrying a
`userMaterial` field, but a reseed-on-inconsistency could drop a hand-written row — so the entry
should carry the `userMaterial` marker (mirror how the merge tags them) to be sticky.
Robust alternative: patch app-server merge (`FUN_0005bff4`/`setBase FUN_0005b578`) to map
`filament_vendor`→`base.brand` and relax/loosen the `inherits` gate (binary patch — harder).

## RESOLVED via forensic log archives (2026-06-05, evidence below)
Searched app-server.log + archives (`*.gz`, back to Jan/Feb). Findings:
- **Current SUNLU presets are always dropped at the inherits gate.** Repeated
  `reqMaterials.h:196 "user inherits nofind in system materials:SUNLU PETG Refill @Creality
  K2 Plus 0.6 nozzle"` (Apr 11/13/14/18/19, May 9). Same fate as `SUNLU PA Easy PA--PA6-66`
  and other self-/non-Creality-inheriting presets (`HP-TPU`, `HP-ASA` also logged "nofind").
- **An OLDER preset DID get added.** Feb 1: `reqMaterials.h:86 setBase` + `:120 setkvParam`
  for **`Sunlu Easy PA @Creality K2 Plus 0.4 nozzle`** — it went through the add path (NOT
  dropped) → got a row in material_database.json → showed in the dropdown. THIS is the SUNLU
  the user saw. The user later renamed/restructured the preset (now `SUNLU PA Easy
  PA--PA6-66 @… 0.6`, inheriting a non-Creality base) → it now fails the gate.
- **7 user presets currently merge** (`reqMaterials.h:367 merge userMaterial origcount:96,
  addcount:7`, Jun 3; addcount grew 1→2→6→7 since Jan) → current DB = 103 = 96 official + 7
  user. BUT all 103 carry OFFICIAL brands (Creality/Generic/Polymaker/eSUN) — the 7 merged
  user presets fold under their INHERITED official brand; the merge does NOT create a
  custom-vendor brand. A "SUNLU" brand row only existed when the cloud's response carried
  `base.brand="SUNLU"` for the resolvable Feb preset.
- No DB-reseed-to-default event found in the window; `material_database.json` survived the
  reset (consistent with the wipe_data correction). SUNLU was lost because the post-reset
  re-consolidation re-evaluated the (changed) presets and dropped them at the inherits gate.

### ROOT CAUSE (definitive)
The on-screen vendor dropdown shows `distinct(base.brand)` from `material_database.json`. A
USER preset only earns a row if (1) its `inherits` resolves to an existing **Creality/official**
system material (name-keyed gate `reqMaterials.h:~190`), and it shows under a **custom vendor**
only if the cloud response set `base.brand` to that vendor. The user's current SUNLU/Foo presets
inherit from **non-Creality / self bases**, so they're dropped → no brand row → not in the dropdown.

### FIX OPTIONS (ranked, evidenced)
1. **Slicer-side, no firmware mod (try first):** edit the custom preset so it **inherits from a
   real Creality/official base material** (e.g. an official "Generic PA"/"Hyper PLA" @ the right
   nozzle) instead of a self/3rd-party base → it passes the gate and merges. (May display under
   the inherited official brand rather than literally "SUNLU" — verify.)
2. **Local-write, JSON-only (gets the literal vendor):** add a `result.list[]` entry to
   `/mnt/UDISK/creality/userdata/box/material_database.json` with `base.brand:"SUNLU"` (+ name/
   meterialType/temps) and a `userMaterial` marker so the non-clobbering merge keeps it; reopen
   the material screen (or delete `material_option.json`) → dropdown shows SUNLU. Approval-gated write.
3. **Binary patch (most robust):** patch app-server `FUN_0005bff4` to relax the inherits gate and
   add a `filament_vendor`→`base.brand` mapping in `setBase FUN_0005b578`. Hardest; reverts on OTA.

Evidence: `scratch/_k2_dig/{app-server_merge,display-server_dropdown,noncloud_write_path}.md`,
decomp under `evidence/2026-06-05_filament_sync/appserver_merge_decomp/` + `scratch/_k2_dig/decomp/`,
forensic log capture in this session (Feb-01 setBase Sunlu Easy PA; Apr–May "nofind" SUNLU PETG).

## EXPERIMENTAL VALIDATION — the "Foo PLA" controlled test (2026-06-05, 21:53)

A live, end-to-end test that validated the trigger, the no-429 finding, and the gate — all at once.

**Setup.** `Foo PLA` is a user preset built the *correct* way (vs SUNLU): `filament_vendor:["Foobar"]`,
`inherits:"Hyper PLA @Creality K2 Plus 0.6 nozzle"`, `base_id:"GFSA04"` (a Creality base id). Cloud
id `6a239917`. Created 21:24; not yet on the printer (the lone gap in the 17-vs-18 reconciliation).

**Trigger CONFIRMED.** User restarted the printer's network (Ethernet). The MQTT/cloud session
re-established and **`reqMaterials` fired** (count 5→6, thread 21734, 21:53:18) — WITHOUT a fresh
`onConnect` line (count stayed 1), so a network-restart-induced re-subscribe/RPC is sufficient to
trigger it, not only a full reconnect. → We can now trigger syncs on demand via a network bounce.

**No 429 (again).** `GET listJwt` → count:18 → `download material suc … /6a239917` succeeded; manifest
17→18; profile file present. One download, clean — consistent with "printer never 429s".

**Foo PLA was DROPPED at the inherits gate — and we caught the exact reason:**
`reqMaterials.h:197 user inherits nofind in system materials:Hyper PLA @Creality K2 Plus 0.6 nozzle`.
material_database.json was rewritten (mtime 21:53) but stayed at **103 entries**; `Foobar`=0, `"Foo PLA"`=0.

**Root cause = a slicer↔catalog NOZZLE/NAME mismatch (KEY new finding):**
- The printer's OFFICIAL catalog is **0.4-centric**: 72 names contain "0.4 nozzle" vs 2 "0.6 nozzle"
  (and the two 0.6 ones are *merged-user* materials, not official). Official Hyper PLA appears as
  `"Hyper PLA"` (bare) and `"Hyper PLA @Creality K2 Plus 0.4 DB nozzle"` — there is **no official
  `Hyper PLA @Creality K2 Plus 0.6 nozzle`**.
- The gate resolves a user preset's `inherits` STRING against official-material names. Foo PLA
  inherits the **0.6** name (because it was derived from the slicer's 0.6 system preset), which the
  printer's official catalog doesn't have → "nofind" → dropped.
- Contrast: the 7 user presets that DO merge inherit **0.4 official** names that exist in the catalog
  (e.g. `Panchroma PLA CoPE @… 0.6` merged because it inherits `Panchroma PLA Matte @… 0.4 nozzle`,
  which is official). So nozzle of the *preset* need not match; the `inherits` string must name an
  *existing official* material — and for the user's 0.6 PLA/PA bases, none exists.

**Consequence for the fixes:**
- **Option 1 (slicer-side "inherit from a Creality base") is UNRELIABLE for this 0.6 setup** — the
  printer's official catalog has no 0.6 PLA/PA base to inherit, and the slicer-derived `inherits`
  carries the 0.6 name the printer can't resolve. (It only works if the preset inherits a name that
  literally exists as an official catalog material — mostly 0.4/bare names.)
- **Option 2 (local-write a `base.brand` row into material_database.json) is the robust fix** — it
  sidesteps the gate and the naming mismatch entirely. The trigger experiment also means we can force
  a re-consolidation to test stickiness afterward.

Evidence this session: app-server.log lines 14300–14633 (21:53 sync), catalog nozzle histogram
(72×"0.4 nozzle" / 2×"0.6 nozzle"), Hyper PLA catalog names.

## ✅ FIX VALIDATED END-TO-END — custom vendor surfaced on the printer (2026-06-06 03:46)

The slicer-side fix was proven live with the "Foo PLA / Foobar" tracer.

**What the user did (the recipe):**
1. Re-derived `Foo PLA` from the **`Hyper PLA @Creality K2 Plus 0.4 nozzle`** base (so
   `inherits` = the 0.4 name the printer's catalog recognizes — NOT the 0.6 base, which fails).
   Kept `filament_vendor:["Foobar"]`. (`Add Related Printer` alone was insufficient — it only
   extends `compatible_printers`; it does NOT change `inherits`.)
2. Auto-sync ON → slicer uploaded it (`doCheckNeedSyncFilamentToCXCloud preUpdateProfile_create ret=0`).
3. Forced a real cloud reconnect (full network restart — a short blip/bounce does NOT work; the
   MQTT keepalive ~60 s rides through brief outages, so the socket must actually tear down).

**Result (app-server.log, thread 1490, 03:46:02):**
```
reqMaterials.h:341 MaterialList version            (reqMaterials 6→7)
reqMaterials.h:91  setBase key:filament_settings_id, val:Foo PLA @Creality K2 Plus 0.4 nozzle   ← ACCEPTED
reqMaterials.h:91  setBase key:filament_vendor,      val:Foobar
```
material_database.json: 103→**104** entries; **Foobar=1**, Foo PLA=1.

**CORRECTION to the static analysis:** `setBase` DOES map `filament_vendor` → `base.brand`
(`setBase key:filament_vendor, val:Foobar`). Agent 1's "no vendor→brand mapping" was wrong — it's
keyed off `filament_settings_id`/`filament_vendor` cases. So a resolved user preset's vendor DOES
become a dropdown brand. (The 7 previously-merged presets folded under official brands only because
they inherit their vendor from official bases — no explicit custom `filament_vendor`.)

### THE COMPLETE, VALIDATED FIX (deliverable §9 answer) — no printer modding
To put a custom vendor on the K2 Plus on-screen dropdown:
1. Slicer filament preset must carry an explicit **`filament_vendor`**.
2. It must **inherit a Creality base whose name exists in the printer's official catalog** — the
   catalog keys materials at the **0.4** nozzle, so inherit `… @Creality K2 Plus 0.4 nozzle`
   (e.g. `Hyper PLA @… 0.4 nozzle`), NOT the 0.6 variant (no official 0.6 base exists).
3. Auto-sync ON (uploads to cloud). 4. Force a real cloud reconnect (network toggle / app-server
   restart) → printer pulls → gate resolves → `filament_vendor`→`base.brand` → dropdown shows it
   (UI regenerates `material_option.json` from `material_database.json` on screen open).
Applies identically to SUNLU (re-derive from a 0.4 Creality base instead of its self/3rd-party base).
The printer-side local-write remains the fallback when no suitable catalog base exists.
