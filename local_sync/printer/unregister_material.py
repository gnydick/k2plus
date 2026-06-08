#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
unregister_material.py -- the inverse of REGISTER_MATERIAL: remove material(s)
from the K2 Plus local catalog. Run from your PC (same interface as deploy.py).

Removes rows by EXACT display name and/or by brand, NON-destructively (every
other entry is kept), backs up material_database.json + material_option.json on
the printer first, and regenerates the on-screen dropdown cache.

    python unregister_material.py --printer-ip 192.168.0.130 \
        --name "SUNLU PETG @Creality K2 Plus 0.4 nozzle"
    python unregister_material.py --printer-ip 192.168.0.130 --brand Foobar
    python unregister_material.py --printer-ip 192.168.0.130 --brand Foobar --dry-run

At least one --name or --brand is required (no accidental mass-delete). Needs
Python 3 + paramiko (pip install paramiko). WRITES to the printer.
"""
import argparse
import json
import os
import sys
import time

try:
    import paramiko
except ImportError:
    sys.exit("paramiko is required: pip install paramiko")

HERE = os.path.dirname(os.path.abspath(__file__))
BOX = "/mnt/UDISK/creality/userdata/box"
DB = BOX + "/material_database.json"
OPT = BOX + "/material_option.json"


def _default_password():
    pw = os.environ.get("SSHPASS")
    if pw:
        return pw
    p = os.path.join(HERE, "..", "..", "scratch", ".ssh_pw")
    if os.path.exists(p):
        return open(p).read().strip()
    return "creality_2024"


def regen_options(lst):
    """Rebuild { brand: { meterialType: "name\\nname..." } } from what remains."""
    o = {}
    for e in lst:
        b = e.get("base", {})
        brand = b.get("brand") or "Generic"
        mt = b.get("meterialType") or "PLA"
        nm = b.get("name") or ""
        if not nm:
            continue
        bucket = o.setdefault(brand, {})
        names = bucket.get(mt, "")
        ex = names.split("\n") if names else []
        if nm not in ex:
            ex.append(nm)
        bucket[mt] = "\n".join(ex)
    return o


def main():
    ap = argparse.ArgumentParser(description="Remove material(s) from the K2 Plus "
                                 "local catalog (inverse of REGISTER_MATERIAL).")
    ap.add_argument("--printer-ip", "--host", dest="host",
                    default=os.environ.get("K2_HOST"),
                    help="printer IP address or hostname (required)")
    ap.add_argument("--user", default=os.environ.get("K2_USER", "root"))
    ap.add_argument("--password", default=None, help="default creality_2024")
    ap.add_argument("--name", action="append", default=[],
                    help="exact base.name to remove (repeatable)")
    ap.add_argument("--brand", action="append", default=[],
                    help="remove ALL rows of this brand (repeatable)")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    if not args.host:
        ap.error("--printer-ip is required")
    if not args.name and not args.brand:
        ap.error("give at least one --name or --brand to remove")

    names = set(args.name)
    brands = set(args.brand)
    pw = args.password or _default_password()

    cli = paramiko.SSHClient()
    cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    cli.connect(args.host, username=args.user, password=pw, timeout=15,
                look_for_keys=False, allow_agent=False)

    def sh(cmd):
        ch = cli.get_transport().open_session()
        ch.exec_command(cmd)
        out = ch.makefile("rb").read()
        ch.recv_exit_status()
        return out

    def put(data, dst):
        ch = cli.get_transport().open_session()
        ch.exec_command("sh -c 'cat > %s'" % dst)
        ch.sendall(data)
        ch.shutdown_write()
        if ch.recv_exit_status() != 0:
            raise SystemExit("write failed: " + dst)

    db = json.loads(sh("sh -c 'cat %s'" % DB).decode("utf-8"))
    lst = db["result"]["list"]

    def hit(e):
        b = e.get("base", {})
        return b.get("name") in names or b.get("brand") in brands

    remove = [e for e in lst if hit(e)]
    kept = [e for e in lst if not hit(e)]

    print("matched to remove (%d):" % len(remove))
    for e in remove:
        b = e["base"]
        print("   %s | %s | %s" % (b.get("brand"), b.get("meterialType"), b.get("name")))
    print("entries: %d -> %d" % (len(lst), len(kept)))

    if not remove:
        print("nothing matched -- no changes.")
        cli.close()
        return
    if args.dry_run:
        print("dry-run: no changes written.")
        cli.close()
        return

    db["result"]["list"] = kept
    db["result"]["count"] = len(kept)
    opt = regen_options(kept)

    ts = time.strftime("%Y%m%d_%H%M%S")
    sh("cp %s %s.bak.%s" % (DB, DB, ts))
    sh("cp %s %s.bak.%s" % (OPT, OPT, ts))
    put(json.dumps(db, ensure_ascii=False, indent=2).encode("utf-8"), DB)
    put(json.dumps(opt, ensure_ascii=False, indent=2).encode("utf-8"), OPT)
    cli.close()
    print("removed %d row(s). backups: *.bak.%s" % (len(remove), ts))
    print("Reopen the material screen to refresh the dropdown.")


if __name__ == "__main__":
    main()
