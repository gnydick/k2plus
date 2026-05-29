#!/usr/bin/env python3
"""elf_anatomy.py - a minimal, dependency-free ELF32 reader.

Prints the ELF header, the section header table, and the symbol table of a
32-bit little-endian ELF (e.g. an ARM EABI .o) in a readelf-like layout.
Pure stdlib so it runs anywhere Python 3 does (no pyelftools).

Usage: py -3 scripts/elf_anatomy.py <elf-file>
"""
import struct, sys

ET = {0: "ET_NONE", 1: "ET_REL", 2: "ET_EXEC", 3: "ET_DYN", 4: "ET_CORE"}
EM = {0: "EM_NONE", 3: "EM_386", 40: "EM_ARM", 62: "EM_X86_64", 183: "EM_AARCH64"}
EI_CLASS = {1: "ELFCLASS32", 2: "ELFCLASS64"}
EI_DATA = {1: "ELFDATA2LSB (little-endian)", 2: "ELFDATA2MSB (big-endian)"}
SHT = {0: "NULL", 1: "PROGBITS", 2: "SYMTAB", 3: "STRTAB", 4: "RELA",
       8: "NOBITS", 9: "REL", 14: "INIT_ARRAY", 15: "FINI_ARRAY",
       0x70000001: "ARM_EXIDX", 0x70000003: "ARM_ATTRIBUTES"}
STT = {0: "NOTYPE", 1: "OBJECT", 2: "FUNC", 3: "SECTION", 4: "FILE"}
STB = {0: "LOCAL", 1: "GLOBAL", 2: "WEAK"}


def main(path):
    with open(path, "rb") as f:
        blob = f.read()
    ident = blob[:16]
    assert ident[:4] == b"\x7fELF", "not an ELF"
    ei_class, ei_data = ident[4], ident[5]
    (e_type, e_machine, e_version, e_entry, e_phoff, e_shoff, e_flags,
     e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum,
     e_shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", blob, 16)

    print("=== ELF Header ===")
    print("  e_ident magic :", " ".join("%02x" % b for b in ident[:4]),
          "(%r)" % ident[:4])
    print("  EI_CLASS      :", EI_CLASS.get(ei_class, ei_class))
    print("  EI_DATA       :", EI_DATA.get(ei_data, ei_data))
    print("  EI_VERSION    :", ident[6])
    print("  e_type        : %d (%s)" % (e_type, ET.get(e_type, "?")))
    print("  e_machine     : %d (%s)" % (e_machine, EM.get(e_machine, "?")))
    print("  e_version     :", e_version)
    print("  e_entry       : 0x%08x" % e_entry)
    print("  e_phoff       : %d (program header table file offset)" % e_phoff)
    print("  e_shoff       : %d (section header table file offset)" % e_shoff)
    print("  e_flags       : 0x%08x" % e_flags)
    print("  e_ehsize      : %d" % e_ehsize)
    print("  e_phentsize   : %d   e_phnum: %d" % (e_phentsize, e_phnum))
    print("  e_shentsize   : %d   e_shnum: %d" % (e_shentsize, e_shnum))
    print("  e_shstrndx    : %d" % e_shstrndx)

    # section header table
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        (sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size,
         sh_link, sh_info, sh_addralign, sh_entsize) = \
            struct.unpack_from("<IIIIIIIIII", blob, off)
        secs.append(dict(name=sh_name, type=sh_type, flags=sh_flags,
                         addr=sh_addr, offset=sh_offset, size=sh_size,
                         link=sh_link, info=sh_info, align=sh_addralign,
                         entsize=sh_entsize))
    # resolve names via .shstrtab
    shstr_off = secs[e_shstrndx]["offset"]

    def cstr(base, rel):
        end = blob.index(b"\x00", base + rel)
        return blob[base + rel:end].decode("latin-1")

    print("\n=== Section Header Table (%d sections) ===" % e_shnum)
    print("  [Nr] %-22s %-10s %-8s %-8s %-8s %s" %
          ("Name", "Type", "Addr", "Off", "Size", "ES Flg Lk Inf Al"))
    for i, s in enumerate(secs):
        nm = cstr(shstr_off, s["name"])
        t = SHT.get(s["type"], "0x%x" % s["type"])
        print("  [%2d] %-22s %-10s %08x %08x %08x %2x  %2x  %2d %3d %2d" %
              (i, nm[:22], t, s["addr"], s["offset"], s["size"],
               s["entsize"], s["flags"], s["link"], s["info"], s["align"]))

    # symbol table
    symtab = next((s for s in secs if s["type"] == 2), None)
    if symtab:
        strtab = secs[symtab["link"]]
        nsyms = symtab["size"] // 16
        print("\n=== Symbol Table (.symtab: %d symbols) ===" % nsyms)
        print("   Num    Value     Size Type    Bind   Ndx Name")
        for i in range(nsyms):
            o = symtab["offset"] + i * 16
            st_name, st_value, st_size, st_info, st_other, st_shndx = \
                struct.unpack_from("<IIIBBH", blob, o)
            typ = STT.get(st_info & 0xf, str(st_info & 0xf))
            bind = STB.get(st_info >> 4, str(st_info >> 4))
            nm = cstr(strtab["offset"], st_name) if st_name else ""
            print("  %4d %08x %6d %-7s %-6s %3s %s" %
                  (i, st_value, st_size, typ, bind,
                   ("UND" if st_shndx == 0 else str(st_shndx)), nm))


if __name__ == "__main__":
    main(sys.argv[1])
