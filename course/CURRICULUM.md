# Reverse Engineering, 101 → PhD — Curriculum & Authoring Standard

A leveled RE textbook. One real target runs through the whole thing — Creality's
K2 Plus `prtouch_v3` load-cell bed-probe subsystem — so every technique is shown
**end to end on a genuine binary**, with the actual commands, the actual decompiled
excerpts, and diagrams of how the pieces relate. But every chapter closes with a
**target-agnostic recipe**, so the reader can run the same play on *their* firmware,
game, driver, or malware sample.

## The authoring standard (the depth contract)

This is enforced on every chapter. A chapter is not done until it has all seven:

1. **Objective** — the transferable skill, one line ("After this you can recover
   symbol names from a stripped, position-independent shared object").
2. **Concept** — the technique stated independent of the target.
3. **Worked example** — the *real* thing: exact shell commands, **verbatim** tool
   output (pasted, not paraphrased), and **verbatim decompiled code excerpts** in
   fenced blocks. Real addresses, real bytes. **Excerpts must carry their context.**
   There is *no target line count* and no quota of landmarks — the rule is: show
   enough of the real code that the reader can (a) see the landmarks you're pointing
   at and (b) **orient themselves** — keep a buffer of ordinary lines around each
   point of interest so they get a feel for *where in the file they are*, not a line
   ripped from its surroundings. A short routine might be shown whole; a 30k-line
   monster is shown in the spans that matter, each with a few lines of lead-in and
   lead-out for bearings (and a note on what's elided and roughly how far away the
   next landmark is). Then walk **whatever landmarks are actually there** (entry/exit,
   arg-parse prologue, loop backbones, error/abort calls, named call sites, tail
   calls, cleanup epilogue — however many) and say why each is a signpost. When
   teaching a transformation, show the same span before and after so the payoff is
   visible at scale.
4. **Diagram** — a Mermaid (or ASCII) figure showing how the artifacts relate
   (data structures, control flow, the mapping you reconstructed).
5. **Recreate-anywhere recipe** — a numbered, generalized procedure, plus what
   changes for other toolchains/architectures.
6. **Pitfalls** — the specific traps, with the symptom and the fix.
7. **Exercise** — a do-it-yourself task with a checkable result.

**Banned:** "I wrote a script to do X." Show the script (or its core), show its
output, show one row of the result. If you can't show it, you don't understand it
well enough to teach it yet. **Also banned:** single-line excerpts torn from their
function; summarizing decompiled logic in prose instead of showing it; diagrams with
no accompanying real artifact.

## Scale, depth, and study time

This is a **degree-grade textbook series**, not a weekend course. Calibrate the depth
to these study-time targets (a motivated learner with the stated prerequisites):

| Volume | Study time | Prerequisites | Shape |
|---|---|---|---|
| RE 101 | ~1 year | comfortable programming; basic Linux shell | many chapters + drills; a capstone (unpack & map an unknown image) |
| RE 201 | ~1 year | 101; C; how a CPU/ISA works | ELF/PE internals, one ISA in depth, a protocol-recovery capstone |
| RE 301 | ~1 year | 201; Python; basic crypto/packing literacy | compiled-language internals, headless tooling, a "name a stripped binary" capstone |
| RE 401 | ~1 year | 301 | reading 10k–50k-line functions to a spec; idiom catalogs; a full-subsystem-spec capstone |
| RE Masters | ~2 years | 401 | verification methodology, scale/automation, a faithful re-implementation + validation thesis |
| RE PhD | ~3 years | Masters | original methods, experiment design, defensible claims under uncertainty; a research contribution |

≈ 9 years end-to-end. Implications for authoring:
- Each **volume** is a full course: **8–15 deep chapters**, each with multiple large
  worked examples, exercises, and a chapter project; plus a volume **capstone**.
- Depth over breadth-per-page: it is better to teach *one* function exhaustively (read
  every landmark, every idiom, every pitfall) than to gesture at ten.
- Reuse the K2 Plus spine, but each volume escalates what we ask of it — 101 reads the
  surface, PhD designs experiments to settle what the binary alone cannot.

> This series is built **incrementally** — one fully-realized chapter at a time. A
> chapter ships only when it meets the 7-part contract above at the large-excerpt depth.

> Diagrams use Mermaid so they render in the published HTML/PDF/EPUB build
> (see [the publishing toolchain](#publishing)). Code excerpts are the *exact*
> decompiler/tool output; where an excerpt is trimmed it says `/* … */`.

## The six volumes

Each volume is self-contained but assumes the prior. The "spine" column is the
concrete K2 Plus artifact that volume is taught on.

| Vol | Title | You will be able to… | Worked-example spine |
|---|---|---|---|
| **RE 101** | Foundations & First Contact | unpack a firmware image, triage file types, and read the human-readable layer to map the attack surface | unsquashfs the K2 image; `file`/`strings`; find `prtouch_v3.py` + the `.so`; read v1 `prtouch.py` |
| **RE 201** | Static Analysis & Interfaces | parse ELF structure, read disassembly/decompiler output, and reconstruct a device's command protocol & hardware from datasheets | the GD32 MCU `.o`, the Klipper data dictionary, the CS1237 config-register decode |
| **RE 301** | Defeating Compiled Protections | tell `.pyc` from native, drive Ghidra headlessly, and **recover names from a stripped binary** by reading the metadata the toolchain left behind | the Cython `.so`; `.rel.dyn` → `__pyx_string_tab`; PLT thunks vs CPython source |
| **RE 401** | Reading Real Code at Scale | navigate 30k-line decompiled functions, decode compiler idioms, and follow indirection (vtables / method tables / computed calls) to a hidden implementation | `cmd_BED_MESH_CALIBRATE`; the Cython `__Pyx_*` legend; `PyMethodDef → __pyx_pw → __pyx_pf` |
| **RE Masters** | Verify, Scale, Re-implement | triangulate claims, fan work out with adversarial verification, and re-implement a subsystem on a clean host without shipping a guess | multi-agent extract→verify→portcheck; `bed_mesh_fall_comp` fix; `regional_bed_mesh` on mainline |
| **RE PhD** | Ground Truth & the Limits | design hardware experiments that isolate one variable, and state honestly what is *known*, *deferred*, and *out of reach* | read-only bench A/Bs; the `high_low_temp_leveling` refute→infer→refute→undetermined arc; numeric-repro limits |

## Chapter map (where the current draft's material goes, deepened)

The 14 casual chapters (`00`–`13`) are *source notes*; each becomes one or more
full-depth chapters under a volume. Mapping:

- **101**: `00_mindset` → *Why RE / the evidence rule*; `01_target` → *Scoping a target*;
  `02_getting_artifacts` → *Unpacking firmware* + *File-type triage*; `03_python_host_side`
  → *Read the readable layer first* + *Find the public surface*.
- **201**: `04_mcu_and_cs1237` → *ELF & MCU firmware* + *Reconstructing a command protocol*
  + *Datasheet-driven register decoding*.
- **301**: `05_cython_so` → *Compiled-Python triage*; `06_ghidra_headless` → *Headless Ghidra
  + scripting*; `07_name_recovery` → *Name recovery from stripped binaries* **(the exemplar
  below)**; `08_thunks_and_helpers` → *Resolving library/runtime calls against source*.
- **401**: `09_giant_functions` → *The landmark technique*; (new) *Decoding compiler idioms*;
  (new) *Following indirection to a hidden impl*.
- **Masters**: `10_multiagent` → *Adversarial verification at scale*; `11_the_port`
  → *Re-implementation discipline* (mirror upstream, verify every API, document divergence).
- **PhD**: `12_bench_validation` → *Experiments that isolate a variable*;
  `13_deep_transcription_limits` → *The taxonomy of unknown* + *Honest endpoints*.

## Publishing

Authored in Markdown, built with **Quarto** (`quarto render` → HTML web book + PDF +
EPUB per volume; Mermaid renders natively). See the toolchain notes; the leveled
volumes map to Quarto "parts" or to one Quarto project per volume for separate
e-books. <a name="publishing"></a>

---

**Status:** architecture set; depth standard defined. The exemplar
(`RE-301-compiled-protections/03_name-recovery.md`) is rebuilt to the full standard
as the reference bar. Remaining chapters are rewritten to match, volume by volume.
