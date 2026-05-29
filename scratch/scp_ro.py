#!/usr/bin/env python3
# Read-only SFTP pull from the K2 Plus (printer -> local), so big logs can be
# searched with local CPU instead of the printer's slow Cortex-A7.
# Credentials from env (SSHPASS / K2_HOST / K2_USER) — not stored here.
# This only READS files off the printer; it never writes to it.
#   usage: scp_ro.py <remote_path> <local_path>
import sys, os, time
import paramiko

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw   = os.environ.get("SSHPASS")
remote, local = sys.argv[1], sys.argv[2]

t = paramiko.Transport((host, 22))
t.connect(username=user, password=pw)
sftp = paramiko.SFTPClient.from_transport(t)
size = sftp.stat(remote).st_size
print("pull %s (%d bytes) -> %s" % (remote, size, local), flush=True)
t0 = time.time()
last = [0]
def prog(done, total):
    if done - last[0] >= 25_000_000 or done == total:
        last[0] = done
        print("  %d/%d MB" % (done // 1_000_000, total // 1_000_000), flush=True)
sftp.get(remote, local, callback=prog)
print("done in %.1fs, local size %d" % (time.time() - t0, os.path.getsize(local)), flush=True)
sftp.close(); t.close()