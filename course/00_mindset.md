> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 0 — The mindset: what RE is, and how to not fool yourself

Reverse engineering is **disciplined guessing that you then disprove.** The single
biggest failure mode is not "I couldn't find it" — it's "I found something
plausible, believed it, and built on top of it." This whole project is a sequence
of plausible-but-wrong readings getting caught. Internalize that before any tooling.

## The one rule

A non-trivial claim is acceptable only when **two independent sources agree.**
Sources, roughly in order of authority:

1. Decompiled machine code (what the chip actually runs).
2. Strings embedded in the binary (names, format strings, error messages).
3. The host-side calling pattern (how the Python that talks to the chip uses it).
4. A runtime trace from the real device (the ground-truth oracle).
5. Upstream / community references (mainline Klipper, prior RE writeups).

If only one source supports a claim, it is a **HYPOTHESIS** and must be labeled as
such, with a note on what would confirm or refute it.

## Anti-fabrication rules we held to

- **No invented addresses.** If you can't find the function, say so.
- **No paraphrased decompiler output presented as exact.** Either paste it, or label
  it a summary.
- **No "this probably does X"** without either evidence (cite it) or a HYPOTHESIS tag.
- **If blocked, stop and write down the blocker** — don't guess to fill space.

## Receipts: times the method caught us in this very project

These are real corrections from later chapters. They're here up front so you trust
the process when your own first reading turns out wrong:

- A config byte (`cfg_regs=60`) proved my CS1237 register encoder had the **wrong
  bit layout** — it would have configured the ADC to the wrong rate *and* gain.
  Caught by cross-checking three known hardware values (Ch. 4, 8, 12).
- A function I "knew" was a 3×3 grid correction turned out to be a **per-column**
  correction — caught by decompiling the function body instead of trusting a summary
  (Ch. 11).
- A waveform routine I characterized as a "linear interpolation" was actually a
  **trigonometric de-rotation + arg-min** — caught by reading the actual math (Ch. 13).
- An automated extraction's first pass had **6 inverted operators / swapped sin&cos**;
  an adversarial second pass caught all six (Ch. 10).
- A whole port module (`high_low_temp_leveling`) was built on a tidy "mesh-cold,
  mesh-hot, fold the delta" story — and the binary **refuted the premise**: the
  firmware never sets a temperature or re-meshes. A 30-second grep for heater gcode
  undid a model that looked finished (Ch. 13).

## The workflow (the rest of the book in one paragraph)

Get the artifacts → read the human-readable host code first → identify the
device-side commands → decompile the compiled blobs → recover names from the
stripped binary → resolve the standard-library/runtime calls → read the big
functions → verify every claim against a second source (ideally the live device)
→ re-implement → validate on hardware → be honest about what's still unknown.

Next: [Chapter 1 — The target and the goal](01_target_and_goal.md)
