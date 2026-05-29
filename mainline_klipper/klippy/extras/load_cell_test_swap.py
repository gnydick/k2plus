# Hardware swap-pin loopback test for inter-MCU load-cell probing.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Verifies that the physical GPIO line wired between the nozzle MCU
# (output) and main MCU (input) is actually present and correctly
# wired: drive HIGH from the nozzle, sample on the main, then drive LOW
# and sample again. Both samples should mirror the drive value.
#
# This is a HARDWARE test, not a config-string compare — it catches
# broken / unsoldered wires, wrong pin assignments, and silently-floating
# GPIOs from a partial firmware reflash. Use during commissioning.
#
# NOTE on usage: this test sets up the `step_in_pin` as a button input.
# That means you cannot ALSO assign the same pin as an endstop / probe
# input — pick one. Most setups want the pin assigned to the load_cell
# probe's trigger path for normal operation; in that case, remove the
# `[load_cell_test_swap]` section before regular printing.
#
# Config:
#   [load_cell_test_swap]
#   pres_out_pin:   nozzle_mcu:PA15      # output we drive
#   step_in_pin:    !PC7                 # input we read on the main MCU
#
# Gcode:
#   TEST_SWAP

import logging


class LoadCellTestSwap:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")
        # Load [buttons] so we can use it to query the input pin state.
        self.printer.load_object(config, "buttons")

        ppins = self.printer.lookup_object("pins")

        self.pres_pin_name = config.get("pres_out_pin")
        self.step_pin_name = config.get("step_in_pin")

        # Output we drive. setup_start_value(start, shutdown).
        out = ppins.setup_pin("digital_out", self.pres_pin_name)
        out.setup_max_duration(0.0)
        out.setup_start_value(1, 1)        # idle HIGH
        self.pres_out = out

        # Input we read — register via the [buttons] machinery so we get
        # state callbacks. We don't reuse `register_button_push` because
        # it ignores the release transition; we want both edges.
        self.step_in_state = None

        self.gcode.register_command(
            "TEST_SWAP", self._cmd_TEST_SWAP,
            desc=("Loopback test of the inter-MCU swap-pin trigger line. "
                  "Drives the configured pres_out_pin and verifies the "
                  "step_in_pin reads back the same value, for both HIGH "
                  "and LOW phases."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        self.toolhead = self.printer.lookup_object("toolhead")
        buttons = self.printer.lookup_object("buttons", None)
        if buttons is None:
            logging.warning(
                "load_cell_test_swap: [buttons] module not present; "
                "TEST_SWAP will report no input state.")
            return
        # Verified API: PrinterButtons.register_buttons(pins, callback).
        # `pins` is a list of pin name strings (e.g. ['!PC7']).
        try:
            buttons.register_buttons(
                [self.step_pin_name], self._on_button_change)
        except Exception:
            logging.exception(
                "load_cell_test_swap: failed to register button on %s",
                self.step_pin_name)

    def _on_button_change(self, eventtime, state):
        # state is 1 when pin reads asserted (post-invert / pullup
        # normalisation), 0 otherwise.
        self.step_in_state = bool(state)

    def _wait_settle(self, delay_s):
        reactor = self.printer.get_reactor()
        reactor.pause(reactor.monotonic() + delay_s)

    def _set_pres_and_read(self, value, settle_s=0.020):
        toolhead = self.toolhead
        toolhead.wait_moves()
        print_time = toolhead.get_last_move_time()
        self.pres_out.set_digital(print_time, value)
        toolhead.dwell(settle_s + 0.005)
        toolhead.wait_moves()
        self._wait_settle(settle_s)
        return self.step_in_state

    def _cmd_TEST_SWAP(self, gcmd):
        gcmd.respond_info("---TEST_SWAP starting---")
        result_high = self._set_pres_and_read(1)
        result_low  = self._set_pres_and_read(0)
        # Restore idle state.
        self._set_pres_and_read(1)
        if result_high is None or result_low is None:
            gcmd.respond_info(
                "!!!Swap Test ERROR!!! No input state available on %s — "
                "the [buttons] registration may not have completed. "
                "Check klippy.log for a register_buttons failure."
                % (self.step_pin_name,))
            return
        if result_high is True and result_low is False:
            gcmd.respond_info(
                "---Swap Test Success--- pres=%s drives step=%s "
                "correctly for both HIGH and LOW phases."
                % (self.pres_pin_name, self.step_pin_name))
        else:
            gcmd.respond_info(
                "!!!Swap Test ERROR!!! pres=%s drove HIGH but step "
                "read=%s; drove LOW but step read=%s. Check the physical "
                "trace between the two MCUs."
                % (self.pres_pin_name, result_high, result_low))

    def get_status(self, eventtime=None):
        return {
            "pres_out_pin": self.pres_pin_name,
            "step_in_pin":  self.step_pin_name,
            "step_in_state": self.step_in_state,
        }


def load_config(config):
    return LoadCellTestSwap(config)
