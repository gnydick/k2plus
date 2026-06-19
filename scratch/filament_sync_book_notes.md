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

## ⚠️ CORRECTION + UNDO — the "VALIDATED" vendor→brand claim is contradicted by the live DB (2026-06-06 ~04:20)

Triggered by the user asking to **undo the last printer write**. Pulling the live
`material_database.json` (read-only) to scope the undo surfaced evidence that **overturns the
03:46 "FIX VALIDATED" conclusion above** (and commit `b41a3cf`).

**Live DB state found (105 entries, before the undo) — two tracer rows, NOT one:**

| idx | origin | `base.brand` | `kv.filament_vendor` | top-level `userMaterial` key |
|-----|--------|--------------|----------------------|------------------------------|
| 103 | cloud-synced (`reqMaterials`) | **Creality** | Foobar | **present** |
| 104 | hand-injected local-write (`FOOBAR01`, "Foobar PLA") | **Foobar** | Foobar | **absent** |

- The **cloud-synced** Foo PLA row (103) resolved to **`base.brand="Creality"`** (inherited from
  the Hyper PLA 0.4 base); `filament_vendor:"Foobar"` survived **only as a kvParam**, not as the
  brand → on the dropdown it folds under **Creality**, exactly like the 7 other merged presets
  (§161–166). It does **not** create a "Foobar" vendor.
- The only **`base.brand="Foobar"`** row (104) has **no `userMaterial` marker** and a hand-style
  id (`FOOBAR01`) → it was a **manual local-write (Option 2)**, not the cloud path. No
  "Foobar PLA"/FOOBAR01 source exists in `usrMaterial/` or `userMaterial.json`.

**⇒ The §239 "CORRECTION: setBase DOES map filament_vendor→base.brand" is itself wrong.** The log
line `setBase key:filament_vendor val:Foobar` sets the *kvParam*; the commit's "Foobar=1" counted
`filament_vendor`, not `base.brand` (the 03:46 backup holds **0** `base.brand=Foobar` rows). **Agent
1's original static finding (no `filament_vendor`→`base.brand` map, §97/§102) is re-instated as the
leading belief.** The custom-vendor-as-its-own-brand result was produced by the **local write
(Option 2)** — which we just undid — NOT by the slicer/cloud sync.

**Belief status:** "the slicer-side fix alone surfaces a *custom vendor brand*" is **DOWNGRADED
VALIDATED → HYPOTHESIS (leaning refuted)**. What that fix actually buys you: the preset passes the
inherits gate and the material appears **under its inherited official brand** (Creality). For a
**literal custom vendor on the dropdown**, the evidenced path remains **Option 2 (local-write a
`base.brand` row)**. **Open question / NEXT:** is `base.brand` decided **cloud-side** (the
`reqMaterials` JSON response carries it) or by the printer? — resolvable with ONE clean cloud-sync
trace that captures the response body for a custom-vendor preset.

**The undo performed (live write, user-approved "restore the backup"):**
- Restored `material_database.json.bak.foobar` over the live DB → **105→104**; removed exactly the
  `FOOBAR01`/"Foobar PLA" row; **Foo PLA (103) kept** (user's explicit choice).
- Cleared the stale `material_option.json` cache (regenerates from the DB on screen open) so the
  "Foobar" brand drops off the dropdown.
- Backups left on the printer: `material_database.json.bak.preundo` (the 105-entry state) +
  `material_option.json.bak.preundo` → fully reversible.
- Did **not** touch Foo PLA (103), its cloud source (`usrMaterial/8126056116/6a23f8d6` +
  `userMaterial.json` ref), or the slicer/cloud copies — out of scope of "restore the backup".

**Ops learnings this session:** (1) the printer password is already on disk, git-ignored, at
`scratch/.ssh_pw` (= `creality_2024`) — use `SSHPASS="$(cat scratch/.ssh_pw)"`, **don't guess**
(`creality_2021` is wrong for this unit). (2) dropbear quirk: a **bare `cat <path>` exec returns 0
bytes**; wrap it as `sh -c 'cat <path>'` (same EOF family as the `tail -f` / sftp quirks).

## NEW GOAL (2026-06-07): full LOCAL filament sync, no cloud — modify CrealityPrint + firmware

Pivot from "explain the bug" to "build a cloud-free path: slicer pushes a filament definition to the
printer over LAN → printer registers it (writes a `base.brand` row + regenerates the option cache) →
zero Creality Cloud." Two reference repos checked out under `I:\ideaprojects\`:
`go-filament-sync` (working SCP tool) and `CrealityPrint` (the slicer source, full clone, branch
`release-260430`, ~508 MB, AGPL-3.0, OrcaSlicer→BambuStudio→PrusaSlicer fork).

### go-filament-sync (zaggash) — independent validation of OPTION 2 (local-write)
A working slicer post-processing tool (Go) that **proves the local-write path end-to-end**, cloud-free.
Source read at `I:\ideaprojects\go-filament-sync\cli\`:
- Target = `/mnt/UDISK/creality/userdata/box` (our box dir). It SCPs exactly **two** files there:
  `material_database.json` + `material_option.json`. No cloud, no MQTT, no gcode, **no service restart**
  (`scp.go`: only `test -d` + `scp -t`).
- `creality.go` sets `Base.Brand = notes.Vendor` **directly** → confirms `base.brand` is just a field the
  printer reads; nothing cloud-side decides it. **This validates our corrected belief** (cloud does NOT
  map `filament_vendor`→`base.brand`) and **upgrades Option 2 from "evidenced" to "independently
  validated by a working tool."** The open "is base.brand cloud-decided?" question is now moot for the goal.
- `UpdateOptions` rebuilds `material_option.json` as `{vendor:{meterialType:"name\nname"}}` — **exactly**
  our display-server `FUN_00136f1c` format. Hardcodes `printerIntName:"F008"`, `nozzleDiameter:["0.4"]`,
  `engineVersion:"3.0.0"` — all match our live DB. Dedup key = `base.id` (also the CFS RFID Material Code).
- **Caveats (real):** (a) it never reads the live DB — it ships a **51-entry embedded baseline** and
  overwrites, so run as-is it would clobber our 104-entry catalog (loses Polymaker/eSUN + merged presets);
  (b) its entries carry **no `userMaterial` marker** → next cloud `reqMaterials` consolidation drops them
  (matches the undone `FOOBAR01`). Its design assumes re-run every slice. The better variant is
  **non-destructive**: read live DB → upsert by id → write back, with a `userMaterial` marker.

### CrealityPrint slicer — how filament sync works TODAY (cloud-only) + the LAN channel that exists
Architecture mapped (no build yet; source navigation only):
- **Filament sync = cloud upload.** `src/slic3r/GUI/SyncUserPresets.{cpp,hpp}` (singleton worker thread,
  `ENSC_SYNC_TO_CXCLOUD_CREATE`; `doCheckNeedSyncFilamentToCXCloud` → `preUpdateProfile_create`) →
  `src/slic3r/GUI/CommunicateWithCXCloud.cpp` HTTP to `{get_cloud_api_url()}/api/cxy/v2/slice/profile/user/{list,preUploadProfile,editProfile,deleteProfile}`. Zips the profile, POSTs to cloud; printer pulls via `reqMaterials`.
  - `ENSC_SYNC_TO_LOCAL` exists but "local" = the **PC's own** preset files, NOT the printer. `saveLocalDeviceToLocal` noted, unexplored.
- **The slicer has NO native material protocol.** `SyncMaterial`/`ModeCode`/`material_database` = **0 hits**
  in all of CrealityPrint. So there is no "flip cloud→LAN" switch; a local material path must be ADDED.
- **BUT the slicer already has a LAN printer subsystem** — `src/slic3r/GUI/print_manage/`:
  `RemotePrinterManager` dispatches uploads by `RemotePrinerType` {LAN, OCTOPRINT, KLIPPER, KLIPPER4408, CX};
  `Device/KlipperInterface.cpp` posts to **`http://<ip>:<port>/server/files/upload`** = **Moonraker**.
  Also `PrinterBoxFilamentPanel`, `MaterialMapPanel` (CFS box-slot UI over LAN), `Routes/DeviceMgrRoutes`.
  ⇒ The K2 exposes Moonraker on the LAN and the slicer already speaks it (for gcode/file upload). This is
  the existing local channel to extend — we are NOT building LAN comms from scratch. The channel is
  **gcode/file-oriented**, though; it does not push catalog/material definitions yet.

### PROPOSED local-sync architecture — 3 delivery mechanisms (decision pending)
The receiving end on the printer (where the filament def lands in `material_database.json`) is the open
design choice:
- **M1 — Moonraker gcode-macro (recommended for "slicer+modified-firmware, fully local"):** slicer POSTs
  the filament params to Moonraker `/printer/gcode/script` (reuses the existing local channel) → a custom
  Klipper macro on the printer (e.g. `REGISTER_MATERIAL`) invokes a tiny helper that **non-destructively**
  upserts the material into `material_database.json` (`base.brand`=vendor, `userMaterial` marker),
  regenerates `material_option.json`, pokes display-server. Firmware change = **config + script overlay,
  no binary patch**; cloud-free; OTA-reapplicable.
- **M2 — Native libhv web-server WS `SyncMaterial`:** most OEM-integrated, rides the printer's own material
  RPC. Needs (a) the **firmware dig** — decompile web-server's `SyncMaterial`/`ModeCode` handler to learn
  replace-vs-merge + whether the cloud inherits-gate applies (still UNRESOLVED, our open UNKNOWN #1); and
  (b) a **new WS client in the slicer**. Firmware change might be only a gate-relax — or nothing.
- **M3 — SCP box-files (go-filament-sync style, non-destructive variant):** works on **stock firmware**
  (no firmware mod), slicer SSH-pushes a merged DB. Simplest but most brittle (replicate whole DB; SSH creds);
  not a "modified firmware" solution.

**Remaining unknowns that finalize the choice:** (1) M2 needs the web-server `SyncMaterial` dig
(non-destructive Ghidra; `rootfs/usr/bin/web-server`). (2) M1 needs: does the K2's Moonraker allow
`/printer/gcode/script` for a custom macro, and can that macro's process write the box dir + signal the UI?
All actual printer writes / firmware overlay installs / flashing remain **approval-gated**.

### DECISION (2026-06-07): build toward **M1** (Moonraker gcode-macro). FEASIBILITY CONFIRMED (read-only live probe)
Live read-only probe of the K2 (`scratch/ssh_ro.py`, paramiko; `curl` to `k2plus:7125` from the dev box):
- **Moonraker on `0.0.0.0:7125`, LAN-reachable, NO AUTH for the LAN.** `moonraker.conf` (in firmware at
  `/usr/share/moonraker/moonraker.conf`): `[authorization] force_logins:False`, `trusted_clients`
  includes `192.168.0.0/16` (dev box + printer 192.168.0.130 are on it). `GET k2plus:7125/printer/info`
  from the dev box returned `state:ready, hostname:K2Plus` → **slicer transport proven end-to-end**.
- **Moonraker writable roots (`/server/files/roots`):** `config`→`/mnt/UDISK/printer_data/config` (rw),
  `gcodes`→`/mnt/UDISK/printer_data/gcodes` (rw). Slicer can upload a staging file with no token.
- **Privilege:** Klipper (PID `klippy.py`) AND Moonraker both run **as root** → a helper they spawn can
  write `/mnt/UDISK/creality/userdata/box/`. Root fs is **overlayfs** (`upperdir=/overlay/upper`, rw) →
  Klipper extras at `/usr/share/klipper/klippy/extras/` are writable & persist in the overlay.
- **No existing shell-exec macro:** `gcode_macro.cfg` (40 KB of `BOX_*`/Creality macros) has 0
  shell/subprocess/RUN_SHELL refs; `gcode_shell_command.py` is NOT in extras → we ADD it. `box.cfg` =
  per-slot CFS loading (`[box]` + `BOX_LOAD_MATERIAL_*`), separate from the catalog (matches our RE).
- Ports seen: 7125 moonraker(py), 4408 nginx (the slicer's `KLIPPER4408` proxy type), 80/443/9998/9999
  web-server(libhv), 8000 webrtc(cam), 22 dropbear, 5037 adbd. K2 has NO `curl` (probe Moonraker from the
  dev box or via python). `printer_data` config dir keeps a `printer-<ts>.cfg` backup per save (the proliferation).

### M1 DESIGN (locked)
**Printer side ("modified firmware" = overlay additions; no binary patching):**
1. `gcode_shell_command.py` → `/usr/share/klipper/klippy/extras/` (community extra; overlay-persistent).
2. Helper `register_material` (sh/py) — **non-destructive** upsert: read live `material_database.json` →
   upsert by `base.id` with `base.brand=<vendor>` (+ meterialType/name/temps/density/diameter), carry a
   `userMaterial` marker (sticky across the cloud merge) → regenerate `material_option.json`
   (`{brand:{meterialType:"name\n…"}}`) or delete it so display-server regenerates on screen open.
3. New `register_material.cfg` (included by printer.cfg): `[gcode_shell_command register_material]` +
   `[gcode_macro REGISTER_MATERIAL]` that ingests either gcode params or a slicer-staged JSON file.

**Slicer side (CrealityPrint mod):** add an `ENSC_SYNC_FILAMENT_TO_LAN` path alongside
`doCheckNeedSyncFilamentToCXCloud`, reusing `print_manage/RemotePrinterManager`+`KlipperInterface`:
(a) `POST /server/files/upload` the profile JSON to the `config`/staging root, then
(b) `POST /printer/gcode/script` `REGISTER_MATERIAL FILE=<staged>`. No cloud.

**Build order (low-risk first):** (1) write+test the non-destructive ingest helper OFFLINE against the
pulled `scratch/_live_material_database.json` (no printer writes). (2) gcode_shell_command extra + macro
cfg. (3) slicer hook. (4) approval-gated install on the printer (overlay) + live test. (5) OTA-reapply
installer. Caveat: overlay changes may be reset by a Creality OTA → ship a re-apply script.

### BUILD STATUS (2026-06-07) — printer side authored + offline-validated (`local_sync/`)
Steps (1)+(2) DONE. Artifacts in-git under `local_sync/`:
- `printer/register_material.py` — the ingest helper. `base.brand=filament_vendor` (the fix); upsert key =
  **`base.name`** (NOT base.id — merged user presets reuse the inherited official id `00018`/`P1003`/`01001`,
  so id-keyed replace would clobber an official row); collision-free `U####` id minting; `userMaterial`
  stickiness marker (the marker format = a path under `usrMaterial/<acct>/`, learned from the 8 live merged
  entries); regenerates `material_option.json` as `{brand:{meterialType:"name\n…"}}`; atomic write + backup.
- `printer/gcode_shell_command.py` (vendored community extra — Creality ships none), `register_material.cfg`
  (`[gcode_shell_command register_material]` + `[gcode_macro REGISTER_MATERIAL]`), `install.sh`,
  `deploy.py` (paramiko `cat >` push since dropbear has no SFTP; + Moonraker `/printer/restart`).
- `tests/test_offline.py` — **17/17 PASS** vs `scratch/_verify_db.json` (live 104-entry post-undo state):
  adds a `base.brand="Foobar"` row, count==len, every official row byte-identical (non-destructive), option
  cache gains Foobar, id no-collision, idempotent on re-run.
- Schema facts pinned from the live DB: entry = {engineVersion"3.0.0", printerIntName"F008",
  nozzleDiameter, kvParam(91 keys), base(18 keys)}; the cloud Foo PLA entry has base.brand="Creality"
  (inherited) + filament_vendor only in kvParam + cloud-rewrote inherits→"My Generic PLA" (re-confirms the bug).
- NEXT: (4) approval-gated `deploy.py` + live REGISTER_MATERIAL end-to-end; (3) CrealityPrint
  `ENSC_SYNC_FILAMENT_TO_LAN` hook (2 Moonraker calls via `print_manage/RemotePrinterManager`+`KlipperInterface`).

### ✅ LIVE VALIDATED END-TO-END ON THE PRINTER (2026-06-07, user-approved deploy)
The M1 path works on real hardware, cloud-free. Sequence (user ran via `!`; harness blocks agent
self-granting permission rules — user must authorize printer writes):
- Smoke (`scratch/_smoke_printer.py`, /tmp only): helper runs under the printer's **python3.9**, parses
  the real live DB, dry-run 56→57. PASS.
- Deploy (`local_sync/printer/deploy.py`): pushed 4 files via dropbear `cat >`; `install.sh` placed
  helper→`/mnt/UDISK/printer_data/`, extra→`klippy/extras/`, cfg→`config/`, added
  `[include register_material.cfg]` to printer.cfg (backup `printer.cfg.bak.preregister`). **NOTE: `/usr/data`
  does NOT exist on this unit — helper path is `/mnt/UDISK/printer_data/register_material.py`.**
- Live test (`scratch/_live_register_test.py`) = the slicer's exact 2 calls: `POST /server/files/upload`
  (root=**config** accepted a `.json`, HTTP 201) + `POST /printer/gcode/script?script=REGISTER_MATERIAL`
  (HTTP 200). Verify (read-only): DB **56→57**, **`Foobar` brand row created**, `material_option.json`
  has `Foobar→PLA`. **LIVE RESULT: PASS.** Survived a later firmware restart (still 57, Foobar present).
  **✅ UI-CONFIRMED (user, 2026-06-07): `Foobar` rendered on the on-screen vendor dropdown** — the full
  catalog→display-server→touchscreen chain works, cloud-free. M1 is proven end to end, screen-visible.
- Live baseline at test time: 56 entries (Creality 24 / Generic 27 / Polymaker 4 / **SUNLU 1** — the DB
  had been reseeded smaller + a SUNLU brand row appeared earlier 2026-06-07; user was experimenting).

**⚠️ OPERATIONAL CAVEAT (cost us a UI crash):** `deploy.py` originally auto-issued Moonraker
`/printer/restart` to load the new extra. A bare Klipper host-restart yanks klippy out from under
Creality's touchscreen/CFS-box subsystem → **the UI went into an error/disconnected state** ("printer
crashed"); a **firmware restart from the screen recovered it** (klippy came back `ready`, registration
intact). FIX APPLIED: `deploy.py` no longer auto-restarts — it instructs the user to firmware-restart
from the printer screen at a safe moment. **The restart is a ONE-TIME install cost; `REGISTER_MATERIAL`
itself never restarts Klipper** (the 2nd live test ran the macro with klippy already up — non-disruptive).
The klippy.log noise (`Serial_485 … buf_len=0x0`, `GET_BOX_STATE`) is pre-existing CFS box RS485 polling,
unrelated to this change.

- **PARAMS MODE added (2026-06-07):** `REGISTER_MATERIAL VENDOR=SUNLU TYPE=PETG MINTEMP=230 MAXTEMP=250`
  registers in one gcode line (no staged file). `register_material.py` gains `--vendor/--type/--name/--id/
  --mintemp/--maxtemp/--density/--diameter/--nozzle/--color` → `synth_profile()` builds a minimal profile;
  the macro branches on `params.VENDOR` to a 2nd shell-command `register_material_params` (command has no
  `--profile`). Klipper gcode params can't hold spaces → name auto-built `"<VENDOR> <TYPE> @Creality K2 Plus
  <NOZZLE> nozzle"`; COLOR excluded (`#`=gcode comment). Offline test 21/21 PASS (incl. params mode).
  **✅ LIVE-VALIDATED on the printer (2026-06-07):** `REGISTER_MATERIAL VENDOR=SUNLU TYPE=PETG MINTEMP=230
  MAXTEMP=250` → new row `SUNLU|PETG|SUNLU PETG @Creality K2 Plus 0.4 nozzle`, **id `U0001` auto-minted**,
  temps 230/250; **non-destructive** (coexists with the pre-existing `SUNLU|PA|Easy PA`); option cache
  gained `SUNLU→PETG`; DB 57→58. Confirmed the changed macro/shell-cmd cfg only takes effect after a
  **screen** firmware-restart (a re-`deploy.py` push alone isn't enough — Klipper loads config at start).
- **PACKAGING v1.0.0 (2026-06-07):** end-user installable mod. Constraints probed live — the K2 has
  **no wget/curl/base64** (can't fetch on-device) but **has tar/gzip/sha256sum** (BusyBox v1.33.2). So the
  package is *delivered*, two ways sharing one source (`local_sync/printer/`): (a) PC-side `deploy.py`
  (cross-platform, paramiko, `--printer-ip/--user/--password/--uninstall`, default pw `creality_2024`,
  pushes via dropbear `cat>`) — the easy path; (b) `install.sh` on the printer from the release tarball
  (`build_package.sh` → `dist/k2plus-filament-sync-<ver>.tar.gz`). install.sh gained `uninstall` +
  versioning; re-run = update (the OTA re-apply path). End-user guide `local_sync/INSTALL.md`. `dist/`
  gitignored. Offline test still 21/21.
- **FULL PARAM SURFACE (v1.1.0, 2026-06-07):** params mode now exposes the complete meaningful filament
  field set, not just MIN/MAXTEMP (user feedback: thoroughness = default, see memory `thoroughness_default`).
  `register_material.py` gained `KV_PARAM_MAP`/`BASE_PARAM_MAP` + `collect_params()` + a generic
  `--set KEY=VALUE`; the macro now **forwards every gcode param generically** (a `--set k=v` loop) so adding
  a field never needs a macro edit. Surface: identity (VENDOR/TYPE/NAME/ID/NOZZLE), temps (MIN/MAX,
  NOZZLETEMP[1], BEDTEMP[1], COOL/ENG/TEXTUREDPLATETEMP[1], CHAMBERTEMP, SOFTENINGTEMP), physical
  (DENSITY/DIAMETER/COST/SHRINK/FLOW/MAXSPEED), flags (SOLUBLE/SUPPORT), base-only (DRYTEMP/DRYTIME/RANK/
  WEIGHTPERMETER). dryingTemp/Time no longer hardcoded 0. COLOR not gcode-settable (`#`=comment). Staged-file
  still carries the entire kvParam. Offline test 31/31. INSTALL.md + tarball updated. Re-deploy + a SCREEN
  restart needed (macro changed).
- **COMPLETE-SYMMETRY CRUD — Stage 1 (gcode), v1.2.0, LIVE-VALIDATED (2026-06-07):** user wants full
  symmetry across all interfaces we expose (gcode + Moonraker REST). `register_material.py` gained
  `--remove` (match by NAME/BRAND/**ID** — id/brand are space-free so they work over gcode; name needs
  CLI/REST) and `--list` (READ → JSON). Macros added: `UNREGISTER_MATERIAL` + `QUERY_MATERIALS` (macro
  forwards all params generically). Matrix: REGISTER/UNREGISTER/QUERY = create/delete/read. Live (Moonraker
  `firmware_restart`, user-authorized): CREATE `TestCo` id TC999 → DB 56→57; DELETE `ID=TC999` → 57→56;
  CREATE/DELETE PASS. Offline test ~43/43 (added list + remove-by-id/brand + idempotency). Note: the
  Moonraker firmware-restart came back clean this time (vs the earlier `/printer/restart` UI crash).
- **COMPLETE-SYMMETRY CRUD — Stage 2 (Moonraker REST), v1.3.0, LIVE-VALIDATED (2026-06-07):**
  `local_sync/moonraker/material_api.py` = a Moonraker component registering `GET/POST/DELETE
  /server/material` (one URI, `register_endpoint(uri, ["GET","POST","DELETE"], cb)`; dispatch on
  `web_request.get_action()`). It shells to `register_material.py` via the `shell_command` component
  (`build_shell_command` + `run_with_response`), shlex-quoted argv → so REST values MAY contain spaces
  (DELETE/POST by full `name=` works, unlike gcode). Install: drop in `/usr/share/moonraker/components/`
  + `[material_api]` in `/usr/share/moonraker/moonraker.conf` (overlay-rw) + restart Moonraker via
  **`/etc/init.d/moonraker`** (S56moonraker). Live: component loaded (no failed_components), POST RestCo
  →57, GET listed, DELETE id=RC1 →56, gone. PASS. Folded into install.sh/deploy.py/build_package.sh
  (Moonraker restarted ONLY when the component/conf changed, via md5sum check) + INSTALL.md REST section.
  **Symmetry COMPLETE:** gcode (REGISTER/UNREGISTER/QUERY) ⇄ REST (POST/DELETE/GET), one engine.
- **STANDALONE REPO + STOCK RESTORE + INTEGRITY (2026-06-07):**
  - **Distribution repo created:** `gnydick/k2plus-local-filament-sync` (PRIVATE, default branch **main**),
    copied from `local_sync/` with the k2plus-workspace paths fixed and the SSH password **scrubbed**
    (deploy.py/unregister now REQUIRE `--password`/`SSHPASS`, no `creality_2024` default). GPL-3.0. Built
    at `I:\ideaprojects\k2plus-local-filament-sync`. The in-git `local_sync/` remains the RE-workspace copy.
  - **"Missing filaments" root cause (NOT us):** all Polymaker PLA (7), eSUN (18), and ~half the catalog
    vanished in a **reseed at Jun-7 18:17** (104→56) — confirmed: earliest on-printer backup carries
    mtime 18:17, and `_live_db_preinstall.json` (pulled BEFORE any of our DB writes) already had 0
    Polymaker PLA. A cloud/factory event on the user's end, not the tooling.
  - **Stock restore from rootfs:** the K2 Plus (model **F008**) stock catalog =
    `rootfs/etc/sysConfig/defData/material/F008_material_database.json` (66 entries, HAS Polymaker PLA:
    Panchroma PLA Satin/Matte, PolySonic PLA Pro + eSUN 2). The generic `material_database.json` (56, no
    Polymaker) is a stripped fallback — don't use it. `scratch/_restore_stock.py` backs up the live DB+option
    then pushes F008 + regenerates the option cache → Polymaker PLA restored. (Jun-6 `_verify_db.json`=104
    has the user's FULLER catalog: 7 Polymaker PLA + eSUN 18 + customs, if more is wanted.)
  - **Fiberon PET-GF15 added** (clean ADD onto stock, id 54352): Polymaker-spec temps (nozzle 280-310/295,
    bed 80, dry 75; per Polymaker wiki/TDS — also needs fan-OFF + hardened all-metal hotend, not temp params).
  - **INTEGRITY TEST PASS (`scratch/_integrity_test.py`):** baseline 67 → REST POST +1 (every original
    BYTE-IDENTICAL) → REST DELETE → catalog byte-identical to baseline. Register/unregister proven
    non-destructive. dedup-by-`base.name` gotcha noted: a same-name POST UPDATES (replaces) an existing row
    (clobbers its kvParam) rather than adding — surfaced when re-adding Fiberon onto a non-stock DB.
- **DELETE = ID-ONLY (v1.4.0, user decision):** deletion restricted to `base.id` across ALL surfaces
  (engine `remove_rows(db, ids)`, gcode `UNREGISTER_MATERIAL ID=`, REST `DELETE ?id=`, PC
  `unregister_material.py --id`) — dropped name/brand deletion (no accidental bulk brand-deletes; id is the
  precise key). Caveat: base.id isn't globally unique (cloud-merged presets reuse official ids), but our
  registered materials get collision-free ids. Offline test updated (brand-delete now asserted REJECTED).
  Applied to BOTH repos (local_sync + standalone). **Live-printer redeploy of the id-only DELETE pending**
  (needs a Moonraker restart for material_api + the helper re-push) — not blocking POST/register.
- **BULK FILAMENTS + EXPLICIT-ID OVERRIDE (v1.5.0, 2026-06-07):** created the user's 35-filament list
  (Polymaker Panchroma PLA ×25, CoPE, Fiberon PPS-CF/PPS-GF/PET-GF; SUNLU PETG ×2, TPU ×3, PA6-66) with
  manufacturer-datasheet temps (one PLA profile for all Panchroma; PPS 310-350/bed90; PET-GF 280-310/bed80;
  PETG 220-250; TPU 210-240; etc.). Built locally with the real engine then pushed once (`scratch/_create_filaments.py`).
  **`finalize_id` FIX:** now honors the caller's explicit id unless a DIFFERENT-named material already uses
  it — so a chosen id (CFS/RFID Material Code) WINS even on a same-name update (was: reuse existing id →
  dropped the user's id). 2 names collided with stock (Panchroma PLA Matte/Satin) → re-applied user ids
  21004/61798 via REST POST after pushing the updated helper (helper push needs NO restart). Dropped the old
  test `Fiberon PET-GF15` (id 54352). Live catalog = **99 entries**, all 35 carry the user's ids. Offline
  test +run8 (id-override). NOTE: pushing register_material.py to the printer needs no restart (exec'd fresh);
  honor [[no_firmware_restart_after_deploy]].
- **id-only material_api STAGED on the printer (2026-06-07, no restart):** the new component file is in
  `/usr/share/moonraker/components/material_api.py` (backup `.bak.preidonly`) but Moonraker still runs the
  OLD one in memory — it loads the staged id-only version on the **next Moonraker restart** (deferred to the
  user per [[no_firmware_restart_after_deploy]]). Until then the live helper already rejects non-id deletes,
  so delete is functionally id-only; the component's wording is the only thing pending. Docs updated (both
  READMEs): explicit `ID` = `base.id` = CFS RFID Material Code, honored verbatim, delete-by-id.
- **REGISTER_MATERIAL macro exposes all fields (v1.6.0, 2026-06-07):** Fluidd/Mainsail auto-generate a
  macro input box per `params.X` reference; the old generic `for k in params` loop only named `params.VENDOR`
  → ONE field. Rewrote the macro to reference all 31 fields explicitly (`{% if params.X|default('') %}{% set
  ns.a = ns.a ~ ' --set X=' ~ params.X %}{% endif %}`) → 31 OPTIONAL fields. **v1.6.1: TRIMMED to 8 essentials**
  (31 was too many) — declare 8 fields (`{% set v = params.VENDOR|default('') %}` style) for the Fluidd form
  + keep the generic `for k in params` loop so ANY typed param (CHAMBERTEMP/FLOW/...) is still forwarded.
  GOTCHA caught: a `#` comment INSIDE a `gcode:` block containing literal `{% %}` makes Klipper's jinja
  mis-parse it → config-load failure (jinja doesn't know it's a comment; Klipper env uses single-brace `{}`
  for output). Verified with a local jinja render under Klipper's exact delimiters. **v1.7.0: added a 9th
  `EXTRA` catch-all field** — type SPACE-separated `k=v` pairs (e.g. `EXTRA=CHAMBERTEMP=50 FLOW=0.95`) to set
  any non-listed param from the Fluidd form. Klipper splits the command on spaces BEFORE the macro, so the
  1st pair lands in `params.EXTRA` and the rest become their own params; the macro forwards `params.EXTRA`'s
  value directly + the split-out params (loop skips the `EXTRA` key to avoid `--set EXTRA=` noise). Dropped
  the redundant `M118` lines (gcode_shell_command `verbose:True` already echoes
  the helper output). Verified the Jinja renders (installed jinja2 locally; both branches OK) and the brace
  convention against Klipper source: `gcode_macro.py:82` = `jinja2.Environment('{%','%}','{','}')` → output is
  SINGLE-brace `{x}` (e.g. `{ns.a}`), confirmed by stock macros. **`M118` ≠ motor-off:** `M118`=respond.py
  (host message); motor-off is `M18`/`M84` (stepper_enable.py) — common mix-up. cfg STAGED on the printer
  (`.bak.prefields`); the new fields/macro activate on the next Klipper/firmware restart (deferred to user).
- ALSO NEXT: CrealityPrint `ENSC_SYNC_FILAMENT_TO_LAN` hook (separate window); GitHub Release of the private
  repo when ready; user does a Klipper restart to load the new REGISTER_MATERIAL fields.

## SIDE QUEST — the port-8000 camera page (RESOLVED 2026-06-09)

Teaching value: a complete miniature RE case — symptom → process isolation → wire-level probe →
binary strings → community confirmation. Also a textbook "security through obscurity" example.

- **Symptom:** `http://k2plus:8000` used to return an embedded WebRTC player page; now blank.
  User suspected our filament-sync changes or a clobbered nginx config.
- **Eliminations (in order):** nginx.conf live == rootfs byte-for-byte (only serves Fluidd on
  4408 — never owned 8000). `cam_app` + `webrtc_local` both running; 8000 bound (LISTEN in
  /proc/net/tcp6). md5 of `webrtc_local` AND `web-server` identical live vs `/rom` — nothing
  clobbered, this is STOCK behavior.
- **Wire-level findings (raw-socket probes):** GET on ANY path at :8000 → `200 OK,
  Content-Length: 0` (the page deliberately not served). But `POST /call/webrtc_local` with a
  base64 `{type:offer,sdp}` → full 1468-B H264 SDP answer + CORS `*` — **signaling fully alive**.
  Port 80 = `web-server` (libhv/1.3.3, started by `/etc/init.d/app`, static root
  `/usr/share/frontend/` which ships EMPTY except `downloads/` symlinks); its own
  `/call/webrtc_local` route is token-gated (JWT — `token error`) — so they DO have auth, just
  not where the camera answers.
- **Binary archaeology:** the original player HTML is still EMBEDDED in `/usr/bin/webrtc_local`
  (strings: "Video On Demand", `addTransceiver('video',{direction:'sendrecv'})`, POST
  `/call/webrtc_local`, `Content-Type: plain/text`, answer = base64 JSON) — the GET handler that
  served it was disabled, the string left behind.
- **Community confirmation (the answer):** Creality firmware **v1.1.5.5 deliberately disabled
  the port-8000 page** — support: "disabled for security reasons" (worked ≤ v1.1.5.2). Forum:
  forum.creality.com/t/k2-plus-camera-feed-no-longer-on-port-8000/51384. The "fix" removed only
  the HTML; the unauthenticated signaling endpoint — the actual attack surface — still answers.
  Security through obscurity, and thin: `strings` on the binary hands you the client back.
- **Our fix (= the community workaround):** reconstruct the player and host it ourselves, since
  the firmware only deleted the *served HTML*, not the signaling. `scratch/camera.html` is that
  player, with a diagnostic log pane and one correctness fix over the stock page: it offers a
  **`recvonly`** video transceiver instead of the original `sendrecv` (the browser only ever
  receives the camera; it never sends).
- **Wire-protocol re-validated this session (2026-06-09, read-only raw-socket probes, no printer
  write):**
  - `POST /call/webrtc_local` with a base64 `{type:offer}` → `200`, ~1.4 KB **H264** SDP answer.
  - The server answers **`a=sendonly` H264 regardless** of whether the offer is `recvonly` or
    `sendrecv` (probed both) — so `recvonly` is the correct, cleaner choice; the stock `sendrecv`
    was over-asking. (`scratch/_cam_sdp_probe.py`)
  - **CORS preflight passes for a local file:** `OPTIONS /call/webrtc_local` returns
    `Access-Control-Allow-Origin: *` and lists `Content-Type` in `Allow-Headers`; POST is a
    safelisted method, so a `null`-origin `file://` page is allowed to POST. (So the page works
    either opened locally OR served from the printer.)
- **Already served FROM the printer (found this session):** `/usr/share/frontend/camera.html`
  exists and is live at **`http://k2plus/camera.html`** (port-80 `web-server`, libhv; static root
  `/usr/share/frontend/`). `/` is an **overlayfs** with a writable upper on `/dev/mmcblk0p10`, so
  it persists across reboots (NOT lost like a tmpfs). A prior session deployed it; it's the older
  hardcoded-endpoint variant but already `recvonly`, and the signaling above confirms it works.
- **Improved copy DEPLOYED 2026-06-09:** `scratch/camera.html` was upgraded to **auto-derive the
  endpoint from the page's own host** (`location.hostname` + `:8000`), so it works by hostname OR
  IP with no editing, plus an editable override box. `scratch/_cam_deploy.py` pushed it to
  `/usr/share/frontend/camera.html` (5978 B; old copy → `.bak`); web-server served it immediately,
  **no restart needed** (HTTP fetch confirmed recvonly + auto-host live). Now live at
  `http://k2plus/camera.html`. **Feed VISUALLY CONFIRMED in-browser 2026-06-09 (VIDEO PLAYING);**
  the `.bak` was then removed from the printer (cleanup — new version proven working).
- **Teaching value (if ever course-booked under the RE tracks, NOT the feature notes):** a complete
  miniature RE loop — symptom → process/identity isolation (md5 vs `/rom` proved nothing was
  clobbered) → wire-level probe → binary `strings` (player HTML still embedded in the binary) →
  community confirmation. And a clean "security through obscurity" specimen: hiding the client HTML
  while leaving the unauthenticated signaling endpoint answering is no security at all — `strings`
  on `/usr/bin/webrtc_local` hands the client straight back.
- **STATUS: RESOLVED.** Not our regression (stock firmware v1.1.5.5 behavior); fix is live on the
  printer; an improved copy is staged in scratch for an optional future push.

## OpenAPI / Swagger for the REST surface (v1.8.0, 2026-06-09)

Made the cloud-free material REST API self-describing. Design = SAME "one implementation"
rule as the rest of the project: the spec is GENERATED FROM the engine's field maps, not
hand-maintained, so it can never drift.

- **Engine (`register_material.py`):** added `build_openapi()` + `--openapi` (META op, touches
  no catalog files). Walks `IDENTITY_PARAMS` + `KV_PARAM_MAP` + `BASE_PARAM_MAP` -> 32 settable
  POST query params (vendor REQUIRED), classifies types by membership (temps/DRY*/RANK ->
  integer, DENSITY/FLOW/COST/SHRINK/MAXSPEED/DIAMETER -> number, SOLUBLE/SUPPORT -> enum 0/1,
  else string), and documents Moonraker's `{"result": ...}` envelope on the GET/POST/DELETE
  responses. Emits OpenAPI 3.0.3.
- **Component (`material_api.py`):** two new endpoints, registered with `wrap_result=False`
  (raw body, not the `{"result":...}` wrapper) + `transports=["http"]`:
    - `GET /server/material/openapi.json` -> shells out to `--openapi`, returns the dict
      (Tornado emits application/json).
    - `GET /server/material/docs` -> RapiDoc HTML (spec-url="openapi.json", allow-try).
  All three (docs, spec, API) live under `/server/` which nginx already proxies to Moonraker
  on :4408 -> same-origin, so Swagger "Try it out" needs no CORS.
- **Moonraker internals confirmed (read-only, live):** `Server.register_endpoint` is aliased to
  `app.register_local_handler(uri, methods, cb, transports=ALL_TRANSPORTS, wrap_result=True)`
  (`moonraker.py:90`); with `wrap_result=False` the DynamicRequestHandler `finish()`es the raw
  result (`app.py:700`). The `register_endpoint` at `app.py:400` is the DEBUG-only variant
  (guards `is_debug_enabled` + `/debug` prefix) -- not the one components use.
- **Tested offline:** `test_offline.py` run 9 added -- spec is valid 3.x, vendor-only-required,
  full 32-field surface, mintemp typed integer, every op has responses. All 9 runs PASS.
- **LIVE-VERIFIED on the printer 2026-06-09** (user restarted Moonraker; agent is boundary-blocked
  from restarting it). `scratch/_swagger_deploy.py --verify` -> 4/4 PASS:
  `GET /server/material/openapi.json` = 200 application/json, openapi 3.0.3, 32 fields, UNWRAPPED;
  `GET /server/material/docs` = 200 text/html, RapiDoc; `GET /server/material/rapidoc-min.js` =
  200 application/javascript, 662202 B same-origin; `GET /server/material` still wrapped (regression
  intact). Docs UI: http://k2plus:7125/server/material/docs. VERSION 1.7.0 -> 1.8.0.
- **FULLY OFFLINE:** RapiDoc 9.3.4 (662 KB IIFE build) is VENDORED (`local_sync/moonraker/vendor/`)
  and served same-origin via Moonraker's `register_static_file_handler` (exposed on Server at
  `moonraker.py:92`; correct .js MIME via FileRequestHandler). Installs to
  `/mnt/UDISK/printer_data/rapidoc-min.js` (md5-verified byte-exact on push); `rapidoc_path:` in
  `[material_api]` overrides. Docs page loads the local copy first, CDN fallback only if it 404s.
  Static handler registers only if the file isfile() at Moonraker start -> push asset BEFORE restart.
- Deploy = 3 files (`_swagger_deploy.py`): engine + component + vendored lib, each `.bak.preswagger`.
  NOTE timing: a `--verify` run that straddles the Moonraker-restart window shows the first request(s)
  as "connection refused" then later ones 200 -> just re-run once it's fully up.
- TODO (HARD RULE): propagate to course book.

## Two-tier upsert key + id immutability (v1.9.0, 13df8ee, LIVE-VERIFIED 2026-06-09)

For bidirectional slicer sync (slicer adopts printer-minted ids). SUPERSEDES v1.5.0's
"explicit ids always win" AND the brief require-ID/no-mint interim (never shipped).

- upsert() now owns id resolution (finalize_id removed), returns (action, canonical_id):
  - Tier 1, id = PRIMARY key: id-match updates that row in place, RENAME INCLUDED.
  - Tier 2, name = SECONDARY: name-match updates the row; its EXISTING id wins (ids are
    IMMUTABLE after creation — differing caller id ignored; burned RFID tags reference forever).
  - Insert: caller id if free, else mint next U#### (5-char vendor-letter+4-digit convention).
- Response always returns canonical `result.id` (both register|update) — the slicer reconciles
  preset ids against it. action renamed 'add'→'register'. DELETE id-only, unchanged.
- ID-format research (web): physical CFS tag filamentId = 6 HEX chars (DnG-Crafts/K2-RFID
  tag layout: |M DD YY|venderId(4hex)|batch|filamentId(6hex)|color|len|serial|reserve|);
  catalog base.id = 5-char `#####`/`A####` (live DB: 70+34, plus tolerated 8-char FOOBAR01)
  ⇒ base.id ≠ tag filamentId; tag→catalog mapping is Creality-internal, UNVERIFIED.
- Tests: run 8 rewritten as acceptance (a) name-only×2 → one row stable id; (b) id+new name →
  rename, id kept; (c) unknown id + name match → existing id wins; (d) both unknown → insert
  with explicit id. Runs 1/3 'add'→'register'. ALL 9 RUNS PASS offline.
- LIVE: deployed via _swagger_deploy.py; all 4 acceptance cases PASSed against
  http://k2plus:7125/server/material (throwaway ZzTest rows, deleted after; catalog 135).
  **NO restart needed** — engine is exec'd per request; material_api.py byte-identical.
- openapi.json POST + id-param descriptions document the two-tier key + immutability.
- DEFERRED (scoped out by user): custom-only filter + LIST_CUSTOM_FILAMENTS console macro,
  full-detail dump (?detail=full). Dormant unwired helpers already in engine.

## Field-contract implementation (v1.10.0, 8569de9, LIVE-VERIFIED 2026-06-09)

Spec: `material-sync-field-contract.md` (repo root) — the SanityPrint↔printer push/pull contract.
User dropped the custom-only filter + LIST_CUSTOM_FILAMENTS macro; the full-detail dump became
the contract's Pull (plain REST GET, not ?detail=full).

- **Rule 1 PARTIAL upsert:** params mode merges into the matched row — absent params leave stored
  kvParam/base values untouched; synth defaults apply ONLY to fresh inserts; absent NAME/TYPE/NOZZLE
  keep the row's stored identity (no accidental rename on tier-1 id match). `find_match()` now holds
  the two-tier key in ONE place; `upsert()` keeps full-replace for staged-file mode (slicer sends a
  complete resolved preset there).
- **Extension passthrough:** any unrecognized param → kvParam under its lowercased name, verbatim
  (the 8 filament_* behavior params + any future key; rule 4 = slicer applies kvParam generically →
  printer-side additions need zero slicer changes).
- **Pull:** REST GET /server/material → COMPLETE entries (base+kvParam+nozzleDiameter+userMaterial)
  via `--list --full`; gcode QUERY_MATERIALS console stays compact. is_custom/format_lines removed.
- **base.type:** written alongside meterialType (stock rows have ONLY the OEM misspelling — 0/104
  have `type`; additive, dropdown unaffected).
- openapi: 40 POST params (32 + 8 extension), partial/passthrough/pull documented.
- Tests: run 10 (field contract), 10 assertions; ALL runs PASS offline. LIVE: seed→partial-update→
  full-pull→cleanup all PASS on the printer; endpoint sweep 4/4. **Moonraker restart was required**
  (component changed: GET adds --full); engine-only parts were live pre-restart.

## v1.10.1 + packaging + GitHub Release (2026-06-09)

- **v1.10.1 (e01caf7, LIVE):** no invented default colour — a no-colour insert stores NO
  `default_filament_colour` kvParam and `base.colors: []` (was #FFFFFF white); explicit colour
  works (REST `color=%23RRGGBB`); partial updates never touched stored colour anyway. Engine-only
  deploy, NO restart; live-verified (colors [] → set #FF8800 → cleanup).
- **Packaging (7683aae):** tarball ships EVERYTHING (engine, macro cfg, Klipper extra, Moonraker
  component, vendored RapiDoc + license, CONTRACT.md = the field contract, installer, deploy.py,
  VERSION). install.sh reads VERSION from payload (was hardcoded 1.7.0), installs/uninstalls
  rapidoc-min.js, treats a NEWLY-appearing docs lib as a Moonraker-restart trigger (static handler
  registers only at start). deploy.py stages extras from both layouts (dev tree / flat tarball).
  Upgrade = ONE command, idempotent, restart-smart: `python deploy.py --printer-ip <ip>`.
- **Branch PUSHED:** origin/re/filament-sync @ e01caf7 (10 commits a0c1849..e01caf7). NOTE: ssh-agent
  service stopped on the dev box → pushed via gh HTTPS credential helper (`gh auth setup-git`);
  origin stays ssh.
- **GitHub Release:** https://github.com/gnydick/k2plus/releases/tag/fsync-v1.10.1 — tag
  `fsync-v1.10.1` (namespaced, not a whole-repo version), target re/filament-sync, assets =
  k2plus-filament-sync-1.10.1.tar.gz + .sha256
  (13a14ce43f3acb77c0d85e0f81a4711a2a4d797edaec7a8a1044c5ec9cfa0777). This is the OTA-recovery
  path: firmware update resets the overlay → re-run deploy.py from the release.

## v1.11.0 — per-nozzle calibration (2026-06-15)

- **Problem:** a material is ONE catalog row, but PA/flow are calibrated per nozzle. The slicer
  collapses a material's per-nozzle filament presets into ONE push: shared fields once (flat
  `kvParam`), each nozzle's calibration as `<slicer_key>@<nozzle>` params.
- **Engine:** new `split_nozzle_params(kv)` (rsplit on `@`) routes `<key>@<nozzle>` to
  `nozzleParam[<nozzle>][<key>]` (sibling of `kvParam`); plain keys stay flat. `nozzleDiameter`
  becomes the sorted set of nozzles that carry calibration. Per-nozzle PARTIAL-UPSERT merge:
  `old_np` is merged bucket-by-bucket so re-syncing one nozzle never clobbers the others
  (field-contract rule 1, per nozzle). OpenAPI gains `nozzleDiameter` + `nozzleParam` and the POST
  description documents the `@<nozzle>` routing.
- **Contract:** `material-sync-field-contract.md` gains a "Per-nozzle calibration" section
  (pressure_advance / enable_pressure_advance / filament_flow_ratio `@<n>`) + rule 1 extended.
- **Tests:** new run 11 (7 assertions: one row two nozzles, both buckets, merge-no-clobber,
  nozzleDiameter == sorted set, no `@` leaks into flat kvParam, `--full` exposes nozzleParam).
  Full suite PASS offline.
- **Commit/push:** 7d96882 on re/filament-sync; pushed to origin via gh HTTPS helper (ssh-agent
  later restored — a newly loaded key now authenticates to GitHub).
- **GitHub Release:** https://github.com/gnydick/k2plus/releases/tag/fsync-v1.11.0 — tag
  `fsync-v1.11.0`, target re/filament-sync, assets = k2plus-filament-sync-1.11.0.tar.gz + .sha256
  (593c407b7a8b9e0e6cbfb6453166492fbbebffba2c4314d8547e3befb031f5c4).
- **DEPLOYED + LIVE-VERIFIED (2026-06-15):** `deploy.py` to k2plus installed v1.11.0. ENGINE-ONLY
  update (material_api.py byte-identical to 1.10.1; it subprocesses the engine at
  /mnt/UDISK/printer_data/register_material.py) → **NO Moonraker restart, NO firmware restart**
  (install.sh moon_changed=0: component md5 unchanged, rapidoc + conf section already present).
  Live `GET /server/material/openapi.json` now carries nozzleParam / nozzleDiameter / `@<nozzle>`
  / "per-nozzle" — proving the new engine is served without any bounce.

---

## Account-scoped markers + device-status userMaterial echo (2026-06-18, re/filament-sync)

Two sync-side additions (engine + REST), evidence-anchored against a live read-only
SSH pull of the printer's box dir (`material_box_info.json`, `material_database.json`).

### 1. `account` push param → `usrMaterial/<userId>/<name>.json`
- **Problem:** the stickiness marker was always written under `usrMaterial/local/`. The
  cloud lays user presets out under `usrMaterial/<userId>/` (live: account `8126056116`).
  A push should be able to name its owning account so the marker lands in the matching
  per-user subdir.
- **Engine:** `ACCOUNT` added to `IDENTITY_PARAMS` (so it is excluded from `base`/`kvParam`
  — it is special-but-not-stored). `main()` sets `args.account = params["ACCOUNT"]` when
  present; `marker_path` already = `usrMaterial/<args.account>/<safe_name>.json`, so it now
  becomes `usrMaterial/<userId>/<name>.json`. Absent → defaults to `local` (unchanged).
- **REST:** material_api.py POST already forwards every query param as `--set KEY=VALUE`,
  so `?account=<userId>` flows through with no handler change. OpenAPI documents `account`
  (via the IDENTITY loop) as an optional, non-stored identity param.

### 2. `GET /server/material/device` — loaded CFS slots annotated with `userMaterial`
- **Device status JSON = `material_box_info.json`** (firmware-produced). Structure (live):
  `Material.info[]` = one CFS unit each (`boxID` T1–T4), `.list[]` = lanes A–D; each loaded
  slot carries `filamentId`, `brand`, `name`, `materialType`, temps; `rackMaterial` = the
  external single-spool holder.
- **Join (live-confirmed):** slot `filamentId` is 6 chars with a 1-char source prefix
  (`0P1003`, `000001`); `base.id` is its **last 5** (`P1003`, `00001`). An id is NOT unique
  (e.g. `P1003`/`00018` recur), so lookup keys on `(id, name)`; `by_id` is a fallback ONLY
  when that exact pair is absent. Exact `(id,name)` is authoritative — empty stays empty, so
  a sibling sharing the id never bleeds its marker (caught on live data: "Panchroma PLA
  Matte"/P1003 has an empty-marker row but a CoPE sibling has one → must report none).
- **Engine:** new `device_status(box_info, db)` mutates each loaded slot in `info[].list[]`
  + `rackMaterial`, adding `userMaterial`; empty lanes (no `filamentId`) left as-is. New
  `--device-status` READ op (`--box-info` to override the path; reuses `--db`). OpenAPI gains
  the `/server/material/device` path.
- **REST:** material_api.py registers `GET /server/material/device` → engine `--device-status`.
- **Tests:** runs 12 (account→marker + device-status enrich: loaded slot echoes marker,
  unknown id → "", empty lane un-annotated, rackMaterial annotated), 12b (shared-id
  disambiguation), 13 (spec carries the new path + `account`). Full suite PASS offline +
  validated against the live pulled `material_box_info.json` (markers resolve for the
  user-account Polymaker presets; Generic/official + empty-marker rows → none).

### Deploy (2026-06-18): ENGINE-ONLY to k2plus, v1.12.0
- Version bump 1.11.0 -> **1.12.0** (new feature: account-scoped markers + device-status echo).
- **Engine-only deploy** (user choice): pushed ONLY register_material.py (45111 B) to
  /mnt/UDISK/printer_data/register_material.py via cat-over-SSH, bypassing install.sh so
  Moonraker is NOT bounced (honors the "user bounces Moonraker" rule). Backup kept
  (register_material.py.bak.<ts>). material_api.py NOT pushed -> `GET /server/material/device`
  registers only when the user next restarts Moonraker.
- **Verified on-printer:** `--device-status` rc=0; OpenAPI carries /server/material/device +
  account; full-pull (`--list --full`) emits userMaterial. Device-status currently resolves
  EMPTY markers for all loaded slots -- CORRECT: the loaded spools are RFID-official ids
  (0P1003 etc.) whose exact (id,name) catalog rows have empty userMaterial; the 10 non-empty
  markers in the live DB are usrMaterial/local/ rows with different identity, and exact-match-
  wins keeps the official slots empty (no sibling bleed). No user-marker spool is loaded now.
- REST `userMaterial` exposure: GET /server/material (full pull) already returns userMaterial
  per material (always has); GET /server/material/device adds it per loaded slot (pending the
  Moonraker bounce to go live).
