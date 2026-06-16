# Cloud-free local filament sync for the K2 Plus (M1)

Goal: a custom filament **vendor** defined in CrealityPrint appears on the
printer's on-screen vendor dropdown **over the LAN, with zero Creality Cloud**.

This is the **M1** design from `../scratch/filament_sync_book_notes.md` (chosen
2026-06-07): the slicer pushes the preset to the printer's **Moonraker** and a
custom Klipper macro registers it into the material catalog locally.

```
CrealityPrint ──HTTP, LAN, no auth──▶ Moonraker (k2plus:7125)
   1. POST /server/files/upload   root=config  file=.register_material_stage.json
   2. POST /printer/gcode/script  script=REGISTER_MATERIAL
                                          │
                                          ▼
                         [gcode_macro REGISTER_MATERIAL]
                                          │  RUN_SHELL_COMMAND
                                          ▼
                         gcode_shell_command  ──▶  register_material.py
                                          │
            non-destructive upsert into material_database.json
            (base.brand = filament_vendor)  +  regenerate material_option.json
                                          ▼
                 display-server reads distinct(base.brand) → dropdown shows vendor
```

## Why this works (RE-established, multi-source)
* The dropdown = `distinct(base.brand)` from `material_database.json`, surfaced
  via the derived cache `material_option.json` (display-server `FUN_00136f1c`).
* `base.brand` is just a field a local writer sets. The **cloud** drops custom
  vendors at its inherits-gate, and even when it keeps a preset it folds it under
  the *inherited official* brand (`filament_vendor` survives only as a kvParam).
  Writing `base.brand = filament_vendor` **locally** is the evidenced fix —
  independently validated by `zaggash/go-filament-sync`.
* Feasibility confirmed on the live unit (read-only probe): Moonraker on
  `0.0.0.0:7125`, **no auth** for the LAN (`trusted_clients 192.168.0.0/16`),
  writable roots `config`/`gcodes`, Klipper+Moonraker run **as root**, root fs is
  a writable overlay. See the book notes "M1 FEASIBILITY CONFIRMED".

## Files
| file | role | where it goes |
|------|------|---------------|
| `printer/register_material.py` | non-destructive catalog upsert (the core) | `/usr/data/register_material.py` |
| `printer/gcode_shell_command.py` | community Klipper extra (shell exec) | `/usr/share/klipper/klippy/extras/` |
| `printer/register_material.cfg` | `[gcode_shell_command]` + `[gcode_macro REGISTER_MATERIAL]` | `/mnt/UDISK/printer_data/config/` (+ `[include]` in printer.cfg) |
| `printer/install.sh` | idempotent on-printer installer | run on the K2 |
| `printer/deploy.py` | dev-box → printer pusher (dropbear `cat >`, no SFTP) + Klipper restart | run on dev box |
| `tests/test_offline.py` | offline non-destructive test vs the live DB snapshot | dev box |

## `register_material.py` contract
* Input: a slicer filament preset JSON (fully-resolved key/values; array-or-scalar
  tolerated). Vendor/type/name/id come from the `filament_notes` blob
  `{"id","vendor","type","name"}` if present, else from `filament_vendor` /
  `filament_type` / `name`.
* `base.brand = filament_vendor` (the fix). Dedup/upsert key = **`base.name`**
  (the unique preset identity — `base.id` is NOT unique; merged user presets reuse
  the inherited official id, so keying replace on it would clobber an official row).
* Tags the entry with a `userMaterial` marker (a path under `usrMaterial/<account>/`)
  so the cloud's non-clobbering merge keeps it **sticky** across any later cloud sync.
* Regenerates `material_option.json` from the full DB; keeps a timestamped backup;
  writes atomically.

## Registering a filament (two modes, both cloud-free)
**(A) Staged-file mode** — what the slicer button will use:
```
curl -F "root=config" -F "file=@preset.json;filename=register_material_stage.json" http://k2plus:7125/server/files/upload
curl -X POST "http://k2plus:7125/printer/gcode/script?script=REGISTER_MATERIAL"
```
**(B) Params mode** — single gcode line, from any console (Fluidd/Mainsail/Moonraker/macro):
```
REGISTER_MATERIAL VENDOR=SUNLU TYPE=PETG MINTEMP=230 MAXTEMP=250
```
Optional params: `DENSITY= DIAMETER= NOZZLE= ID= NAME=`. All values must be **space-free** (Klipper gcode
params can't contain spaces); the display name is auto-built as `"<VENDOR> <TYPE> @Creality K2 Plus
<NOZZLE> nozzle"`. `COLOR` is not a param (`#` starts a gcode comment) — use staged-file mode for a colour.

### Upsert key & ids (v1.9.0)
The upsert uses a **two-tier key**: `ID` is the **primary key** — if it matches an existing row, that
row is updated in place (including a rename when `NAME` differs). Otherwise `NAME` is the **secondary
key** — a same-named row is updated, and its **existing id wins** (ids are **immutable** after creation;
a differing `ID` on a name match is ignored). Only a brand-new material inserts: with your `ID` if free,
else a minted `U####`. Every response returns the row's canonical id (`result.id`) — sync clients (the
slicer) reconcile their preset ids against it. Note: the catalog `base.id` is the 5-char catalog code
(`#####`/`A####` convention); it is NOT the 6-hex `filamentId` burned on physical CFS RFID tags (that
mapping lives in Creality's firmware and is unverified).

### Per-nozzle calibration (v1.11.0)
A material is **one** catalog row, but calibration (pressure advance, flow) differs per nozzle. A param of
the form `<slicer_key>@<nozzle>` (e.g. `pressure_advance@0.4=0.04`) is routed to `nozzleParam[<nozzle>]`
(a sibling of `kvParam`) instead of the flat map, and `<nozzle>` joins the row's `nozzleDiameter` set — so a
single row carries **every** nozzle's PA/flow. Per-nozzle buckets merge on partial upsert: re-syncing one
nozzle updates only that bucket and never clobbers the others. Plain (non-`@`) keys stay flat in `kvParam`.

## Offline test (no printer, no network)
```
py -3 tests/test_offline.py      # 17 assertions vs scratch/_verify_db.json — PASS
```

## Install  ⚠️ APPROVAL-GATED (writes to the printer)
Everything above is non-destructive design + offline-tested code. Installing
touches the live printer and must be approved per step.
```
SSHPASS=$(cat ../scratch/.ssh_pw) K2_HOST=k2plus py -3 printer/deploy.py
```
`deploy.py` stages the four files, runs `install.sh` (copies them into place,
adds `[include register_material.cfg]` to printer.cfg with a `.bak.preregister`
backup), then POSTs `/printer/restart` so Klipper imports the new extra.

### Reversibility
* `printer.cfg.bak.preregister` restores the original include set.
* `material_database.json.bak.<ts>` / `material_option.json.bak.<ts>` (per write).
* Remove `register_material.cfg`, the extra, and the helper to fully uninstall.
* **OTA caveat:** a Creality firmware update may reset the overlay → re-run deploy.

## Slicer side (next)
Add an `ENSC_SYNC_FILAMENT_TO_LAN` path in CrealityPrint
(`src/slic3r/GUI/SyncUserPresets.cpp`) that, for the selected LAN printer, makes
the two Moonraker calls above via the existing
`print_manage/RemotePrinterManager` + `KlipperInterface`. No cloud.

## Status
- [x] M1 feasibility confirmed (live read-only probe)
- [x] `register_material.py` written + offline-validated (non-destructive, idempotent)
- [x] Klipper extra + macro/config + installer/deploy authored
- [x] **approval-gated install + live end-to-end test on the printer — PASS** (2026-06-07): the
      slicer's two Moonraker calls created a real `Foobar` vendor row (DB 56→57) + option-cache entry,
      no cloud. Survived a firmware restart.
- [x] **params mode** `REGISTER_MATERIAL VENDOR=.. TYPE=..` (one-line gcode) — live-validated (SUNLU PETG).
- [x] **packaging** (v1.0.0): versioned install/update/uninstall via PC-side `deploy.py` (cross-platform,
      paramiko) or on-printer `install.sh`; `build_package.sh` → release tarball. End-user guide: `INSTALL.md`.
      Re-running the installer is the OTA re-apply path (printer can't fetch — no wget/curl on BusyBox).
- [ ] CrealityPrint `ENSC_SYNC_FILAMENT_TO_LAN` hook (in progress, separate window)
- [ ] (optional) publish to a dedicated public repo + GitHub Release; PyInstaller binary so users skip pip

> **Install caveat (learned the hard way):** loading the `gcode_shell_command` extra needs a **one-time
> Klipper restart** — do it from the **printer screen** (firmware restart), NOT Moonraker
> `/printer/restart` (that yanks klippy out from under the Creality UI and crashes the touchscreen).
> `REGISTER_MATERIAL` itself never restarts Klipper, so ongoing syncs are non-disruptive.

## Sync field contract
The authoritative push/pull contract with the slicer (SanityPrint) — param→field mapping,
extension params, partial-upsert rules, response shape — is `../material-sync-field-contract.md`
(repo root). The engine implements it: partial upsert (absent params untouched), verbatim
kvParam passthrough for unknown params, full-entry Pull on REST GET.
