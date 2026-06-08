# material_api.py -- Moonraker component: a REST surface for the K2 Plus local
# material catalog, symmetric with the REGISTER_MATERIAL / UNREGISTER_MATERIAL /
# QUERY_MATERIALS gcode macros. Cloud-free.
#
#   GET    /server/material                         -> list all materials (JSON)
#   POST   /server/material?vendor=..&type=..&..    -> register/update (create)
#   DELETE /server/material?id=.. | brand=.. | name=..  -> remove (delete)
#
# Install: drop this file in Moonraker's components/ dir and add `[material_api]`
# to moonraker.conf, then restart Moonraker. It shells out to the same engine the
# gcode macros use (register_material.py), so there is one implementation.
#
# Unlike gcode, REST args may contain spaces -> DELETE/POST by full `name` works.
from __future__ import annotations

import shlex
import json
import logging


class MaterialApi:
    def __init__(self, config):
        self.server = config.get_server()
        self.python = config.get(
            "python_path", "/usr/share/klippy-env/bin/python")
        self.helper = config.get(
            "helper_path", "/mnt/UDISK/printer_data/register_material.py")
        self.timeout = config.getfloat("timeout", 60.)
        self.server.register_endpoint(
            "/server/material", ["GET", "POST", "DELETE"], self._handle)

    async def _run(self, argv):
        shell_cmd = self.server.lookup_component("shell_command")
        cmd = " ".join(shlex.quote(a) for a in argv)
        scmd = shell_cmd.build_shell_command(cmd, log_stderr=True)
        out = await scmd.run_with_response(timeout=self.timeout, log_complete=False)
        out = (out or "").strip()
        if not out:
            return {"output": ""}
        try:
            return json.loads(out.splitlines()[-1])
        except Exception:
            return {"output": out}

    async def _handle(self, web_request):
        action = web_request.get_action()          # GET / POST / DELETE
        args = web_request.get_args()
        low = {str(k).lower(): v for k, v in args.items()}
        argv = [self.python, self.helper]
        if action == "GET":
            argv.append("--list")
        elif action == "DELETE":
            argv.append("--remove")
            sent = False
            for k in ("name", "brand", "id"):
                if k in low:
                    argv += ["--set", "%s=%s" % (k.upper(), low[k])]
                    sent = True
            if not sent:
                raise self.server.error("provide name, brand, or id", 400)
        elif action == "POST":
            if "vendor" not in low:
                raise self.server.error("vendor is required", 400)
            for k, v in args.items():
                argv += ["--set", "%s=%s" % (str(k).upper(), v)]
        else:
            raise self.server.error("unsupported method", 405)
        result = await self._run(argv)
        logging.info("material_api %s -> %s", action, result)
        return result


def load_component(config):
    return MaterialApi(config)
