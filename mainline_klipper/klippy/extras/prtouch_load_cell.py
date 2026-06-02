# prtouch -> mainline load_cell bridge (open-Python, KEEPS stock MCU firmware)
#
# Copyright (C) 2026  K2 Plus mainline-integration project
# This file may be distributed under the terms of the GNU GPLv3 license.
#
# ===========================================================================
# WHAT THIS IS  (read before editing)
# ===========================================================================
# Open-Python replacement for the SENSING CORE of Creality's closed host blob
# `prtouch_v3_wrapper.cpython-39.so`, for the path where we DO NOT reflash the
# GD32 nozzle MCU (it keeps Creality's stock firmware).
#
# It presents the SAME host interface as `cs1237.py` (get_mcu /
# get_samples_per_second / get_range / add_client / get_collector-feed via
# add_client / lookup_sensor_error + a <NAME>_SENSOR_TYPES dict), so mainline
# `load_cell` and the 13 feature modules consume it identically. The ONLY
# difference vs cs1237.py is the data path:
#
#   cs1237.py        : our flashed MCU driver streams via Klipper's standard
#                      `sensor_bulk_data` -> bulk_sensor.FixedFreqReader.
#   prtouch_load_cell: the STOCK firmware speaks the prtouch protocol -> we
#                      drive config/start/read/stop_prtouch_pres and decode the
#                      custom `resault_prtouch_pres` zip blobs ourselves, then
#                      feed them through the same BatchBulkHelper add_client API.
#
# Protocol spec + provenance: scratch/prtouch_mcu_protocol_inventory.md and
# understanding/ migration 0017. The floor (stays Creality's C on the MCU): the
# CS1237 register I/O, the FTR filter, and the trigger-hold comparator.
#
# STATUS: compiles; unzip() decoder unit-tested with synthetic data. NOT yet
# validated against a live printer (needs a deploy + a captured blob — see the
# unzip() CAVEATS and bench_validation_plan.md). The streaming sample path and
# the probe-arming helpers are implemented; get_bst_time trigger-Z refinement is
# left to the probe module (prtouch_probe.py) as a documented TODO.
#
# ===========================================================================
# PROBE CONTACT — RESOLVED (2026-06-01): the swap-pin hardware trigger
# ---------------------------------------------------------------------------
# Contact is NOT software-detected on the host. The nozzle MCU's prtouch
# trigger (min/max/add_hold, armed via start_prtouch_pres) asserts the swap pin
# in HARDWARE on contact (prtouch_pres_task@00010e50); that pin is wired to the
# main MCU input step_swap_pin = !PC7. This is the functional equivalent of
# mainline's MCU-side load-cell trigger (trigger_analog / load_cell_endstop);
# the host consumes it the standard mainline way (swap pin = config_endstop,
# homed via endstop_home + trsync + stepper_stop_on_trigger — all present in
# the stock main-MCU dict, verified 2026-06-01). The probe object lives in
# prtouch_probe.py; this sensor only ARMS/DISARMS the trigger and STREAMS force.
#
# NOTE: the prtouch acquisition is SINGLE-MODE — streaming (min==max) OR trigger
# (min!=max), never both. So continuous force streaming (this sensor's
# add_client path) and a probing tap (prtouch_probe) are sequenced, not
# simultaneous; the probe must ensure no streaming client is active when it arms
# the trigger.
# ===========================================================================

import logging, threading
from . import bulk_sensor
# Reuse the CS1237 config-register encoder — it's the same chip, same byte.
from .cs1237 import _encode_cfg, CS1237_SAMPLE_RATE_CHOICES, CS1237_GAIN_CHOICES

UPDATE_INTERVAL = 0.10
SAMPLE_NO_DATA = -0x80000000     # prtouch_write_zip sentinel (skipped sample)
# A streaming-mode hold value (min==max forces raw streaming, no trigger).
STREAM_HOLD = 0x7fffffff


def unzip(blob):
    """Decode a prtouch_write_zip blob into a list of absolute int values.

    Format (from prtouch_write_zip@0001006c / prtouch_read_zip@00010108):
      byte 0          : sample count N
      next ceil(N/4)  : 2-bit-per-sample TILE type codes (0..3 -> 1..4 bytes),
                        packed 4/byte. NOTE: serialized in REVERSE tile order
                        (the writer stored tile k at buf_data[~k]).
      remainder       : per-sample little-endian SIGNED deltas vs the previous
                        value; lst_data resets to 0 each blob, so sample 0 is
                        absolute. Width = (code + 1) bytes.

    CAVEATS (decomp-derived; VALIDATE against a captured `resault_prtouch_pres`
    blob before trusting): the reversed tile-byte ordering, and a possible +1
    trailing pad byte when N % 4 == 0.
    """
    if not blob:
        return []
    count = blob[0]
    if count == 0:
        return []
    n_tiles = (count + 3) >> 2
    tiles = blob[1:1 + n_tiles]
    data = blob[1 + n_tiles:]
    out = []
    running = 0
    pos = 0
    for i in range(count):
        tile_byte = tiles[n_tiles - 1 - (i >> 2)]      # reversed (see CAVEATS)
        code = (tile_byte >> ((i & 3) << 1)) & 0x3
        width = code + 1
        delta = int.from_bytes(data[pos:pos + width], 'little', signed=True)
        pos += width
        running += delta
        out.append(running)
    return out


class PrtouchLoadCellBase:
    """load_cell-compatible sensor backed by Creality's stock prtouch MCU
    firmware. Public API mirrors cs1237.CS1237Base."""

    def __init__(self, config):
        self.printer = printer = config.get_printer()
        self.name = config.get_name().split()[-1]
        self.sensor_type = "prtouch"
        self.last_error_count = 0
        self.overflows = 0

        # --- pins: swap (trigger loopback), clock, sdo -- all on the nozzle MCU
        ppins = printer.lookup_object('pins')
        clk = ppins.lookup_pin(config.get('clk_pin'))
        sdo = ppins.lookup_pin(config.get('sdo_pin'))
        swp = ppins.lookup_pin(config.get('swap_pin'))
        self.mcu = mcu = clk['chip']
        if sdo['chip'] is not mcu or swp['chip'] is not mcu:
            raise config.error(
                "prtouch %s: clk/sdo/swap pins must be on the same MCU"
                % (self.name,))
        self.clk_pin, self.sdo_pin, self.swp_pin = clk['pin'], sdo['pin'], swp['pin']

        # --- CS1237 cfg (reuse the cs1237 encoder; defaults match stock 0x3C)
        self.sps = config.getchoice('sample_rate', CS1237_SAMPLE_RATE_CHOICES,
                                    default=1280)
        self.gain = config.getchoice('gain', CS1237_GAIN_CHOICES, default=128)
        self.cfg_byte = _encode_cfg(self.sps, self.gain,
                                    config.getboolean('internal_reference', False))

        # --- trigger-hold thresholds: pres_tri_hold = min,max,add (stock 4000,10000,500)
        self.min_hold = config.getint('min_hold', 4000)
        self.max_hold = config.getint('max_hold', 10000)
        self.add_hold = config.getint('add_hold', 500)
        self.lmt_dead = config.getint('dead_zone', 0)
        self.ned_tftr = config.getint('despike_filter', 0)
        self.ned_hftr = config.getint('highpass_filter', 0)
        self.ned_lftr = config.getint('lowpass_filter', 0)
        self.acq_tick = None        # computed in _build_config (clock not ready here)

        self.oid = mcu.create_oid()

        # --- incoming-blob queue (filled in the serial thread, drained in batch)
        self._lock = threading.Lock()
        self._raw_q = []

        mcu.add_config_cmd(
            "config_prtouch_pres oid=%d idx=0 swp_pin=%s clk_pin=%s sdo_pin=%s"
            % (self.oid, self.swp_pin, self.clk_pin, self.sdo_pin))
        mcu.register_config_callback(self._build_config)

        self.start_cmd = self.read_cmd = self.stop_cmd = None
        mcu.register_response(self._handle_resault_pres,
                              "resault_prtouch_pres", self.oid)
        mcu.register_response(self._handle_ack, "ack_prtouch", self.oid)

        # Same batch helper / add_client contract as cs1237.py.
        self.batch_bulk = bulk_sensor.BatchBulkHelper(
            self.printer, self._process_batch,
            self._start_measurements, self._finish_measurements,
            UPDATE_INTERVAL)

        logging.info("prtouch %s: %d SPS / gain=%d / cfg=0x%02x / "
                     "swp=%s clk=%s sdo=%s / hold=%d,%d,%d",
                     self.name, self.sps, self.gain, self.cfg_byte,
                     self.swp_pin, self.clk_pin, self.sdo_pin,
                     self.min_hold, self.max_hold, self.add_hold)

    def _build_config(self):
        cq = self.mcu.alloc_command_queue()
        self.acq_tick = self.mcu.seconds_to_clock(1. / float(self.sps))
        self.start_cmd = self.mcu.lookup_command(
            "start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c"
            " ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i"
            " lmt_dead=%u", cq=cq)
        self.read_cmd = self.mcu.lookup_command(
            "read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c", cq=cq)
        self.stop_cmd = self.mcu.lookup_command(
            "stop_prtouch_pres oid=%c sta_swap=%c", cq=cq)

    # ----------------------------------------------------------- sensor API
    def get_mcu(self):
        return self.mcu

    def get_samples_per_second(self):
        return self.sps

    def get_range(self):
        return -0x800000, 0x7FFFFF        # 24-bit signed

    def lookup_sensor_error(self, code):
        return "prtouch: ack err=%d" % (code,)

    def add_client(self, callback):
        self.batch_bulk.add_client(callback)

    def setup_trigger_analog(self, trigger_analog_oid):
        # Path A: contact is the swap-pin HARDWARE endstop, not a host/
        # trigger_analog comparator. On stock firmware there is no
        # trigger_analog to attach (that would need our flashed MCU driver), so
        # this mainline hook is intentionally unsupported — configure the probe
        # as a swap-pin config_endstop (prtouch_probe.py).
        raise self.printer.config_error(
            "prtouch %s: no MCU trigger_analog on stock firmware; use the swap "
            "pin as a config_endstop probe (prtouch_probe / path A)."
            % (self.name,))

    # ----------------------------------------------- probe-arming helpers
    # Used by prtouch_probe.py. The acquisition is single-mode, so the caller
    # must ensure no streaming client is active before arming the trigger.
    def arm_trigger(self):
        """Arm the on-MCU contact trigger (min!=max). On contact the MCU
        asserts the swap pin -> the swap-pin endstop fires via trsync."""
        if self.start_cmd is None:
            raise self.printer.command_error("prtouch %s: not configured"
                                             % (self.name,))
        self.start_cmd.send([self.oid, self.cfg_byte, self.acq_tick,
                             self.ned_tftr, self.ned_hftr, self.ned_lftr,
                             self.min_hold, self.max_hold, self.add_hold,
                             self.lmt_dead])

    def disarm(self, leave_swap=0):
        if self.stop_cmd is not None and not self.printer.is_shutdown():
            self.stop_cmd.send([self.oid, leave_swap])

    def read_waveform(self, is_src=0, ch=0, idx=0, length=64):
        """Read back the buffered post-trigger waveform for get_bst_time
        refinement. NOTE: returns the raw response; decoding + the get_bst_time
        de-rotation/baseline/argmin port is TODO in prtouch_probe.py."""
        if self.read_cmd is None:
            raise self.printer.command_error("prtouch %s: not configured"
                                             % (self.name,))
        return self.read_cmd.send([self.oid, is_src, ch, idx, length])

    # ----------------------------------------------------------- data path
    def _handle_resault_pres(self, params):
        # Serial-response thread: do minimal work, just queue the raw blobs.
        # resault_prtouch_pres oid tri_chxs buf_len ch idx len ticks datas
        with self._lock:
            self._raw_q.append((bytes(params['ticks']), bytes(params['datas'])))

    def _handle_ack(self, params):
        if params.get('err'):
            self.last_error_count += 1
            logging.warning("prtouch %s: ack err=%s expar0=%s expar1=%s",
                            self.name, params['err'],
                            params.get('expar0'), params.get('expar1'))

    def _process_batch(self, eventtime):
        # Reactor-timer context: drain queued blobs, unzip, align ticks, emit.
        with self._lock:
            raw, self._raw_q = self._raw_q, []
        adc_factor = 1. / (1 << 23)
        samples = []
        for tick_blob, data_blob in raw:
            ticks = unzip(bytearray(tick_blob))
            datas = unzip(bytearray(data_blob))
            for tick, val in zip(ticks, datas):
                if val == SAMPLE_NO_DATA:
                    self.last_error_count += 1
                    continue
                # ticks are 32-bit MCU timer_read_time values -> print time
                clock = self.mcu.clock32_to_clock64(tick & 0xFFFFFFFF)
                ptime = self.mcu.clock_to_print_time(clock)
                samples.append((round(ptime, 6), val, round(val * adc_factor, 9)))
        return {
            'data': samples,
            'errors': self.last_error_count,
            'overflows': self.overflows,
        }

    def _start_measurements(self):
        # Continuous streaming feed for load_cell clients = min_hold==max_hold
        # (the firmware raw-streams instead of arming the trigger).
        with self._lock:
            self._raw_q = []
        self.last_error_count = 0
        self.start_cmd.send([self.oid, self.cfg_byte, self.acq_tick,
                             self.ned_tftr, self.ned_hftr, self.ned_lftr,
                             STREAM_HOLD, STREAM_HOLD, 0, self.lmt_dead])
        logging.info("prtouch %s: start streaming", self.name)

    def _finish_measurements(self):
        if self.stop_cmd is not None and not self.printer.is_shutdown():
            self.stop_cmd.send_wait_ack([self.oid, 0])
        logging.info("prtouch %s: stop streaming", self.name)


def PrtouchLoadCell(config):
    return PrtouchLoadCellBase(config)


# Registered with mainline load_cell/load_cell_probe the same way cs1237 is
# (extend cs1237_load_cell.patch, or a sibling patch, to merge this dict).
PRTOUCH_LOAD_CELL_SENSOR_TYPES = {
    "prtouch": PrtouchLoadCell,
}
