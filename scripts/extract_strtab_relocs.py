#!/usr/bin/env python3
# Extract a Cython __pyx_string_tab from a PIE 32-bit-LE ARM shared object by
# walking .rel.dyn dynamic relocations. (Bash/Python port of the original
# PowerShell implementation — same algorithm, same output format.)
#
# Why this works: each __pyx_string_tab[] entry has
#     { PyObject **target;  // slot in .bss/.data/.got  (needs a reloc)
#       const char  *s;     // ptr in .rodata           (needs a reloc)
#       Py_ssize_t   n;     // static length, no reloc
#       const char  *enc;   // NULL, no reloc
#       ...flags... }
# So an entry shows up as TWO adjacent relocations at vaddr V and V+4 whose
# addends point into .bss/.data/.got and .rodata respectively, with a static
# 4-byte length at V+8 that equals strlen(s) (Cython 0.29.x) or strlen(s)+1.
#
# Image is PIE -> R_ARM_RELATIVE (type 23) / R_ARM_ABS32 (type 2, sym 0)
# addends ARE the target vaddrs. Ghidra rebases the image by +0x10000 on
# display, so we emit both the raw ELF vaddr and the Ghidra address.
#
# usage: extract_strtab_relocs.py <input.so> <output.tsv>
import sys
import struct

if len(sys.argv) != 3:
    sys.exit("usage: extract_strtab_relocs.py <input.so> <output.tsv>")
in_path, out_path = sys.argv[1], sys.argv[2]

with open(in_path, "rb") as fh:
    data = fh.read()


def u32(off):
    return struct.unpack_from("<I", data, off)[0]


def u16(off):
    return struct.unpack_from("<H", data, off)[0]


# --- ELF section header table walk -----------------------------------------
e_shoff   = u32(0x20)
e_shentsz = u16(0x2E)
e_shnum   = u16(0x30)
e_shstrndx = u16(0x32)
shstrtab_off = u32(e_shoff + e_shstrndx * e_shentsz + 0x10)


def ascii_str(raw):
    """Mimic .NET Encoding.ASCII.GetString: bytes >= 0x80 become '?'."""
    return "".join(chr(b) if b < 0x80 else "?" for b in raw)


def sec_name(name_off):
    p = shstrtab_off + name_off
    e = p
    while e < len(data) and data[e] != 0:
        e += 1
    return ascii_str(data[p:e])


SHT_NOBITS = 8
sections = []
for i in range(e_shnum):
    h = e_shoff + i * e_shentsz
    sections.append({
        "name":    sec_name(u32(h)),
        "type":    u32(h + 4),
        "vaddr":   u32(h + 0xC),
        "fileoff": u32(h + 0x10),
        "size":    u32(h + 0x14),
    })


def find_sec(name):
    for s in sections:
        if s["name"] == name:
            return s
    return None


rodata = find_sec(".rodata")
reldyn = find_sec(".rel.dyn")
bss    = find_sec(".bss")
dat    = find_sec(".data")
got    = find_sec(".got")
print("sections: .rodata 0x%x+%d; .data 0x%x+%d; .bss 0x%x+%d; "
      ".rel.dyn @file 0x%x (%d bytes)" % (
          rodata["vaddr"], rodata["size"], dat["vaddr"], dat["size"],
          bss["vaddr"], bss["size"], reldyn["fileoff"], reldyn["size"]))


def v2f(v):
    """vaddr -> file offset (None for .bss, which has no file bytes)."""
    for s in sections:
        if s["type"] == SHT_NOBITS:
            continue
        if s["vaddr"] <= v < s["vaddr"] + s["size"]:
            return s["fileoff"] + (v - s["vaddr"])
    return None


rodata_lo, rodata_hi = rodata["vaddr"], rodata["vaddr"] + rodata["size"]
# include .got + .data + .bss (any RW global slot)
bss_lo = got["vaddr"] if got else dat["vaddr"]
bss_hi = bss["vaddr"] + bss["size"]

# --- read relocations: entry = (r_offset u32, r_info u32) -------------------
rel_addend = {}   # r_offset (vaddr) -> addend (u32 read at that vaddr's file off)
rel_count = reldyn["size"] // 8
kept = 0
for i in range(rel_count):
    h = reldyn["fileoff"] + i * 8
    r_off  = u32(h)
    r_info = u32(h + 4)
    r_type = r_info & 0xFF
    if r_type in (23, 2):   # R_ARM_RELATIVE / R_ARM_ABS32(sym 0)
        f = v2f(r_off)
        if f is not None:
            rel_addend[r_off] = u32(f)
            kept += 1
print("relocations of interest: %d / %d" % (kept, rel_count))


def read_str(vaddr, maxlen=256):
    f = v2f(vaddr)
    if f is None:
        return None
    e = f
    while e < len(data) and data[e] != 0 and (e - f) < maxlen:
        e += 1
    return ascii_str(data[f:e])


# --- scan every 4-aligned RW slot for a string-tab entry --------------------
def esc(s):
    return (s.replace("\\", "\\\\").replace("\t", "\\t")
             .replace("\n", "\\n").replace("\r", "\\r"))


lines = ["# slot_addr_ghidra\tslot_addr_elf\tstring_addr_elf\tlength\tstring"]
emitted = 0
start_v = got["vaddr"] if got else dat["vaddr"]
end_v   = bss["vaddr"] + bss["size"]
print("scanning vaddr 0x%08x .. 0x%08x" % (start_v, end_v))
v = start_v
while v < end_v:
    this_v = v
    v += 4
    add_a = rel_addend.get(this_v)
    if add_a is None:
        continue
    add_b = rel_addend.get(this_v + 4)
    if add_b is None:
        continue
    if not (bss_lo <= add_a < bss_hi):
        continue
    if not (rodata_lo <= add_b < rodata_hi):
        continue
    len_off = v2f(this_v + 8)
    if len_off is None:
        continue
    declared_len = u32(len_off)
    s = read_str(add_b)
    if not s:
        continue
    # Accept Cython 0.29.x (n = strlen) or 3.x (n = strlen + 1 = sizeof).
    if declared_len != len(s) and declared_len != len(s) + 1:
        continue
    ghidra_addr = (add_a + 0x10000) & 0xFFFFFFFF
    lines.append("0x%08x\t0x%08x\t0x%08x\t%d\t%s" % (
        ghidra_addr, add_a, add_b, declared_len, esc(s)))
    emitted += 1

with open(out_path, "w", encoding="utf-8", newline="\n") as fh:
    fh.write("\n".join(lines) + "\n")
print("wrote %d entries -> %s" % (emitted, out_path))
