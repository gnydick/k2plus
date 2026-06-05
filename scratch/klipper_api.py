#!/usr/bin/env python3
# Client for the Klipper API server (/tmp/klippy_uds), executed ON the printer over
# SSH (base64-exec; no files written on the device). Modes:
#   info                 -> server info + state           (READ-ONLY)
#   query "obj1,obj2"    -> objects/query (all fields)    (READ-ONLY)
#   gcode "SCRIPT"       -> gcode/script + capture output (EXECUTES gcode)
#   restart              -> FIRMWARE_RESTART              (EXECUTES; host reloads)
# Creds from env (K2_HOST/K2_USER/SSHPASS).
import sys, os, base64, paramiko

MODE = sys.argv[1]
ARG = sys.argv[2] if len(sys.argv) > 2 else ""

if MODE == "info":
    DEV = r'''
import socket,json
S=socket.socket(socket.AF_UNIX,socket.SOCK_STREAM);S.connect("/tmp/klippy_uds")
S.sendall(json.dumps({"id":1,"method":"info"}).encode()+b"\x03")
b=b""
while b"\x03" not in b:
    d=S.recv(65536)
    if not d: break
    b+=d
print(json.dumps(json.loads(b.split(b"\x03")[0].decode("utf-8","replace")).get("result",{}),indent=2,ensure_ascii=False))
'''
elif MODE == "query":
    objs = "{" + ",".join("%r:None" % o.strip() for o in ARG.split(",") if o.strip()) + "}"
    DEV = r'''
import socket,json
S=socket.socket(socket.AF_UNIX,socket.SOCK_STREAM);S.connect("/tmp/klippy_uds")
S.sendall(json.dumps({"id":1,"method":"objects/query","params":{"objects":__OBJS__}}).encode()+b"\x03")
b=b""
while b"\x03" not in b:
    d=S.recv(65536)
    if not d: break
    b+=d
r=json.loads(b.split(b"\x03")[0].decode("utf-8","replace"))
print(json.dumps(r.get("result",r),indent=2,ensure_ascii=False))
'''.replace("__OBJS__", objs)
elif MODE == "gcode":
    DEV = r'''
import socket,json,time
S=socket.socket(socket.AF_UNIX,socket.SOCK_STREAM);S.connect("/tmp/klippy_uds")
def snd(o): S.sendall(json.dumps(o).encode()+b"\x03")
snd({"id":1,"method":"gcode/subscribe_output","params":{"response_template":{"k":"go"}}})
snd({"id":2,"method":"gcode/script","params":{"script":__SCRIPT__}})
b=b"";t0=time.time();out=[];err=None;done=False;S.settimeout(1.0)
while time.time()-t0<20:
    try: d=S.recv(65536)
    except Exception: d=b""
    if d: b+=d
    while b"\x03" in b:
        m,b=b.split(b"\x03",1)
        try: o=json.loads(m.decode("utf-8","replace"))
        except Exception: continue
        if o.get("k")=="go" and o.get("params",{}).get("response") is not None:
            out.append(o["params"]["response"])
        if o.get("id")==2:
            err=o.get("error"); done=True
    if done: break
for l in out: print(l)
if err is not None: print("GCODE_ERROR: "+json.dumps(err,ensure_ascii=False))
'''.replace("__SCRIPT__", repr(ARG))
elif MODE == "restart":
    DEV = r'''
import socket,json,time
S=socket.socket(socket.AF_UNIX,socket.SOCK_STREAM);S.connect("/tmp/klippy_uds")
S.sendall(json.dumps({"id":1,"method":"gcode/script","params":{"script":"FIRMWARE_RESTART"}}).encode()+b"\x03")
time.sleep(1)
try:
    S.settimeout(2.0); S.recv(4096)
except Exception: pass
print("FIRMWARE_RESTART sent")
'''
else:
    sys.stderr.write("unknown mode %r\n" % MODE); sys.exit(2)

host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw = os.environ.get("SSHPASS")
b64 = base64.b64encode(DEV.encode()).decode()
cmd = ('/usr/share/klippy-env/bin/python -c '
       '"import base64;exec(base64.b64decode(\'%s\'))"' % b64)
cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)
_in, out, err = cli.exec_command(cmd, timeout=40)
sys.stdout.write(out.read().decode("utf-8", "replace"))
e = err.read().decode("utf-8", "replace")
if e.strip():
    sys.stderr.write(e)
cli.close()
