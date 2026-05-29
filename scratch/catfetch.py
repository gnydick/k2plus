#!/usr/bin/env python3
# Read-only file pull from the K2 Plus via `cat` over an SSH exec channel
# (dropbear here has no SFTP subsystem). Streams to a local file in chunks so
# the channel never starves. Creds from env (SSHPASS/K2_HOST/K2_USER); does
# NOT write anything to the printer.
#   usage: catfetch.py <remote_path> <local_path> [remote_filter_cmd]
# If a 3rd arg is given it is used as the remote command (e.g. a tail|grep)
# instead of a bare `cat`, so the transfer can be bounded server-side.
import sys, os, time
import paramiko

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw   = os.environ.get("SSHPASS")
remote, local = sys.argv[1], sys.argv[2]
remote_cmd = sys.argv[3] if len(sys.argv) > 3 else ("cat " + remote)

cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)
chan = cli.get_transport().open_session()
chan.settimeout(120)          # per-recv; cat streams steadily so this is safe
chan.exec_command(remote_cmd)

n = 0; t0 = time.time(); last = 0
with open(local, "wb") as f:
    while True:
        try:
            data = chan.recv(1 << 20)
        except Exception as e:
            print("recv stopped:", e, flush=True); break
        if not data:
            break
        f.write(data); n += len(data)
        if n - last >= 25_000_000:
            last = n
            print("  %d MB (%.0f KB/s)" % (n // 1_000_000,
                  n / 1024.0 / max(0.001, time.time() - t0)), flush=True)
print("done: %d bytes in %.1fs -> %s" % (n, time.time() - t0, local), flush=True)
cli.close()