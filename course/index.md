# Reverse Engineering, 101 → PhD {.unnumbered}

A field manual for reverse engineering, taught end-to-end on one real target — the
Creality K2 Plus `prtouch_v3` load-cell bed-probe subsystem — and built to a strict
rule: **show the real work.** Verbatim decompiled excerpts with their surrounding
context, the actual tools and their output, diagrams of how the pieces relate, and a
*recreate-it-on-any-target* recipe in every chapter.

A distinctive feature of this book is **semantic thread highlighting**: each logical
object keeps **one color** as it changes shape across files — a stripped global
`DAT_0015d314`, the recovered name `self`, the C arg `param_1`, the Python instance —
all the same color, so you can *follow an object, not a name*, through every
transformation.

Start with the **[Curriculum & authoring standard](CURRICULUM.md)** for the six-volume
structure (RE 101 → PhD), then read in order.

> **Status.** Under active construction. The pipeline (Quarto + the thread-highlight
> filter, all driven by `threads.yaml`) is in place; chapters are being authored to the
> full depth standard, volume by volume. See `BUILD.md` to build the HTML/PDF/EPUB.
