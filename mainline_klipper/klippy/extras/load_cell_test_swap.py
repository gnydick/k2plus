# Hardware swap-pin loopback test for inter-MCU load-cell probing.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports cmd_TEST_SWAP from PRTouchEndstopWrapper. Verifies that the
# physical GPIO line wired between the nozzle MCU (output) and main MCU
# (input) is actually present and correctly wired: drive HIGH from the
# nozzle, sample on the main, then drive LOW and sample again. Both
# samples should mirror the drive value.
#
# This is a HARDWARE test, not a config-string compare — it catches:
#   - broken / unsoldered wires
#   - wrong pin assignments in printer.cfg
#   - silently-floating GPIOs from a partial firmware reflash
#
# Use during commissioning. Failure means the swap-pin hardware path
# isn't usable; users can still probe via the standard trsync fallback
# but won't get the sub-millisecond hardware latency.
#
# Config:
#   [load_cell_test_swap]
#   pres_out_pin:   nozzle_mcu:PA15      # output we drive
#   step_in_pin:    !PC7                 # input we read on the main MCU
#
# Gcode:
#   TEST_SWAP                            # runs the loopback test
#
# RE source: cmd_TEST_SWAP @ FUN_00031f50 (559 lines).

import logging


class LoadCellTestSwap:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        ppins = self.printer.lookup_object("pins")

        pres_pin_name = config.get("pres_out_pin")
        step_pin_name = config.get("step_in_pin")
        self.pres_pin_name = pres_pin_name
        self.step_pin_name = step_pin_name

        # Output we drive.
        out = ppins.setup_pin("digital_out", pres_pin_name)
        out.setup_max_duration(0.0)
        out.setup_start_value(1, 1)        # idle HIGH (matches Creality init)
        self.pres_out = out

        # Input we read. Use a buttons-style probe so we get a digital
        # state-query callback.
        self.step_in_state = None
        in_params = ppins.lookup_pin(step_pin_name, can_invert=True,
                                     can_pullup=True)
        self.step_mcu = in_params["chip"]
        self.step_mcu_pin = in_params["pin"]
        self.step_invert = in_params.get("invert", 0)
        self.step_pullup = in_params.get("pullup", 1)

        self.gcode.register_command(
            "TEST_SWAP", self._cmd_TEST_SWAP,
            desc=("Loopback test of the inter-MCU swap-pin trigger line. "
                  "Drives the configured pres_out_pin and verifies the "
                  "step_in_pin reads back the same value, for both HIGH "
                  "and LOW phases."))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        # Set up a one-shot query command for the step-side GPIO. The
        # standard endstop_query_state command works for any input pin
        # already declared in printer.cfg, so we reuse it.
        self.toolhead = self.printer.lookup_object("toolhead")
        # Try to find a Klipper "buttons" or "gpio" helper to query the
        # input state — fall back to documenting "user must verify manually"
        # if the necessary API isn't available.
        self._query_state = self._build_query()

    def _build_query(self):
        # Mainline exposes gpio query via buttons.py / gpio_status. We use
        # the simplest portable path: register the pin as a digital-input
        # event and read its cached state on demand.
        try:
            from . import buttons
            btns = self.printer.lookup_object("buttons")
            btns.register_button(
                [self.step_pin_name], self._on_button_change)
            return self._read_button_state
        except Exception:
            return None

    def _on_button_change(self, eventtime, state):
        # state is True when pin reads asserted (post-invert / pullup
        # normalisation). Cache for the test routine.
        self.step_in_state = bool(state)

    def _read_button_state(self):
        return self.step_in_state

    def _wait_settle(self, delay_s):
        # Use the reactor to wait without blocking the event loop.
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
        if self._query_state is None:
            return None
        return self._query_state()

    def _cmd_TEST_SWAP(self, gcmd):
        gcmd.respond_info("---TEST_SWAP starting---")
        result_high = self._set_pres_and_read(1)
        result_low  = self._set_pres_and_read(0)
        # Restore idle state.
        self._set_pres_and_read(1)
        if result_high is None or result_low is None:
            gcmd.respond_info(
                "!!!Swap Test ERROR!!! No input state available on %s — "
                "wire it via [buttons] or a digital-input section to enable "
                "the loopback test."
                % (self.step_pin_name,))
            return
        if result_high is True and result_low is False:
            gcmd.respond_info(
                "---Swap Test Success--- pres=%s ↔ step=%s read back correctly "
                "for both HIGH and LOW phases."
                % (self.pres_pin_name, self.step_pin_name))
        else:
            gcmd.respond_info(
                "!!!Swap Test ERROR!!! pres_swap_pin=%s drove HIGH but step "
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
