# K2 Plus Local Filament Sync — install guide

Put a **custom filament vendor** (SUNLU, Polymaker, your own brand…) onto your
Creality **K2 Plus** on-screen filament menu **over your LAN — with no Creality
Cloud account and no internet round-trip.**

It works by adding one tiny Klipper macro, `REGISTER_MATERIAL`, that writes the
material into the printer's own catalog (`material_database.json`) and refreshes
the on-screen dropdown cache. Nothing is overwritten — your existing materials
are kept, and the change is fully reversible.

> **Before you start**
> - K2 Plus with **root SSH enabled** (the default login is `root` / `creality_2024`).
> - Printer and your computer on the **same network**; know the printer's IP.
> - This modifies the printer. It keeps backups and can be uninstalled, but a
>   **firmware update from Creality may remove it** — just re-run the installer.

---

## Install — Option A: from your computer (recommended)
One command, works on Windows/macOS/Linux. Needs Python 3 and paramiko:

```bash
pip install paramiko
python deploy.py --printer-ip 192.168.0.130
```
(Use your printer's IP. `--user` / `--password` default to `root` / `creality_2024`.)

Then **firmware-restart from the printer screen once** (Settings → firmware
restart) to load the macro. That's it.

## Install — Option B: over SSH (tarball)
For people who'd rather do it on the printer:

```bash
scp k2plus-filament-sync-*.tar.gz root@192.168.0.130:/tmp/
ssh root@192.168.0.130
cd /tmp && tar xzf k2plus-filament-sync-*.tar.gz && cd k2plus-filament-sync-*
sh install.sh
```
Then **firmware-restart from the printer screen once**.

> ⚠️ Do the load-restart **from the printer's own screen**, *not* via Moonraker
> `/printer/restart` — restarting Klipper out from under the Creality UI can leave
> the touchscreen in an error state (a screen firmware-restart fixes it).

---

## Use it
From any gcode console (the printer, Fluidd/Mainsail, or your slicer's device console):

```
REGISTER_MATERIAL VENDOR=SUNLU TYPE=PETG MINTEMP=230 MAXTEMP=250
```
**`VENDOR` is the only required field; everything else is optional.** The full set:

| group | params |
|-------|--------|
| identity | `VENDOR` `TYPE` `NAME` `ID` `NOZZLE` |
| temps | `MINTEMP` `MAXTEMP` `NOZZLETEMP` `NOZZLETEMP1` `BEDTEMP` `BEDTEMP1` `COOLPLATETEMP[1]` `ENGPLATETEMP[1]` `TEXTUREDPLATETEMP[1]` `CHAMBERTEMP` `SOFTENINGTEMP` |
| physical | `DENSITY` `DIAMETER` `COST` `SHRINK` `FLOW` `MAXSPEED` |
| flags | `SOLUBLE` `SUPPORT` |
| drying / misc | `DRYTEMP` `DRYTIME` `RANK` |

Values can't contain spaces (Klipper limitation) — the display name is auto-built as
`"<VENDOR> <TYPE> @Creality K2 Plus <NOZZLE> nozzle"` unless you pass `NAME=`. `COLOR`
isn't available over gcode (`#` starts a comment) — use staged-file mode for a colour.
Reopen the material screen and your vendor appears in the dropdown.

> **Staged-file mode carries the *entire* slicer profile** (every temperature, plate
> setting, retraction, etc.) — params mode above is the curated single-line set.

> **`ID` is the material's PRIMARY key — immutable after creation (v1.9.0).** The upsert is
> two-tier: an `ID` matching an existing row updates **that row** in place (rename included);
> otherwise a matching `NAME` updates the same-named row and its **existing id wins** (a
> differing `ID` is ignored — an issued id never changes, so sync clients and burned RFID tags
> can reference it forever). Only a brand-new material inserts: with your `ID` if it's free,
> else an auto-minted `U####`. Every response returns the canonical `result.id` — reconcile
> against it. (Catalog `base.id` = the 5-char catalog code; the 6-hex `filamentId` on physical
> CFS tags is a separate field — the tag→catalog mapping is Creality-internal/unverified.)
> **Delete is by that id** (`UNREGISTER_MATERIAL ID=…` / `DELETE ?id=…` / `unregister_material.py --id`).

### Delete or list from gcode
```
UNREGISTER_MATERIAL ID=U0001        # delete a material BY ID
QUERY_MATERIALS                     # print the catalog (with ids) to the console
```
**Delete is by id only** — the precise key, no name/brand bulk deletes. `QUERY_MATERIALS`
prints each material's id so you know what to remove. The gcode interface is fully symmetric:
`REGISTER_MATERIAL` / `UNREGISTER_MATERIAL` / `QUERY_MATERIALS` = create / delete / read.

### REST API (Moonraker)
The installer also adds a Moonraker component exposing the **same** operations over HTTP at
`/server/material` (LAN, no auth) — so the two interfaces are fully symmetric:
```bash
# create / update  (same field names as the params table, lowercase)
curl -X POST "http://192.168.0.130:7125/server/material?vendor=SUNLU&type=PETG&id=02345&mintemp=230&maxtemp=250&nozzletemp=240&bedtemp=70"
# read / list
curl "http://192.168.0.130:7125/server/material"
# delete  (by id only)
curl -X DELETE "http://192.168.0.130:7125/server/material?id=02345"
```
`POST` ⇄ `REGISTER_MATERIAL`, `DELETE` ⇄ `UNREGISTER_MATERIAL`, `GET` ⇄ `QUERY_MATERIALS`.
Both call the same engine, so behavior is identical.

#### OpenAPI / Swagger
The same component self-describes, so the REST surface works with any OpenAPI tool:
```bash
# OpenAPI 3.0 spec (generated from the engine's field maps -> never drifts)
curl "http://192.168.0.130:7125/server/material/openapi.json"
```
```
# interactive docs UI (RapiDoc, "Try it out" works same-origin):
http://192.168.0.130:7125/server/material/docs
```
The spec enumerates the **complete** POST surface — all 32 settable fields with
types (`vendor` required) — and documents Moonraker's `{"result": ...}` response
envelope. Import `openapi.json` into Postman / Insomnia / swagger-editor, or use
it for client codegen.

The docs UI (RapiDoc) is **vendored onto the printer** and served same-origin at
`/server/material/rapidoc-min.js`, so the page works on a fully offline LAN — no
internet needed. (If that asset is ever absent, the page falls back to the public
CDN automatically.) The vendored copy installs to
`/mnt/UDISK/printer_data/rapidoc-min.js`; override with `rapidoc_path:` under
`[material_api]` in `moonraker.conf`.

You can also register a full slicer preset: upload its JSON to the printer's
Moonraker `config` root as `register_material_stage.json`, then send bare
`REGISTER_MATERIAL`.

## Remove a single material
To delete a material you registered (without uninstalling the whole mod) — by id:
```bash
python unregister_material.py --printer-ip 192.168.0.130 --id 02345
python unregister_material.py --printer-ip 192.168.0.130 --id 02345 --dry-run   # preview only
```
Non-destructive to everything else; backs up both catalog files first and refreshes
the dropdown cache. Reopen the material screen afterward.

## Update
Re-run the same install command (Option A or B) with the new release — the installer is
idempotent and restart-smart:

```bash
python deploy.py --printer-ip 192.168.0.130        # that's the whole upgrade
```

- **Engine-only changes** (most releases): live immediately — the helper runs fresh on
  every request; nothing restarts.
- **REST-component / docs-UI changes**: the installer md5-compares the Moonraker component
  (and detects a newly-added docs lib) and bounces **Moonraker only when actually needed**.
- **Macro/extra changes** (rare): the installer tells you — one firmware-restart **from the
  printer screen** (never Moonraker `/printer/restart`; it crashes the Creality UI).

Your registered filaments are never touched by an upgrade (the catalog lives in
`material_database.json`, which only `REGISTER/UNREGISTER` ops write, with timestamped backups).

## Uninstall
```bash
python deploy.py --printer-ip 192.168.0.130 --uninstall      # from your PC
# or, over SSH:  sh install.sh uninstall
```
Then firmware-restart from the screen. Backups of `printer.cfg` are left on the
printer (`*.bak.preregister`, `*.bak.fsync-uninstall`).

## How it works / what it touches
- `/mnt/UDISK/printer_data/register_material.py` — the catalog writer (non-destructive).
- `/usr/share/klipper/klippy/extras/gcode_shell_command.py` — a stock community Klipper extra.
- `/mnt/UDISK/printer_data/config/register_material.cfg` — the `REGISTER_MATERIAL`/`UNREGISTER_MATERIAL`/`QUERY_MATERIALS` macros.
- one `[include register_material.cfg]` line added to `printer.cfg`.
- `/usr/share/moonraker/components/material_api.py` + a `[material_api]` line in `moonraker.conf` — the REST endpoint (Moonraker is restarted once on install).

No cloud, no telemetry, no internet access required by the printer.
