#!/usr/bin/env python3
# Annotate a directory of stripped-Cython decomp .c files with identifier
# strings recovered from the __pyx_string_tab map.
# (Bash/Python port of annotate_decomp.ps1 — same behavior, same output.)
#
# Reads the strtab TSV produced by extract_strtab_relocs.py:
#     slot_ghidra(0)  slot_elf(1)  str_addr(2)  length(3)  string(4)
# For every DAT_xxxxxxxx that matches a slot, inserts /*=<string>*/ (truncated
# to 60 chars). Originals are left untouched as immutable evidence.
#
# usage: annotate_decomp.py <strtab.tsv> <inDir> <outDir>
import sys
import os
import re
import glob

if len(sys.argv) != 4:
    sys.exit("usage: annotate_decomp.py <strtab.tsv> <inDir> <outDir>")
tsv_path, in_dir, out_dir = sys.argv[1], sys.argv[2], sys.argv[3]
os.makedirs(out_dir, exist_ok=True)

# Build slot_addr (8-hex lowercase) -> string map (column 0 = Ghidra slot addr).
slot2str = {}
with open(tsv_path, encoding="utf-8") as fh:
    for line in fh:
        if line.startswith("#") or not line.strip():
            continue
        parts = line.rstrip("\n").split("\t")
        if len(parts) < 5:
            continue
        slot = parts[0].strip().lower().removeprefix("0x").rjust(8, "0")
        if slot not in slot2str:
            slot2str[slot] = parts[4]
print("loaded %d DAT->string entries" % len(slot2str))

pat = re.compile(r"DAT_([0-9a-fA-F]{8})")
annotated_files = 0
annotated_refs = 0
for path in glob.glob(os.path.join(in_dir, "*.c")):
    with open(path, encoding="utf-8", errors="replace") as fh:
        text = fh.read()

    def repl(m):
        global annotated_refs
        h = m.group(1).lower()
        if h in slot2str:
            s = slot2str[h].replace("*/", "*\\/").replace("\r\n", "\\n").replace("\n", "\\n")
            if len(s) > 60:
                s = s[:57] + "..."
            annotated_refs += 1
            return "DAT_%s/*=%s*/" % (m.group(1), s)
        return m.group(0)

    new_text = pat.sub(repl, text)
    with open(os.path.join(out_dir, os.path.basename(path)),
              "w", encoding="utf-8", newline="") as out:
        out.write(new_text)
    if new_text != text:
        annotated_files += 1
print("annotated %d files (%d DAT refs) -> %s"
      % (annotated_files, annotated_refs, out_dir))
