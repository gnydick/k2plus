#!/usr/bin/env python3
"""Characterize the K2 Plus material-database JSON schema without dumping it whole.

Evidence generator for the filament-sync RE. Run:
    py -3 scratch/filament_sync_schema_probe.py > evidence/<date>_material_db_schema.log

Reports, per DB file: top-level shape, list length, the `base` key set, the
`kvParam` key set (count + sample), the distinct brands (the *vendor list*), and
the distinct material types. The vendor list is the crux of the user's goal:
"update just what filament vendors there are in the printer".
"""
import json, os, sys, collections

ROOT = os.path.join(os.path.dirname(__file__), "..",
                    "rootfs", "etc", "sysConfig", "defData", "material")
FILES = [
    "material_database.json",          # generic/default
    "F008_material_database.json",     # K2 Plus (per TARGETS active profile)
]

def load(path):
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)

def keyset(dicts):
    """Union and intersection of keys across a list of dicts."""
    union, inter = set(), None
    for d in dicts:
        if not isinstance(d, dict):
            continue
        ks = set(d.keys())
        union |= ks
        inter = ks if inter is None else (inter & ks)
    return union, (inter or set())

def main():
    for fn in FILES:
        path = os.path.normpath(os.path.join(ROOT, fn))
        print("=" * 78)
        print("FILE:", path, "(%d bytes)" % os.path.getsize(path))
        try:
            doc = load(path)
        except Exception as e:
            print("  !! load failed:", e); continue

        print("top-level type:", type(doc).__name__)
        if isinstance(doc, dict):
            print("top-level keys:", sorted(doc.keys()))
            # envelope: {code,msg,result:{list:[...]}}
            result = doc.get("result", doc)
            lst = result.get("list") if isinstance(result, dict) else None
        else:
            lst = doc if isinstance(doc, list) else None

        if not isinstance(lst, list):
            print("  (no result.list array found; top-level not a list either)")
            continue

        print("list length:", len(lst))
        if not lst:
            continue

        # entry-level keys
        u, i = keyset(lst)
        print("entry keys (union):", sorted(u))
        print("entry keys (in ALL):", sorted(i))

        # base sub-object
        bases = [e.get("base") for e in lst if isinstance(e.get("base"), dict)]
        if bases:
            bu, bi = keyset(bases)
            print("base keys (union):", sorted(bu))
            print("sample base[0]:", json.dumps(bases[0], ensure_ascii=False))

        # kvParam sub-object (the full slicer profile)
        kvs = [e.get("kvParam") for e in lst if isinstance(e.get("kvParam"), dict)]
        if kvs:
            ku, ki = keyset(kvs)
            print("kvParam key count (union):", len(ku))
            print("kvParam keys (sorted):", sorted(ku))
            # surface the vendor-relevant keys explicitly
            vend = [k for k in ku if "vendor" in k.lower() or "brand" in k.lower()]
            print("kvParam vendor/brand keys:", sorted(vend))

        # THE VENDOR LIST: distinct brands and how they are represented
        def grab(e, *path):
            cur = e
            for p in path:
                if isinstance(cur, dict):
                    cur = cur.get(p)
                else:
                    return None
            return cur
        base_brand = collections.Counter(
            grab(e, "base", "brand") for e in lst)
        kv_vendor = collections.Counter(
            grab(e, "kvParam", "filament_vendor") for e in lst)
        print("--- VENDOR LIST via base.brand (%d distinct) ---" % len(base_brand))
        for v, n in base_brand.most_common():
            print("   %4d  %r" % (n, v))
        print("--- VENDOR LIST via kvParam.filament_vendor (%d distinct) ---" % len(kv_vendor))
        for v, n in kv_vendor.most_common():
            print("   %4d  %r" % (n, v))

        # material types and id pattern
        mtypes = collections.Counter(grab(e, "base", "meterialType") for e in lst)
        print("--- material types (%d distinct) ---" % len(mtypes))
        for v, n in mtypes.most_common():
            print("   %4d  %r" % (n, v))
        ids = [grab(e, "base", "id") for e in lst][:8]
        print("sample base.id values:", ids)
        printers = collections.Counter(e.get("printerIntName") for e in lst)
        print("printerIntName values:", dict(printers))

if __name__ == "__main__":
    main()
