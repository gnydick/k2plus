# Chipsea CS1237 24-bit load-cell ADC support
#
# Copyright (C) 2025  K2 Plus mainline-integration project
#
# This file may be distributed under the terms of the GNU GPLv3 license.
#
# The CS1237 is a 24-bit single-channel load-cell ADC with selectable
# sample rate (10/40/640/1280 SPS) and PGA gain (1/2/64/128). It uses
# the same 2-wire bit-bang interface as the HX71x family (one host-driven
# clock + one bidirectional data line), so this driver mirrors the
# `klippy/extras/hx71x.py` structure exactly — same `FixedFreqReader`
# decoding, same `setup_trigger_analog` hook for `load_cell_probe`, same
# add_client / get_range / get_samples_per_second API surface. The only
# CS1237-specific bit is the config-register encoder below.
#
# Usage: in `printer.cfg`, declare the CS1237 inside a `[load_cell]`
# (or `[load_cell_probe]`) section:
#
#     [load_cell toolhead_load_cell]
#     sensor_type: cs1237
#     sclk_pin:    nozzle_mcu:PB13
#     sdo_pin:     nozzle_mcu:PB14
#     sample_rate: 1280
#     gain:        128
#
# To register the sensor with mainline `[load_cell]` and `[load_cell_probe]`,
# apply the two-line patch in `cs1237_load_cell.patch` (in the same
# directory as this file). See INSTALL.md for the step-by-step.

import logging
from . import bulk_sensor


# ---------------------------------------------------------------------------
# CS1237 config-register layout (datasheet §"Configuration Register")
# ---------------------------------------------------------------------------
#   bit 6   : REFO    1 = enable internal reference output on REFO pin
#   bit 5:4 : SPEED   00=10Hz  01=40Hz  10=640Hz  11=1280Hz
#   bit 3:2 : PGA     00=1     01=2     10=64     11=128
#   bit 1:0 : CH      00=ChA   (reserved on the single-channel CS1237)
#
# VERIFIED against the live K2 Plus `pres_cfg_regs` values (2026-05-28):
#   60 (0x3C)=1280/128, 44 (0x2C)=640/128, 56 (0x38)=1280/64. These pin SPEED
#   to bits[5:4] and PGA to bits[3:2] (an earlier version of this file had them
#   one bit too high, at [6:5]/[4:3], which produced 0x78 for 1280/128 and would
#   have mis-configured the chip — corrected below).

# `config.getchoice` returns the dict VALUE for the user-selected KEY,
# so we map rate→rate / gain→gain here (the encoder below converts to
# register bits). Same idiom as hx71x.py's sample_rate_options.
CS1237_SAMPLE_RATE_CHOICES = {10: 10, 40: 40, 640: 640, 1280: 1280}
CS1237_GAIN_CHOICES        = {1: 1, 2: 2, 64: 64, 128: 128}

_RATE_BITS = {10: 0, 40: 1, 640: 2, 1280: 3}
_GAIN_BITS = {1: 0,  2: 1, 64: 2, 128: 3}

CS1237_DEFAULT_RATE = 1280
CS1237_DEFAULT_GAIN = 128

# Match hx71x.py's batch update interval (the host pull cadence).
UPDATE_INTERVAL = 0.10

# Error codes mirroring sensor_cs1237.c.
SAMPLE_ERROR_DESYNC       = -0x80000000        # int32(1L << 31)
SAMPLE_ERROR_CFG_MISMATCH = 0x40000000


def _encode_cfg(sample_rate, gain, refo_enabled=False):
    """Pack the CS1237 configuration register byte. SPEED→bits[5:4],
    PGA→bits[3:2], REFO→bit6, CH(=ChA)→bits[1:0]=00. Verified to reproduce
    the K2 Plus's `pres_cfg_regs` 60/44/56."""
    cfg = (_RATE_BITS[sample_rate] << 4) | (_GAIN_BITS[gain] << 2)
    if refo_enabled:
        cfg |= 0x40
    return cfg


class CS1237Base:
    """Mirrors `hx71x.HX71xBase` so load_cell.py / load_cell_probe.py
    can consume CS1237 samples through the standard sensor protocol.
    """

    def __init__(self, config):
        self.printer = printer = config.get_printer()
        self.name = config.get_name().split()[-1]
        self.sensor_type = "cs1237"
        self.last_error_count = 0
        self.consecutive_fails = 0

        # Chip pins
        sclk_pin_name = config.get('sclk_pin')
        sdo_pin_name  = config.get('sdo_pin')
        ppins = printer.lookup_object('pins')
        sclk_ppin = ppins.lookup_pin(sclk_pin_name)
        sdo_ppin  = ppins.lookup_pin(sdo_pin_name)
        self.mcu = mcu = sclk_ppin['chip']
        if sdo_ppin['chip'] is not mcu:
            raise config.error(
                "cs1237 %s: sclk_pin and sdo_pin must be on the same MCU"
                % (self.name,))
        self.sclk_pin = sclk_ppin['pin']
        self.sdo_pin  = sdo_ppin['pin']

        # Sample rate / gain — user-facing values map directly through
        # getchoice (key == value), then the encoder converts to bits.
        self.sps = config.getchoice(
            'sample_rate', CS1237_SAMPLE_RATE_CHOICES,
            default=CS1237_DEFAULT_RATE)
        self.gain = config.getchoice(
            'gain', CS1237_GAIN_CHOICES, default=CS1237_DEFAULT_GAIN)
        self.refo = config.getboolean('internal_reference', default=False)
        self.cfg_byte = _encode_cfg(self.sps, self.gain, self.refo)

        self.oid = mcu.create_oid()

        # FixedFreqReader: matches hx71x.py exactly. The MCU emits 4-byte
        # little-endian int32 samples through sensor_bulk_data, this layer
        # aligns them to MCU ticks via query_cs1237_status.
        chip_smooth = self.sps * UPDATE_INTERVAL * 2
        self.ffreader = bulk_sensor.FixedFreqReader(mcu, chip_smooth, "<i")

        # Process messages in batches (same cadence as hx71x).
        self.batch_bulk = bulk_sensor.BatchBulkHelper(
            self.printer, self._process_batch,
            self._start_measurements, self._finish_measurements,
            UPDATE_INTERVAL)

        # Command configuration
        self.query_cs1237_cmd = None
        mcu.add_config_cmd(
            "config_cs1237 oid=%d sclk_pin=%s sdo_pin=%s"
            % (self.oid, self.sclk_pin, self.sdo_pin))
        mcu.add_config_cmd(
            "query_cs1237 oid=%d rest_ticks=0 cfg=0"
            % (self.oid,), on_restart=True)
        mcu.register_config_callback(self._build_config)

        logging.info(
            "cs1237 %s: %d SPS / gain=%d / refo=%s / cfg=0x%02x / "
            "sclk=%s sdo=%s",
            self.name, self.sps, self.gain, self.refo,
            self.cfg_byte, self.sclk_pin, self.sdo_pin)

    # ------------------------------------------------------------------ MCU
    def setup_trigger_analog(self, trigger_analog_oid):
        """Called by load_cell_probe to wire this sensor's sample stream
        to a `trigger_analog` instance. Compiled out on MCU builds that
        don't enable WANT_TRIGGER_ANALOG."""
        self.mcu.add_config_cmd(
            "cs1237_attach_trigger_analog oid=%d trigger_analog_oid=%d"
            % (self.oid, trigger_analog_oid), is_init=True)

    def _build_config(self):
        cmd_queue = self.mcu.alloc_command_queue()
        self.query_cs1237_cmd = self.mcu.lookup_command(
            "query_cs1237 oid=%c rest_ticks=%u cfg=%c", cq=cmd_queue)
        self.ffreader.setup_query_command(
            "query_cs1237_status oid=%c", oid=self.oid, cq=cmd_queue)

    # ------------------------------------------------------------------ sensor API
    def get_mcu(self):
        return self.mcu

    def get_samples_per_second(self):
        return self.sps

    def get_range(self):
        # 24-bit signed sensor.
        return -0x800000, 0x7FFFFF

    def lookup_sensor_error(self, error_code):
        if error_code == SAMPLE_ERROR_DESYNC:
            return "cs1237: sample-rate desync (read too long or DRDY missed)"
        if error_code == SAMPLE_ERROR_CFG_MISMATCH:
            return ("cs1237: config-register readback did not match the "
                    "host-requested rate/gain — check wiring")
        return "cs1237: unknown error code %d" % (error_code,)

    def add_client(self, callback):
        # Pass-through to the bulk_sensor batch helper.
        self.batch_bulk.add_client(callback)

    # ------------------------------------------------------------------ data path
    def _convert_samples(self, samples):
        adc_factor = 1. / (1 << 23)
        count = 0
        for ptime, val in samples:
            if val == SAMPLE_ERROR_DESYNC or val == SAMPLE_ERROR_CFG_MISMATCH:
                self.last_error_count += 1
                break  # additional errors are duplicates
            samples[count] = (round(ptime, 6), val,
                              round(val * adc_factor, 9))
            count += 1
        del samples[count:]

    def _start_measurements(self):
        self.consecutive_fails = 0
        self.last_error_count = 0
        rest_ticks = self.mcu.seconds_to_clock(1. / (10. * self.sps))
        self.query_cs1237_cmd.send(
            [self.oid, rest_ticks, self.cfg_byte])
        logging.info("cs1237 %s: starting measurements", self.name)
        self.ffreader.note_start()

    def _finish_measurements(self):
        if self.printer.is_shutdown():
            return
        self.query_cs1237_cmd.send_wait_ack(
            [self.oid, 0, self.cfg_byte])
        self.ffreader.note_end()
        logging.info("cs1237 %s: finished measurements", self.name)

    def _process_batch(self, eventtime):
        prev_overflows = self.ffreader.get_last_overflows()
        prev_error_count = self.last_error_count
        samples = self.ffreader.pull_samples()
        self._convert_samples(samples)
        overflows = self.ffreader.get_last_overflows() - prev_overflows
        errors = self.last_error_count - prev_error_count
        if errors > 0:
            logging.error(
                "cs1237 %s: forced sensor restart due to error", self.name)
            self._finish_measurements()
            self._start_measurements()
        elif overflows > 0:
            self.consecutive_fails += 1
            if self.consecutive_fails > 4:
                logging.error(
                    "cs1237 %s: forced sensor restart due to overflows",
                    self.name)
                self._finish_measurements()
                self._start_measurements()
        else:
            self.consecutive_fails = 0
        return {
            'data':      samples,
            'errors':    self.last_error_count,
            'overflows': self.ffreader.get_last_overflows(),
        }


def CS1237(config):
    return CS1237Base(config)


# Public sensor-type registry for load_cell.py / load_cell_probe.py.
# Mainline expects each sensor module to publish a `<NAME>_SENSOR_TYPES`
# dict mapping `sensor_type` string → constructor callable. The
# constructor is invoked with the `[load_cell <name>]` section's config,
# so all cs1237 options (sclk_pin / sdo_pin / sample_rate / gain) live
# inside that same section — there is intentionally no separate
# `[cs1237 …]` config section, matching the hx71x pattern.
CS1237_SENSOR_TYPES = {
    "cs1237": CS1237,
}
