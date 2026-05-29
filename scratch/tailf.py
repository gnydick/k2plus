#!/usr/bin/env python3
# Read-only live `tail -f` of a remote file over an SSH exec channel, streamed
# to a local file so it can be inspected while it grows. Stops after maxsec or
# when the stop-marker (argv[4]) is seen. Creds from env (SSHPASS/K2_HOST/K2_USER).
#   usage: tailf.py <remote_path> <local_path> [maxsec=900] [stop_marker]
import sys, os, time, socket
import paramiko

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw   = os.environ.get("SSHPASS")
remote = sys.argv[1]
local  = sys.argv[2]
maxsec = int(sys.argv[3]) if len(sys.argv) > 3 else 900
stop_marker = sys.argv[4].encode() if len(sys.argv) > 4 else None

cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)
chan = cli.get_transport().open_session()
chan.settimeout(1.0)
# follow new lines (busybox tail supports -f); show a little context
chan.exec_command("tail -n 3 -f " + remote)

t0 = time.time(); n = 0; tailbuf = b""
with open(local, "wb") as f:
    while time.time() - t0 < maxsec:
        try:
            data = chan.recv(65536)
        except socket.timeout:
            continue
        except Exception as e:
            print("recv ended:", e, flush=True); break
        if not data:
            break
        f.write(data); f.flush(); n += len(data)
        if stop_marker:
            tailbuf = (tailbuf + data)[-4096:]
            if stop_marker in tailbuf:
                print("stop-marker seen", flush=True)
                break
print("captured %d bytes over %.0fs -> %s" % (n, time.time() - t0, local), flush=True)
try:
    chan.close(); cli.close()
except Exception:
    pass
