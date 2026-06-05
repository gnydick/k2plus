#!/usr/bin/env python3
# Read-only: query Klipper's API server (/tmp/klippy_uds) gcode/help endpoint.
# gcode/help returns the registered command->description dict. It does NOT run
# any gcode (that's gcode/script). No hardware touched, nothing written.
import os, base64, paramiko

DEVICE = r'''
import socket, json
s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
s.connect("/tmp/klippy_uds")
s.sendall(json.dumps({"id": 1, "method": "gcode/help"}).encode() + b"\x03")
buf = b""
while b"\x03" not in buf:
    d = s.recv(65536)
    if not d:
        break
    buf += d
obj = json.loads(buf.split(b"\x03")[0].decode())
res = obj.get("result", obj)
if isinstance(res, dict):
    for k in sorted(res):
        print(u"%s\t%s" % (k, res[k]))
else:
    print(json.dumps(obj))
'''

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw = os.environ.get("SSHPASS")
b64 = base64.b64encode(DEVICE.encode()).decode()
cmd = ('/usr/share/klippy-env/bin/python -c '
       '"import base64;exec(base64.b64decode(\'%s\'))"' % b64)

cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)
_in, out, err = cli.exec_command(cmd, timeout=30)
o = out.read().decode(errors="replace")
e = err.read().decode(errors="replace")
with open("scratch/_k2_help.txt", "w", encoding="utf-8") as f:
    f.write(o)
print(o)
if e.strip():
    print("---STDERR---\n" + e)
cli.close()
