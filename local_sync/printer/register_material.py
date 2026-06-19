#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
register_material.py -- non-destructive local registration of a slicer filament
profile into the K2 Plus material catalog, so a CUSTOM VENDOR appears on the
on-screen vendor dropdown WITHOUT any Creality Cloud round-trip.

This is the printer-side half of the "M1" fully-local filament-sync path:

    CrealityPrint --(Moonraker /server/files/upload + /printer/gcode/script)-->
        [gcode_macro REGISTER_MATERIAL] --> gcode_shell_command --> THIS SCRIPT

Why it works (established by RE, see scratch/filament_sync_book_notes.md):
  * the on-screen vendor dropdown = distinct(base.brand) read from
    material_database.json, via the derived cache material_option.json
    (display-server FUN_00136f1c regenerates it on material-screen open);
  * base.brand is just a field a local writer sets -- nothing cloud-side decides
    it. The cloud DROPS custom vendors at its inherits-gate and, even when it
    keeps a preset, folds it under the inherited official brand (filament_vendor
    survives only as a kvParam). Writing base.brand = filament_vendor locally is
    the evidenced fix (independently validated by zaggash/go-filament-sync).

What this does, all NON-destructive (existing rows untouched, backup kept):
  1. read the live material_database.json (the dropdown's source of truth);
  2. convert the slicer preset -> a Creality catalog entry with
     base.brand = filament_vendor (the fix);
  3. upsert by base.name -- the unique preset identity. base.id is NOT unique
     (merged user presets reuse the inherited official id), so we never key on
     it for replace, which would clobber an official row;
  4. tag the entry with a `userMaterial` marker so the cloud's non-clobbering
     merge keeps it sticky across any later cloud consolidation;
  5. regenerate material_option.json from the full DB (so the dropdown updates
     immediately, matching what display-server would produce on screen open);
  6. write atomically and keep a timestamped backup.

Pure stdlib. Runs on the printer's python3.9 and on a dev box for offline tests.
"""

import argparse
import json
import os
import shutil
import sys
import time

# Default on-printer locations (overridable for offline testing).
BOX_DIR_DEFAULT = "/mnt/UDISK/creality/userdata/box"
ACCOUNT_DEFAULT = "local"  # subdir under usrMaterial/ for locally-registered presets

# Fields hardcoded by the OEM cloud converter for this printer (observed live).
ENGINE_VERSION = "3.0.0"
PRINTER_INT_NAME = "F008"
DEFAULT_NOZZLE = "0.4"

# ---- the full param surface ------------------------------------------------ #
# Params mode (one-line gcode / CLI) exposes the COMPLETE set of meaningful
# filament fields, consistent with staged-file mode (which carries the entire
# slicer kvParam). Canonical names are UPPERCASE (as sent over gcode).
#
# KV_PARAM_MAP: canonical name -> slicer kvParam field. Stored as strings;
# build_base() promotes the relevant ones into base{}.
KV_PARAM_MAP = {
    "COLOR": "default_filament_colour",     # note: NOT settable over gcode ('#' = comment)
    # --- temperatures ---
    "MINTEMP": "nozzle_temperature_range_low",
    "MAXTEMP": "nozzle_temperature_range_high",
    "NOZZLETEMP": "nozzle_temperature",
    "NOZZLETEMP1": "nozzle_temperature_initial_layer",
    "BEDTEMP": "hot_plate_temp",
    "BEDTEMP1": "hot_plate_temp_initial_layer",
    "COOLPLATETEMP": "cool_plate_temp",
    "COOLPLATETEMP1": "cool_plate_temp_initial_layer",
    "ENGPLATETEMP": "eng_plate_temp",
    "ENGPLATETEMP1": "eng_plate_temp_initial_layer",
    "TEXTUREDPLATETEMP": "textured_plate_temp",
    "TEXTUREDPLATETEMP1": "textured_plate_temp_initial_layer",
    "CHAMBERTEMP": "chamber_temperature",
    "SOFTENINGTEMP": "temperature_vitrification",
    # --- physical / print ---
    "DENSITY": "filament_density",
    "DIAMETER": "filament_diameter",
    "COST": "filament_cost",
    "SHRINK": "filament_shrink",
    "FLOW": "filament_flow_ratio",
    "MAXSPEED": "filament_max_volumetric_speed",
    # --- flags ---
    "SOLUBLE": "filament_soluble",
    "SUPPORT": "filament_is_support",
}
# BASE_PARAM_MAP: canonical name -> base{} field, for fields with NO slicer
# kvParam equivalent. Values coerced to int.
BASE_PARAM_MAP = {
    "DRYTEMP": "dryingTemp",
    "DRYTIME": "dryingTime",
    "RANK": "rank",
    "WEIGHTPERMETER": "weightPerMeter",
}
# Identity params handled specially (base.brand/name/type/id + nozzleDiameter).
# ACCOUNT is special-but-not-stored: it does NOT land in base{} or kvParam -- it
# selects the usrMaterial/<account>/ subdir the stickiness marker is written under
# (see main()), so a pushed account routes the marker to usrMaterial/<userId>/.
IDENTITY_PARAMS = ("VENDOR", "TYPE", "NAME", "ID", "NOZZLE", "ACCOUNT")
# Convenience argparse flags -> canonical param name (so --vendor == --set VENDOR=).
FLAG_ALIASES = {
    "vendor": "VENDOR", "ftype": "TYPE", "name": "NAME", "fid": "ID",
    "nozzle": "NOZZLE", "mintemp": "MINTEMP", "maxtemp": "MAXTEMP",
    "density": "DENSITY", "diameter": "DIAMETER", "color": "COLOR",
}


def log(msg):
    sys.stderr.write("[register_material] " + msg + "\n")


# --------------------------------------------------------------------------- #
# slicer-profile parsing
# --------------------------------------------------------------------------- #
def flatten(value):
    """OrcaSlicer stores most fields as 1-element arrays; the catalog wants
    scalar strings. Reduce array->first element, everything->str."""
    if isinstance(value, list):
        value = value[0] if value else ""
    if isinstance(value, bool):
        return "1" if value else "0"
    if value is None:
        return ""
    return str(value)


def parse_notes(profile):
    """The slicer's Notes field carries {"id","vendor","type","name"} as a JSON
    string (zaggash convention, also how the printer keys RFID Material Code).
    Returns a dict (possibly empty)."""
    raw = profile.get("filament_notes", "")
    if isinstance(raw, list):
        raw = raw[0] if raw else ""
    raw = (raw or "").strip().strip('"')
    if not raw or '"id"' not in raw:
        return {}
    try:
        return json.loads(raw)
    except Exception:
        # tolerate doubled-escaped notes
        try:
            return json.loads(raw.replace('\\"', '"'))
        except Exception:
            return {}


def derive_identity(profile, notes):
    """Vendor / type / display-name / id, from notes first then top-level."""
    vendor = (notes.get("vendor") or flatten(profile.get("filament_vendor"))).strip()
    ftype = (notes.get("type") or flatten(profile.get("filament_type"))).strip()
    name = (notes.get("name")
            or flatten(profile.get("filament_settings_id"))
            or flatten(profile.get("name"))).strip()
    fid = str(notes.get("id") or "").strip()
    if not vendor:
        raise ValueError("profile has no filament_vendor / notes.vendor -- "
                         "a custom vendor is the whole point; refusing to guess")
    if not name:
        raise ValueError("profile has no name / filament_settings_id")
    if not ftype:
        ftype = "PLA"
    return vendor, ftype, name, fid


def build_kvparam(profile):
    """Flatten every scalar/array slicer field into the catalog kvParam map.
    The slicer sends a fully-resolved preset, so this yields a complete kvParam.
    Non-kv structural keys are skipped."""
    skip = {"filament_notes", "type", "from", "instantiation", "setting_id",
            "filament_id", "version", "is_custom_defined", "filament_settings_id",
            "__base__", "nozzle_diameter"}
    kv = {}
    for k, v in profile.items():
        if k in skip:
            continue
        kv[k] = flatten(v)
    return kv


def split_nozzle_params(kv):
    """Separate a kvParam-shaped dict into (flat, per_nozzle). A key of the form
    '<slicer_key>@<nozzle>' (e.g. 'pressure_advance@0.4') is a PER-NOZZLE
    calibration value: it goes to per_nozzle['0.4']['pressure_advance'], not the
    flat map -- so ONE material row carries every nozzle's pressure-advance/flow.
    Plain keys stay flat. Same 'key == literal slicer config name' rule as
    kvParam, just nozzle-qualified."""
    flat, per = {}, {}
    for k, v in kv.items():
        if "@" in k:
            key, noz = k.rsplit("@", 1)
            if key and noz:
                per.setdefault(noz, {})[key] = v
                continue
        flat[k] = v
    return flat, per


def _to_int(s, default=0):
    try:
        return int(float(str(s).strip().rstrip("%")))
    except Exception:
        return default


def _to_float(s, default=0.0):
    try:
        return float(str(s).strip())
    except Exception:
        return default


def build_base(profile, kv, vendor, ftype, name, fid):
    """Construct base{} -- the 18-field block the dropdown reads. base.brand is
    set to the custom vendor (the fix)."""
    # No default colour: absent = empty (the caller/slicer owns colour; we never
    # invent one).
    colour = kv.get("default_filament_colour") or ""
    base = {
        "id": fid,  # the caller's desired id; upsert() resolves the canonical id
        "brand": vendor,            # <<< THE FIX: custom vendor becomes the brand
        "name": name,
        "meterialType": ftype,      # sic -- OEM spelling (the dropdown reads this)
        "type": ftype,              # field-contract spelling (the slicer reads this)
        "colors": [colour] if colour else [],
        "density": _to_float(kv.get("filament_density"), 1.24),
        "diameter": kv.get("filament_diameter") or "1.75",
        "costPerMeter": _to_int(kv.get("filament_cost")),
        "weightPerMeter": 0,
        "rank": 0,
        "minTemp": _to_int(kv.get("nozzle_temperature_range_low"), 190),
        "maxTemp": _to_int(kv.get("nozzle_temperature_range_high"), 240),
        "isSoluble": kv.get("filament_soluble") == "1",
        "isSupport": kv.get("filament_is_support") == "1",
        "shrinkageRate": _to_int(kv.get("filament_shrink")),
        "softeningTemp": _to_int(kv.get("temperature_vitrification")),
        "dryingTemp": 0,
        "dryingTime": 0,
    }
    # base-direct overrides (params with no slicer-kvParam equivalent), all ints
    for bfield, val in (profile.get("__base__") or {}).items():
        base[bfield] = _to_int(val)
    return base


# --------------------------------------------------------------------------- #
# catalog upsert
# --------------------------------------------------------------------------- #
def mint_uid(db):
    """Next free U#### id (5 chars: 'U' + 4 digits, the vendor-letter+4-digits
    ecosystem convention). Used only when inserting a name-only material with no
    caller id."""
    ids = {e.get("base", {}).get("id", "") for e in db["result"]["list"]}
    n = 1
    while ("U%04d" % n) in ids:
        n += 1
    return "U%04d" % n


def find_match(db, desired_id, name):
    """THE two-tier key, in one place. Returns (index, keep_id):
      Tier 1 (id = PRIMARY key): a row whose base.id == desired_id;
      Tier 2 (name = SECONDARY key): else a row whose base.name == name -- and its
        EXISTING id wins (ids are immutable; a differing caller id is ignored);
      no match -> (-1, None).
    Id immutability is the contract that makes bidirectional slicer sync safe: an
    id, once issued, references the same material forever (burned RFID tags rely
    on it)."""
    lst = db["result"]["list"]
    desired_id = (desired_id or "").strip()
    if desired_id:
        for i, e in enumerate(lst):
            if e.get("base", {}).get("id") == desired_id:
                return i, desired_id
    for i, e in enumerate(lst):
        if e.get("base", {}).get("name") == name:
            keep = e.get("base", {}).get("id") or desired_id or mint_uid(db)
            return i, keep
    return -1, None


def upsert(db, entry):
    """Two-tier-key upsert, FULL-REPLACE semantics (staged-file mode: the slicer
    sends a complete resolved preset, so the whole entry is authoritative).
    Params-mode partial updates merge in main() instead -- see the field
    contract's rule 1. Returns (action, canonical_id); sets entry['base']['id']
    to the canonical id in every branch."""
    lst = db["result"]["list"]
    idx, keep = find_match(db, entry["base"].get("id"), entry["base"]["name"])
    if idx >= 0:
        entry["base"]["id"] = keep
        lst[idx] = entry
        db["result"]["count"] = len(lst)
        return "update", keep
    desired = (entry["base"].get("id") or "").strip()
    ids = {e.get("base", {}).get("id", "") for e in lst}   # Insert
    new_id = desired if (desired and desired not in ids) else mint_uid(db)
    entry["base"]["id"] = new_id
    lst.append(entry)
    db["result"]["count"] = len(lst)
    return "register", new_id


def collect_params(args):
    """Merge convenience flags and repeatable `--set KEY=VALUE` into one dict of
    canonical UPPERCASE params. (The gcode macro forwards every gcode param as
    `--set KEY=VALUE`, so params mode covers the full surface, not a subset.)"""
    P = {}
    for attr, canon in FLAG_ALIASES.items():
        v = getattr(args, attr, None)
        if v is not None:
            P[canon] = v
    for pair in (args.setp or []):
        if "=" in pair:
            k, v = pair.split("=", 1)
            P[k.strip().upper()] = v
    return P


def provided_kv_fields(P):
    """Map ONLY the explicitly-provided params to their kvParam keys, for the
    partial-upsert merge: known canonicals -> their mapped slicer key, extension
    params -> their lowercased name verbatim (field-contract rule). Identity and
    base-direct params are handled separately."""
    out = {}
    for canon, val in P.items():
        if canon in IDENTITY_PARAMS or canon in BASE_PARAM_MAP:
            continue
        out[KV_PARAM_MAP.get(canon, canon.lower())] = val
    return out


def synth_profile(P):
    """Build a slicer-style profile from a canonical params dict P, for params-mode
    (one-line gcode / CLI) registration. Identity comes from VENDOR/TYPE/NAME/NOZZLE;
    every KV_PARAM_MAP entry -> its kvParam field; every BASE_PARAM_MAP entry ->
    a base{} override; ID -> the notes blob. Klipper gcode params can't contain
    spaces, so the (spaced) display name is auto-built here unless NAME is given."""
    vendor = P["VENDOR"]
    ftype = P.get("TYPE") or "PLA"
    nozzle = P.get("NOZZLE") or DEFAULT_NOZZLE
    name = P.get("NAME") or ("%s %s @Creality K2 Plus %s nozzle" % (vendor, ftype, nozzle))
    prof = {
        "name": name,
        "filament_vendor": [vendor],
        "filament_type": [ftype],
        "nozzle_diameter": [nozzle],
    }
    for canon, kvfield in KV_PARAM_MAP.items():
        if canon in P:
            prof[kvfield] = [P[canon]]
    # Extension passthrough (field-contract rule: param name == kvParam key,
    # stored verbatim). Any param not in the known maps lands in kvParam under
    # its lowercased name -- e.g. filament_temp_type, filament_is_flexible. The
    # slicer applies kvParam keys generically on pull, so printer-side additions
    # flow to it with zero slicer changes.
    known = set(IDENTITY_PARAMS) | set(KV_PARAM_MAP) | set(BASE_PARAM_MAP)
    for canon, val in P.items():
        if canon not in known:
            prof[canon.lower()] = [val]
    # sensible defaults so base{} is well-formed even from a bare VENDOR/TYPE
    prof.setdefault("nozzle_temperature_range_low", ["190"])
    prof.setdefault("nozzle_temperature_range_high", ["240"])
    prof.setdefault("filament_density", ["1.24"])
    prof.setdefault("filament_diameter", ["1.75"])
    # deliberately NO colour default -- absent colour stays empty
    base_over = {b: P[c] for c, b in BASE_PARAM_MAP.items() if c in P}
    if base_over:
        prof["__base__"] = base_over
    if P.get("ID"):
        prof["filament_notes"] = [json.dumps(
            {"id": P["ID"], "vendor": vendor, "type": ftype, "name": name})]
    return prof


def regen_options(db):
    """Rebuild material_option.json: { brand: { meterialType: "name\\nname..." } }
    -- exactly the shape display-server FUN_00136f1c derives from the DB."""
    options = {}
    for e in db["result"]["list"]:
        b = e.get("base", {})
        brand = b.get("brand") or "Generic"
        mtype = b.get("meterialType") or "PLA"
        name = b.get("name") or ""
        if not name:
            continue
        bucket = options.setdefault(brand, {})
        names = bucket.get(mtype, "")
        existing = names.split("\n") if names else []
        if name not in existing:
            existing.append(name)
        bucket[mtype] = "\n".join(existing)
    return options


def list_materials(db, full=False):
    """Read op: list catalog materials.
      full -> the COMPLETE entry per material (base + kvParam + nozzleDiameter +
              userMaterial), the field-contract Pull shape -- the slicer reads
              materials[].base + kvParam and applies kvParam keys generically;
      else -> a compact {brand,type,name,id} summary (gcode console)."""
    if full:
        return list(db["result"]["list"])
    out = []
    for e in db["result"]["list"]:
        b = e.get("base", {})
        out.append({"brand": b.get("brand"), "meterialType": b.get("meterialType"),
                    "name": b.get("name"), "id": b.get("id")})
    return out


def device_status(box_info, db):
    """READ op: annotate each LOADED CFS slot in the device-status JSON
    (material_box_info.json) with the `userMaterial` marker path of the material
    loaded in it, joined from material_database.json. This ties a physical slot
    back to the per-account marker register_material.py wrote (usrMaterial/<acct>/),
    so a consumer of the device status can see which user-material backs each spool.

    The device status nests slots as Material.info[].list[] (one CFS unit per
    info[], lanes A-D per list[]); the external single-spool holder is rackMaterial.
    A slot's `filamentId` is 6 chars with a 1-char source prefix (e.g. '0P1003',
    '000001'); base.id is its last 5 ('P1003', '00001') -- live-confirmed. A
    material id is NOT unique (many presets share one), so we key by (id, name) and
    fall back to id alone. A slot with no `filamentId` (empty lane) is left as-is.
    Mutates and returns box_info."""
    by_idname, by_id = {}, {}
    for e in db["result"]["list"]:
        b = e.get("base", {})
        bid = (b.get("id") or "").strip()
        if not bid:
            continue
        um = e.get("userMaterial") or ""
        key = (bid, b.get("name") or "")
        if key not in by_idname or (um and not by_idname[key]):
            by_idname[key] = um
        if um and bid not in by_id:
            by_id[bid] = um

    def lookup(fid, name):
        # Exact (id, name) is authoritative -- if that row exists, honor its value
        # even when empty (a sibling sharing the id must NOT supply a marker the
        # matched row doesn't have). by_id is a fallback ONLY when (id, name) is
        # absent entirely (slot name not catalogued -- stale/renamed).
        key5 = fid[-5:] if len(fid) >= 5 else fid
        k = (key5, name or "")
        return by_idname[k] if k in by_idname else by_id.get(key5, "")

    def annotate(slot):
        if isinstance(slot, dict) and (slot.get("filamentId") or "").strip():
            slot["userMaterial"] = lookup(slot["filamentId"].strip(), slot.get("name"))

    annotate(box_info.get("rackMaterial"))           # external single-spool holder
    for box in ((box_info.get("Material") or {}).get("info") or []):
        for slot in (box.get("list") or []):         # the 4 lanes A-D per CFS unit
            annotate(slot)
    return box_info


def remove_rows(db, ids):
    """Delete op: drop rows whose base.id is in `ids`. Delete is BY ID ONLY -- the
    single precise key (no name/brand bulk deletes). Non-destructive to everything
    else. Returns the removed names."""
    lst = db["result"]["list"]

    def hit(e):
        return e.get("base", {}).get("id") in ids

    removed = [e["base"]["name"] for e in lst if hit(e)]
    db["result"]["list"] = [e for e in lst if not hit(e)]
    db["result"]["count"] = len(db["result"]["list"])
    return removed


# --------------------------------------------------------------------------- #
# io
# --------------------------------------------------------------------------- #
def load_json(path):
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)


def write_atomic(path, obj, backup=True):
    if backup and os.path.exists(path):
        bak = "%s.bak.%s" % (path, time.strftime("%Y%m%d_%H%M%S"))
        shutil.copy2(path, bak)
        log("backup -> " + bak)
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(obj, f, ensure_ascii=False, indent=2)
    os.replace(tmp, path)


# --------------------------------------------------------------------------- #
# OpenAPI / Swagger self-description
# --------------------------------------------------------------------------- #
# The REST surface (components/material_api.py) is generated FROM these field
# maps so the spec can never drift from the engine. Numeric classification is by
# membership; any unclassified field falls back to string (safe + still listed).
_INT_PARAMS = set(BASE_PARAM_MAP) | {
    "MINTEMP", "MAXTEMP", "NOZZLETEMP", "NOZZLETEMP1", "BEDTEMP", "BEDTEMP1",
    "COOLPLATETEMP", "COOLPLATETEMP1", "ENGPLATETEMP", "ENGPLATETEMP1",
    "TEXTUREDPLATETEMP", "TEXTUREDPLATETEMP1", "CHAMBERTEMP", "SOFTENINGTEMP"}
_NUM_PARAMS = {"DENSITY", "DIAMETER", "COST", "SHRINK", "FLOW", "MAXSPEED"}
_BOOL_PARAMS = {"SOLUBLE", "SUPPORT"}
# SanityPrint extension params (see material-sync-field-contract.md): the param
# name IS the kvParam key, stored verbatim -- representative of the generic rule
# that ANY unrecognized param passes through to kvParam under its own name.
_EXTENSION_PARAMS = {
    "filament_temp_type": ("integer", "0=HighTemp 1=LowTemp 2=HighLowCompatible 3=Undefined"),
    "filament_cooling_smart_zone": ("string", "cooling slowdown smart zone, '0'/'1'"),
    "filament_bed_adhesion_strength": ("number", "bed adhesion yield strength (MPa)"),
    "filament_thermal_length": ("number", "thermal expansion characteristic length (mm)"),
    "filament_brim_adhesion_coeff": ("number", "brim adhesion multiplier"),
    "filament_small_island_threshold": ("number", "small-island slowdown threshold (mm^2)"),
    "filament_chamber_temp_limit": ("integer", "max safe chamber temp degC, 0 = no limit"),
    "filament_is_flexible": ("string", "TPU-like flexible material, '0'/'1'"),
}

_IDENTITY_DESC = {
    "VENDOR": "Filament vendor. Becomes base.brand -> its own group on the "
              "on-screen vendor dropdown. REQUIRED.",
    "TYPE": "Material type (PLA, PETG, ABS, ...). Default PLA.",
    "NAME": "Display name. Default '<vendor> <type> @Creality K2 Plus <nozzle> nozzle'. "
            "SECONDARY upsert key (matched when no id matches).",
    "ID": "base.id -- the PRIMARY upsert key, IMMUTABLE after creation. If it matches an "
          "existing row that row is updated (and renamed if NAME differs); otherwise it is "
          "used for a new row. Optional: a name-only insert mints the next U####. A differing "
          "id on a NAME match is ignored (an existing row's id never changes).",
    "NOZZLE": "Nozzle diameter in mm. Default 0.4.",
    "ACCOUNT": "Owning account / user id. Selects the usrMaterial/<account>/ subdir the "
               "stickiness marker is written under (so a cloud account's presets land in "
               "usrMaterial/<userId>/, matching the cloud layout). Not stored in base/kvParam. "
               "Default 'local'.",
}


def _param_schema(name):
    if name in _INT_PARAMS:
        return {"type": "integer"}
    if name in _NUM_PARAMS:
        return {"type": "number"}
    if name in _BOOL_PARAMS:
        return {"type": "string", "enum": ["0", "1"]}
    return {"type": "string"}


def _post_query_params():
    """Every settable field as an OpenAPI query parameter, in a stable order:
    identity first, then kvParam fields, then base-direct fields."""
    out = []
    for name in IDENTITY_PARAMS:
        p = {"name": name.lower(), "in": "query",
             "required": name == "VENDOR",
             "description": _IDENTITY_DESC.get(name, ""),
             "schema": _param_schema(name)}
        out.append(p)
    for name, kv in KV_PARAM_MAP.items():
        desc = "slicer kvParam: %s" % kv
        if name == "COLOR":
            desc += " (settable over REST; gcode cannot send '#')"
        out.append({"name": name.lower(), "in": "query", "required": False,
                    "description": desc, "schema": _param_schema(name)})
    for name, bf in BASE_PARAM_MAP.items():
        out.append({"name": name.lower(), "in": "query", "required": False,
                    "description": "base field: %s" % bf,
                    "schema": _param_schema(name)})
    for name, (typ, desc) in _EXTENSION_PARAMS.items():
        out.append({"name": name, "in": "query", "required": False,
                    "description": "extension kvParam (stored verbatim): %s" % desc,
                    "schema": {"type": typ}})
    return out


def build_openapi(server_url="/"):
    """Construct the OpenAPI 3.0 document for /server/material. Responses are
    wrapped in Moonraker's {"result": ...} envelope (wrap_result=True on the
    data endpoints), which the schemas below reflect."""
    def wrapped(inner):
        return {"type": "object", "properties": {"result": inner}}
    material = {
        "type": "object",
        "description": "A catalog material. base{} holds the dropdown-visible "
                       "identity; kvParam{} the slicer fields.",
        "properties": {
            "base": {"type": "object", "properties": {
                "brand": {"type": "string", "description": "vendor (dropdown group)"},
                "name": {"type": "string"}, "type": {"type": "string"},
                "id": {"type": "string"}}, "additionalProperties": True},
            "kvParam": {"type": "object", "additionalProperties": {"type": "string"}},
            "nozzleDiameter": {"type": "array", "items": {"type": "string"},
                "description": "nozzles this material carries calibration for"},
            "nozzleParam": {"type": "object",
                "description": "per-nozzle calibration: nozzle -> {slicer_key: value} "
                               "(e.g. pressure_advance, enable_pressure_advance, "
                               "filament_flow_ratio). One row, every nozzle's PA/flow.",
                "additionalProperties": {"type": "object",
                                         "additionalProperties": {"type": "string"}}},
        },
        "additionalProperties": True,
    }
    return {
        "openapi": "3.0.3",
        "info": {
            "title": "K2 Plus Local Material Catalog",
            "version": ENGINE_VERSION,
            "description": "Cloud-free REST surface for the K2 Plus filament "
                           "catalog, symmetric with the REGISTER_MATERIAL / "
                           "UNREGISTER_MATERIAL / QUERY_MATERIALS gcode macros. "
                           "All write ops are non-destructive upserts keyed on "
                           "base.name; delete is by id only.",
        },
        "servers": [{"url": server_url}],
        "paths": {
            "/server/material": {
                "get": {
                    "operationId": "listMaterials",
                    "summary": "List all materials (full entries: base + kvParam)",
                    "description": "Field-contract Pull: each material carries its "
                                   "complete base{} and kvParam{} (kvParam keys are "
                                   "literal slicer config names -- apply generically).",
                    "responses": {"200": {"description": "the full catalog",
                        "content": {"application/json": {"schema": wrapped({
                            "type": "object", "properties": {
                                "count": {"type": "integer"},
                                "materials": {"type": "array", "items": material}}})}}}},
                },
                "post": {
                    "operationId": "registerMaterial",
                    "summary": "Register or update a material (two-tier-key upsert)",
                    "description": "PARTIAL upsert with a TWO-TIER key. "
                                   "(1) if `id` matches an existing row, that row is "
                                   "updated in place -- including a rename if `name` "
                                   "differs; (2) else if `name` matches, that row is "
                                   "updated and its EXISTING id wins (ids are immutable -- "
                                   "a differing `id` is ignored); (3) else a new row is "
                                   "inserted, using `id` if given and free, otherwise a "
                                   "minted U####. On update, any param ABSENT from the "
                                   "request leaves the stored value untouched (partial "
                                   "upsert). Any param not listed here also passes through "
                                   "verbatim as a kvParam key under its own (lowercased) "
                                   "name. A param of the form `<key>@<nozzle>` (e.g. "
                                   "`pressure_advance@0.4`) is stored PER-NOZZLE in "
                                   "nozzleParam[<nozzle>] instead of flat kvParam, and "
                                   "<nozzle> joins the material's nozzleDiameter set -- so "
                                   "ONE material row carries every nozzle's pressure-advance / "
                                   "flow calibration; per-nozzle buckets merge on partial "
                                   "upsert (re-syncing one nozzle never clobbers the others). "
                                   "`vendor` is required; every other field is optional. The "
                                   "response's `result.id` is always the row's canonical id "
                                   "-- reconcile your preset against it.",
                    "parameters": _post_query_params(),
                    "responses": {"200": {"description":
                        "upsert result (result.id = the row's canonical, immutable id)",
                        "content": {"application/json": {"schema": wrapped({
                            "type": "object", "properties": {
                                "action": {"type": "string",
                                           "description": "register (insert) | update"},
                                "brand": {"type": "string"},
                                "id": {"type": "string",
                                       "description": "canonical immutable id of the row"},
                                "name": {"type": "string"},
                                "count": {"type": "integer"}}})}}},
                        "400": {"description": "vendor missing"}},
                },
                "delete": {
                    "operationId": "removeMaterial",
                    "summary": "Remove a material by id (by id ONLY)",
                    "parameters": [{"name": "id", "in": "query", "required": True,
                                    "description": "base.id of the row to remove",
                                    "schema": {"type": "string"}}],
                    "responses": {"200": {"description": "remove result",
                        "content": {"application/json": {"schema": wrapped({
                            "type": "object", "properties": {
                                "action": {"type": "string"},
                                "removed": {"type": "array",
                                            "items": {"type": "string"}},
                                "count": {"type": "integer"}}})}}},
                        "400": {"description": "id missing"}},
                },
            },
            "/server/material/device": {"get": {
                "operationId": "getDeviceStatus",
                "summary": "Device status with per-slot userMaterial",
                "description": "The box/CFS device status (material_box_info.json) with "
                               "each loaded slot annotated with the userMaterial marker "
                               "path of the material loaded in it, joined from "
                               "material_database.json by filamentId (last 5 chars == "
                               "base.id, disambiguated by name). Loaded slots are "
                               "Material.info[].list[] (lanes A-D per CFS unit) plus "
                               "rackMaterial; empty lanes (no filamentId) are not annotated.",
                "responses": {"200": {"description":
                    "device status; each loaded slot carries an extra userMaterial field"}}}},
            "/server/material/openapi.json": {"get": {
                "operationId": "getOpenApi", "summary": "This OpenAPI document",
                "responses": {"200": {"description": "the spec (unwrapped)"}}}},
            "/server/material/docs": {"get": {
                "operationId": "getDocs", "summary": "Interactive API docs (HTML)",
                "responses": {"200": {"description": "docs UI"}}}},
        },
    }


def main(argv=None):
    ap = argparse.ArgumentParser(description="Locally register a slicer filament "
                                 "profile into the K2 Plus material catalog.")
    ap.add_argument("--profile",
                    help="slicer filament preset JSON (the staged upload). Omit when using "
                         "params mode (--vendor/--type/...).")
    ap.add_argument("--box-dir", default=BOX_DIR_DEFAULT,
                    help="printer box dir (default %s)" % BOX_DIR_DEFAULT)
    ap.add_argument("--db", help="override material_database.json path")
    ap.add_argument("--option", help="override material_option.json path")
    ap.add_argument("--usrmaterial-dir", help="override usrMaterial dir")
    ap.add_argument("--account", default=ACCOUNT_DEFAULT,
                    help="usrMaterial subdir for local presets (default 'local')")
    ap.add_argument("--no-backup", action="store_true")
    ap.add_argument("--no-option-regen", action="store_true",
                    help="delete material_option.json instead of regenerating "
                         "(display-server rebuilds it on next screen open)")
    ap.add_argument("--dry-run", action="store_true")
    # ops (default = register/upsert)
    ap.add_argument("--remove", action="store_true",
                    help="DELETE op: remove rows matching NAME=.. and/or BRAND=..")
    ap.add_argument("--list", dest="list_op", action="store_true",
                    help="READ op: print all materials as JSON and exit (no write)")
    ap.add_argument("--full", action="store_true",
                    help="with --list: complete entries (base + kvParam + nozzle + "
                         "userMaterial) -- the field-contract Pull shape for 2-way sync")
    ap.add_argument("--openapi", action="store_true",
                    help="META op: print the OpenAPI 3.0 spec for the REST surface and exit")
    ap.add_argument("--device-status", dest="device_status", action="store_true",
                    help="READ op: print the device status (material_box_info.json) with each "
                         "loaded slot's userMaterial marker injected (joined from "
                         "material_database.json by filamentId), then exit (no write)")
    ap.add_argument("--box-info",
                    help="override material_box_info.json path "
                         "(default <box-dir>/material_box_info.json)")
    ap.add_argument("--server-url", default="/",
                    help="OpenAPI servers[].url (default '/', i.e. same origin)")
    # params mode (single-line gcode / CLI; used when --profile is absent)
    ap.add_argument("--vendor", help="params mode: filament vendor/brand, no spaces [required]")
    ap.add_argument("--type", dest="ftype", help="params mode: material type (default PLA)")
    ap.add_argument("--name", help="params mode: display name (default "
                    "'<vendor> <type> @Creality K2 Plus <nozzle> nozzle')")
    ap.add_argument("--id", dest="fid", help="params mode: explicit base.id (else auto U####)")
    ap.add_argument("--nozzle", help="params mode: nozzle diameter (default 0.4)")
    # convenience aliases (each is also settable via --set)
    ap.add_argument("--mintemp")
    ap.add_argument("--maxtemp")
    ap.add_argument("--density")
    ap.add_argument("--diameter")
    ap.add_argument("--color")
    # the FULL surface: any field as --set KEY=VALUE (repeatable). Canonical names
    # live in KV_PARAM_MAP / BASE_PARAM_MAP -- e.g. NOZZLETEMP, NOZZLETEMP1, BEDTEMP,
    # CHAMBERTEMP, SOFTENINGTEMP, FLOW, MAXSPEED, SHRINK, COST, SOLUBLE, SUPPORT,
    # DRYTEMP, DRYTIME, RANK. The gcode macro forwards every param this way.
    ap.add_argument("--set", dest="setp", action="append", default=[],
                    metavar="KEY=VALUE",
                    help="params mode: set any field as KEY=VALUE (repeatable)")
    args = ap.parse_args(argv)

    # ---- META op: openapi ----------------------------------------------------
    # Pure self-description; touches no catalog files.
    if args.openapi:
        print(json.dumps(build_openapi(args.server_url), ensure_ascii=False))
        return 0

    db_path = args.db or os.path.join(args.box_dir, "material_database.json")
    opt_path = args.option or os.path.join(args.box_dir, "material_option.json")
    usr_dir = args.usrmaterial_dir or os.path.join(args.box_dir, "usrMaterial")

    # ---- READ op: device-status ----------------------------------------------
    # Joins the firmware-produced device status (material_box_info.json) to the
    # catalog and echoes each loaded slot's userMaterial marker. Read-only.
    if args.device_status:
        box_info_path = args.box_info or os.path.join(args.box_dir,
                                                      "material_box_info.json")
        box_info = load_json(box_info_path)
        db = load_json(db_path)
        print(json.dumps(device_status(box_info, db), ensure_ascii=False))
        return 0

    # ---- READ op: list -------------------------------------------------------
    if args.list_op:
        db = load_json(db_path)
        print(json.dumps({"count": db["result"].get("count"),
                          "materials": list_materials(db, full=args.full)},
                         ensure_ascii=False))
        return 0

    # ---- DELETE op: remove ---------------------------------------------------
    if args.remove:
        P = collect_params(args)
        ids = {P["ID"]} if P.get("ID") else set()
        if not ids:
            ap.error("--remove needs ID=.. (delete is by id only)")
        db = load_json(db_path)
        removed = remove_rows(db, ids)
        log("remove: %r -> %d entries" % (removed, db["result"]["count"]))
        if not args.dry_run and removed:
            write_atomic(db_path, db, backup=not args.no_backup)
            if args.no_option_regen:
                if os.path.exists(opt_path):
                    os.remove(opt_path)
            else:
                write_atomic(opt_path, regen_options(db), backup=not args.no_backup)
        print(json.dumps({"action": "remove", "removed": removed,
                          "count": db["result"]["count"]}, ensure_ascii=False))
        return 0

    # ---- CREATE/UPDATE op: register -----------------------------------------
    params = None
    if args.profile:
        profile = load_json(args.profile)
    else:
        params = collect_params(args)
        if "VENDOR" not in params:
            ap.error("provide --profile (staged JSON), or --vendor / --set VENDOR=.. "
                     "(params mode)")
        # A pushed `account` selects the marker subdir: usrMaterial/<account>/<name>.json.
        if params.get("ACCOUNT"):
            args.account = params["ACCOUNT"]
        profile = synth_profile(params)
    notes = parse_notes(profile)
    vendor, ftype, name, fid = derive_identity(profile, notes)
    kv = build_kvparam(profile)
    nozzle = flatten(profile.get("nozzle_diameter")) or DEFAULT_NOZZLE

    db = load_json(db_path)

    idx, keep_id, ob = -1, None, {}
    old_np = {}
    if params is not None:
        # Params mode = PARTIAL upsert (field-contract rule 1): on a match, any
        # param absent from the request leaves the stored value untouched --
        # including the synth defaults, which apply only to a fresh insert.
        idx, keep_id = find_match(db, fid, name)
        if idx >= 0:
            old = db["result"]["list"][idx]
            ob = old.get("base", {})
            old_np = {n: dict(d) for n, d in (old.get("nozzleParam") or {}).items()}
            if "NAME" not in params:        # absent name = keep, not rename
                name = ob.get("name") or name
            if "TYPE" not in params:
                ftype = ob.get("meterialType") or ftype
            if "NOZZLE" not in params:
                oz = old.get("nozzleDiameter")
                nozzle = (oz[0] if isinstance(oz, list) and oz else oz) or nozzle
            kv = dict(old.get("kvParam") or {})
            kv.update(provided_kv_fields(params))

    # Per-nozzle split: '<slicer_key>@<nozzle>' keys are calibration values bound
    # to ONE nozzle of a multi-nozzle material (pressure advance, flow). They go
    # to nozzleParam[<nozzle>], not flat kvParam, so a single row carries every
    # nozzle's calibration.
    kv, nozzleparam = split_nozzle_params(kv)
    # Partial-upsert merge, per nozzle: re-syncing one nozzle updates that bucket
    # and leaves the other nozzles untouched (field-contract rule 1, per nozzle).
    if old_np:
        for n, d in nozzleparam.items():
            old_np.setdefault(n, {}).update(d)
        nozzleparam = old_np

    base = build_base(profile, kv, vendor, ftype, name, fid)
    if idx >= 0:
        # preserve untouched base-direct fields (no kvParam equivalent)
        for canon, bf in BASE_PARAM_MAP.items():
            if canon not in params:
                base[bf] = ob.get(bf, base[bf])

    # stickiness marker: persist the source profile and point userMaterial at it
    # (the cloud merge re-injects entries whose userMaterial path is non-empty).
    acct_dir = os.path.join(usr_dir, args.account)
    safe = "".join(c if (c.isalnum() or c in "-_.") else "_" for c in name)
    marker_path = os.path.join(acct_dir, safe + ".json")

    # nozzleDiameter = the sorted set of nozzles that carry calibration; for a
    # plain (pre-per-nozzle) registration it stays the single declared nozzle.
    nozzle_dia = sorted(nozzleparam) if nozzleparam else [nozzle]
    entry = {
        "engineVersion": ENGINE_VERSION,
        "printerIntName": PRINTER_INT_NAME,
        "nozzleDiameter": nozzle_dia,
        "kvParam": kv,
        "nozzleParam": nozzleparam,
        "base": base,
        "userMaterial": marker_path,
    }

    if params is not None and idx >= 0:
        # partial-merge update in place; id immutability via keep_id
        entry["base"]["id"] = keep_id
        db["result"]["list"][idx] = entry
        db["result"]["count"] = len(db["result"]["list"])
        action, canonical_id = "update", keep_id
    else:
        # staged mode (full replace) or params-mode insert: upsert owns id
        # resolution and returns the canonical id the caller reconciles against.
        action, canonical_id = upsert(db, entry)
    options = None if args.no_option_regen else regen_options(db)

    log("%s: brand=%r type=%r name=%r id=%r -> %d entries"
        % (action, vendor, ftype, name, canonical_id, db["result"]["count"]))

    if args.dry_run:
        log("dry-run: no files written")
        print(json.dumps({"action": action, "brand": vendor, "id": canonical_id,
                          "name": name, "count": db["result"]["count"]}))
        return 0

    if not os.path.isdir(acct_dir):
        os.makedirs(acct_dir, exist_ok=True)
    with open(marker_path, "w", encoding="utf-8") as f:
        json.dump(profile, f, ensure_ascii=False, indent=2)

    write_atomic(db_path, db, backup=not args.no_backup)
    if args.no_option_regen:
        if os.path.exists(opt_path):
            os.remove(opt_path)
            log("removed " + opt_path + " (display-server will regenerate)")
    else:
        write_atomic(opt_path, options, backup=not args.no_backup)

    print(json.dumps({"action": action, "brand": vendor, "id": canonical_id,
                      "name": name, "count": db["result"]["count"]}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
