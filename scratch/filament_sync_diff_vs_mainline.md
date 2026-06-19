# filament-sync — diff vs mainline / upstream

Unlike prtouch/load_cell, there is **no 1:1 mainline Klipper analog**: stock Klipper has
no material database, no vendor concept, and no slicer-push channel. So the "diff" is
better framed as *what Creality built that has no upstream equivalent* plus *the nearest
open-source patterns to replace it with*.

## Kept / reused from open source
- **OrcaSlicer filament-profile JSON**: `kvParam` (94 keys) is verbatim OrcaSlicer/Bambu
  filament-preset schema (`filament_vendor`, `filament_type`, `nozzle_temperature*`,
  `pressure_advance`, `inherits`, `compatible_printers`, …). Creality stores the slicer's
  own profile format almost unchanged. Authoritative schema = OrcaSlicer.
- **libhv** for the HTTP/WebSocket server (`hv::WebSocketChannel`) — open source, but the
  RPC layer on top (`ModeCode`, `{code,msg,reqId,result}`) is Creality's.
- **protobuf-c** for inter-daemon IPC (open lib; the `.proto` messages are proprietary).

## Renamed-but-equivalent
- The `base` summary block is a Creality-specific condensation of the slicer profile for
  the printer UI (id/brand/name/meterialType/temps/colors). No upstream name; it is a
  derived projection of `kvParam`.

## Genuinely added (the proprietary delta = RE target)
- A persistent on-printer **material database** (`/creality/userdata/box/material_database.json`)
  seeded from `/etc/sysConfig/defData/material/<MODEL>_material_database.json`.
- The **SyncMaterial / ModifyMaterialInfo** RPC operations and their merge/replace semantics.
- The 3-daemon split (web/app/master-server) with protobuf material messages
  (`material_prefer`, `modify_material_info`, `material_box*`, `refresh_rfid_material`,
  `load_quit_material`).
- Coupling of the material record to **CFS slot state** (RFID id → material id → temp/speed)
  via box_wrapper.

## Closest open-source replacement targets (for the "replace it" path)
- **Moonraker `database`** component for persistence + the JSON-RPC/websocket API.
- **Moonraker `spoolman` integration / Spoolman** for filament+vendor metadata as a
  first-class, queryable entity (vendors ARE entities there — solves the user's goal
  structurally, unlike Creality's data-only brand field).
- **OrcaSlicer profile import** to ingest definitions slicer-side.

## Implication for the user's goal
Mainline gives vendors a real identity (Spoolman has a `Vendor` table). Creality does not —
vendor = `distinct(base.brand)`. So either (a) add a vendor-scoped op + dedup contract to
the Creality path, or (b) port the metadata store to Moonraker+Spoolman where "update just
the vendors" is a native operation. The deliverable §9 must spell out both.
