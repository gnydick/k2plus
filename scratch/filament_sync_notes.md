# filament-sync — host/daemon map (working notes)

Subsystem: **slicer ↔ printer filament/material-definition sync** on the K2 Plus (F008).
Goal (user, 2026-06-05): fix the sync so the slicer can push filament definitions and
"update just what filament vendors there are in the printer."

Status: RECON + readable/string-level host map. Compiled internals (daemons, box_wrapper)
not yet decompiled. Evidence under `evidence/2026-06-05_filament_sync/`.

> NOTE on layout: on this branch the unsquashed rootfs is at `rootfs/...`, NOT
> `rootfs/extracted/...` as CLAUDE.md step 4 says. (CLAUDE.md is stale here.)

---

## 0. One-line architecture (evidenced)

```
Creality Print / OrcaSlicer  ──wss (libhv WebSocket, ModeCode RPC)──▶  web-server
                                                                          │ protobuf-c IPC
                                                                          ▼
   material JSON files  ◀──reads/writes──  app-server / master-server  (DataManager/multiColor)
   /creality/userdata/box/*.json                                          │
   /etc/sysConfig/defData/material/*.json (defaults, read-only)           │ Klipper gcode
                                                                          ▼
                                       box.py → box_wrapper.cpython-39.so (Cython)
                                                  reads material DB by id for temp/speed/type
                                                                          │ RS485 (serial485)
                                                                          ▼
                                                              CFS0 MCU (box hardware)
```

The RS485/box-hardware leg (box_wrapper ↔ CFS0) is the **existing CFS RE target**
(`re/cfs-rs485-protocol` branch). filament-sync is the **upstream definition/DB leg**:
slicer → daemons → material DB → box_wrapper's *lookups*. Don't re-RE the RS485 wire.

---

## 1. The data model — material database (CONFIRMED, readable JSON)

Evidence: `evidence/2026-06-05_filament_sync/material_db_schema.log`
(generator `scratch/filament_sync_schema_probe.py`).

Files: `rootfs/etc/sysConfig/defData/material/{material_database.json, F008_…, F012_…,
F021_…, F025_…, GS-04_…, Z2_…}`. These are the **shipped defaults**. The runtime/user
copy lives at `/creality/userdata/box/material_database.json` (NOT in the rootfs image;
created on the printer — pull via SSH to inspect live).

Envelope (an RPC *response* shape): `{ "code":0, "msg":"ok", "reqId":…, "result": { "list": [ … ] } }`

Each list entry (all 5 keys present in every entry):
- `printerIntName`  — `"F008"` for the K2 Plus DB (56 entries generic / 66 entries F008).
- `engineVersion`   — slicer engine ver (e.g. "3.0.0").
- `nozzleDiameter`  — e.g. ["0.4"].
- `base`            — the **printer-UI summary** of the material (18 keys).
- `kvParam`         — the **full OrcaSlicer/Bambu filament profile** (94 keys).

`base` keys: `id, brand, name, meterialType(sic), colors, density, diameter,
costPerMeter, weightPerMeter, rank, minTemp, maxTemp, isSoluble, isSupport,
shrinkageRate, softeningTemp, dryingTemp, dryingTime`.
Sample: `{"id":"01001","brand":"Creality","name":"Hyper PLA","meterialType":"PLA",
"colors":["#ffffff"],"minTemp":190,"maxTemp":240,…}`

`kvParam` = 94 keys, verbatim OrcaSlicer filament-profile keys: `filament_vendor,
filament_type, filament_diameter, nozzle_temperature[_range_high/low/initial_layer],
filament_max_volumetric_speed, filament_density, filament_cost, pressure_advance,
inherits, compatible_printers, filament_start_gcode, …`. (The slicer profile is carried
through almost verbatim — this is the OrcaSlicer fork's filament JSON.)

### THE VENDOR LIST (crux of the user's goal)

There is **no separate vendor registry**. "Filament vendors in the printer" = the distinct
set of `base.brand` values (identical to `kvParam.filament_vendor`) over the material list:

| DB | distinct vendors (count) |
|----|---|
| `material_database.json` (generic) | Generic×31, Creality×24, eSUN×1 |
| `F008_material_database.json` (K2 Plus) | Generic×31, Creality×30, Polymaker×3, eSUN×2 |

→ To add/remove a vendor you must add/remove material **entries** carrying that brand.
There is no vendor-scoped API. (See §4 for why this is the bug.)

---

## 2. Host Klipper modules (CONFIRMED)

- `rootfs/usr/share/klipper/klippy/extras/box.py` — **4-line shim**:
  `from .box_wrapper import MultiColorMeterialBoxWrapper`. All logic is in the Cython
  `box_wrapper.cpython-39.so` (1.9 MB, stripped ARM ELF — strings+Ghidra only).
- `filament_rack.py` — same, shim over `filament_rack_wrapper.cpython-39.so` (non-CFS models).
- Config: `rootfs/usr/share/klipper/config/F008/box.cfg` — `[serial_485 serial485]`
  (`/dev/ttyS6` @460800), `[box] bus:serial485`, mechanical positions, `version:1`, and
  the `BOX_*` macros (`BOX_LOAD_MATERIAL_WITH_MATERIAL`, `BOX_INFO_REFRESH` →
  `BOX_SET_PRE_LOADING`/`BOX_GET_RFID`/`BOX_GET_REMAIN_LEN`).

box_wrapper's material-DB consumers (evidence: `box_wrapper_material_strings.txt`):
`BoxAction.get_material_target_temp`, `get_material_target_max_temp`,
`get_material_max_extrusion_speed`, `get_material_type`, `is_material_available`,
`material_volume_to_length`, `update_same_material_list`. → box_wrapper *reads* the DB by
material id to drive per-slot temp/speed; it does **not** ingest slicer definitions.
Full BOX_ gcode surface: `evidence/…/box_wrapper_gcode_cmds.txt` (≈70 commands).

---

## 3. The daemons (CONFIRMED via strings; internals = Ghidra TODO)

`rootfs/usr/bin/{app-server (579K), master-server (1.9M), web-server (1.1M)}`, started by
`/etc/init.d/app` (per recon). All three statically share the same material vocabulary
(common DataManager lib). Source-path strings: `DataManager/multiColor/materialInfo.h`,
`Server/WebSocket.cpp`.

**Transport**: libhv (`hv::WebSocketChannel`, `hv::HttpContext`). web-server runs an HTTP +
WebSocket(wss) server ("start wss websocket port"); RPC selector field = `ModeCode`;
response envelope = `{code,msg,reqId,result}` (matches the DB JSON).
Evidence: `evidence/…/web-server_material_strings.txt`, inline grep 2026-06-05.

**IPC between daemons**: protobuf-c. Material messages (CONFIRMED, assertion strings
`message->base.descriptor == &…__descriptor`, file `app-server_material_protobuf.txt`):
`material_prefer`, `material_prefer_list`, `material_box`, `material_box_config`,
`material_box_list`, `material_info`, `modify_material_info`, `refresh_rfid_material`,
`load_quit_material`.

**Material operations seen as strings** (web-server): `SyncMaterial start`,
`ModifyMaterialInfo`, `RefreshRfidMaterial`, `LoadQuitMaterial`, `clearMaterialBox`,
`loadMaterial`, `loadMultiColorMaterial`, `materialDetect`, `materialDelect`(sic),
`currentMaterialId`, `materialType`, `materialColors`, `materialState`.
→ The sync entry is **SyncMaterial**; per-item edit is **ModifyMaterialInfo**.

**Runtime DB files** (`/creality/userdata/box/`, referenced by all 3 daemons):
`material_database.json`, `usrMaterial.json` (user/custom materials), `material_modify_info.json`,
`material_box_config.json`, `material_box_info.json`, `material_option.json`,
`remain_material_data.json`, `local_mcolor_match`, `udisk_mcolor_match`.

**vendor/brand**: 0 occurrences in any of the 3 daemons (`grep -ci vendor|brand` = 0).
Strong negative result → vendor is a data-only concept, not a code entity.

---

## 4. Why "update just the vendors" is broken (HYPOTHESIS — needs Ghidra/runtime to confirm)

Working hypothesis built from §1+§3:
- The only sync primitives are whole-DB (`SyncMaterial`) and per-material
  (`ModifyMaterialInfo`). There is no vendor-scoped op (vendor isn't an entity).
- A vendor is "present" iff ≥1 material entry has that `base.brand`. So the UI vendor
  picker is `distinct(brand)` over the DB.
- Therefore the slicer cannot "send just the vendor list"; to change vendors it must push
  material entries. If `SyncMaterial` **replaces** the DB (vs merges), pushing a partial
  set would drop the others; if it **merges by id**, stale vendors can never be removed.
  Which of replace/merge it does is the key unknown → decompile the web-server
  `SyncMaterial` handler + app-server's `material_database.json` writer.

UNKNOWNS (carry into TARGETS):
1. SyncMaterial semantics: replace vs merge vs upsert-by-id; does it touch defData or only
   userdata; does it dedupe by `id` or by `(brand,name)`.
2. ModeCode → handler mapping (the actual integer/string codes the slicer sends).
3. protobuf field layouts of material_prefer / modify_material_info (field names+tags).
4. Which daemon process actually owns the file write (all 3 link the strings).
5. Live `/creality/userdata/box/*.json` contents vs shipped defaults (SSH read).
6. How box_wrapper resolves a slot's material id → DB lookup (key path).
7. Cloud path: `crealitycloud_get_materials` / `…user_materials` (recon-claimed; verify).

---

## 5. Mainline / upstream reference (for the diff)

No mainline Klipper analog (Klipper has no material DB). Closest upstream references:
- **OrcaSlicer filament-profile JSON** — the `kvParam` keys are literally OrcaSlicer's;
  the printer stores slicer profiles verbatim. (Authoritative schema source.)
- **Moonraker** `database` + `spoolman` components — the open-source pattern for
  filament/spool metadata; useful as the replacement target, not as a 1:1 match.
- Creality's protobuf+libhv WebSocket daemon stack has no open-source equivalent; it's the
  proprietary delta.

---

## 6. Next actions (ordered)

1. SSH-pull (read-only, authorized) live `/creality/userdata/box/*.json` to see real
   user-synced state vs defaults. → `scratch/catfetch.py`.
2. Ghidra (web-server): decompile the WebSocket `ModeCode` dispatch; isolate the
   `SyncMaterial` + `ModifyMaterialInfo` handlers. Recover replace-vs-merge semantics.
3. Ghidra (app-server): the `material_database.json` read/write path; confirm owner +
   merge logic + whether vendor de-dup happens anywhere.
4. Recover protobuf field layouts for `material_prefer` / `modify_material_info`.
5. Write deliverable + the TARGETS stop-conditions; extend the course book.

---

## 7. THE ACTUAL BUG — 429 throttle on cloud material sync (2026-06-05)

User symptom (2026-06-05): "one or two filaments will sync, then **error 429**" — a
throttling mechanism. Evidence: `evidence/2026-06-05_filament_sync/cloud_material_sync.md`.

**Material sync goes through Creality CLOUD, not the LAN/box path.** Cloud client =
`rootfs/usr/lib/libcrealitycloud.so` (app-server links it via `crealitycloud_get_materials`
/ `crealitycloud_get_user_materials`).
- Hosts: `https://api.crealitycloud.com` / `.cn` (+ dev/pre).
- Endpoints: `GET /api/cxy/v2/slice/profile/official/material/printerParameter` (Creality
  catalog) and `GET /api/cxy/v2/slice/profile/user/listJwt` (user's material list, JWT).
- Profile **files** upload to Alibaba OSS (`libalibabacloud-oss-cpp-sdk.so`, 32 material refs);
  metadata registers via the crealitycloud API.
- Local ingest: `userMaterial::parseUserMaterials` → writes `userMaterial.json`;
  `deleteNoExsitMats` removes entries absent from the new list ⇒ **replace-by-id**. So the
  local file path + reconcile rule are KNOWN (helps the bypass fix).

**Where the 429 comes from (HYPOTHESIS, ranked):**
- The PULL is a single batched list call (`user/listJwt`) → not the per-item bottleneck.
- The per-filament 429 is on the **upload/send** side: one cloud write (API register +
  OSS put) per filament. Creality's cloud rate-limits these → 429 after 1–2.
- **No retry/backoff anywhere**: `429|throttl|retry|backoff` = 0 in libcrealitycloud.so;
  the ~21 hits in the daemons are generic "retry" in unrelated paths. So a throttled
  request hard-fails instead of pacing — exactly the symptom.
- CAVEAT: the only "Too Many Requests" string in the rootfs is in `libhv.so`'s HTTP status
  table. The printer's own libhv web-server *could* emit 429 to a LAN client; not yet ruled
  out. The live capture decides cloud-vs-local.

**Conclusion:** the limiter is almost certainly **server-side at api.crealitycloud.\***;
the client lacks backoff. We cannot change Creality's server. Fix must be client-side.

### Fix options (what's needed to "just fix it")
1. **Pace + retry-on-429** (respect Retry-After) between per-filament uploads. Needs either
   slicer-side pacing or a local throttling shim/proxy in front of the cloud calls.
2. **Batch** the uploads if the API has a bulk write (data model is list-shaped → likely).
3. **Bypass the cloud**: write `userMaterial.json` / `material_database.json` directly
   (format known; reconcile = replace-by-id) + trigger the printer to reload. Robust;
   converges with the Spoolman idea. Open Q = the reload trigger (does box_wrapper/UI cache?).
4. **Local mirror**: redirect `api.crealitycloud.*` (hosts/DNS on printer) to an unthrottled
   local endpoint serving the same JSON. Aggressive but fully decouples from the cloud limit.

### DECISIVE next step
Capture the live 429 in context (read-only SSH authorized): which endpoint + direction
(upload vs fetch), and whether the response carries `Retry-After` / resets over a window.
That picks pacing(1) vs batch(2) vs bypass(3). Look in app-server / cloud-client logs and
klippy.log during a real slicer sync; or packet-watch :443 to api.crealitycloud.*.

---

## 8. LIVE evidence — sync mechanism confirmed on hardware (2026-06-05, k2plus 192.168.0.130)

Read-only SSH (creds in gitignored scratch/_k2_pass). Live data on **/mnt/UDISK**
(not /usr/data). Daemon logs: `/mnt/UDISK/creality/userdata/log/{app,web,master}-server.log`.
Material library: `/mnt/UDISK/creality/userdata/box/{material_database.json (500 KB),
usrMaterial/userMaterial.json (4 KB), material_modify_info.json, material_box_*.json}`.

### The cloud sync path (app-server.log, 18:51 successful run)
The printer pulls the user material **list** (each item: printerIntName, version, a
`zipUrl: https://file2-cdn.creality.com/model/slice-profile/user/<userId>/<hash>`), compares
`oldVer` vs `version`, and **downloads each changed preset's zip individually**
(`userMaterial.hpp:81/82/89` per item → `:154 result size:N` → `:49 matList … file:…/
userMaterial.json`; `deleteNoExsitMats` = replace-by-id). N changed presets = N CDN fetches.
This per-zip loop, with **no backoff** (libcrealitycloud.so has 0 retry/429 handling), is the
429 source. → THE BULK CLOUD AUTO-SYNC IS THE ONLY PATH THAT UPDATES THE LIBRARY, AND IT
IS THE ONE THAT 429s.

### Controlled experiment — "auto-sync user presets" OFF, then "just send"
Baseline locked (app-server.log 13436, web-server.log 3379, DB 500740 B, userMaterial 4107 B).
After send:
- app-server.log +12 lines, **zero** material/cloud lines → **no cloud call, no 429.**
- web-server.log +384 lines = box-state reporting only: `materialInfo.h:289/290` (temp/
  humidity per box), `DataParser.cpp:34 procResp "boxsInfo"`, `materialInfo.h:705/579
  "now get multicolor info"`, `ServerMessage.cpp:211 Manager Sync Print Save Para` ×8,
  `multiColor.cpp:320 reqMaterialBoxsInfoProc`.
- **material_database.json + userMaterial.json mtimes UNCHANGED.**
⇒ "Send to printer" transfers PRINT PARAMS + queries loaded-slot state. It does **NOT**
ingest material definitions and does **NOT** update the vendor library. Printing works
(gcode carries temps); the library/vendor update does not happen. Cleanly separates the two.

### CORRECTION to §3/§4 ("vendor is data-only, 0 code refs")
That was a binary-scope artifact: `strings` on the three daemon ELFs missed "vendor"/"brand"
because the material-JSON serializer lives in a **linked .so**, not statically in the ELF.
The LIVE web-server output proves vendor/brand ARE first-class in the runtime model — each
slot material carries `vendor`/`brand`, `type`, `name`, `rfid`, `minTemp/maxTemp`, `pressure`,
`color` (e.g. "Polymaker"/"Generic"). So vendor IS represented in code; what's still true is
there is no vendor-*scoped* sync op — updates ride the per-preset cloud path.

### Fix direction (sharpened)
The durable fix = **populate the local library files directly** (`userMaterial.json` +
`material_database.json`; formats known, reconcile = replace-by-id) and trigger a reload,
bypassing file2-cdn entirely → no per-zip 429, and vendor edits become trivial. Open Q
(next): the **reload trigger** — does the printer re-read these files on demand, or only
after the cloud sync writes them + signals (e.g. the `cfsUpdateTime` MQTT attr / a
reqMaterialBoxsInfoProc)? Alternatives: pace/cache the cloud downloads; or DNS-redirect
file2-cdn/api.crealitycloud to a local mirror.

NOTE: live pulls (userMaterial.json etc. contain account id + box SNs) stay LOCAL-only in
gitignored scratch/_k2_* — do not commit raw.

### 8b. Print-start does NOT update the library (hypothesis tested + disproven, 2026-06-05)
Hypothesis (user): running a print extracts filament metadata from the gcode and updates the
DB. Test: the sliced files carry OrcaSlicer metadata incl. `; filament_vendor = Foobar;…`
(Foobar = a unique custom vendor tracer the user set). Printed `1.4mm wedge…PLA…gcode`
(confirmed `grep -c Foobar`=1; vendor list `Foobar;Creality;Creality;Polymaker;…`, Foobar on
slot 0 = active extruder). After print start:
- `Foobar` = 0 in ALL of userMaterial.json / material_database.json / material_modify_info.json
  / material_box_info.json / tn_data.json.
- material_database.json + userMaterial.json mtimes UNCHANGED (no write).
- print-start handler = `printinfo.cpp` (logs file name/photo/times only). `material_modify_info.json`
  updated with EXISTING brands only (Polymaker×13, Generic×3) = it maps the job's slots to the
  RFID-known loaded spools; it does NOT register the gcode's vendor strings.
⇒ DISPROVEN. Neither send nor print-START updates the material library.

### 8b-2. End-of-print also tested + disproven (2026-06-05)
Let the same Foobar wedge print run to completion (~21:08). After finish: Foobar=0 in ALL
library/state files; material_database.json + userMaterial.json mtimes UNCHANGED (18:51);
new app-server.log lines in the window = memCheck heartbeats only (no print-end material/cloud
activity). The ONLY file that changed was remain_material_data.json (21:01) = per-slot filament
remaining-length tracking, no vendor/library data. ⇒ print-END does not update the library either.

### 8b-3. CLARIFICATION (user, 2026-06-05): auto-sync was ON during the print tests
The wedge print (8b/8b-2) ran with "auto sync user presets" ON. So even with auto-sync ENABLED,
send + print-start + print-end produced ZERO material-sync activity in app-server.log (only
memCheck heartbeats) and no 429. ⇒ the preset sync is a SEPARATE event, NOT triggered by send
or print. (Also: the wedge referenced Foobar on slot 0, an unknown-to-printer preset, yet the
print did not fetch it — confirming the print path is fully decoupled from library sync.)
The sync that 429s must be fired by a distinct action (slicer/app "sync presets to printer",
device-connect, or a cloud push) — to be captured live next.

### 8b-4. Live toggle test — 429 NOT reproducible from the printer (2026-06-05)
User toggled "auto sync user presets" OFF→ON→OFF and closed the slicer. Across all of it +
several minutes after: app-server.log grew only with memCheck heartbeats, web-server.log only
with box-state telemetry; ZERO MaterialList/listJwt/cloudCurl/download/429 lines; userMaterial.json
stayed at 17 entries / 0 Foobar; material_database.json 0 Foobar; mtimes still 18:51; 17 profile
files on disk. ⇒ No slicer action (toggle/close) triggers a printer-side pull. We never reproduced
a printer-side 429 (the only observed pull, 18:51, had 1 new item and succeeded).
CONCLUSION (HYPOTHESIS, strongest fit): the 429 is on the **slicer→cloud upload** leg (Creality
Print pushing user presets to the account, throttled at api/file2-cdn), which is INVISIBLE to the
printer. The printer-side per-zip pull loop is a *potential* second 429 source but remains UNPROVEN
(never exercised with many new items). To confirm origin: next time, watch the SLICER host (its
logs / network to api.crealitycloud.*) while adding several presets — not the printer.
Either way the local-write fix bypasses both legs.

### 8c. CONCLUSION — all three paths characterized
| action | cloud? | 429? | updates material LIBRARY? |
|---|---|---|---|
| cloud preset auto-sync | yes (per-preset zip from file2-cdn) | YES (no backoff) | YES — the ONLY updater |
| "send to printer" | no | no | no (print params + box-state query) |
| run a print | no | no | no (maps slots to already-loaded RFID spools) |

There is NO send-time or print-time backdoor to register a new vendor/material. The library is
updated solely by the throttled cloud path. ⇒ Durable fix is unchanged and now unambiguous:
write material_database.json + userMaterial.json locally (replace-by-id) and trigger reload,
bypassing file2-cdn; or pace/cache the cloud downloads. Next: the reload trigger + the exact
userMaterial.json schema (note: it had no top-level `brand` keys via grep — confirm its shape).

---

## 9. FULL cloud-sync mechanism + fix design (read-only research, 2026-06-05)

Evidence window: app-server.log 18:51:33–35 (thread 28033); files pulled to gitignored
scratch/_k2_fix_research.txt + scratch/_k2_profile_probe.txt (contain account id 8126056116
+ box SNs → LOCAL ONLY, not committed).

### Data shapes (CONFIRMED from live files)
- `userMaterial.json` = a **manifest array**, NOT material data:
  `[{ "zipUrl": "https://file2-cdn.creality.com/model/slice-profile/user/<userId>/<hash>",
      "version": "<unix>", "path": "/mnt/UDISK/.../usrMaterial/<userId>/<hash>" }, …]` (16 entries).
- Each `path` = a downloaded **user-material override** (~457 B, CRLF):
  `{ "base_id":"<officialId>", "from":"User", "inherits":"<base profile name>",
     "compatible_printers":[…], "filament_settings_id":[…], <overridden kv keys> }`.
  → user presets are OrcaSlicer inheritance deltas over a base material (not full profiles).
- `material_database.json` = consolidated library the UI/box read:
  `{code,msg,reqId,result:{list:[{engineVersion,printerIntName:"F008",nozzleDiameter,kvParam{…94…},base{…}}]}}`.

### The sync flow (CONFIRMED)
1. Trigger fires reqMaterials (thread 28033). (Exact trigger = a cloud/app "refresh" cmd;
   not captured — the cfsUpdateTime MQTT attrs are print telemetry, NOT the trigger.)
2. OFFICIAL: `GET api.crealitycloud.com/api/cxy/v2/slice/profile/official/material/printerParameter`
   → returns the full official list when its `version` changed (here count:0 = unchanged).
   **Batched — one call — never the 429 source.**
3. Read local manifest (`userMaterial.hpp:33 oldMap`, size 16).
4. USER: `GET …/api/cxy/v2/slice/profile/user/listJwt` → cloud manifest (count 17 = +1 vs local).
5. **Loop all N**: compare `oldVer` vs cloud `version`. Equal → skip. New/changed → `GET <zipUrl>`
   (`userMaterial.hpp:108 download material suc`). ← **the per-zip back-to-back GET loop with NO
   backoff = the 429** when many are new (libcrealitycloud.so has 0 retry logic). Here only 1 new
   (`6a237798…`) → 1 download. `deleteNoExsitMats` (`:59 no exsit size:0`).
6. Rewrite `userMaterial.json` (now 17); `reqMaterials.h` consolidates official+user (resolving
   `inherits`) → rewrites `material_database.json` (mtime moved to 18:51:35).

### The decisive lever
A `zipUrl` is fetched ONLY when `oldVer != version`. If the file already exists at `path` AND
the manifest `version` matches what listJwt reports → **download skipped → no 429.**
Official sync is batched and unaffected. So the bug is narrowly the user-preset per-zip loop.

### Fix options
- **(B, recommended) Direct local write + auto-sync OFF.** With cloud refresh disabled (no
  reqMaterials run), write the consolidated `material_database.json` directly (add base+kvParam
  entries for the wanted vendors/materials) + keep `userMaterial.json` consistent; trigger a
  reload. Nothing re-fetches, nothing overwrites. "Update just the vendors" = edit the list.
  Open Q = reload trigger: do app/web-server cache material_database.json in memory (=> need a
  refresh signal or daemon restart), or re-read on `reqMaterialBoxsInfoProc`? RESOLVE NEXT.
- **(A) Pre-seed the cache (cloud-assisted).** Place the 457 B override at `path` + a manifest
  entry whose `version` == cloud's → the refresh skips the download (no 429) and consolidates.
  Caveat: consolidation appears driven by the listJwt result + deleteNoExsitMats, so a purely
  local material not in listJwt may be pruned — needs confirming.
- **(C) Local mirror.** hosts/DNS-redirect file2-cdn + api.crealitycloud to a local server that
  serves listJwt + the zips unthrottled. Most faithful to the real path; most work.
- **(D) Pace the cloud.** Can't change Creality's server limit; client has no backoff to tune
  without patching libcrealitycloud.so. Weakest.

### Still-open (read-only) before implementing
1. Reload trigger after material_database.json is written (cache vs on-demand read).
2. Whether consolidation will keep a manifest entry that is NOT in listJwt (decides A vs B).
3. material_modify_info.json / box mapping is per-print slot state (Polymaker/Generic), separate
   from the library — not part of the fix.
NOTE: actually WRITING any of this to the printer is approval-gated (CLAUDE.md).
