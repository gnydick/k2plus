# prtouch -> mainline load_cell bridge (open-Python, KEEPS stock MCU firmware)
#
# Copyright (C) 2026  K2 Plus mainline-integration project
# This file may be distributed under the terms of the GNU GPLv3 license.
#
# ===========================================================================
# WHAT THIS IS  (read before editing)
# ===========================================================================
# This is the open-Python replacement for the SENSING CORE of Creality's
# closed host blob `prtouch_v3_wrapper.cpython-39.so`, for the path where we
# DO NOT reflash the GD32 nozzle MCU (it keeps Creality's stock firmware).
#
# It presents the SAME host interface as `cs1237.py` (get_mcu /
# get_samples_per_second / get_range / add_client / setup_trigger_analog /
# lookup_sensor_error + a <NAME>_SENSOR_TYPES dict), so mainline `load_cell`
# and `load_cell_probe` — and therefore the 12 feature modules on top — consume
# it identically. The ONLY difference vs cs1237.py is the data path:
#
#   cs1237.py        : our flashed MCU driver streams via Klipper's standard
#                      `sensor_bulk_data` -> bulk_sensor.FixedFreqReader.
#   prtouch_load_cell: the STOCK firmware speaks the prtouch protocol -> we
#                      drive config/start/read/stop_prtouch_pres and decode the
#                      custom `resault_prtouch_pres` zip blobs ourselves.
#
# Protocol spec + provenance: scratch/prtouch_mcu_protocol_inventory.md and
# understanding/ migration 0017. The floor (stays Creality's C on the MCU): the
# CS1237 register I/O, the FTR filter, and the trigger-hold comparator.
#
# STATUS: SCAFFOLD. Config parse + MCU bindings + the zip decoder are real;
# the measurement/dispatch path and the probe-trigger wiring are stubbed and
# marked TODO. Not yet runnable. See the DESIGN DECISION block below.
# ===========================================================================

import logging

# Reuse the CS1237 config-register encoder — it's the same chip, same byte.
from .cs1237 import _encode_cfg, CS1237_SAMPLE_RATE_CHOICES, CS1237_GAIN_CHOICES

UPDATE_INTERVAL = 0.10
SAMPLE_NO_DATA = -0x80000000     # prtouch_write_zip sentinel (skipped sample)


# ===========================================================================
# PROBE CONTACT — RESOLVED (2026-06-01): the swap-pin hardware trigger
# ---------------------------------------------------------------------------
# Contact is NOT software-detected on the host. The nozzle MCU's prtouch
# trigger (min/max/add_hold, armed via start_prtouch_pres) asserts the swap pin
# in HARDWARE on contact (prtouch_pres_task@00010e50); that pin is wired to the
# main MCU input step_swap_pin = !PC7 (config_prtouch_step,
# prtouch_step_task@00011280). This is the functional equivalent of mainline's
# MCU-side load-cell trigger (trigger_analog / load_cell_endstop) — both detect
# on the MCU and emit a trsync trigger; mainline does NOT host-detect the tap
# either. So the host consumes it the standard mainline way: the swap pin is a
# `config_endstop`, homed via `endstop_home` + `trsync` +
# `stepper_stop_on_trigger` — ALL present in the stock main-MCU command dict
# (verified 2026-06-01 against evidence/2026-05-27_mcu0_F008_klipper_dict.json).
#
# Division of labour:
#   - THIS sensor: arm/disarm the nozzle trigger (start/stop_prtouch_pres) and
#     stream force samples (read_prtouch_pres -> resault) for force readout / PA
#     / get_bst_time trigger-Z refinement.
#   - the PROBE object: a swap-pin endstop driven by standard mainline trsync.
#     Open sub-step (next): reuse load_cell_probe with the swap pin as its
#     endstop, vs. a thin prtouch_probe that arms this sensor + homes the
#     swap-pin endstop. (Note: load_cell_probe's setup_trigger_analog hook
#     assumes an MCU comparator we don't have on stock fw — see below.)
# ===========================================================================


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
    blob from the bench logs before trusting):
      - the reversed tile-byte ordering, and
      - a possible +1 trailing pad byte when N % 4 == 0.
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

        # --- CS1237 cfg (reuse the cs1237 encoder; defaults match the stock 0x3C)
        self.sps = config.getchoice('sample_rate', CS1237_SAMPLE_RATE_CHOICES,
                                    default=1280)
        self.gain = config.getchoice('gain', CS1237_GAIN_CHOICES, default=128)
        self.cfg_byte = _encode_cfg(self.sps, self.gain,
                                    config.getboolean('internal_reference', False))

        # --- trigger-hold thresholds: pres_tri_hold = min,max,add (stock 4000,10000,500)
        self.min_hold = config.getint('min_hold', 4000)
        self.max_hold = config.getint('max_hold', 10000)
        self.add_hold = config.getint('add_hold', 500)
        self.lmt_dead = config.getint('dead_zone', 0)        # lmt_dead arming dead-zone
        # filter-stage enables (ned_tftr/hftr despike+highpass, ned_lftr EMA k)
        self.ned_tftr = config.getint('despike_filter', 0)
        self.ned_hftr = config.getint('highpass_filter', 0)
        self.ned_lftr = config.getint('lowpass_filter', 0)
        # acquisition tick interval (MCU clock ticks between samples)
        self.acq_tick = self.mcu.seconds_to_clock(1. / float(self.sps)) \
            if False else None   # TODO compute at _build_config (clock not ready here)

        self.oid = mcu.create_oid()
        self._clients = []

        mcu.add_config_cmd(
            "config_prtouch_pres oid=%d idx=0 swp_pin=%s clk_pin=%s sdo_pin=%s"
            % (self.oid, self.swp_pin, self.clk_pin, self.sdo_pin))
        mcu.register_config_callback(self._build_config)

        self.start_cmd = self.read_cmd = self.stop_cmd = None
        mcu.register_response(self._handle_resault_pres,
                              "resault_prtouch_pres", self.oid)
        mcu.register_response(self._handle_ack, "ack_prtouch", self.oid)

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
        self._clients.append(callback)

    def setup_trigger_analog(self, trigger_analog_oid):
        # Path A (resolved): contact is the swap-pin HARDWARE endstop, not a
        # host/trigger_analog comparator. On stock firmware there is no
        # trigger_analog to attach (that would need our flashed MCU driver), so
        # this mainline hook is intentionally unsupported — configure the probe
        # as a swap-pin config_endstop instead (see the PROBE CONTACT block).
        raise self.printer.config_error(
            "prtouch %s: no MCU trigger_analog on stock firmware; use the swap "
            "pin as a config_endstop probe (path A)." % (self.name,))

    # ----------------------------------------------------------- data path
    def _handle_resault_pres(self, params):
        # resault_prtouch_pres oid tri_chxs buf_len ch idx len ticks datas
        ticks = unzip(bytearray(params['ticks']))
        datas = unzip(bytearray(params['datas']))
        # TODO: align ticks (MCU clock32 -> clock64 -> print_time via clocksync),
        # drop SAMPLE_NO_DATA, dispatch (print_time, counts) batches to
        # self._clients in the bulk_sensor shape. Needs validation against a
        # real captured blob (see unzip() CAVEATS).
        logging.debug("prtouch %s: resault tri_chxs=%s n_ticks=%d n_datas=%d",
                      self.name, params.get('tri_chxs'), len(ticks), len(datas))

    def _handle_ack(self, params):
        if params.get('err'):
            self.last_error_count += 1
            logging.warning("prtouch %s: ack err=%s expar0=%s expar1=%s",
                            self.name, params['err'],
                            params.get('expar0'), params.get('expar1'))

    def _start_measurements(self):
        # Streaming mode for a continuous sample feed = min_hold == max_hold
        # (the firmware then raw-streams instead of arming the trigger).
        # TODO: this is the streaming path; the probing path (A/B) differs.
        raise NotImplementedError(
            "prtouch %s: _start_measurements streaming path TODO" % (self.name,))

    def _finish_measurements(self):
        if self.stop_cmd is not None and not self.printer.is_shutdown():
            self.stop_cmd.send([self.oid, 0])


def PrtouchLoadCell(config):
    return PrtouchLoadCellBase(config)


# Registered with mainline load_cell/load_cell_probe the same way cs1237 is
# (extend cs1237_load_cell.patch, or a sibling patch, to merge this dict).
PRTOUCH_LOAD_CELL_SENSOR_TYPES = {
    "prtouch": PrtouchLoadCell,
}
