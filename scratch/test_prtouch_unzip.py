#!/usr/bin/env python3
"""Self-consistency test for prtouch_load_cell.unzip().

Encodes value lists with a reference encoder that mirrors prtouch_write_zip's
serialization (count byte | REVERSED 2-bit tile codes | LE signed deltas,
lst_data=0 at block start), then checks unzip() round-trips them.

IMPORTANT: this validates the DECODER LOGIC against our understanding of the
format. It does NOT prove the format matches the firmware — that needs a real
captured `resault_prtouch_pres` blob (see prtouch_mcu_protocol_inventory.md
CAVEATS: reversed tile order + the N%4==0 pad). Run: py -3 scratch/test_prtouch_unzip.py
"""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(__file__),
                                "..", "mainline_klipper", "klippy", "extras"))

# import only unzip() without triggering the relative imports at module top
import re
_src = open(os.path.join(os.path.dirname(__file__), "..", "mainline_klipper",
            "klippy", "extras", "prtouch_load_cell.py")).read()
_ns = {}
exec(re.search(r"^def unzip\(blob\):.*?\n(?=\nclass )", _src, re.S | re.M).group(0), _ns)
unzip = _ns["unzip"]


def zip_encode(values):
    """Reference encoder mirroring prtouch_write_zip@0001006c serialization."""
    last = 0
    codes = []
    data = bytearray()
    for v in values:
        oft = v - last
        last = v
        if -0x80 <= oft < 0x80:
            w, c = 1, 0
        elif -0x8000 <= oft < 0x8000:
            w, c = 2, 1
        elif -0x800000 <= oft < 0x800000:
            w, c = 3, 2
        else:
            w, c = 4, 3
        data += int(oft).to_bytes(w, 'little', signed=True)
        codes.append(c)
    count = len(values)
    n_tiles = (count + 3) >> 2
    tiles = bytearray(n_tiles)
    for i, c in enumerate(codes):
        tiles[i >> 2] |= (c & 3) << ((i & 3) << 1)
    tiles_rev = bytes(reversed(tiles))             # writer stores tile k at buf[~k]
    return bytes([count]) + tiles_rev + bytes(data)


CASES = [
    [],
    [5, 8],                                          # the smoke case
    [0, 1, -1, 127, -128],                           # 1-byte edges
    [4000, 10000, 9999, -32768, 32767],              # 2-byte deltas
    [0, 8_000_000, -8_000_000, 100],                 # 3/4-byte deltas
    list(range(0, 40, 3)),                           # >4 samples => multi-tile
    [1 << 20, (1 << 20) + 1, (1 << 20) - 5,          # mixed widths, 9 samples
     50, 50, -7, 9_000_000, -9_000_000, 0],
]


def main():
    ok = 0
    for vals in CASES:
        blob = zip_encode(vals)
        got = unzip(bytearray(blob))
        assert got == vals, "FAIL %r -> %r (blob=%s)" % (vals, got, blob.hex())
        ok += 1
    print("test_prtouch_unzip: %d/%d cases pass (decoder self-consistent)" % (ok, len(CASES)))
    print("NOTE: firmware-format validation still pending a captured blob.")


if __name__ == "__main__":
    main()
