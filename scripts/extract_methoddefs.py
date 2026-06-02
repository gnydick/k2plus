#!/usr/bin/env python3
# Map Cython method NAMES -> function ENTRY addresses in a stripped PIE 32-bit-LE
# ARM .so, by walking .rel.dyn for PyMethodDef-shaped reloc pairs.
#
# A PyMethodDef is { char *ml_name; PyCFunction ml_meth; int ml_flags; char *ml_doc; }.
# In a PIE, ml_name and ml_meth are both relocated -> the table shows up as TWO
# adjacent relocations at vaddr V (addend -> .rodata name string) and V+4
# (addend -> .text function). ARM thumb fn pointers have bit0 set; clear it for
# the entry. Ghidra rebases +0x10000 on display.
#
# This is the methoddef sibling of extract_strtab_relocs.py (which does the
# __pyx_string_tab). Use it to get a function address to feed DecompileFuncAddr.
#
# usage: extract_methoddefs.py <input.so> <output.tsv> [name-substr-filter ...]
import sys, struct

if len(sys.argv) < 3:
    sys.exit("usage: extract_methoddefs.py <input.so> <output.tsv> [filter ...]")
in_path, out_path = sys.argv[1], sys.argv[2]
filters = [f.lower() for f in sys.argv[3:]]

data = open(in_path, "rb").read()
u32 = lambda o: struct.unpack_from("<I", data, o)[0]
u16 = lambda o: struct.unpack_from("<H", data, o)[0]

e_shoff, e_shentsz, e_shnum, e_shstrndx = u32(0x20), u16(0x2E), u16(0x30), u16(0x32)
shstrtab_off = u32(e_shoff + e_shstrndx * e_shentsz + 0x10)


def sec_name(no):
    p = shstrtab_off + no
    e = p
    while e < len(data) and data[e] != 0:
        e += 1
    return "".join(chr(b) if b < 0x80 else "?" for b in data[p:e])


SHT_NOBITS = 8
sections = []
for i in range(e_shnum):
    h = e_shoff + i * e_shentsz
    sections.append({"name": sec_name(u32(h)), "type": u32(h + 4),
                     "vaddr": u32(h + 0xC), "fileoff": u32(h + 0x10),
                     "size": u32(h + 0x14)})
find = lambda n: next((s for s in sections if s["name"] == n), None)


def v2f(v):
    for s in sections:
        if s["type"] == SHT_NOBITS:
            continue
        if s["vaddr"] <= v < s["vaddr"] + s["size"]:
            return s["fileoff"] + (v - s["vaddr"])
    return None


rodata, text, reldyn = find(".rodata"), find(".text"), find(".rel.dyn")
ro_lo, ro_hi = rodata["vaddr"], rodata["vaddr"] + rodata["size"]
tx_lo, tx_hi = text["vaddr"], text["vaddr"] + text["size"]
print("sections: .text 0x%x+%d  .rodata 0x%x+%d  .rel.dyn @0x%x (%d B)" % (
    text["vaddr"], text["size"], rodata["vaddr"], rodata["size"],
    reldyn["fileoff"], reldyn["size"]))

rel = {}
for i in range(reldyn["size"] // 8):
    h = reldyn["fileoff"] + i * 8
    r_off, r_info = u32(h), u32(h + 4)
    if (r_info & 0xFF) in (23, 2):
        f = v2f(r_off)
        if f is not None:
            rel[r_off] = u32(f)


def read_str(v, maxlen=128):
    f = v2f(v)
    if f is None:
        return None
    e = f
    while e < len(data) and data[e] != 0 and (e - f) < maxlen:
        e += 1
    return "".join(chr(b) if 0x20 <= b < 0x7f else "?" for b in data[f:e])


lines = ["# name\tfn_ghidra\tfn_elf\tmethoddef_elf"]
emitted = 0
for v, add_name in sorted(rel.items()):
    if not (ro_lo <= add_name < ro_hi):
        continue
    add_meth = rel.get(v + 4)
    if add_meth is None:
        continue
    entry = add_meth & ~1            # clear thumb bit
    if not (tx_lo <= entry < tx_hi):
        continue
    name = read_str(add_name)
    if not name or not all(c.isalnum() or c in "_." for c in name):
        continue
    if filters and not any(f in name.lower() for f in filters):
        continue
    lines.append("%s\t0x%08x\t0x%08x\t0x%08x" % (
        name, (entry + 0x10000) & 0xFFFFFFFF, entry, v))
    emitted += 1

open(out_path, "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
print("wrote %d methoddef entries -> %s" % (emitted, out_path))
