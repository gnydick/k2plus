# Building this book (`course-cfs`)

Same toolchain as the main book — see `../course/BUILD.md` for the full tool paths
and the PDF gotchas; this is the short version.

From the repo root:

```bash
# all three formats (HTML + PDF + EPUB) into course-cfs/_book/
"/d/Program Files/Quarto/bin/quarto" render course-cfs

# fast single-chapter HTML check while authoring
"/d/Program Files/Quarto/bin/quarto" render \
    course-cfs/CFS-101-foundations-and-bus/01_first-contact-second-target.qmd --to html
```

Notes (inherited from the main book):

- **Chapter files are `.qmd`** so executable ```` ```{mermaid} ```` cells rasterize for
  PDF/EPUB. Keep that extension.
- The `_quarto.yml` `format.pdf.include-in-header` is copied verbatim from the main
  book and must stay that way: it fixes long-path/code overflow and **must not** add
  `breakanywhere` (it recurses against Quarto's `microtype` and overflows TeX's stack).
- `_book/` and `.quarto/` are git-ignored (build artifacts).
- The semantic-thread highlighter is **not** wired in yet (it is prtouch-specific). Add
  a CFS `threads.yaml` + the `_filters/threads.lua` filter later; chapters render fully
  without it.
