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

        print("\nRESULT:", "PASS" if check.failed == 0 else ("FAIL (%d)" % check.failed))
        return 1 if check.failed else 0
    finally:
        shutil.rmtree(sandbox, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
