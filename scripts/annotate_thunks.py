#!/usr/bin/env python3
# Annotate a directory of decomp .c files with PLT thunk / CPython-API names.
# (Bash/Python port of annotate_thunks.ps1 — same behavior, same output.)
#
# Reads a TSV whose first column is a FUN address and second is the resolved
# name (extra columns are notes). For every `FUN_xxxxxxxx(` call site that
# matches, inserts an inline comment so the call reads as the API it invokes:
#     FUN_00012a40(...)  ->  FUN_00012a40/*=PyList_Append*/(...)
# Originals are left untouched; annotated copies go to OutDir.
#
# usage: annotate_thunks.py <map.tsv> <inDir> <outDir>
import sys
import os
import re
import glob

if len(sys.argv) != 4:
    sys.exit("usage: annotate_thunks.py <map.tsv> <inDir> <outDir>")
tsv_path, in_dir, out_dir = sys.argv[1], sys.argv[2], sys.argv[3]
os.makedirs(out_dir, exist_ok=True)

# Build an 8-hex-lowercase FUN address -> name map.
addr2name = {}
with open(tsv_path, encoding="utf-8") as fh:
    for line in fh:
        if line.startswith("#") or not line.strip():
            continue
        if re.match(r"^fun_addr\s", line):   # header row
            continue
        parts = line.rstrip("\n").split("\t")
        if len(parts) < 2:
            continue
        addr = parts[0].strip().lower().removeprefix("0x").rjust(8, "0")
        name = parts[1].strip()
        if name and addr not in addr2name:
            addr2name[addr] = name
print("loaded %d FUN->name entries" % len(addr2name))

# Match only call sites: FUN_xxxxxxxx immediately followed by '(' — so we don't
# annotate address-only mentions in comments.
pat = re.compile(r"FUN_([0-9a-fA-F]{8})(?=\()")
annotated_files = 0
annotated_refs = 0
for path in glob.glob(os.path.join(in_dir, "*.c")):
    with open(path, encoding="utf-8", errors="replace") as fh:
        text = fh.read()

    def repl(m):
        global annotated_refs
        h = m.group(1).lower()
        if h in addr2name:
            annotated_refs += 1
            return "FUN_%s/*=%s*/" % (m.group(1), addr2name[h])
        return m.group(0)

    new_text = pat.sub(repl, text)
    with open(os.path.join(out_dir, os.path.basename(path)),
              "w", encoding="utf-8", newline="") as out:
        out.write(new_text)
    if new_text != text:
        annotated_files += 1
print("annotated %d files (%d FUN call sites) -> %s"
      % (annotated_files, annotated_refs, out_dir))
