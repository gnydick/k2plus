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

        check(res1["action"] == "add", "action == add")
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
        check(res3["action"] == "add", "params-mode action == add")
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

        print("\n# run 8 (explicit ID override: the caller's id wins on re-register)")
        ovr_base = base_cmd + ["--set", "VENDOR=OvrCo", "--set", "TYPE=PLA"]
        subprocess.run(ovr_base + ["--set", "ID=OV111"], capture_output=True, text=True)
        r = subprocess.run(ovr_base + ["--set", "ID=OV222"], capture_output=True, text=True)
        res8 = json.loads(r.stdout.strip().splitlines()[-1])
        db8 = json.load(open(db_path, encoding="utf-8"))
        ovr = [e for e in db8["result"]["list"] if e["base"]["brand"] == "OvrCo"]
        check(res8["action"] == "update", "re-register same name -> update")
        check(len(ovr) == 1 and ovr[0]["base"]["id"] == "OV222",
              "explicit ID override applied (OV111 -> OV222)")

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

        print("\nRESULT:", "PASS" if check.failed == 0 else ("FAIL (%d)" % check.failed))
        return 1 if check.failed else 0
    finally:
        shutil.rmtree(sandbox, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
