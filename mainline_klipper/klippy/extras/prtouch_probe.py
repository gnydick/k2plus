# prtouch probe — path-A swap-pin endstop probe (open Python, stock MCU firmware)
#
# Copyright (C) 2026  K2 Plus mainline-integration project
# This file may be distributed under the terms of the GNU GPLv3 license.
#
# Open-Python replacement for the PROBE half of Creality's host blob's
# `PRTouchEndstopWrapper`, for the keep-stock-MCU-firmware path.
#
# Contact detection is the swap-pin HARDWARE trigger (see prtouch_load_cell.py,
# "PROBE CONTACT — RESOLVED"): the nozzle MCU's prtouch trigger asserts the swap
# pin on contact; that pin is wired to the main MCU input (step_swap_pin, e.g.
# !PC7) and is configured HERE as a standard mainline endstop `pin`. So this is
# just mainline's generic ProbeEndstopWrapper (endstop + descend-via-homing),
# with each descend BRACKETED by arming/disarming the on-MCU prtouch trigger so
# the swap pin actually fires on contact.
#
# Config:
#   [load_cell toolhead]            # the prtouch_load_cell sensor
#   sensor_type:  prtouch
#   clk_pin:  nozzle_mcu:PB13
#   sdo_pin:  nozzle_mcu:PB14
#   swap_pin: nozzle_mcu:PA15
#   ...trigger thresholds (min_hold/max_hold/add_hold)...
#
#   [prtouch_probe]
#   load_cell: toolhead             # the [load_cell <name>] above
#   pin: ^!PC7                      # the MAIN-MCU swap input (step_swap_pin)
#   x_offset / y_offset / z_offset / speed / samples / ... (standard probe opts)
#
# STATUS: structurally complete + compiles; NOT live-validated (needs deploy).
# The bare arm/descend/disarm probe is functional (the MCU's filters + min/add
# thresholds handle baseline). get_bst_time sub-sample Z refinement is a marked
# TODO (a precision upgrade, not required for a working probe).

import logging
from . import probe


class PrtouchProbeEndstop(probe.ProbeEndstopWrapper):
    """mainline ProbeEndstopWrapper (swap-pin endstop) + arm/disarm of the
    on-MCU prtouch contact trigger around each descend."""

    def __init__(self, config, probe_offsets, param_helper):
        probe.ProbeEndstopWrapper.__init__(self, config, probe_offsets,
                                           param_helper)
        self._lc_name = config.get('load_cell')
        self._sensor = None     # lazy: the [load_cell] may configure after us

    def _get_sensor(self):
        if self._sensor is None:
            lc = self.printer.lookup_object('load_cell ' + self._lc_name)
            self._sensor = lc.get_sensor()
            if not hasattr(self._sensor, 'arm_trigger'):
                raise self.printer.command_error(
                    "prtouch_probe: [load_cell %s] is not a prtouch sensor"
                    % (self._lc_name,))
        return self._sensor

    def _probe_prepare(self):
        probe.ProbeEndstopWrapper._probe_prepare(self)
        # Single-mode acquisition: the caller must not have a streaming client
        # active. Arm the on-MCU trigger so the swap pin asserts on contact.
        self._get_sensor().arm_trigger()

    def _probe_finish(self):
        try:
            self._get_sensor().disarm()
        finally:
            probe.ProbeEndstopWrapper._probe_finish(self)
        # TODO (precision upgrade): read_waveform() + port get_bst_time
        # (de-rotation / baseline / argmin) to refine the trigger Z to
        # sub-sample precision. The bare trigger Z already works without it.


class PrtouchPrinterProbe:
    """Mirrors probe.PrinterProbe, swapping in the prtouch endstop. Registers
    itself as the printer 'probe' object so bed_mesh / homing / the feature
    modules use it transparently."""

    def __init__(self, config):
        self.printer = config.get_printer()
        self.probe_offsets = probe.ProbeOffsetsHelper(config)
        self.param_helper = probe.ProbeParameterHelper(config)
        self.mcu_probe = PrtouchProbeEndstop(config, self.probe_offsets,
                                             self.param_helper)
        self.probe_session = probe.SampleAveragingHelper(
            config, self.param_helper, self.mcu_probe.start_probe_session)
        query_endstop = self.mcu_probe.query_endstop
        self.cmd_helper = probe.ProbeCommandHelper(config, self, query_endstop)
        probe.HomingViaProbeHelper(config, self.probe_offsets.get_offsets()[2],
                                   query_endstop)
        self.printer.add_object('probe', self)

    def get_probe_params(self, gcmd=None):
        return self.param_helper.get_probe_params(gcmd)

    def get_offsets(self, gcmd=None):
        return self.probe_offsets.get_offsets(gcmd)

    def get_status(self, eventtime):
        return self.cmd_helper.get_status(eventtime)

    def start_probe_session(self, gcmd):
        return self.probe_session.start_probe_session(gcmd)


def load_config(config):
    return PrtouchPrinterProbe(config)
