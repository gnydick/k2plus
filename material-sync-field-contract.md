# SanityPrint <-> K2 Plus Material Sync — Field Contract

**Push** = `POST /server/material?<params>` (all data in query string; body is a throwaway `"{}"`, ignore it).
**Pull** = `GET /server/material` (slicer reads `result.materials[].base` + `kvParam`).
**Device status** = `GET /server/material/device` (loaded CFS slots, each annotated with `userMaterial`; see "Device status" below).

## Identity params (-> `base`)

| Query param | base field | Notes |
|---|---|---|
| `vendor` | `base.brand` | REQUIRED. Slicer sends `filament_vendor`, falls back to `"Custom"` |
| `name` | `base.name` | Upsert match key (tier 2). The preset's display name |
| `id` | `base.id` | Upsert primary key (tier 1). Omitted until the slicer holds a canonical id; **5 chars**; printer auto-mints `U####` when absent. Immutable after creation. Response must always return the row's canonical `result.id` |
| `type` | `base.type` | `filament_type` (e.g. PLA, PETG, TPU, or custom strings) |
| `account` | *(none — not stored)* | Owning account / user id. Selects the `usrMaterial/<account>/` subdir the stickiness marker is written under, so a cloud account's presets land in `usrMaterial/<userId>/<name>.json` (mirrors the cloud layout; e.g. `usrMaterial/8126056116/…`). Absent → defaults to `local` (`usrMaterial/local/<name>.json`). Never written into `base` or `kvParam` |

## Standard parameter params (-> `kvParam`, keyed by slicer config name)

| Query param | kvParam key | Format |
|---|---|---|
| `color` | `default_filament_colour` | `#RRGGBB` |
| `mintemp` | `nozzle_temperature_range_low` | int |
| `maxtemp` | `nozzle_temperature_range_high` | int |
| `nozzletemp` | `nozzle_temperature` | int |
| `nozzletemp1` | `nozzle_temperature_initial_layer` | int |
| `bedtemp` | `hot_plate_temp` | int |
| `bedtemp1` | `hot_plate_temp_initial_layer` | int |
| `coolplatetemp` | `cool_plate_temp` | int |
| `coolplatetemp1` | `cool_plate_temp_initial_layer` | int |
| `engplatetemp` | `eng_plate_temp` | int |
| `engplatetemp1` | `eng_plate_temp_initial_layer` | int |
| `texturedplatetemp` | `textured_plate_temp` | int |
| `texturedplatetemp1` | `textured_plate_temp_initial_layer` | int |
| `chambertemp` | `chamber_temperature` | int |
| `softeningtemp` | `temperature_vitrification` | int |
| `density` | `filament_density` | float, trailing zeros trimmed |
| `diameter` | `filament_diameter` | float |
| `cost` | `filament_cost` | float |
| `shrink` | `filament_shrink` | float, percent value **without** `%` |
| `flow` | `filament_flow_ratio` | float |
| `maxspeed` | `filament_max_volumetric_speed` | float |
| `soluble` | `filament_soluble` | `"0"` / `"1"` |
| `support` | `filament_is_support` | `"0"` / `"1"` |

## NEW — material behavior params (SanityPrint extension; param name == kvParam key, store verbatim)

| Query param / kvParam key | Format | Meaning |
|---|---|---|
| `filament_temp_type` | int 0-3 | 0=HighTemp, 1=LowTemp, 2=HighLowCompatible, 3=Undefined |
| `filament_cooling_smart_zone` | `"0"`/`"1"` | cooling slowdown smart zone |
| `filament_bed_adhesion_strength` | float (MPa) | bed adhesion yield strength |
| `filament_thermal_length` | float (mm) | thermal expansion characteristic length |
| `filament_brim_adhesion_coeff` | float | brim adhesion multiplier |
| `filament_small_island_threshold` | float (mm^2) | small-island slowdown threshold |
| `filament_chamber_temp_limit` | int (degC) | max safe chamber temp, 0 = no limit |
| `filament_is_flexible` | `"0"`/`"1"` | TPU-like flexible material |

## Per-nozzle calibration params (ONE material, many nozzles)

A material is a single catalog row, but its calibration differs per nozzle. Such a
field is sent as `<slicer_key>@<nozzle>` and stored in `nozzleParam[<nozzle>]` (a
sibling of `kvParam`), and `<nozzle>` joins the row's `nozzleDiameter` array.

| Query param | nozzleParam key | Format |
|---|---|---|
| `pressure_advance@<n>` | `pressure_advance` | float |
| `enable_pressure_advance@<n>` | `enable_pressure_advance` | `"0"`/`"1"` |
| `filament_flow_ratio@<n>` | `filament_flow_ratio` | float |

e.g. `pressure_advance@0.4=0.04`. The slicer collapses a material's per-nozzle
filament presets into ONE push: shared fields once (flat `kvParam`), each nozzle's
PA/flow as its own `@<n>` params. So flow is sent per-nozzle here; the flat `flow`
param above is still accepted for single-nozzle clients. The generic rule: any
`<key>@<nozzle>` param routes to `nozzleParam[<nozzle>][<key>]` verbatim.

## Color policy

Colors are authored ONLY in the slicer. The printer stores `default_filament_colour`
verbatim when the `color` param is provided and must NEVER fabricate a value
(no `#FFFFFF` default). When the param is absent, the stored value is left
untouched (absent stays absent). Junk values — empty string and the literal
two-character string `""` — are never stored; the slicer likewise never sends
them. Bare 6-hex values (gcode registrations cannot send `#`) may be
normalized to `#RRGGBB` on either side.

## Rules

1. Any param absent from a request -> leave that kvParam untouched (partial upsert). Per-nozzle buckets merge the same way: re-syncing one nozzle updates `nozzleParam[<that nozzle>]` and leaves the other nozzles untouched.
2. Two-tier upsert key: `id` first (update in place, rename allowed), then `name` (update, return existing id — never overwrite a row's id), else insert (mint `U####` or honor explicit unused id).
3. Response shape on POST: `{"result":{"action":"register|update","brand":...,"id":...,"name":...,"count":N}}` — `id` must always be the row's canonical id; the slicer adopts it.
4. On GET, every `kvParam` key the printer stores is applied generically by the slicer (keys are literal slicer config names) — so printer-side additions flow to the slicer with zero slicer changes.

## Delete (remove a material)

`DELETE /server/material?id=<id>` — removal is **by id only** (the precise key; no
name/brand bulk delete), non-destructive to every other row, and a timestamped
backup is kept. Symmetric with the `UNREGISTER_MATERIAL ID=…` gcode macro.

SanityPrint's pushes are id-less, so its remove flow first `GET`s the catalog,
matches the target row by `(vendor=brand, name)` to learn its `id`, then `DELETE`s
that id. The slicer only lists/removes rows it registered — those carrying a
non-empty `userMaterial` marker; factory/official rows have no marker and are never
deletable from the slicer.

## Device status (loaded CFS slots → userMaterial)

`GET /server/material/device` returns the firmware-produced device status
(`material_box_info.json`) with each **loaded** slot annotated with the
`userMaterial` marker path of the material in it — tying a physical slot back to the
per-account marker a push wrote.

Loaded slots live at `Material.info[].list[]` (one CFS unit per `info[]`, lanes A–D
per `list[]`) plus the external single-spool holder `rackMaterial`. The join into
`material_database.json`:

- a slot's `filamentId` is **6 chars** with a 1-char source prefix (e.g. `0P1003`,
  `000001`); `base.id` is its **last 5** (`P1003`, `00001`) — live-confirmed.
- a material id is **not unique** (many presets share one), so the lookup keys on
  `(id, name)` and falls back to id alone only when that exact pair is absent from
  the catalog (a stale/renamed slot name). An exact `(id, name)` match is
  authoritative — if that row's `userMaterial` is empty, the slot's stays empty (a
  sibling sharing the id never supplies a marker the matched row lacks).
- a lane with no `filamentId` (empty slot) is left un-annotated.

Official/factory materials carry no marker, so their slots get `userMaterial: ""`;
slots loaded with a user-registered material echo its marker (e.g.
`…/usrMaterial/8126056116/<file>`).
