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
            "filament_id", "version", "is_custom_defined", "filament_settings_id"}
    kv = {}
    for k, v in profile.items():
        if k in skip:
            continue
        kv[k] = flatten(v)
    return kv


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
    colour = kv.get("default_filament_colour") or "#FFFFFF"
    base = {
        "id": fid,  # finalized later (uniqueness)
        "brand": vendor,            # <<< THE FIX: custom vendor becomes the brand
        "name": name,
        "meterialType": ftype,      # sic -- OEM spelling
        "colors": [colour],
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
    return base


# --------------------------------------------------------------------------- #
# catalog upsert
# --------------------------------------------------------------------------- #
def existing_ids(db):
    return set(e.get("base", {}).get("id", "") for e in db["result"]["list"])


def finalize_id(db, entry):
    """Keep the desired id if it is free OR already belongs to *our* same-named
    entry; otherwise mint a collision-free local id (U#### namespace) so we never
    shadow an official row."""
    name = entry["base"]["name"]
    desired = entry["base"]["id"]
    for e in db["result"]["list"]:
        if e.get("base", {}).get("name") == name:
            # re-registration of the same preset -> reuse its current id
            return e["base"].get("id", desired) or desired
    ids = existing_ids(db)
    if desired and desired not in ids:
        return desired
    n = 1
    while ("U%04d" % n) in ids:
        n += 1
    return "U%04d" % n


def upsert(db, entry):
    """Replace the entry with the same base.name (our own prior registration),
    else append. Returns ('update'|'add')."""
    lst = db["result"]["list"]
    name = entry["base"]["name"]
    for i, e in enumerate(lst):
        if e.get("base", {}).get("name") == name:
            lst[i] = entry
            db["result"]["count"] = len(lst)
            return "update"
    lst.append(entry)
    db["result"]["count"] = len(lst)
    return "add"


def synth_profile(args):
    """Build a minimal slicer-style profile from params-mode CLI args, for
    single-line `REGISTER_MATERIAL VENDOR=.. TYPE=..` gcode registration. Klipper
    gcode params cannot contain spaces, so vendor/type arrive as space-free tokens
    and the (spaced) display name is auto-built here rather than passed via gcode."""
    vendor = args.vendor
    ftype = args.ftype or "PLA"
    nozzle = args.nozzle or DEFAULT_NOZZLE
    name = args.name or ("%s %s @Creality K2 Plus %s nozzle" % (vendor, ftype, nozzle))
    prof = {
        "name": name,
        "filament_vendor": [vendor],
        "filament_type": [ftype],
        "nozzle_diameter": [nozzle],
        "nozzle_temperature_range_low": [args.mintemp or "190"],
        "nozzle_temperature_range_high": [args.maxtemp or "240"],
        "filament_density": [args.density or "1.24"],
        "filament_diameter": [args.diameter or "1.75"],
        "default_filament_colour": [args.color or "#FFFFFF"],
    }
    if args.fid:
        prof["filament_notes"] = [json.dumps(
            {"id": args.fid, "vendor": vendor, "type": ftype, "name": name})]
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
    # params mode (single-line gcode registration; used when --profile is absent)
    ap.add_argument("--vendor", help="params mode: filament vendor/brand (no spaces)")
    ap.add_argument("--type", dest="ftype", help="params mode: material type (default PLA)")
    ap.add_argument("--name", help="params mode: display name (default "
                    "'<vendor> <type> @Creality K2 Plus <nozzle> nozzle')")
    ap.add_argument("--id", dest="fid", help="params mode: explicit base.id (else auto U####)")
    ap.add_argument("--mintemp")
    ap.add_argument("--maxtemp")
    ap.add_argument("--density")
    ap.add_argument("--diameter")
    ap.add_argument("--nozzle")
    ap.add_argument("--color")
    args = ap.parse_args(argv)

    db_path = args.db or os.path.join(args.box_dir, "material_database.json")
    opt_path = args.option or os.path.join(args.box_dir, "material_option.json")
    usr_dir = args.usrmaterial_dir or os.path.join(args.box_dir, "usrMaterial")

    if args.profile:
        profile = load_json(args.profile)
    elif args.vendor:
        profile = synth_profile(args)
    else:
        ap.error("provide --profile (staged JSON) or --vendor (params mode)")
    notes = parse_notes(profile)
    vendor, ftype, name, fid = derive_identity(profile, notes)
    kv = build_kvparam(profile)
    base = build_base(profile, kv, vendor, ftype, name, fid)
    nozzle = flatten(profile.get("nozzle_diameter")) or DEFAULT_NOZZLE

    # stickiness marker: persist the source profile and point userMaterial at it
    # (the cloud merge re-injects entries whose userMaterial path is non-empty).
    acct_dir = os.path.join(usr_dir, args.account)
    safe = "".join(c if (c.isalnum() or c in "-_.") else "_" for c in name)
    marker_path = os.path.join(acct_dir, safe + ".json")

    entry = {
        "engineVersion": ENGINE_VERSION,
        "printerIntName": PRINTER_INT_NAME,
        "nozzleDiameter": [nozzle],
        "kvParam": kv,
        "base": base,
        "userMaterial": marker_path,
    }

    db = load_json(db_path)
    entry["base"]["id"] = finalize_id(db, entry)
    action = upsert(db, entry)
    options = None if args.no_option_regen else regen_options(db)

    log("%s: brand=%r type=%r name=%r id=%r -> %d entries"
        % (action, vendor, ftype, name, entry["base"]["id"], db["result"]["count"]))

    if args.dry_run:
        log("dry-run: no files written")
        print(json.dumps({"action": action, "brand": vendor, "id": entry["base"]["id"],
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

    print(json.dumps({"action": action, "brand": vendor, "id": entry["base"]["id"],
                      "name": name, "count": db["result"]["count"]}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
