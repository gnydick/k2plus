# Run a non-blocking shell command from a Klipper gcode macro.
#
# Vendored community extra (the canonical Arksine/kiauh implementation), needed
# because Creality's firmware ships no shell-exec macro. Drop into
# klippy/extras/ and reference with:
#
#   [gcode_shell_command NAME]
#   command: /path/to/program arg1 arg2
#   timeout: 2.0
#   verbose: True
#
# then call `RUN_SHELL_COMMAND CMD=NAME [PARAMS="..."]` from gcode. PARAMS, if
# given, are appended to `command` as additional arguments.
#
# Copyright (C) 2019  Eric Callahan <arksine.code@gmail.com>
# This file may be distributed under the terms of the GNU GPLv3 license.
import os
import shlex
import subprocess
import logging


class ShellCommand:
    def __init__(self, config):
        self.name = config.get_name().split()[-1]
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object('gcode')
        cmd = config.get('command')
        cmd = os.path.expanduser(cmd)
        self.command = shlex.split(cmd)
        self.timeout = config.getfloat('timeout', 2., above=0.)
        self.verbose = config.getboolean('verbose', True)
        self.proc_fd = None
        self.partial_output = ""
        self.gcode.register_mux_command(
            "RUN_SHELL_COMMAND", "CMD", self.name,
            self.cmd_RUN_SHELL_COMMAND,
            desc=self.cmd_RUN_SHELL_COMMAND_help)

    def _process_output(self, eventtime):
        if self.proc_fd is None:
            return
        try:
            data = os.read(self.proc_fd, 4096)
        except Exception:
            pass
        else:
            data = self.partial_output + data.decode()
            if '\n' not in data:
                self.partial_output = data
                return
            elif data[-1] != '\n':
                split = data.rfind('\n') + 1
                self.partial_output = data[split:]
                data = data[:split]
            else:
                self.partial_output = ""
            self.gcode.respond_info(data)

    cmd_RUN_SHELL_COMMAND_help = "Run a linux shell command"

    def cmd_RUN_SHELL_COMMAND(self, params):
        gcode_params = params.get('PARAMS', '')
        gcode_params = shlex.split(gcode_params)
        reactor = self.printer.get_reactor()
        try:
            proc = subprocess.Popen(
                self.command + gcode_params, stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT)
        except Exception:
            logging.exception(
                "shell_command: Command {%s} failed" % (self.name))
            raise self.gcode.error("Error running command {%s}" % (self.name))
        if self.verbose:
            self.gcode.respond_info("Running Command {%s}...:" % (self.name))
        self.proc_fd = proc.stdout.fileno()
        try:
            proc.wait(timeout=self.timeout)
        except subprocess.TimeoutExpired:
            logging.exception(
                "shell_command: Command {%s} timed out" % (self.name))
            proc.terminate()
        if self.verbose:
            self._process_output(reactor.monotonic())
            if self.partial_output:
                self.gcode.respond_info(self.partial_output)
                self.partial_output = ""
            if proc.returncode == 0:
                self.gcode.respond_info(
                    "Command {%s} finished\n" % (self.name))
            else:
                self.gcode.respond_info(
                    "Command {%s} exited with return code %d\n"
                    % (self.name, proc.returncode))
        self.proc_fd = None


def load_config_prefix(config):
    return ShellCommand(config)
