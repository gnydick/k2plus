#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Offline test for register_material.py -- runs entirely on the dev box against a
snapshot of the live printer DB. NO printer writes, NO network.

Fixture DB: scratch/_verify_db.json (the current post-undo live state, 104
entries, brands Creality/Generic/eSUN/Polymaker, NO custom vendor).

Asserts the non-destructive contract:
  * a brand:"Foobar" row is created (the dropdown gains the vendor);
  * result.count == len(list);
  * a pre-existing official row is byte-identical afterward (nothing clobbered);
  * material_option.json gains Foobar -> {type: name};
  * re-running is idempotent (update in place, no duplicate);
  * base.id does not collide with / overwrite any official id.
"""
import json, os, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
HELPER = os.path.join(REPO, "local_sync", "printer", "register_material.py")
# Baseline DB: prefer a real live snapshot if present (richer), else the bundled
# self-contained fixture so the test runs on a fresh checkout. Override with
# REGMAT_TEST_DB=<path>.
FIXTURE = os.path.join(HERE, "fixtures", "material_database.sample.json")
_SNAP = os.path.join(REPO, "scratch", "_verify_db.json")
SNAPSHOT = os.environ.get("REGMAT_TEST_DB") or (_SNAP if os.path.exists(_SNAP) else FIXTURE)

FIXTURE_PROFILE = {
    "name": "Foobar Test PLA @Creality K2 Plus 0.4 nozzle",
    "filament_vendor": ["Foobar"],
    "filament_type": ["PLA"],
    "filament_notes": ['{"id":"90210","vendor":"Foobar","type":"PLA","name":"Foobar Test PLA @Creality K2 Plus 0.4 nozzle"}'],
    "inherits": "Generic PLA @Creality K2 Plus 0.6 nozzle",  # a base the printer can't resolve -- irrelevant locally
    "nozzle_temperature_range_low": ["190"],
    "nozzle_temperature_range_high": ["230"],
    "filament_density": ["1.24"],
    "filament_diameter": ["1.75"],
    "filament_cost": ["20"],
    "filament_flow_ratio": ["0.95"],
    "filament_max_volumetric_speed": ["21"],
    "default_filament_colour": ["#33CC00"],
}


def run(db_path, opt_path, usr_dir, profile_path):
    cmd = [sys.executable, HELPER, "--profile", profile_path,
           "--db", db_path, "--option", opt_path, "--usrmaterial-dir", usr_dir,
           "--no-backup"]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print("HELPER STDERR:\n" + r.stderr)
        raise SystemExit("helper failed (rc=%d)" % r.returncode)
    return json.loads(r.stdout.strip().splitlines()[-1]), r.stderr


def check(cond, msg):
    print(("  OK  " if cond else " FAIL ") + msg)
    if not cond:
        check.failed += 1
check.failed = 0


def main():
    if not os.path.exists(SNAPSHOT):
        raise SystemExit("missing snapshot: " + SNAPSHOT)
    sandbox = tempfile.mkdtemp(prefix="regmat_")
    try:
        db_path = os.path.join(sandbox, "material_database.json")
        opt_path = os.path.join(sandbox, "material_option.json")
        usr_dir = os.path.join(sandbox, "usrMaterial")
        prof_path = os.path.join(sandbox, "profile.json")
        shutil.copy2(SNAPSHOT, db_path)
        with open(prof_path, "w", encoding="utf-8") as f:
            json.dump(FIXTURE_PROFILE, f)

        before = json.load(open(db_path, encoding="utf-8"))
        n_before = len(before["result"]["list"])
        # pick a witness official row to prove non-destructiveness
        witness = next(e for e in before["result"]["list"]
                       if e["base"]["brand"] == "Creality")
        witness_name = witness["base"]["name"]
        witness_json = json.dumps(witness, sort_keys=True, ensure_ascii=False)
        official_ids = set(e["base"]["id"] for e in before["result"]["list"])

        print("\n# run 1 (add)")
        res1, _ = run(db_path, opt_path, usr_dir, prof_path)
        db1 = json.load(open(db_path, encoding="utf-8"))
        lst1 = db1["result"]["list"]
        new = [e for e in lst1 if e["base"]["name"] == FIXTURE_PROFILE["name"]]

        check(res1["action"] == "register", "action == register (insert)")
        check(len(lst1) == n_before + 1, "list grew by exactly 1 (%d -> %d)" % (n_before, len(lst1)))
        check(db1["result"]["count"] == len(lst1), "result.count == len(list) (%d)" % db1["result"]["count"])
        check(len(new) == 1, "exactly one Foobar Test PLA row")
        check(bool(new) and new[0]["base"]["brand"] == "Foobar", "new row base.brand == 'Foobar'")
        check(bool(new) and new[0]["base"]["meterialType"] == "PLA", "new row meterialType == 'PLA'")
        check(bool(new) and new[0]["base"]["minTemp"] == 190 and new[0]["base"]["maxTemp"] == 230,
              "temps parsed (min 190 / max 230)")
        check(bool(new) and new[0].get("userMaterial", "").endswith(".json"),
              "userMaterial stickiness marker set")
        check(bool(new) and new[0]["base"]["id"] not in official_ids,
              "new base.id does NOT collide with an official id (got %r)" % (new and new[0]["base"]["id"]))

        # non-destructive: witness official row byte-identical
        w_after = next(e for e in lst1 if e["base"]["name"] == witness_name)
        check(json.dumps(w_after, sort_keys=True, ensure_ascii=False) == witness_json,
              "witness official row unchanged (non-destructive)")
        # all original names still present
        names_before = set(e["base"]["name"] for e in before["result"]["list"])
        names_after = set(e["base"]["name"] for e in lst1)
        check(names_before.issubset(names_after), "all original entries preserved")

        # option cache
        opt = json.load(open(opt_path, encoding="utf-8"))
        check("Foobar" in opt, "material_option.json has 'Foobar' brand key")
        check(opt.get("Foobar", {}).get("PLA", "") == FIXTURE_PROFILE["name"],
              "option cache Foobar->PLA == preset name")
        check("Creality" in opt and "Polymaker" in opt, "official brands retained in option cache")

        print("\n# run 2 (idempotent update)")
        res2, _ = run(db_path, opt_path, usr_dir, prof_path)
        db2 = json.load(open(db_path, encoding="utf-8"))
        lst2 = db2["result"]["list"]
        dup = [e for e in lst2 if e["base"]["name"] == FIXTURE_PROFILE["name"]]
        check(res2["action"] == "update", "second run action == update")
        check(len(lst2) == len(lst1), "no duplicate created on re-run (%d)" % len(lst2))
        check(len(dup) == 1, "still exactly one Foobar row after re-run")

        print("\n# run 3 (params mode: VENDOR/TYPE, no --profile)")
        cmd = [sys.executable, HELPER, "--db", db_path, "--option", opt_path,
               "--usrmaterial-dir", usr_dir, "--no-backup",
               "--vendor", "SUNLU", "--type", "PETG", "--mintemp", "230", "--maxtemp", "250"]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            print("HELPER STDERR:\n" + r.stderr)
            raise SystemExit("params-mode helper failed (rc=%d)" % r.returncode)
        res3 = json.loads(r.stdout.strip().splitlines()[-1])
        db3 = json.load(open(db_path, encoding="utf-8"))
        auto_name = "SUNLU PETG @Creality K2 Plus 0.4 nozzle"
        sun = [e for e in db3["result"]["list"] if e["base"]["brand"] == "SUNLU"]
        opt3 = json.load(open(opt_path, encoding="utf-8"))
        check(res3["action"] == "register", "params-mode action == register")
        check(any(e["base"]["name"] == auto_name for e in sun),
              "params-mode auto-built name == '%s'" % auto_name)
        check(any(e["base"]["meterialType"] == "PETG" and e["base"]["minTemp"] == 230
                  and e["base"]["maxTemp"] == 250 for e in sun),
              "params-mode SUNLU row well-formed (type + temps)")
        check(opt3.get("SUNLU", {}).get("PETG", "") == auto_name,
              "option cache SUNLU->PETG == auto-name")

        print("\n# run 4 (full param surface: --set temps/physical/flags/base-only)")
        cmd = [sys.executable, HELPER, "--db", db_path, "--option", opt_path,
               "--usrmaterial-dir", usr_dir, "--no-backup",
               "--vendor", "Hatchbox", "--type", "ABS", "--id", "77001",
               "--mintemp", "240", "--maxtemp", "270",
               "--set", "NOZZLETEMP=255", "--set", "NOZZLETEMP1=260",
               "--set", "BEDTEMP=100", "--set", "CHAMBERTEMP=50",
               "--set", "FLOW=0.92", "--set", "MAXSPEED=16",
               "--set", "SHRINK=2", "--set", "COST=25", "--set", "SOFTENINGTEMP=105",
               "--set", "DRYTEMP=70", "--set", "DRYTIME=240"]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            print("HELPER STDERR:\n" + r.stderr)
            raise SystemExit("full-params helper failed (rc=%d)" % r.returncode)
        db4 = json.load(open(db_path, encoding="utf-8"))
        hb = next((e for e in db4["result"]["list"] if e["base"]["brand"] == "Hatchbox"), None)
        check(hb is not None, "Hatchbox row created")
        kv = hb["kvParam"] if hb else {}
        b = hb["base"] if hb else {}
        check(kv.get("nozzle_temperature") == "255"
              and kv.get("nozzle_temperature_initial_layer") == "260",
              "NOZZLETEMP / NOZZLETEMP1 -> kvParam")
        check(kv.get("hot_plate_temp") == "100", "BEDTEMP -> hot_plate_temp")
        check(kv.get("chamber_temperature") == "50", "CHAMBERTEMP -> chamber_temperature")
        check(kv.get("filament_flow_ratio") == "0.92"
              and kv.get("filament_max_volumetric_speed") == "16", "FLOW / MAXSPEED -> kvParam")
        check(b.get("minTemp") == 240 and b.get("maxTemp") == 270, "MIN/MAXTEMP -> base")
        check(b.get("softeningTemp") == 105 and b.get("shrinkageRate") == 2
              and b.get("costPerMeter") == 25, "SOFTENINGTEMP/SHRINK/COST -> base")
        check(b.get("dryingTemp") == 70 and b.get("dryingTime") == 240,
              "DRYTEMP/DRYTIME -> base (base-only params)")
        check(b.get("id") == "77001", "explicit ID honored (no collision)")
        check(b.get("meterialType") == "ABS", "TYPE -> base.meterialType")
        check("hot_plate_temp" in kv and "nozzle_diameter" not in kv,
              "kvParam clean (nozzle_diameter excluded, __base__ excluded)")

        base_cmd = [sys.executable, HELPER, "--db", db_path, "--option", opt_path,
                    "--usrmaterial-dir", usr_dir, "--no-backup"]

        print("\n# run 5 (READ op: --list)")
        r = subprocess.run(base_cmd[:-1] + ["--list"], capture_output=True, text=True)
        lst_out = json.loads(r.stdout.strip().splitlines()[-1])
        db5 = json.load(open(db_path, encoding="utf-8"))
        check(r.returncode == 0, "--list rc == 0")
        check(lst_out["count"] == len(db5["result"]["list"]), "--list count matches DB")
        check(any(m["brand"] == "Hatchbox" for m in lst_out["materials"]), "--list includes Hatchbox")
        check(any(m["name"] == FIXTURE_PROFILE["name"] for m in lst_out["materials"]),
              "--list includes the Foobar row")

        print("\n# run 6 (DELETE op: --remove by ID)")
        before6 = len(db5["result"]["list"])
        r = subprocess.run(base_cmd + ["--remove", "--set", "ID=77001"], capture_output=True, text=True)
        rem6 = json.loads(r.stdout.strip().splitlines()[-1])
        db6 = json.load(open(db_path, encoding="utf-8"))
        opt6 = json.load(open(opt_path, encoding="utf-8"))
        check(rem6["action"] == "remove", "remove action == remove")
        check(any("Hatchbox" in n for n in rem6["removed"]), "removed the Hatchbox row by ID")
        check(len(db6["result"]["list"]) == before6 - 1, "DELETE-by-ID dropped exactly 1")
        check(not any(e["base"]["brand"] == "Hatchbox" for e in db6["result"]["list"]),
              "Hatchbox gone from DB")
        check("Hatchbox" not in opt6, "Hatchbox gone from option cache")

        print("\n# run 7 (DELETE is id-only: brand/name rejected, delete by id, idempotent)")
        sunlu_id = res3["id"]
        rj = subprocess.run(base_cmd + ["--remove", "--set", "BRAND=SUNLU"], capture_output=True, text=True)
        check(rj.returncode != 0, "remove without ID is rejected (delete is id-only)")
        r = subprocess.run(base_cmd + ["--remove", "--set", "ID=%s" % sunlu_id], capture_output=True, text=True)
        db7 = json.load(open(db_path, encoding="utf-8"))
        check(not any(e["base"]["brand"] == "SUNLU" for e in db7["result"]["list"]),
              "SUNLU PETG removed by id")
        r2 = subprocess.run(base_cmd + ["--remove", "--set", "ID=%s" % sunlu_id], capture_output=True, text=True)
        rem7b = json.loads(r2.stdout.strip().splitlines()[-1])
        check(rem7b["removed"] == [], "second remove (same id) finds nothing (idempotent)")
        check(any(e["base"]["brand"] == "Creality" for e in db7["result"]["list"]),
              "official rows intact after deletes")

        # --- run 8: two-tier-key upsert + id immutability (acceptance a-d) -----
        def reg(**kv):
            """Register via params mode; return the parsed JSON response."""
            cmd = list(base_cmd)
            for k, v in kv.items():
                cmd += ["--set", "%s=%s" % (k.upper(), v)]
            r = subprocess.run(cmd, capture_output=True, text=True)
            return json.loads(r.stdout.strip().splitlines()[-1])

        def rows(pred):
            db = json.load(open(db_path, encoding="utf-8"))
            return [e for e in db["result"]["list"] if pred(e)]

        print("\n# run 8a (name-only twice -> one row, stable minted id)")
        a1 = reg(VENDOR="AcmeA", TYPE="PLA", NAME="Acme A1")
        a2 = reg(VENDOR="AcmeA", TYPE="PLA", NAME="Acme A1")
        check(a1["id"] and a1["id"] == a2["id"], "(a) same id in both responses")
        check(a1["action"] == "register" and a2["action"] == "update",
              "(a) first inserts, second updates")
        check(len(rows(lambda e: e["base"]["name"] == "Acme A1")) == 1,
              "(a) exactly one row")

        print("\n# run 8b (known id + new name -> rename, id immutable)")
        reg(VENDOR="AcmeB", TYPE="PLA", NAME="Bee One", ID="K1234")
        b = reg(VENDOR="AcmeB", TYPE="PLA", NAME="Bee Two", ID="K1234")
        check(b["id"] == "K1234" and b["action"] == "update",
              "(b) id-match -> update, id stays K1234")
        krows = rows(lambda e: e["base"]["id"] == "K1234")
        check(len(krows) == 1 and krows[0]["base"]["name"] == "Bee Two",
              "(b) row renamed to 'Bee Two', still one K1234 row")
        check(not rows(lambda e: e["base"]["name"] == "Bee One"),
              "(b) old name gone (renamed, not duplicated)")

        print("\n# run 8c (unknown id + name match -> existing id wins)")
        reg(VENDOR="AcmeC", TYPE="PLA", NAME="Cee One", ID="U0007")
        c = reg(VENDOR="AcmeC", TYPE="PETG", NAME="Cee One", ID="P0042")
        check(c["id"] == "U0007" and c["action"] == "update",
              "(c) name-match keeps existing id U0007 (P0042 ignored)")
        check(not rows(lambda e: e["base"]["id"] == "P0042"), "(c) P0042 absent")
        crows = rows(lambda e: e["base"]["name"] == "Cee One")
        check(len(crows) == 1 and crows[0]["base"]["id"] == "U0007",
              "(c) one row, id still U0007")

        print("\n# run 8d (unknown id + unknown name -> insert with explicit id)")
        d = reg(VENDOR="AcmeD", TYPE="PLA", NAME="Dee One", ID="Z0009")
        check(d["id"] == "Z0009" and d["action"] == "register",
              "(d) inserted with the explicit id Z0009")
        check(bool(rows(lambda e: e["base"]["id"] == "Z0009"
                        and e["base"]["name"] == "Dee One")),
              "(d) Z0009 / 'Dee One' row present")

        print("\n# run 9 (META op: --openapi spec is valid + complete)")
        r = subprocess.run(base_cmd + ["--openapi"], capture_output=True, text=True)
        check(r.returncode == 0, "--openapi rc == 0")
        spec = json.loads(r.stdout.strip().splitlines()[-1])
        check(spec.get("openapi", "").startswith("3."), "openapi 3.x document")
        post = spec["paths"]["/server/material"]["post"]["parameters"]
        names = [p["name"] for p in post]
        req = [p["name"] for p in post if p.get("required")]
        check(req == ["vendor"], "vendor is the only required POST field")
        check("color" in names and "weightpermeter" in names and "flow" in names,
              "full param surface exposed (kv + base fields)")
        check(next(p for p in post if p["name"] == "mintemp")["schema"]["type"]
              == "integer", "mintemp typed as integer")
        for pth, ops in spec["paths"].items():
            for m, op in ops.items():
                check("responses" in op, "%s %s has responses" % (m.upper(), pth))

        print("\n# run 10 (field contract: partial upsert, extension passthrough, full pull)")
        # seed a row with temps + flow + drytemp
        s = reg(VENDOR="CtrCo", TYPE="PETG", NAME="Ctr One", ID="C7001",
                MINTEMP="220", MAXTEMP="260", FLOW="0.93", DRYTEMP="65")
        # partial update: density + one extension param ONLY -> everything else kept
        u = reg(VENDOR="CtrCo", ID="C7001", DENSITY="1.27", FILAMENT_TEMP_TYPE="2")
        check(u["action"] == "update" and u["id"] == "C7001",
              "partial update hit the row by id")
        check(u["name"] == "Ctr One", "absent NAME -> kept (no accidental rename)")
        row = rows(lambda e: e["base"]["id"] == "C7001")[0]
        kv, b = row["kvParam"], row["base"]
        check(kv.get("filament_flow_ratio") == "0.93", "absent flow untouched")
        check(kv.get("nozzle_temperature_range_low") == "220"
              and b.get("minTemp") == 220, "absent mintemp untouched (not reset to default)")
        check(kv.get("filament_density") == "1.27", "provided density updated")
        check(b.get("dryingTemp") == 65, "absent base-direct drytemp preserved")
        check(kv.get("filament_temp_type") == "2",
              "extension param stored verbatim under its own kvParam key")
        check(b.get("meterialType") == "PETG" and b.get("type") == "PETG",
              "absent TYPE kept; base.type mirrors meterialType (contract pull)")
        # full pull shape
        r = subprocess.run(base_cmd + ["--list", "--full"], capture_output=True, text=True)
        full = json.loads(r.stdout.strip().splitlines()[-1])["materials"]
        c = [m for m in full if m.get("base", {}).get("id") == "C7001"][0]
        check("kvParam" in c and "base" in c and "nozzleDiameter" in c,
              "--full returns complete entries (base + kvParam + nozzle)")
        check(c["base"].get("colors") == [] and
              "default_filament_colour" not in c["kvParam"],
              "no colour param -> colour stays EMPTY (no invented white)")
        r = subprocess.run(base_cmd + ["--list"], capture_output=True, text=True)
        compact = json.loads(r.stdout.strip().splitlines()[-1])["materials"]
        check("kvParam" not in compact[0], "plain --list stays compact (gcode console)")

        print("\n# run 11 (per-nozzle calibration: nozzleParam buckets, merge, no clobber)")
        # nozzle 0.2 with PA + flow, as one material
        subprocess.run(base_cmd + [
            "--vendor", "NozCo", "--type", "PLA", "--name", "Noz One", "--id", "N7001",
            "--set", "pressure_advance@0.2=0.05", "--set", "enable_pressure_advance@0.2=1",
            "--set", "filament_flow_ratio@0.2=0.95"], capture_output=True, text=True)
        # nozzle 0.4 in a SEPARATE partial upsert -> must MERGE, not clobber 0.2
        subprocess.run(base_cmd + [
            "--vendor", "NozCo", "--id", "N7001",
            "--set", "pressure_advance@0.4=0.03", "--set", "filament_flow_ratio@0.4=0.98"],
            capture_output=True, text=True)
        nrow = next((e for e in json.load(open(db_path, encoding="utf-8"))["result"]["list"]
                     if e["base"]["id"] == "N7001"), None)
        np_ = nrow.get("nozzleParam", {}) if nrow else {}
        check(nrow is not None and len(rows(lambda e: e["base"]["id"] == "N7001")) == 1,
              "per-nozzle: ONE material row for both nozzles")
        check(set(np_.keys()) == {"0.2", "0.4"}, "nozzleParam has both 0.2 and 0.4 buckets")
        check(np_.get("0.2", {}).get("pressure_advance") == "0.05"
              and np_["0.2"].get("enable_pressure_advance") == "1"
              and np_["0.2"].get("filament_flow_ratio") == "0.95",
              "0.2 bucket intact after 0.4 sync (merge, no clobber)")
        check(np_.get("0.4", {}).get("pressure_advance") == "0.03"
              and np_["0.4"].get("filament_flow_ratio") == "0.98", "0.4 bucket stored")
        check(nrow and nrow.get("nozzleDiameter") == ["0.2", "0.4"],
              "nozzleDiameter == sorted nozzle set")
        check(nrow and all("@" not in k for k in (nrow.get("kvParam") or {})),
              "flat kvParam carries no '@' keys (all per-nozzle routed out)")
        r = subprocess.run(base_cmd + ["--list", "--full"], capture_output=True, text=True)
        cn = next(m for m in json.loads(r.stdout.strip().splitlines()[-1])["materials"]
                  if m.get("base", {}).get("id") == "N7001")
        check("nozzleParam" in cn
              and cn["nozzleParam"].get("0.2", {}).get("pressure_advance") == "0.05",
              "--full pull exposes nozzleParam")

        print("\n# run 12 (account param -> usrMaterial/<userId>/ marker; device-status echo)")
        acct = "8126056116"
        reg(VENDOR="DevCo", TYPE="PLA", NAME="Dev One", ID="D9001", ACCOUNT=acct)
        drow = rows(lambda e: e["base"]["id"] == "D9001")[0]
        um = drow.get("userMaterial", "")
        check(("/usrMaterial/%s/" % acct) in um.replace("\\", "/"),
              "ACCOUNT param routes marker to usrMaterial/<userId>/ (got %r)" % um)
        check(um.replace("\\", "/").endswith("/Dev_One.json"),
              "marker is usrMaterial/<userId>/<name>.json")
        # absent ACCOUNT still defaults to usrMaterial/local/
        reg(VENDOR="LocCo", TYPE="PLA", NAME="Loc One", ID="L9001")
        lrow = rows(lambda e: e["base"]["id"] == "L9001")[0]
        check("/usrMaterial/local/" in lrow.get("userMaterial", "").replace("\\", "/"),
              "no ACCOUNT -> marker stays under usrMaterial/local/")
        # craft a device-status (material_box_info.json) and enrich it
        box_info = {
            "rackMaterial": {"filamentId": "0D9001", "name": "Dev One", "brand": "DevCo"},
            "Material": {"info": [
                {"boxID": "T1", "filament": "A", "list": [
                    {"materialId": "A", "filamentId": "0D9001", "name": "Dev One"},
                    {"materialId": "B", "filamentId": "0ZZZZZ", "name": "Unknown Spool"},
                    {"materialId": "C"},  # empty lane (no filamentId)
                ]},
            ]},
        }
        bi_path = os.path.join(sandbox, "material_box_info.json")
        with open(bi_path, "w", encoding="utf-8") as f:
            json.dump(box_info, f)
        r = subprocess.run(base_cmd + ["--device-status", "--box-info", bi_path],
                           capture_output=True, text=True)
        check(r.returncode == 0, "--device-status rc == 0")
        out = json.loads(r.stdout.strip().splitlines()[-1])
        t1 = out["Material"]["info"][0]["list"]
        check(t1[0].get("userMaterial") == um,
              "loaded slot A echoes its userMaterial marker (filamentId 0D9001 -> base.id D9001)")
        check(t1[1].get("userMaterial") == "",
              "unknown-id slot B -> empty userMaterial (no DB match)")
        check("userMaterial" not in t1[2],
              "empty lane (no filamentId) is left un-annotated")
        check(out["rackMaterial"].get("userMaterial") == um,
              "rackMaterial (external holder) annotated too")

        print("\n# run 12b (shared-id disambiguation: exact (id,name) wins over sibling)")
        # Hand-built DB: two rows share base.id 'S9001'; only one carries a marker.
        mini_db = os.path.join(sandbox, "mini_db.json")
        with open(mini_db, "w", encoding="utf-8") as f:
            json.dump({"result": {"count": 2, "list": [
                {"base": {"id": "S9001", "name": "Shared A"},
                 "userMaterial": "/x/usrMaterial/u1/Shared_A.json"},
                {"base": {"id": "S9001", "name": "Shared B"}, "userMaterial": ""},
            ]}}, f)
        mini_bi = os.path.join(sandbox, "mini_bi.json")
        with open(mini_bi, "w", encoding="utf-8") as f:
            json.dump({"Material": {"info": [{"boxID": "T1", "list": [
                {"materialId": "A", "filamentId": "0S9001", "name": "Shared A"},
                {"materialId": "B", "filamentId": "0S9001", "name": "Shared B"},
            ]}]}}, f)
        r = subprocess.run([sys.executable, HELPER, "--device-status",
                            "--box-info", mini_bi, "--db", mini_db],
                           capture_output=True, text=True)
        ms = json.loads(r.stdout.strip().splitlines()[-1])["Material"]["info"][0]["list"]
        check(ms[0].get("userMaterial") == "/x/usrMaterial/u1/Shared_A.json",
              "shared-id slot A -> its own marker")
        check(ms[1].get("userMaterial") == "",
              "shared-id slot B -> empty (exact match wins; no sibling-marker bleed)")

        print("\n# run 13 (device-status path in the OpenAPI spec)")
        r = subprocess.run(base_cmd + ["--openapi"], capture_output=True, text=True)
        spec13 = json.loads(r.stdout.strip().splitlines()[-1])
        check("/server/material/device" in spec13["paths"],
              "/server/material/device documented in the spec")
        check("account" in [p["name"] for p in
                            spec13["paths"]["/server/material"]["post"]["parameters"]],
              "account param documented on POST")

        print("\nRESULT:", "PASS" if check.failed == 0 else ("FAIL (%d)" % check.failed))
        return 1 if check.failed else 0
    finally:
        shutil.rmtree(sandbox, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
