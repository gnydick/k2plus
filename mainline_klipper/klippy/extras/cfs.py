# cfs.py -- open host control layer for the Creality Filament System (CFS / "box")
#
# Copyright (C) 2026  K2 Plus mainline-integration project
# This file may be distributed under the terms of the GNU GPLv3 license.
#
# ===========================================================================
# WHAT THIS IS  (read before editing)
# ===========================================================================
# Open-Python replacement for the CONTROL LOGIC of Creality's closed host blob
# `box_wrapper.cpython-39.so` (the CFS multi-colour filament changer / "box").
# It exposes the box's LOW-LEVEL primitives -- motor run/stop, set speed, read
# the measuring-wheel encoder, read buffer / filament / RFID sensors -- and
# composes the headline behaviour, FEED-BY-DISTANCE, as a HOST-SIDE closed loop
# (run the feed motor, poll the encoder, stop at the target). This is the
# open-MMU philosophy (Happy Hare / AFC / ERCF): thin understood primitives +
# host orchestration, replacing the vendor's sealed cut->retract->extrude->wipe
# sequence.
#
# WHAT IT KEEPS (the floor, NOT replaced):
#   * serial_485_wrapper.cpython-39.so  -- the half-duplex RS485 transport. It
#     owns line-turnaround timing, prepends HEAD 0xF7, appends the CRC-8, and
#     moves bytes on /dev/ttyS6 @460800. We reuse its ONE public method exactly
#     as Creality's own readable `auto_addr_wrapper.py` does:
#         ret = serial.cmd_send_data_with_response(payload, timeout, report_err)
#     where payload = [addr, length, status, function_code, *data]  (no head/crc)
#     and   ret     = [head, addr, length, status, function_code, *data, crc].
#   * auto_addr_wrapper.py (READABLE) -- the RS485 discovery/addressing layer.
#     Keep `[auto_addr]` loaded; it assigns box addresses 0x01..0x04 and tracks
#     online status. This module targets a box by address (gcode ADDR=, default
#     from config) and does not re-implement discovery.
#
# Protocol spec + provenance (every constant below is cited there):
#   deliverables/cfs_rs485.md  (frame/CRC/addressing/catalog/payload, mig 0019)
#   rootfs/.../extras/auto_addr_wrapper.py  (readable wire-format oracle)
#   course RE-Masters ch.14 "A Bus and a Readable Oracle" (the design arc)
#
# ===========================================================================
# STATUS / HONEST CEILING  (compiles vs tested vs validated)
# ===========================================================================
#   * Protocol framing, the command catalog (op->function_code), and the
#     control-model decision (host-side, Model B) are CONFIRMED (mig 0019).
#   * This module COMPILES and its pure logic (frame build, CRC, response parse,
#     encoder decode, feed-target math) is UNIT-TESTED in
#     scratch/test_cfs.py -- self-consistent with our understanding of the wire.
#   * It is NOT validated against a real box. No CFS hardware was on the bench;
#     read-only file SSH only (no serial capture authorised). So it has never
#     exchanged a real frame.
#
# ===========================================================================
# THE THREE UNVERIFIED NUMBERS  (live-capture-gated, mig 0019 / deliverable §8)
# ---------------------------------------------------------------------------
# These were VERIFIED not statically recoverable (the motor callers compile to
# gcode-string + goto-soup; the slave that interprets them is a separate GD32
# binary). They are config-overridable so a bus capture or a cfs0_*.bin decode
# fills them in WITHOUT a code change:
#   (1) motor ACTION bytes  (stop / forward / backward) for cmd 0x06 / 0x07
#   (2) SET_MOTOR_SPEED byte units                       for cmd 0x09
#   (3) encoder COUNTS->MM factor + response byte layout for cmd 0x0E / 0x03
# The defaults below are LABELLED GUESSES. Because a wrong action byte could run
# a motor the wrong way (or not stop it), every MOTOR-DRIVING command is GATED
# behind `motor_constants_verified: 1`. Read-only queries are always available;
# use CFS_SEND to discover the constants on a known box, then set the config and
# flip the flag. See `‡ refresh-when` markers and the course's residual-by-kind
# lesson (ch.14 §6).
# ===========================================================================

import logging

# --- box-app command catalog (function_code) -- deliverables/cfs_rs485.md §4 ---
CMD = {
    'CREATE_CONNECT':               0x01,
    'GET_RFID':                     0x02,
    'GET_REMAIN_LEN':               0x03,
    'SET_BOX_MODE':                 0x04,
    'GET_BUFFER_STATE':             0x05,
    'CTRL_MATERIAL_MOTOR_ACTION':   0x06,
    'CTRL_CONNECTION_MOTOR_ACTION': 0x07,
    'GET_FILAMENT_SENSOR_STATE':    0x08,
    'SET_MOTOR_SPEED':              0x09,
    'GET_BOX_STATE':                0x0A,
    'GET_BOX_MODE':                 0x0C,
    'SET_PRE_LOADING':              0x0D,
    'MEASURING_WHEEL':              0x0E,
    'TIGHTEN_UP_ENABLE':            0x0F,
    'EXTRUDE_PROCESS':              0x10,
    'RETRUDE_PROCESS':              0x11,
    'EXTRUDE_PROCESS_MODEL2':       0x13,
    'GET_VERSION_SN':               0x14,
    'GET_HARDWARE_STATUS':          0x15,
    'COMMUNICATION_TEST':           0x55,
}
# Commands that physically move a motor -> gated behind motor_constants_verified.
_MOTOR_CMDS = frozenset((0x06, 0x07, 0x09, 0x0D, 0x0F, 0x10, 0x11, 0x13))

PACK_HEAD = 0xF7      # auto_addr_wrapper.PACK_HEAD
STATUS_OK = 0x00      # auto_addr_wrapper.STATUS_OK
POLY = 0x07           # CRC-8 poly (auto_addr_wrapper.POLY)
BROADCAST_ADDR_MB = 0xFE
MB_ADDR_RANGE = (0x01, 0x04)


def crc8(buf):
    """CRC-8, poly 0x07, init 0, MSB-first -- auto_addr_wrapper.crc8_cal.
    The transport blob computes this for TX; we use it to VERIFY responses (and
    it documents the format for a future raw-pyserial path)."""
    crc = 0
    for b in buf:
        crc ^= b & 0xFF
        for _ in range(8):
            crc = ((crc << 1) ^ POLY) & 0xFF if (crc & 0x80) else (crc << 1) & 0xFF
    return crc


def decode_uint(data, byteorder='big'):
    """Decode the response payload bytes as one unsigned int.
    ‡ refresh-when: a captured MEASURING_WHEEL/GET_REMAIN_LEN response fixes the
    real layout (width + byte order). Default big-endian is a LABELLED GUESS."""
    if not data:
        return 0
    return int.from_bytes(bytes(b & 0xFF for b in data),
                          'little' if byteorder == 'little' else 'big')


class CFSError(Exception):
    pass


class CFSBus:
    """Thin payload builder over the stock serial_485 object (the RS485 floor).
    Mirrors auto_addr_wrapper.send_package / data_handler exactly."""
    def __init__(self, printer, serial_name):
        self.printer = printer
        self.serial_name = serial_name
        self._serial = None

    def bind(self):
        # serial_485 registers as object "serial_485 <name>" (see box.cfg).
        self._serial = self.printer.lookup_object('serial_485 ' + self.serial_name)

    def transfer(self, addr, cmd, data=(), timeout=0.1, status=STATUS_OK,
                 report_err=False, verify_crc=True):
        """Send one frame and return the parsed response, or None on timeout.
        payload = [addr, len(data)+3, status, cmd, *data]; the transport adds
        HEAD 0xF7 + CRC. Returns a dict {addr,length,status,function_code,data,crc}."""
        if self._serial is None:
            self.bind()
        data = [int(d) & 0xFF for d in data]
        length = len(data) + 3                       # status + fn + data + crc
        payload = bytes([addr & 0xFF, length & 0xFF, status & 0xFF, cmd & 0xFF]
                        + data)
        ret = self._serial.cmd_send_data_with_response(payload, timeout, report_err)
        if ret is None:
            return None
        ret = bytes(ret)
        if len(ret) < 6:
            raise CFSError("short response (%d bytes): %s" % (len(ret), ret.hex()))
        resp = {
            'head':          ret[0],
            'addr':          ret[1],
            'length':        ret[2],
            'status':        ret[3],
            'function_code': ret[4],
            'data':          list(ret[5:-1]),
            'crc':           ret[-1],
        }
        if verify_crc:
            want = crc8([resp['length'], resp['status'], resp['function_code']]
                        + resp['data'])
            if want != resp['crc']:
                raise CFSError("bad response CRC: got 0x%02X want 0x%02X (%s)"
                               % (resp['crc'], want, ret.hex()))
        return resp


class CFS:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.reactor = self.printer.get_reactor()
        self.gcode = self.printer.lookup_object('gcode')
        self.name = config.get_name().split()[-1]
        # --- transport (reuse the stock serial_485 floor) ---
        self.bus = CFSBus(self.printer, config.get('bus', 'serial485'))
        self.default_addr = config.getint('default_addr',
                                          MB_ADDR_RANGE[0],
                                          minval=MB_ADDR_RANGE[0],
                                          maxval=MB_ADDR_RANGE[1])
        # --- timeouts (auto_addr_wrapper: short 0.05 / med 0.1 / long 1.0) ---
        self.query_timeout = config.getfloat('query_timeout', 0.1, above=0.)
        self.motor_timeout = config.getfloat('motor_timeout', 0.05, above=0.)
        # --- feed-by-distance loop tuning ---
        self.poll_interval = config.getfloat('encoder_poll_interval', 0.05,
                                             above=0.)
        self.feed_timeout = config.getfloat('feed_timeout', 120., above=0.)
        self.stall_polls = config.getint('feed_stall_polls', 20, minval=2)
        # --- THE THREE UNVERIFIED NUMBERS (config-overridable, see header) ---
        self.act = {
            'stop':     config.getint('motor_act_stop',     0, minval=0, maxval=255),
            'forward':  config.getint('motor_act_forward',  1, minval=0, maxval=255),
            'backward': config.getint('motor_act_backward', 2, minval=0, maxval=255),
        }
        self.default_speed = config.getint('motor_speed', 100, minval=0, maxval=255)
        self.counts_per_mm = config.getfloat('encoder_counts_per_mm', 1.0,
                                             above=0.)
        self.encoder_byteorder = config.getchoice('encoder_byteorder',
                                                  {'big': 'big', 'little': 'little'},
                                                  'big')
        # Safety gate: motor-driving commands refuse to run until a human has
        # validated the three numbers above (via CFS_SEND on a known box).
        self.motor_constants_verified = config.getboolean(
            'motor_constants_verified', False)
        # runtime
        self._feeding = False
        self._last = {}   # addr -> last encoder reading (diagnostics)
        self.printer.register_event_handler('klippy:connect', self._connect)
        self._register_gcode()

    def _connect(self):
        # serial_485 must be configured before [cfs]; bind now (not in __init__)
        # so config order is forgiving.
        try:
            self.bus.bind()
        except Exception as e:
            raise self.printer.config_error(
                "[cfs] cannot find serial_485 '%s' -- is [serial_485 %s] "
                "configured before [cfs]? (%s)"
                % (self.bus.serial_name, self.bus.serial_name, e))

    # ---------------------------------------------------------------- helpers
    def _addr(self, gcmd):
        return gcmd.get_int('ADDR', self.default_addr,
                            minval=MB_ADDR_RANGE[0], maxval=MB_ADDR_RANGE[1])

    def _require_verified(self, cmd):
        if cmd in _MOTOR_CMDS and not self.motor_constants_verified:
            raise self.gcode.error(
                "CFS: motor-driving command 0x%02X is BLOCKED -- the motor "
                "action/speed bytes are UNVERIFIED (live-capture-gated, see "
                "deliverables/cfs_rs485.md §8). Discover them with CFS_SEND on a "
                "known box, set motor_act_*/motor_speed/encoder_counts_per_mm in "
                "[cfs], then set 'motor_constants_verified: 1'." % cmd)

    def _xfer(self, addr, cmd, data=(), timeout=None, verify_crc=True):
        to = self.query_timeout if timeout is None else timeout
        resp = self.bus.transfer(addr, cmd, data, timeout=to, verify_crc=verify_crc)
        if resp is None:
            raise self.gcode.error(
                "CFS: no response from box 0x%02X (cmd 0x%02X). Offline? "
                "(check PRINT_ADDR_TABLE)" % (addr, cmd))
        if resp['status'] != STATUS_OK:
            raise self.gcode.error("CFS: box 0x%02X returned status 0x%02X "
                                   "(cmd 0x%02X)" % (addr, resp['status'], cmd))
        return resp

    # ------------------------------------------------- primitive box commands
    def ping(self, addr):
        return self.bus.transfer(addr, CMD['COMMUNICATION_TEST'],
                                 timeout=self.query_timeout) is not None

    def measuring_wheel(self, addr):
        """Read the box's measuring-wheel encoder -> raw counts."""
        resp = self._xfer(addr, CMD['MEASURING_WHEEL'])
        counts = decode_uint(resp['data'], self.encoder_byteorder)
        self._last[addr] = counts
        return counts

    def get_remain_len(self, addr, num):
        resp = self._xfer(addr, CMD['GET_REMAIN_LEN'], [num])
        return decode_uint(resp['data'], self.encoder_byteorder)

    def get_buffer_state(self, addr):
        return self._xfer(addr, CMD['GET_BUFFER_STATE'])['data']

    def get_filament_sensor_state(self, addr):
        return self._xfer(addr, CMD['GET_FILAMENT_SENSOR_STATE'])['data']

    def get_rfid(self, addr, num):
        return self._xfer(addr, CMD['GET_RFID'], [num])['data']

    def get_box_state(self, addr):
        return self._xfer(addr, CMD['GET_BOX_STATE'])['data']

    def get_hardware_status(self, addr):
        return self._xfer(addr, CMD['GET_HARDWARE_STATUS'])['data']

    def get_version_sn(self, addr):
        return self._xfer(addr, CMD['GET_VERSION_SN'])['data']

    def set_motor_speed(self, addr, speed):
        self._require_verified(CMD['SET_MOTOR_SPEED'])
        self._xfer(addr, CMD['SET_MOTOR_SPEED'], [speed], timeout=self.motor_timeout)

    def ctrl_material_motor(self, addr, act):
        self._require_verified(CMD['CTRL_MATERIAL_MOTOR_ACTION'])
        self._xfer(addr, CMD['CTRL_MATERIAL_MOTOR_ACTION'], [act],
                   timeout=self.motor_timeout)

    def ctrl_connection_motor(self, addr, act):
        self._require_verified(CMD['CTRL_CONNECTION_MOTOR_ACTION'])
        self._xfer(addr, CMD['CTRL_CONNECTION_MOTOR_ACTION'], [act],
                   timeout=self.motor_timeout)

    # ----------------------------------------------- feed-by-distance (Model B)
    def feed(self, addr, distance_mm, speed=None, direction='forward'):
        """Host-side closed loop: run the feed motor, poll the encoder, stop at
        the target distance. ALWAYS stops the motor (finally), even on timeout,
        stall, or shutdown. Returns the number of counts actually moved."""
        self._require_verified(CMD['CTRL_MATERIAL_MOTOR_ACTION'])
        if direction not in ('forward', 'backward'):
            raise self.gcode.error("CFS feed: direction must be forward/backward")
        target = int(round(abs(distance_mm) * self.counts_per_mm))
        start = self.measuring_wheel(addr)
        speed = self.default_speed if speed is None else speed
        moved = 0
        last_moved = 0
        idle_polls = 0
        deadline = self.reactor.monotonic() + self.feed_timeout
        self._feeding = True
        try:
            self.set_motor_speed(addr, speed)
            self.ctrl_material_motor(addr, self.act[direction])
            while moved < target:
                if self.printer.is_shutdown():
                    raise self.gcode.error("CFS feed: printer shutdown")
                now = self.reactor.monotonic()
                if now > deadline:
                    raise self.gcode.error(
                        "CFS feed: timeout after %.0fs (moved %d/%d counts)"
                        % (self.feed_timeout, moved, target))
                self.reactor.pause(now + self.poll_interval)
                cur = self.measuring_wheel(addr)
                moved = abs(cur - start)
                # stall guard: encoder not advancing => jam / wrong act byte
                if moved <= last_moved:
                    idle_polls += 1
                    if idle_polls >= self.stall_polls:
                        raise self.gcode.error(
                            "CFS feed: STALL -- encoder stopped advancing at "
                            "%d/%d counts (jam, or wrong motor_act_%s?)"
                            % (moved, target, direction))
                else:
                    idle_polls = 0
                    last_moved = moved
        finally:
            # motor MUST stop regardless of how we leave the loop
            try:
                self.ctrl_material_motor(addr, self.act['stop'])
            except Exception:
                logging.exception("CFS feed: failed to STOP motor on box 0x%02X "
                                  "-- check the box!" % addr)
            self._feeding = False
        return moved

    # --------------------------------------------------------------- gcode API
    def _register_gcode(self):
        g = self.gcode
        g.register_command('CFS_PING', self.cmd_CFS_PING,
                           desc="Ping a CFS box (COMMUNICATION_TEST 0x55).")
        g.register_command('CFS_STATUS', self.cmd_CFS_STATUS,
                           desc="Dump box state/buffer/sensor/hardware/version.")
        g.register_command('CFS_GET_ENCODER', self.cmd_CFS_GET_ENCODER,
                           desc="Read the measuring-wheel encoder (raw counts).")
        g.register_command('CFS_GET_BUFFER', self.cmd_CFS_GET_BUFFER,
                           desc="Read the buffer state.")
        g.register_command('CFS_GET_SENSOR', self.cmd_CFS_GET_SENSOR,
                           desc="Read the filament-sensor state.")
        g.register_command('CFS_GET_RFID', self.cmd_CFS_GET_RFID,
                           desc="Read a slot's RFID (NUM=lane).")
        g.register_command('CFS_GET_REMAIN', self.cmd_CFS_GET_REMAIN,
                           desc="Read a slot's remaining length (NUM=lane).")
        g.register_command('CFS_MOTOR', self.cmd_CFS_MOTOR,
                           desc="Run/stop the feed motor (gated; ACT=, DIR=).")
        g.register_command('CFS_SET_SPEED', self.cmd_CFS_SET_SPEED,
                           desc="Set feed motor speed (gated; SPEED=).")
        g.register_command('CFS_FEED', self.cmd_CFS_FEED,
                           desc="Feed-by-distance host loop (gated; DIST=mm).")
        g.register_command('CFS_SEND', self.cmd_CFS_SEND,
                           desc="Raw frame: CMD=0xNN [DATA=b,b,..] -- the "
                                "constant-discovery tool.")

    def cmd_CFS_PING(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS box 0x%02X: %s"
                          % (addr, "ONLINE" if self.ping(addr) else "no response"))

    def cmd_CFS_GET_ENCODER(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS 0x%02X encoder = %d counts (~%.2f mm @ %.3f cnt/mm "
                          "[UNVERIFIED])"
                          % (addr, self.measuring_wheel(addr),
                             self._last[addr] / self.counts_per_mm,
                             self.counts_per_mm))

    def cmd_CFS_GET_BUFFER(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS 0x%02X buffer = %s"
                          % (addr, self.get_buffer_state(addr)))

    def cmd_CFS_GET_SENSOR(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS 0x%02X filament sensor = %s"
                          % (addr, self.get_filament_sensor_state(addr)))

    def cmd_CFS_GET_RFID(self, gcmd):
        addr = self._addr(gcmd)
        num = gcmd.get_int('NUM', 0, minval=0)
        gcmd.respond_info("CFS 0x%02X RFID[%d] = %s"
                          % (addr, num, self.get_rfid(addr, num)))

    def cmd_CFS_GET_REMAIN(self, gcmd):
        addr = self._addr(gcmd)
        num = gcmd.get_int('NUM', 0, minval=0)
        gcmd.respond_info("CFS 0x%02X remain[%d] = %d (raw)"
                          % (addr, num, self.get_remain_len(addr, num)))

    def cmd_CFS_STATUS(self, gcmd):
        addr = self._addr(gcmd)
        lines = ["CFS box 0x%02X:" % addr,
                 "  online:   %s" % ("yes" if self.ping(addr) else "NO"),
                 "  box_state:%s" % self.get_box_state(addr),
                 "  buffer:   %s" % self.get_buffer_state(addr),
                 "  fsensor:  %s" % self.get_filament_sensor_state(addr),
                 "  hardware: %s" % self.get_hardware_status(addr),
                 "  version:  %s" % self.get_version_sn(addr),
                 "  encoder:  %d counts" % self.measuring_wheel(addr)]
        gcmd.respond_info("\n".join(lines))

    def cmd_CFS_SET_SPEED(self, gcmd):
        addr = self._addr(gcmd)
        speed = gcmd.get_int('SPEED', self.default_speed, minval=0, maxval=255)
        self.set_motor_speed(addr, speed)
        gcmd.respond_info("CFS 0x%02X motor speed set to %d" % (addr, speed))

    def cmd_CFS_MOTOR(self, gcmd):
        addr = self._addr(gcmd)
        if gcmd.get('ACT', None) is not None:
            act = gcmd.get_int('ACT', minval=0, maxval=255)   # raw act byte
        else:
            direction = gcmd.get('DIR', 'stop').lower()
            if direction not in self.act:
                raise self.gcode.error("CFS_MOTOR: DIR must be "
                                       "forward/backward/stop, or pass ACT=")
            act = self.act[direction]
        self.ctrl_material_motor(addr, act)
        gcmd.respond_info("CFS 0x%02X material motor act=%d" % (addr, act))

    def cmd_CFS_FEED(self, gcmd):
        addr = self._addr(gcmd)
        dist = gcmd.get_float('DIST', minval=0.)
        speed = gcmd.get_int('SPEED', self.default_speed, minval=0, maxval=255)
        direction = gcmd.get('DIR', 'forward').lower()
        moved = self.feed(addr, dist, speed=speed, direction=direction)
        gcmd.respond_info("CFS 0x%02X fed %s %.2f mm target -> %d counts moved "
                          "(~%.2f mm @ %.3f cnt/mm [UNVERIFIED])"
                          % (addr, direction, dist, moved,
                             moved / self.counts_per_mm, self.counts_per_mm))

    def cmd_CFS_SEND(self, gcmd):
        """Raw frame -- the tool for discovering the unverified constants on a
        known box. Queries are free; a motor-class CMD requires I_UNDERSTAND=1."""
        addr = self._addr(gcmd)
        cmd = gcmd.get_int('CMD', minval=0, maxval=255)
        raw = gcmd.get('DATA', '')
        data = []
        if raw:
            for tok in raw.replace(',', ' ').split():
                data.append(int(tok, 0) & 0xFF)
        if cmd in _MOTOR_CMDS and not self.motor_constants_verified:
            if not gcmd.get_int('I_UNDERSTAND', 0):
                raise self.gcode.error(
                    "CFS_SEND: cmd 0x%02X drives a motor and the constants are "
                    "UNVERIFIED. This is how you discover them -- but pass "
                    "I_UNDERSTAND=1 to confirm you accept the risk, and be ready "
                    "to power-cut." % cmd)
        to = self.motor_timeout if cmd in _MOTOR_CMDS else self.query_timeout
        resp = self.bus.transfer(addr, cmd, data, timeout=to, verify_crc=True)
        if resp is None:
            gcmd.respond_info("CFS_SEND 0x%02X cmd=0x%02X data=%s -> NO RESPONSE"
                              % (addr, cmd, data))
            return
        gcmd.respond_info("CFS_SEND 0x%02X cmd=0x%02X data=%s -> status=0x%02X "
                          "fn=0x%02X data=%s"
                          % (addr, cmd, data, resp['status'],
                             resp['function_code'], resp['data']))

    def get_status(self, eventtime):
        return {
            'feeding': self._feeding,
            'default_addr': self.default_addr,
            'motor_constants_verified': self.motor_constants_verified,
            'last_encoder': dict(self._last),
        }


def load_config(config):
    return CFS(config)


def load_config_prefix(config):
    return CFS(config)
