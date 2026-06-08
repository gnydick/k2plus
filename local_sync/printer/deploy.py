#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
deploy.py -- push the local filament-sync printer-side files to the K2 Plus and
install them. APPROVAL-GATED: this WRITES to the printer (overlay + Klipper
config) and restarts Klipper. Do NOT run without explicit per-step approval.

Transport: dropbear on the K2 has no SFTP subsystem, so files are streamed over
an SSH exec channel (`cat > dest`) -- the same trick the read path uses in
reverse. Credentials from env (SSHPASS / K2_HOST / K2_USER), like ssh_ro.py.

    SSHPASS=$(cat scratch/.ssh_pw) K2_HOST=k2plus py -3 local_sync/printer/deploy.py
"""
import os
import sys

import paramiko

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = "/tmp/local_sync_stage"
FILES = ["register_material.py", "gcode_shell_command.py",
         "register_material.cfg", "install.sh"]

HOST = os.environ.get("K2_HOST", "k2plus")
USER = os.environ.get("K2_USER", "root")


def _password():
    pw = os.environ.get("SSHPASS")
    if pw:
        return pw
    for p in ("scratch/.ssh_pw",
              os.path.join(HERE, "..", "..", "scratch", ".ssh_pw")):
        if os.path.exists(p):
            return open(p).read().strip()
    return None


PW = _password()


def run(cli, cmd):
    chan = cli.get_transport().open_session()
    chan.exec_command(cmd)
    out = chan.makefile("rb").read()
    err = chan.makefile_stderr("rb").read()
    rc = chan.recv_exit_status()
    return rc, out.decode("utf-8", "replace"), err.decode("utf-8", "replace")


def put(cli, local_path, remote_path):
    """Stream a local file to remote_path via `cat > remote_path`."""
    with open(local_path, "rb") as f:
        data = f.read()
    chan = cli.get_transport().open_session()
    chan.exec_command("sh -c 'cat > %s'" % remote_path)
    chan.sendall(data)
    chan.shutdown_write()
    rc = chan.recv_exit_status()
    if rc != 0:
        raise SystemExit("put failed (%d): %s" % (rc, remote_path))
    print("  pushed %-28s -> %s (%d bytes)" % (os.path.basename(local_path),
                                               remote_path, len(data)))


def main():
    if not PW:
        raise SystemExit("set SSHPASS (e.g. SSHPASS=$(cat scratch/.ssh_pw))")
    cli = paramiko.SSHClient()
    cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    cli.connect(HOST, username=USER, password=PW, timeout=15,
                look_for_keys=False, allow_agent=False)

    print("[deploy] staging files in %s" % STAGE)
    run(cli, "mkdir -p %s" % STAGE)
    for f in FILES:
        put(cli, os.path.join(HERE, f), "%s/%s" % (STAGE, f))

    print("[deploy] running install.sh")
    rc, out, err = run(cli, "STAGE=%s sh %s/install.sh" % (STAGE, STAGE))
    sys.stdout.write(out)
    if err.strip():
        sys.stderr.write("[stderr]\n" + err)
    if rc != 0:
        raise SystemExit("install.sh failed (%d)" % rc)

    cli.close()
    print("[deploy] files installed.")
    print("[deploy] ACTION NEEDED: the new gcode_shell_command extra loads only")
    print("         after a Klipper restart. Do it from the PRINTER SCREEN")
    print("         (Settings -> firmware restart) at a safe moment -- NOT via")
    print("         Moonraker /printer/restart, which yanks Klipper out from under")
    print("         the Creality UI and can leave the touchscreen in an error state.")
    print("         A one-time restart is required only for this first install;")
    print("         REGISTER_MATERIAL itself never restarts Klipper.")


if __name__ == "__main__":
    main()
