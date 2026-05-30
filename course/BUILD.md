# Building the book

The book is authored in **Quarto Markdown (`.qmd`)** and built with **Quarto** into a
searchable HTML web book, a PDF, and an EPUB e-book. A custom **semantic-thread filter**
colors every tracked object consistently across prose, code, and diagrams.

> Chapter files are `.qmd` (not `.md`) because diagrams are executable ` ```{mermaid} `
> cells, which Quarto only runs in `.qmd` — that's what rasterizes them to images for PDF.
> The flat `course/00..13_*.md` files are SOURCE NOTES (not rendered).

## One-time setup

1. Install **Quarto** (free, open source): <https://quarto.org/docs/get-started/>
   (`winget install quarto`, or the platform installer).
2. PDF output needs a LaTeX engine — let Quarto install its bundled one:
   `quarto install tinytex`.
3. PDF/EPUB diagram rasterization needs Chrome/Chromium available
   (`quarto install chromium`, or use a system Chrome).

## Build

From `course/`:

```bash
py -3 ../scripts/gen_threads.py     # (re)generate thread assets from threads.yaml
quarto render                       # builds HTML + PDF + EPUB into _book/
quarto preview                      # live HTML preview while writing
```

Single format: `quarto render --to html` (or `pdf`, `epub`) — **but a single-format render
CLEANS `_book/` and rebuilds only that format, deleting the others.** To keep all three,
always render them together with `quarto render` (no `--to`). `--to html,pdf` is INVALID.

## Gotchas (hard-won — don't reintroduce)

- **PDF code wrapping:** use `breaklines=true,breakafter={,()/;:}` in `_quarto.yml`'s `\fvset`
  + `Highlighting` env **and** in the thread filter's `Verbatim`. **Never** add
  `breakanywhere` — it conflicts with Quarto's `microtype` and makes `\@setfontsize` recurse
  past TeX's input-stack limit (`TeX capacity exceeded`). Never add `fontsize=\small` to
  fvextra here either.
- **Thread filter LaTeX escaping** (`_filters/threads.lua`): two escapers — verbatim (only
  `\{}`) for code blocks, full-text (`_#$%&~^` too) for `\texttt`/prose. Identifiers are
  full of underscores; the text-mode one prevents `Missing $ inserted`.
- **Diagrams need executable cells in `.qmd`.** Plain ` ```mermaid ` renders in HTML but is
  just code in PDF (leaks the source). Use ` ```{mermaid} ` in `.qmd` → rasterized PNGs.
- **Debug LaTeX fast:** don't full-render to chase a TeX error. Extract `course/index.tex`'s
  preamble + a small body into a test `.tex` and run `lualatex -interaction=nonstopmode`
  (~10s). Standalone `.qmd` render works for testing mermaid-cell behavior. (Repro harnesses
  kept in `scratch/tex_test/`, `scratch/mermaid_test/`.)
- Rasterized diagrams are cached in per-chapter `*_files/` dirs (gitignored), so re-renders
  don't re-run Chromium 72×.

## How the thread-highlighting pipeline works

```
course/threads.yaml          ← single source of truth: object → color → forms
        │  scripts/gen_threads.py
        ▼
  _assets/threads.css         ← .t-<thread> color rules (HTML/EPUB)
  _filters/thread_table.lua   ← form→class table the filter reads
  _assets/threads.mmd         ← Mermaid classDefs (same palette, for diagram nodes)

  _filters/threads.lua  (Pandoc/Quarto filter)
        wraps every registered form in <span class="t-…"> (HTML/EPUB)
        or \textcolor (PDF), in code blocks, inline code, and prose.
        Skips ```mermaid``` blocks; no-ops safely if the table is missing.
```

**To add or recolor a tracked object:** edit `course/threads.yaml` only, then re-run
`gen_threads.py`. Colors live in exactly one place.

- **Stable identifiers** (recovered names, `DAT_`/`FUN_` addresses, MCU command params,
  attributes) color reliably — they're globally unique.
- **Reused decompiler temporaries** (`iVar3`, `local_3c`, `uVar2`) are reused for
  different things, so give them a `scope:` in `threads.yaml` (a chapter path) so they
  only color where they're actually that object.
- **Diagrams**: paste the relevant lines from `_assets/threads.mmd` into a `mermaid`
  block and tag nodes (`class ticksNode tick_stream`) to match the code colors.

## Authoring standard

Every chapter meets the 7-part contract in `CURRICULUM.md` (Objective · Concept ·
Worked example with verbatim excerpts in context · Diagram · Recreate-anywhere recipe ·
Pitfalls · Exercise). Excerpts carry enough surrounding context for the reader to
orient in the file; no line-count or landmark quotas.
