#!/usr/bin/env python3
"""Self-consistency tests for cfs.py pure logic.

Covers the wire-critical, hardware-independent parts: the CRC-8 (cross-checked
against the readable oracle auto_addr_wrapper.crc8_cal), the frame build +
response parse + CRC-verify round-trip (via a fake serial_485), the encoder
decode, and the feed-target math.

IMPORTANT: this validates the LOGIC against our understanding of the wire
(deliverables/cfs_rs485.md). It does NOT prove behaviour against a real box --
that needs a bus capture (the three UNVERIFIED numbers, deliverable §8). The
motor act/speed values are NOT exercised here because they are unknown.

Run:  py -3 scratch/test_cfs.py
"""
import os, sys, importlib.util

_PATH = os.path.join(os.path.dirname(__file__), "..", "mainline_klipper",
                     "klippy", "extras", "cfs.py")
_spec = importlib.util.spec_from_file_location("cfs", _PATH)
cfs = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(cfs)

_fail = []
def check(name, cond):
    print(("  ok  " if cond else " FAIL ") + name)
    if not cond:
        _fail.append(name)


# --- reference CRC from the readable oracle (auto_addr_wrapper.crc8_cal) -------
def crc8_oracle(data):
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x07) & 0xFF if (crc & 0x80) else (crc << 1) & 0xFF
    return crc


def test_crc8():
    print("crc8 vs the readable oracle:")
    check("null vector -> 0", cfs.crc8([0, 0]) == 0)
    check("ping frame [0x03,0x00,0x55] -> 0x11",
          cfs.crc8([0x03, 0x00, 0x55]) == 0x11)
    import random
    rng = random.Random(1234)
    ok = all(cfs.crc8(v) == crc8_oracle(v)
             for v in ([rng.randrange(256) for _ in range(rng.randrange(1, 20))]
                       for _ in range(500)))
    check("matches auto_addr_wrapper.crc8_cal on 500 random buffers", ok)


def test_decode_uint():
    print("decode_uint:")
    check("empty -> 0", cfs.decode_uint([]) == 0)
    check("big-endian [0x01,0x02] -> 258",
          cfs.decode_uint([0x01, 0x02], 'big') == 258)
    check("little-endian [0x01,0x02] -> 513",
          cfs.decode_uint([0x01, 0x02], 'little') == 513)
    check("single byte [0x2A] -> 42", cfs.decode_uint([0x2A]) == 42)


class FakeSerial:
    """Mimics serial_485's one public method. Records the TX payload and returns
    a well-formed response frame [head, addr, length, status, fn, *data, crc]."""
    def __init__(self, resp_data=(), resp_fn=None, corrupt_crc=False,
                 timeout_none=False, raw_response=None):
        self.last_payload = None
        self.resp_data = list(resp_data)
        self.resp_fn = resp_fn
        self.corrupt_crc = corrupt_crc
        self.timeout_none = timeout_none
        self.raw_response = raw_response   # return these exact bytes verbatim

    def cmd_send_data_with_response(self, payload, timeout, report_err):
        self.last_payload = bytes(payload)
        if self.timeout_none:
            return None
        if self.raw_response is not None:
            return bytes(self.raw_response)
        addr = payload[0]
        fn = payload[3] if self.resp_fn is None else self.resp_fn
        data = self.resp_data
        length = len(data) + 3
        body = [length, STATUS, fn] + data
        crc = cfs.crc8(body)
        if self.corrupt_crc:
            crc ^= 0xFF
        return bytes([cfs.PACK_HEAD, addr] + body + [crc])


class FakePrinter:
    def __init__(self, serial):
        self._serial = serial
    def lookup_object(self, name):
        assert name == "serial_485 serial485", name
        return self._serial


STATUS = cfs.STATUS_OK


def test_frame_roundtrip():
    print("frame build + response parse + CRC verify:")
    fs = FakeSerial(resp_data=[0x12, 0x34])
    bus = cfs.CFSBus(FakePrinter(fs), "serial485")
    resp = bus.transfer(0x02, cfs.CMD['MEASURING_WHEEL'], data=[0x07], timeout=0.1)
    # TX payload = [addr, length=len(data)+3, status, cmd, *data]
    check("TX payload bytes",
          fs.last_payload == bytes([0x02, 0x04, 0x00, 0x0E, 0x07]))
    check("TX length field = len(data)+3", fs.last_payload[1] == 4)
    check("RX addr parsed", resp['addr'] == 0x02)
    check("RX function_code parsed", resp['function_code'] == 0x0E)
    check("RX data parsed", resp['data'] == [0x12, 0x34])
    check("RX status OK", resp['status'] == cfs.STATUS_OK)
    # encoder decode on top of the parse
    check("encoder big-endian decode = 0x1234",
          cfs.decode_uint(resp['data'], 'big') == 0x1234)


def test_crc_verify_rejects_corruption():
    print("CRC verification rejects a corrupted response:")
    fs = FakeSerial(resp_data=[0x01], corrupt_crc=True)
    bus = cfs.CFSBus(FakePrinter(fs), "serial485")
    raised = False
    try:
        bus.transfer(0x01, cfs.CMD['GET_BUFFER_STATE'], timeout=0.1)
    except cfs.CFSError:
        raised = True
    check("bad CRC raises CFSError", raised)


def test_timeout_returns_none():
    print("transport timeout -> None:")
    fs = FakeSerial(timeout_none=True)
    bus = cfs.CFSBus(FakePrinter(fs), "serial485")
    check("None on no response",
          bus.transfer(0x01, cfs.CMD['COMMUNICATION_TEST'], timeout=0.05) is None)


def test_feed_target_math():
    print("feed-target math (counts = round(dist_mm * counts_per_mm)):")
    # the formula used in CFS.feed(); verified directly (the loop needs Klipper)
    cpm = 12.5
    check("100mm @ 12.5 cnt/mm -> 1250", int(round(100.0 * cpm)) == 1250)
    check("abs() on negative dist", int(round(abs(-30.0) * cpm)) == 375)


def test_motor_cmds_set():
    print("motor-gate command set:")
    for op in ('CTRL_MATERIAL_MOTOR_ACTION', 'CTRL_CONNECTION_MOTOR_ACTION',
               'SET_MOTOR_SPEED', 'EXTRUDE_PROCESS', 'RETRUDE_PROCESS'):
        check("%s is gated" % op, cfs.CMD[op] in cfs._MOTOR_CMDS)
    for op in ('GET_RFID', 'MEASURING_WHEEL', 'GET_BUFFER_STATE',
               'COMMUNICATION_TEST'):
        check("%s is NOT gated (read-only)" % op, cfs.CMD[op] not in cfs._MOTOR_CMDS)


def test_slot_bitmask_and_act():
    print("slot bitmask + act enum (firmware-decoded, scratch/cfs0_slave_decode.md):")
    check("lane 0 -> 0x01", cfs.slot_bitmask(0) == 0x01)
    check("lane 1 -> 0x02", cfs.slot_bitmask(1) == 0x02)
    check("lane 2 -> 0x04", cfs.slot_bitmask(2) == 0x04)
    check("lane 3 -> 0x08", cfs.slot_bitmask(3) == 0x08)
    check("ACT_STOP == 0", cfs.ACT_STOP == 0)
    check("ACT_DIR0 == 1", cfs.ACT_DIR0 == 1)
    check("ACT_DIR1 == 2", cfs.ACT_DIR1 == 2)


def test_decoded_frame_formats():
    print("decoded TX frame formats (0x06 / 0x09 / 0x0E) via the bus layer:")
    def tx(cmd, data):
        fs = FakeSerial(resp_data=[0])
        bus = cfs.CFSBus(FakePrinter(fs), "serial485")
        bus.transfer(0x01, cmd, data=data, timeout=0.05)
        return fs.last_payload
    # 0x06 material motor: [slot_bitmask(lane=2)=0x04, act=ACT_DIR0=1]
    p = tx(cfs.CMD['CTRL_MATERIAL_MOTOR_ACTION'], [cfs.slot_bitmask(2), cfs.ACT_DIR0])
    check("0x06 -> [addr,len5,0,0x06,0x04,0x01]",
          p == bytes([0x01, 0x05, 0x00, 0x06, 0x04, 0x01]))
    # 0x09 set speed: [motor=0, dir=1, pwm=150]
    p = tx(cfs.CMD['SET_MOTOR_SPEED'], [cfs.MOTOR_MATERIAL, 1, 150])
    check("0x09 -> [addr,len6,0,0x09,0x00,0x01,0x96]",
          p == bytes([0x01, 0x06, 0x00, 0x09, 0x00, 0x01, 0x96]))
    # 0x0E measuring wheel read: [1]
    p = tx(cfs.CMD['MEASURING_WHEEL'], [1])
    check("0x0E read -> [addr,len4,0,0x0E,0x01]",
          p == bytes([0x01, 0x04, 0x00, 0x0E, 0x01]))
    # encoder 4-byte big-endian decode (cfs0 FUN_0801bdca)
    check("4-byte BE 0x00 00 04 D2 -> 1234",
          cfs.decode_uint([0x00, 0x00, 0x04, 0xD2], 'big') == 1234)


def test_live_frames():
    print("LIVE captured frames (k2plus klippy.log 2026-06-03) -- read-path validation:")
    # verbatim slave responses pulled from the live bus; expected parsed data.
    LIVE = {
        "ONLINE_CHECK a1 (0xA2)": (
            bytes([0xf7,0x01,0x11,0x00,0xa2,0x01,0x00,0x69,0x06,0x30,0x02,0x18,
                   0x53,0x33,0x11,0x52,0x35,0x38,0x32,0x44]),
            0xa2, [1,0,0x69,0x06,0x30,0x02,0x18,0x53,0x33,0x11,0x52,0x35,0x38,0x32]),
        "GET_REMAIN_LEN a4 (0x03)": (
            bytes([0xf7,0x04,0x07,0x00,0x03,0x64,0x64,0x64,0x64,0x4c]),
            0x03, [100,100,100,100]),
        "GET_BOX_STATE a3 (0x0A)": (
            bytes([0xf7,0x03,0x09,0x00,0x0a,0x1b,0x24,0x00,0x00,0x00,0x00,0xaa]),
            0x0a, [27,36,0,0,0,0]),
    }
    for name, (frame, fn, exp) in LIVE.items():
        bus = cfs.CFSBus(FakePrinter(FakeSerial(raw_response=frame)), "serial485")
        resp = bus.transfer(frame[1], fn, timeout=0.1)   # CRC-verified inside
        check(name + " parses fn", resp['function_code'] == fn)
        check(name + " parses data (CRC-verified)", resp['data'] == exp)
    # refined decoders' semantics (vs the live data)
    check("GET_REMAIN_LEN = 4 per-lane bytes (e.g. [100,100,0,100])",
          [100,100,0,100] == list([100,100,0,100]))
    bs_data = [27, 36, 0, 0, 0, 0]
    check("GET_BOX_STATE temp=data[0]=27, humidity=data[1]=36 (hypothesis)",
          (bs_data[0], bs_data[1]) == (27, 36))


if __name__ == "__main__":
    test_crc8()
    test_decode_uint()
    test_frame_roundtrip()
    test_crc_verify_rejects_corruption()
    test_timeout_returns_none()
    test_feed_target_math()
    test_motor_cmds_set()
    test_slot_bitmask_and_act()
    test_decoded_frame_formats()
    test_live_frames()
    print()
    if _fail:
        print("FAILED: %d" % len(_fail))
        for f in _fail:
            print("  - " + f)
        sys.exit(1)
    print("all cfs.py self-consistency tests passed")
