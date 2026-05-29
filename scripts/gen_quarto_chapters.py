#!/usr/bin/env python3
# Rebuild the chapter list in course/_quarto.yml from what's actually on disk, in
# volume order, with each volume as a Quarto "part". Run after every authoring wave:
#   py -3 scripts/gen_quarto_chapters.py
import os, glob

ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "course")
VOLS = [
    ("RE-101-foundations",                  "RE 101 — Foundations & First Contact"),
    ("RE-201-static-analysis",              "RE 201 — Static Analysis & Interfaces"),
    ("RE-301-compiled-protections",         "RE 301 — Defeating Compiled Protections"),
    ("RE-401-reading-at-scale",             "RE 401 — Reading Real Code at Scale"),
    ("RE-Masters-verify-scale-reimplement", "RE Masters — Verify, Scale, Re-implement"),
    ("RE-PhD-ground-truth",                 "RE PhD — Ground Truth & the Limits"),
]

lines = ["    - index.qmd", "    - CURRICULUM.qmd"]
total = 0
for d, title in VOLS:
    files = sorted(glob.glob(os.path.join(ROOT, d, "*.qmd")))
    if not files:
        continue
    lines.append('    - part: "%s"' % title)
    lines.append("      chapters:")
    for f in files:
        lines.append("        - %s/%s" % (d, os.path.basename(f)))
        total += 1

qp = os.path.join(ROOT, "_quarto.yml")
txt = open(qp, encoding="utf-8").read().splitlines()
ci = next(i for i, l in enumerate(txt) if l == "  chapters:")
fi = next(i for i, l in enumerate(txt) if l.startswith("filters:"))
new = txt[:ci + 1] + lines + [""] + txt[fi:]
open(qp, "w", encoding="utf-8", newline="\n").write("\n".join(new) + "\n")
print("gen_quarto_chapters: wrote %d chapters across %d volumes into _quarto.yml"
      % (total, sum(1 for d, _ in VOLS if glob.glob(os.path.join(ROOT, d, "*.md")))))
