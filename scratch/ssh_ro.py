#!/usr/bin/env python3
# Read-only SSH helper for K2 Plus bench-validation.
# Connects to the printer and runs ONE command passed as argv[1].
# Credentials come from the environment (SSHPASS / K2_HOST / K2_USER) — NOT
# stored in this file. Intended for read-only commands (cat/grep/tail/ls);
# the caller is responsible for not passing mutating commands.
import sys, os
import paramiko

# Force UTF-8 stdout/stderr: the K2 Plus config/logs contain non-ASCII (Chinese)
# comments that crash the default cp1252 Windows console encoder.
for _s in (sys.stdout, sys.stderr):
    try:
        _s.reconfigure(encoding="utf-8", errors="replace")
    except Exception:
        pass

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw   = os.environ.get("SSHPASS")
cmd  = sys.argv[1] if len(sys.argv) > 1 else "true"

cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)
_in, out, err = cli.exec_command(cmd, timeout=600)
sys.stdout.write(out.read().decode("utf-8", "replace"))
e = err.read().decode("utf-8", "replace")
if e.strip():
    sys.stderr.write("\n[stderr] " + e)
cli.close()