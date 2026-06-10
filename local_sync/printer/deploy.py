#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
k2plus-filament-sync -- PC-side installer/updater. Run this from your computer to
push the mod to the printer over the network and install it. Re-run any time to
UPDATE. Cross-platform; needs only Python 3 + paramiko (`pip install paramiko`).

    python deploy.py --printer-ip 192.168.0.130
    python deploy.py --printer-ip 192.168.0.130 --uninstall

Defaults: user `root`, password `creality_2024` (the K2 Plus stock SSH login).
Transport: files stream over an SSH exec channel (`cat >`) because the K2's
dropbear has no SFTP. WRITES to the printer (overlay + Klipper config); after a
fresh install you must do a ONE-TIME firmware restart FROM THE PRINTER SCREEN.
"""
import argparse
import os
import sys

try:
    import paramiko
except ImportError:
    sys.exit("paramiko is required: pip install paramiko")

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = "/tmp/k2_fsync_stage"
PAYLOAD = ["register_material.py", "gcode_shell_command.py",
           "register_material.cfg", "install.sh"]


def _default_password():
    # end users: stock password. (devs: SSHPASS env or a local creds file.)
    pw = os.environ.get("SSHPASS")
    if pw:
        return pw
    for p in (os.path.join(HERE, "..", "..", "scratch", ".ssh_pw"),):
        if os.path.exists(p):
            return open(p).read().strip()
    return "creality_2024"


def connect(host, user, pw):
    cli = paramiko.SSHClient()
    cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    cli.connect(host, username=user, password=pw, timeout=15,
                look_for_keys=False, allow_agent=False)
    return cli


def run(cli, cmd):
    ch = cli.get_transport().open_session()
    ch.exec_command(cmd)
    out = ch.makefile("rb").read().decode("utf-8", "replace")
    err = ch.makefile_stderr("rb").read().decode("utf-8", "replace")
    return ch.recv_exit_status(), out, err


def put(cli, local_path, remote_path):
    data = open(local_path, "rb").read()
    ch = cli.get_transport().open_session()
    ch.exec_command("sh -c 'cat > %s'" % remote_path)
    ch.sendall(data)
    ch.shutdown_write()
    if ch.recv_exit_status() != 0:
        raise SystemExit("failed to upload %s" % remote_path)


def main():
    ap = argparse.ArgumentParser(description="Install/update the K2 Plus local "
                                 "filament-sync mod over the network.")
    ap.add_argument("--printer-ip", "--host", dest="host",
                    default=os.environ.get("K2_HOST"),
                    help="printer IP address or hostname (required)")
    ap.add_argument("--user", default=os.environ.get("K2_USER", "root"),
                    help="SSH user (default root)")
    ap.add_argument("--password", default=None,
                    help="SSH password (default creality_2024)")
    ap.add_argument("--uninstall", action="store_true",
                    help="remove the mod instead of installing")
    args = ap.parse_args()

    host = args.host
    if not host:
        ap.error("--printer-ip is required (e.g. --printer-ip 192.168.0.130)")
    pw = args.password or _default_password()

    print("[k2-fsync] connecting to %s@%s ..." % (args.user, host))
    cli = connect(host, args.user, pw)

    run(cli, "mkdir -p %s" % STAGE)
    for f in PAYLOAD:
        src = os.path.join(HERE, f)
        if not os.path.exists(src):
            raise SystemExit("missing payload file: " + src)
        put(cli, src, "%s/%s" % (STAGE, f))
    # Optional extras living outside printer/ (present in the dev tree and in the
    # release tarball; install.sh skips whatever is absent):
    #   material_api.py  -- Moonraker REST component
    #   rapidoc-min.js   -- vendored docs UI (offline Swagger)
    #   VERSION          -- installer banner
    for rel, name in ((("..", "moonraker", "material_api.py"), "material_api.py"),
                      (("..", "moonraker", "vendor", "rapidoc-min.js"), "rapidoc-min.js"),
                      (("..", "VERSION"), "VERSION"),
                      (("VERSION",), "VERSION"),
                      (("material_api.py",), "material_api.py"),
                      (("rapidoc-min.js",), "rapidoc-min.js")):
        src = os.path.join(HERE, *rel)
        if os.path.exists(src):
            put(cli, src, "%s/%s" % (STAGE, name))
    print("[k2-fsync] payload staged.")

    sub = "uninstall" if args.uninstall else ""
    rc, out, err = run(cli, "sh %s/install.sh %s" % (STAGE, sub))
    sys.stdout.write(out)
    if err.strip():
        sys.stderr.write(err)
    run(cli, "rm -rf %s" % STAGE)
    cli.close()
    if rc != 0:
        raise SystemExit("[k2-fsync] install.sh failed (rc=%d)" % rc)

    if not args.uninstall:
        print("\n[k2-fsync] NEXT: firmware-restart FROM THE PRINTER SCREEN once, to load")
        print("           the macro. (Skip on later updates -- only needed when the")
        print("           extra/macro changes.) Then register filaments with gcode:")
        print("             REGISTER_MATERIAL VENDOR=SUNLU TYPE=PETG MINTEMP=230 MAXTEMP=250")
    print("[k2-fsync] done.")


if __name__ == "__main__":
    main()
