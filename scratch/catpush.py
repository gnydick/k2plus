#!/usr/bin/env python3
# WRITE counterpart of catfetch.py: push a local file to the printer over an SSH
# exec channel (dropbear here has no SFTP). base64-encodes locally and decodes on
# the device with python, so binary content + shell quoting are both safe. Then
# reads the remote sha256 back and compares. Creds from env (SSHPASS/K2_HOST/K2_USER).
#   usage: catpush.py <local_path> <remote_path>
import sys, os, base64, hashlib, paramiko

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw = os.environ.get("SSHPASS")
local, remote = sys.argv[1], sys.argv[2]

data = open(local, "rb").read()
b64 = base64.b64encode(data).decode()
local_sha = hashlib.sha256(data).hexdigest()

cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)

# write: device python decodes the b64 (alnum+/=, no shell metachars) to the file
wr = "import base64;open(%r,'wb').write(base64.b64decode('%s'))" % (remote, b64)
_in, out, err = cli.exec_command(
    '/usr/share/klippy-env/bin/python -c "%s"' % wr, timeout=60)
out.read(); e = err.read().decode("utf-8", "replace")

# verify by reading the remote sha back
vr = "import hashlib;print(hashlib.sha256(open(%r,'rb').read()).hexdigest())" % remote
_in2, out2, err2 = cli.exec_command(
    '/usr/share/klippy-env/bin/python -c "%s"' % vr, timeout=30)
remote_sha = out2.read().decode().strip()
cli.close()

ok = remote_sha == local_sha
print("pushed %d bytes -> %s" % (len(data), remote))
print("sha256 local =%s" % local_sha)
print("sha256 remote=%s  %s" % (remote_sha, "OK" if ok else "*** MISMATCH ***"))
if e.strip():
    print("STDERR:", e)
sys.exit(0 if ok else 1)
