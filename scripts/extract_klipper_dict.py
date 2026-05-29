#!/usr/bin/env python3
# Extract the embedded zlib-compressed Klipper data dictionary from an MCU .bin.
# (Bash/Python port of extract_klipper_dict.ps1.)
#
# Klipper bakes out/klipper.dict (zlib-compressed JSON) into the firmware so it can
# serve it to the host on `identify`. A zlib stream starts with a 2-byte header
# (0x78 followed by 0x9c / 0xda / 0x01) + raw DEFLATE + 4-byte adler32. We scan for
# that header and try to inflate; the dict is the blob that inflates to JSON.
#
# usage: extract_klipper_dict.py <input.bin> [out.json]
import sys
import zlib

if len(sys.argv) < 2:
    sys.exit("usage: extract_klipper_dict.py <input.bin> [out.json]")
in_file = sys.argv[1]
out_file = sys.argv[2] if len(sys.argv) > 2 else None

with open(in_file, "rb") as fh:
    data = fh.read()

best = None
for i in range(len(data) - 2):
    if data[i] != 0x78:
        continue
    if data[i + 1] not in (0x9C, 0xDA, 0x01):
        continue
    try:
        # full zlib stream (header + adler32); zlib.decompress validates it.
        out = zlib.decompress(data[i:])
    except zlib.error:
        try:
            # fall back to raw DEFLATE if the trailing adler32 is truncated.
            out = zlib.decompressobj(-zlib.MAX_WBITS).decompress(data[i + 2:])
        except zlib.error:
            continue
    if len(out) > 200:
        txt = out.decode("ascii", "replace")
        if txt[:1] == "{" or "commands" in txt:
            print("FOUND zlib dict at offset 0x%X -> %d bytes inflated" % (i, len(out)))
            best = txt
            break

if best is None:
    print("No Klipper dictionary found.")
    sys.exit(1)
if out_file:
    with open(out_file, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(best)
    print("wrote " + out_file)
else:
    print(best)
