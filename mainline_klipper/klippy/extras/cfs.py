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
# (run the feed motor, poll the encoder, stop at the target). Open-MMU model
# (Happy Hare / AFC / ERCF): thin understood primitives + host orchestration.
#
# WHAT IT KEEPS (the floor, NOT replaced):
#   * serial_485_wrapper.cpython-39.so -- the half-duplex RS485 transport. It
#     prepends HEAD 0xF7, appends CRC-8, and moves bytes on /dev/ttyS6 @460800.
#     We reuse its one public method exactly as readable `auto_addr_wrapper.py`:
#         ret = serial.cmd_send_data_with_response(payload, timeout, report_err)
#     payload = [addr, length, status, function_code, *data]  (no head/crc)
#     ret     = [head, addr, length, status, function_code, *data, crc].
#   * auto_addr_wrapper.py (READABLE) -- RS485 discovery/addressing. Keep
#     `[auto_addr]` loaded; it assigns box addresses 0x01..0x04.
#
# Protocol spec + provenance:
#   deliverables/cfs_rs485.md          (host-side: frame/CRC/catalog/control-model)
#   scratch/cfs0_slave_decode.md       (slave-side: the motor/encoder semantics)
#   understanding/ migrations 0019-0023
#
# ===========================================================================
# PROTOCOL DECODED  (slave firmware RE, 2026-06-03 -- migration 0023)
# ---------------------------------------------------------------------------
# The motor/speed/encoder semantics were recovered from the cfs0 GD32 slave
# firmware (`fw/cfs/cfs0_*.bin`, RT-Thread, base 0x08010000). The box has TWO
# DC motors on AT8236/MS3791 H-bridges: motor 0 = MATERIAL/feed, motor 1 =
# CONNECTION/coupling. direction = a GPIO level (dir 0 / dir 1); speed = PWM
# duty (0-255). The RS485 handlers (cfs0 dispatcher FUN_0801c080):
#   0x06 CTRL_MATERIAL_MOTOR_ACTION : data=[slot_bitmask, act]   (FUN_0801b9de)
#   0x07 CTRL_CONNECTION_MOTOR_ACTION: data=[act]                (FUN_0801ba2a)
#   0x09 SET_MOTOR_SPEED           : data=[motor_sel, dir_sel, pwm]  (FUN_0801bad6)
#   0x0E MEASURING_WHEEL           : data=[0=reset | 1=read]     (FUN_0801bdca)
#                                    read reply = 4-byte BIG-ENDIAN raw count
# act enum (both motors): 0 = STOP, 1 = run dir 0, 2 = run dir 1.
# slot_bitmask: 1<<lane (lane A..D = 0x01/0x02/0x04/0x08); the slave decodes it
# to a lane index (FUN_0801b98c, == host ParseData.get_cmd_num).
#
# ===========================================================================
# WHAT STILL NEEDS A REAL BOX  (2 one-time confirmations, not protocol unknowns)
# ---------------------------------------------------------------------------
#   (A) DIRECTION SIGN: which act (1=dir0 vs 2=dir1) physically FEEDS filament
#       out toward the nozzle vs RETRACTS it. The firmware only toggles a GPIO;
#       the filament-direction depends on H-bridge wiring. `feed_act` config
#       (default 1) sets it; confirm by running act 1 and watching the filament.
#   (B) ENCODER counts->mm: the slave returns RAW counts; mm = counts /
#       `encoder_counts_per_mm`, a physical calibration (wheel circumference /
#       resolution). Default 1.0 -> set after measuring a known feed.
# Until (A)/(B) are set for YOUR box, motor-driving commands are GATED behind
# `motor_constants_verified: 1` (a wrong direction sign could retract when you
# meant to feed). Read-only queries always work. `‡ refresh-when:` a live box
# confirms (A)+(B), then flip the gate (next migration).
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

# Motor action enum (firmware-decoded, FUN_0801b9de / FUN_0801ba2a).
ACT_STOP = 0
ACT_DIR0 = 1
ACT_DIR1 = 2
# Motor selector for SET_MOTOR_SPEED (FUN_0801bad6).
MOTOR_MATERIAL = 0
MOTOR_CONNECTION = 1
# Operational-state enum from firmware FUN_0801c7e4 (the box state MACHINE). NOTE:
# this is NOT what GET_BOX_STATE (0x0A) returns on the wire -- a live capture shows
# 0x0A is a temp/humidity status block (see get_box_state). This enum likely maps to
# GET_BOX_MODE (0x0C) or an internal field; kept for reference (confirm with a capture).
BOX_STATES = {0: 'IDLE', 1: 'PRELOAD', 2: 'PRINT', 3: 'RELOAD', 4: 'ERROR', 5: 'TEST'}

PACK_HEAD = 0xF7      # auto_addr_wrapper.PACK_HEAD
STATUS_OK = 0x00      # auto_addr_wrapper.STATUS_OK
POLY = 0x07           # CRC-8 poly (auto_addr_wrapper.POLY)
BROADCAST_ADDR_MB = 0xFE
MB_ADDR_RANGE = (0x01, 0x04)


def crc8(buf):
    """CRC-8, poly 0x07, init 0, MSB-first -- auto_addr_wrapper.crc8_cal /
    cfs0 FUN_0801b7f0. The transport blob computes this for TX; we use it to
    VERIFY responses (and it documents the format for a future raw-pyserial path)."""
    crc = 0
    for b in buf:
        crc ^= b & 0xFF
        for _ in range(8):
            crc = ((crc << 1) ^ POLY) & 0xFF if (crc & 0x80) else (crc << 1) & 0xFF
    return crc


def decode_uint(data, byteorder='big'):
    """Decode the response payload bytes as one unsigned int. The slave sends the
    measuring-wheel count as 4 bytes BIG-ENDIAN (cfs0 FUN_0801bdca byte-reverse)."""
    if not data:
        return 0
    return int.from_bytes(bytes(b & 0xFF for b in data),
                          'little' if byteorder == 'little' else 'big')


def slot_bitmask(lane):
    """Lane index 0..3 (A..D) -> the one-hot bitmask the 0x06 handler decodes."""
    return 1 << (lane & 0x03)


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
        self.default_addr = config.getint('default_addr', MB_ADDR_RANGE[0],
                                          minval=MB_ADDR_RANGE[0],
                                          maxval=MB_ADDR_RANGE[1])
        self.default_lane = config.getint('default_lane', 0, minval=0, maxval=3)
        # --- timeouts (auto_addr_wrapper: short 0.05 / med 0.1 / long 1.0) ---
        self.query_timeout = config.getfloat('query_timeout', 0.1, above=0.)
        self.motor_timeout = config.getfloat('motor_timeout', 0.05, above=0.)
        # --- feed-by-distance loop tuning ---
        self.poll_interval = config.getfloat('encoder_poll_interval', 0.05, above=0.)
        self.feed_timeout = config.getfloat('feed_timeout', 120., above=0.)
        self.stall_polls = config.getint('feed_stall_polls', 20, minval=2)
        # --- motor params. The act ENUM is firmware-decoded (0=stop,1=dir0,2=dir1);
        #     `feed_act` is the one-time DIRECTION-SIGN choice (which act feeds out)
        #     and `encoder_counts_per_mm` the one-time calibration. See header. ---
        self.feed_act = config.getint('feed_act', ACT_DIR0, minval=1, maxval=2)
        self.retract_act = ACT_DIR1 if self.feed_act == ACT_DIR0 else ACT_DIR0
        self.default_pwm = config.getint('motor_pwm', 100, minval=1, maxval=255)
        self.counts_per_mm = config.getfloat('encoder_counts_per_mm', 1.0, above=0.)
        self.encoder_byteorder = config.getchoice(
            'encoder_byteorder', {'big': 'big', 'little': 'little'}, 'big')
        # Safety gate: a wrong direction-sign could retract when you meant to feed,
        # so directional motor commands refuse until you confirm (A)+(B) on a box.
        self.motor_constants_verified = config.getboolean(
            'motor_constants_verified', False)
        # runtime
        self._feeding = False
        self._last = {}   # addr -> last encoder reading (diagnostics)
        self.printer.register_event_handler('klippy:connect', self._connect)
        self._register_gcode()

    def _connect(self):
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

    def _lane(self, gcmd):
        return gcmd.get_int('LANE', self.default_lane, minval=0, maxval=3)

    def _require_verified(self, cmd):
        if cmd in _MOTOR_CMDS and not self.motor_constants_verified:
            raise self.gcode.error(
                "CFS: motor-driving command 0x%02X is BLOCKED. The protocol is "
                "decoded, but you must confirm on YOUR box (1) which act feeds vs "
                "retracts -> set `feed_act`, and (2) `encoder_counts_per_mm`, then "
                "set `motor_constants_verified: 1`. See cfs.py header + cfs.cfg. "
                "(Use CFS_SEND / CFS_MOTOR ACT=0 stop is always safe.)" % cmd)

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
        """Read the measuring-wheel encoder -> raw counts (0x0E sub=1)."""
        resp = self._xfer(addr, CMD['MEASURING_WHEEL'], [1])
        counts = decode_uint(resp['data'], self.encoder_byteorder)
        self._last[addr] = counts
        return counts

    def measuring_wheel_reset(self, addr):
        """Zero the measuring-wheel counter (0x0E sub=0)."""
        self._xfer(addr, CMD['MEASURING_WHEEL'], [0])
        self._last[addr] = 0

    def get_remain_len(self, addr, lane=0):
        """0x03 -> 4 PER-LANE remaining-fill bytes [A,B,C,D], 0-100. Confirmed
        from live frames (e.g. [100,100,0,100] = lane C empty), NOT a single int.
        Returns the 4-byte list."""
        return self._xfer(addr, CMD['GET_REMAIN_LEN'], [slot_bitmask(lane)])['data']

    def get_buffer_state(self, addr):
        return self._xfer(addr, CMD['GET_BUFFER_STATE'])['data']

    def get_filament_sensor_state(self, addr):
        return self._xfer(addr, CMD['GET_FILAMENT_SENSOR_STATE'])['data']

    def get_rfid(self, addr, lane):
        return self._xfer(addr, CMD['GET_RFID'], [slot_bitmask(lane)])['data']

    def get_box_state(self, addr):
        """0x0A -> 6-byte status block. Live frames show [b0, b1, 0,0,0,0] with
        b0 ~26-27 (stable) and b1 ~34-41 (drifting) -> HYPOTHESIS b0=temp degC,
        b1=humidity %% (the CFS has a temp/humidity sensor). The operational-state
        enum (0=IDLE..5=TEST, firmware FUN_0801c7e4) is a SEPARATE field/command,
        NOT this response."""
        data = self._xfer(addr, CMD['GET_BOX_STATE'])['data']
        return {'raw': data,
                'temp_c': data[0] if len(data) > 0 else None,        # HYPOTHESIS
                'humidity_pct': data[1] if len(data) > 1 else None}  # HYPOTHESIS

    def get_hardware_status(self, addr):
        return self._xfer(addr, CMD['GET_HARDWARE_STATUS'])['data']

    def get_version_sn(self, addr):
        return self._xfer(addr, CMD['GET_VERSION_SN'])['data']

    def set_motor_speed(self, addr, motor, direction, pwm):
        """0x09: store the PWM duty (0-255) for (motor 0/1, dir 0/1)."""
        self._require_verified(CMD['SET_MOTOR_SPEED'])
        self._xfer(addr, CMD['SET_MOTOR_SPEED'],
                   [motor & 1, direction & 1, pwm & 0xFF], timeout=self.motor_timeout)

    def ctrl_material_motor(self, addr, lane, act):
        """0x06: act 0=stop / 1=dir0 / 2=dir1 on the feed motor for `lane`."""
        self._require_verified(CMD['CTRL_MATERIAL_MOTOR_ACTION'])
        self._xfer(addr, CMD['CTRL_MATERIAL_MOTOR_ACTION'],
                   [slot_bitmask(lane), act], timeout=self.motor_timeout)

    def ctrl_connection_motor(self, addr, act):
        """0x07: act 0=stop / 1=dir0 / 2=dir1 on the connection/coupling motor."""
        self._require_verified(CMD['CTRL_CONNECTION_MOTOR_ACTION'])
        self._xfer(addr, CMD['CTRL_CONNECTION_MOTOR_ACTION'], [act],
                   timeout=self.motor_timeout)

    # ----------------------------------------------- feed-by-distance (Model B)
    def feed(self, addr, lane, distance_mm, pwm=None, direction='feed'):
        """Host-side closed loop: set the feed motor speed, run it, poll the
        encoder, stop at the target distance. ALWAYS stops the motor (finally),
        even on timeout, stall, or shutdown. Returns the counts actually moved."""
        self._require_verified(CMD['CTRL_MATERIAL_MOTOR_ACTION'])
        if direction == 'feed':
            act = self.feed_act
        elif direction in ('retract', 'back'):
            act = self.retract_act
        else:
            raise self.gcode.error("CFS feed: direction must be feed/retract")
        pwm = self.default_pwm if pwm is None else pwm
        target = int(round(abs(distance_mm) * self.counts_per_mm))
        # speed is stored per (motor, dir); set it for this run's direction
        self.set_motor_speed(addr, MOTOR_MATERIAL, act - 1, pwm)
        self.measuring_wheel_reset(addr)
        moved = 0
        last_moved = 0
        idle_polls = 0
        deadline = self.reactor.monotonic() + self.feed_timeout
        self._feeding = True
        try:
            self.ctrl_material_motor(addr, lane, act)
            while moved < target:
                if self.printer.is_shutdown():
                    raise self.gcode.error("CFS feed: printer shutdown")
                now = self.reactor.monotonic()
                if now > deadline:
                    raise self.gcode.error(
                        "CFS feed: timeout after %.0fs (moved %d/%d counts)"
                        % (self.feed_timeout, moved, target))
                self.reactor.pause(now + self.poll_interval)
                moved = self.measuring_wheel(addr)     # reset to 0 at start
                if moved <= last_moved:
                    idle_polls += 1
                    if idle_polls >= self.stall_polls:
                        raise self.gcode.error(
                            "CFS feed: STALL -- encoder stopped advancing at "
                            "%d/%d counts (jam, buffer limit, or wrong feed_act?)"
                            % (moved, target))
                else:
                    idle_polls = 0
                    last_moved = moved
        finally:
            try:
                self.ctrl_material_motor(addr, lane, ACT_STOP)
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
        g.register_command('CFS_RESET_ENCODER', self.cmd_CFS_RESET_ENCODER,
                           desc="Zero the measuring-wheel counter.")
        g.register_command('CFS_GET_BUFFER', self.cmd_CFS_GET_BUFFER,
                           desc="Read the buffer state.")
        g.register_command('CFS_GET_SENSOR', self.cmd_CFS_GET_SENSOR,
                           desc="Read the filament-sensor state.")
        g.register_command('CFS_GET_RFID', self.cmd_CFS_GET_RFID,
                           desc="Read a lane's RFID (LANE=0..3).")
        g.register_command('CFS_GET_REMAIN', self.cmd_CFS_GET_REMAIN,
                           desc="Read a lane's remaining length (LANE=0..3).")
        g.register_command('CFS_MOTOR', self.cmd_CFS_MOTOR,
                           desc="Run/stop the feed motor (gated; LANE=, ACT=/DIR=).")
        g.register_command('CFS_SET_SPEED', self.cmd_CFS_SET_SPEED,
                           desc="Set a motor PWM (gated; MOTOR= DIR= PWM=).")
        g.register_command('CFS_FEED', self.cmd_CFS_FEED,
                           desc="Feed-by-distance host loop (gated; LANE= DIST=mm).")
        g.register_command('CFS_SEND', self.cmd_CFS_SEND,
                           desc="Raw frame: CMD=0xNN [DATA=b,b,..] (the probe tool).")

    def cmd_CFS_PING(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS box 0x%02X: %s"
                          % (addr, "ONLINE" if self.ping(addr) else "no response"))

    def cmd_CFS_GET_ENCODER(self, gcmd):
        addr = self._addr(gcmd)
        counts = self.measuring_wheel(addr)
        gcmd.respond_info("CFS 0x%02X encoder = %d counts (~%.2f mm @ %.3f cnt/mm)"
                          % (addr, counts, counts / self.counts_per_mm,
                             self.counts_per_mm))

    def cmd_CFS_RESET_ENCODER(self, gcmd):
        addr = self._addr(gcmd)
        self.measuring_wheel_reset(addr)
        gcmd.respond_info("CFS 0x%02X encoder reset to 0" % addr)

    def cmd_CFS_GET_BUFFER(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS 0x%02X buffer = %s" % (addr, self.get_buffer_state(addr)))

    def cmd_CFS_GET_SENSOR(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS 0x%02X filament sensor = %s"
                          % (addr, self.get_filament_sensor_state(addr)))

    def cmd_CFS_GET_RFID(self, gcmd):
        addr = self._addr(gcmd)
        lane = self._lane(gcmd)
        gcmd.respond_info("CFS 0x%02X RFID[lane %d] = %s"
                          % (addr, lane, self.get_rfid(addr, lane)))

    def cmd_CFS_GET_REMAIN(self, gcmd):
        addr = self._addr(gcmd)
        gcmd.respond_info("CFS 0x%02X remain per-lane [A,B,C,D] = %s"
                          % (addr, self.get_remain_len(addr)))

    def cmd_CFS_STATUS(self, gcmd):
        addr = self._addr(gcmd)
        bs = self.get_box_state(addr)
        lines = ["CFS box 0x%02X:" % addr,
                 "  online:      %s" % ("yes" if self.ping(addr) else "NO"),
                 "  temp/hum:    %s C / %s %% (hypothesis; raw %s)"
                 % (bs['temp_c'], bs['humidity_pct'], bs['raw']),
                 "  remain ABCD: %s" % self.get_remain_len(addr),
                 "  buffer:      %s" % self.get_buffer_state(addr),
                 "  fsensor:     %s" % self.get_filament_sensor_state(addr),
                 "  hardware:    %s" % self.get_hardware_status(addr),
                 "  version:     %s" % self.get_version_sn(addr),
                 "  encoder:     %d counts" % self.measuring_wheel(addr)]
        gcmd.respond_info("\n".join(lines))

    def cmd_CFS_SET_SPEED(self, gcmd):
        addr = self._addr(gcmd)
        motor = gcmd.get_int('MOTOR', MOTOR_MATERIAL, minval=0, maxval=1)
        direction = gcmd.get_int('DIR', 0, minval=0, maxval=1)
        pwm = gcmd.get_int('PWM', self.default_pwm, minval=0, maxval=255)
        self.set_motor_speed(addr, motor, direction, pwm)
        gcmd.respond_info("CFS 0x%02X motor %d dir %d PWM = %d"
                          % (addr, motor, direction, pwm))

    def cmd_CFS_MOTOR(self, gcmd):
        addr = self._addr(gcmd)
        lane = self._lane(gcmd)
        if gcmd.get('ACT', None) is not None:
            act = gcmd.get_int('ACT', minval=0, maxval=2)
        else:
            d = gcmd.get('DIR', 'stop').lower()
            act = {'stop': ACT_STOP, 'feed': self.feed_act,
                   'retract': self.retract_act, 'back': self.retract_act}.get(d)
            if act is None:
                raise self.gcode.error("CFS_MOTOR: DIR=stop/feed/retract, or ACT=0/1/2")
        motor = gcmd.get('MOTOR', 'material').lower()
        if motor in ('connection', 'conn', '1'):
            self.ctrl_connection_motor(addr, act)
            gcmd.respond_info("CFS 0x%02X connection motor act=%d" % (addr, act))
        else:
            self.ctrl_material_motor(addr, lane, act)
            gcmd.respond_info("CFS 0x%02X material motor lane %d act=%d"
                              % (addr, lane, act))

    def cmd_CFS_FEED(self, gcmd):
        addr = self._addr(gcmd)
        lane = self._lane(gcmd)
        dist = gcmd.get_float('DIST', minval=0.)
        pwm = gcmd.get_int('PWM', self.default_pwm, minval=1, maxval=255)
        direction = gcmd.get('DIR', 'feed').lower()
        moved = self.feed(addr, lane, dist, pwm=pwm, direction=direction)
        gcmd.respond_info("CFS 0x%02X lane %d %s %.2f mm target -> %d counts "
                          "(~%.2f mm @ %.3f cnt/mm)"
                          % (addr, lane, direction, dist, moved,
                             moved / self.counts_per_mm, self.counts_per_mm))

    def cmd_CFS_SEND(self, gcmd):
        """Raw frame -- bench probe. Queries free; a motor-class CMD needs I_UNDERSTAND=1."""
        addr = self._addr(gcmd)
        cmd = gcmd.get_int('CMD', minval=0, maxval=255)
        raw = gcmd.get('DATA', '')
        data = [int(t, 0) & 0xFF for t in raw.replace(',', ' ').split()] if raw else []
        if cmd in _MOTOR_CMDS and not self.motor_constants_verified:
            if not gcmd.get_int('I_UNDERSTAND', 0):
                raise self.gcode.error(
                    "CFS_SEND: cmd 0x%02X drives a motor and the direction sign is "
                    "unconfirmed. Pass I_UNDERSTAND=1 and be ready to power-cut." % cmd)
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
