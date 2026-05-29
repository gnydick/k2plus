# RE 301 · Chapter 7 — Industrializing Recovery: The Two-Pass Annotation Pipeline

> **Objective.** After this chapter you can take the two name maps you recovered in the
> earlier chapters — the **`DAT_` → identifier** table (Chapter 3, from
> `__pyx_string_tab`) and the **`FUN_` → API-name** table (Chapters 4–5, from the PLT
> thunks and Cython helpers) — and apply them to an *entire directory* of decompiled
> `.c` files **mechanically and reproducibly**, in a strict two-pass order, leaving the
> raw decompilation untouched as immutable evidence. The transferable skill is building a
> **non-destructive, syntax-aware text-rewriter**: a regex that matches *only* the form
> you mean to annotate, a map keyed in the *right* address space, and an inline comment
> that lands exactly where the reader's eye already is.

---

## 1. Concept

Chapters 3–5 each ended with a *map*: a table of address → name. A map is a hypothesis
proven once. But a map sitting in a TSV does nothing for the person reading
`FUN_0001ed38@0001ed38.c` at two in the morning. The recovery only **pays off** when it
is *applied* — when every one of the thousands of `DAT_` and `FUN_` references in the
decompiled text is decorated with the name you recovered, so the reader stops
context-switching between "decomp window" and "lookup table" and just *reads*.

Hand-renaming does not scale. The full decomp of this one `.so` is **557 `.c` files**
(`ls evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/ | wc -l` → `557`), and a
single function — `cmd_AUTO_APAX` — contains **1,943 call sites** alone
(`deliverables/prtouch_v3.md:457`). Across the whole directory the thunk pass touches
**8,511 call sites** (`deliverables/prtouch_v3.md:462`). You cannot rename eight thousand
things by hand without (a) it taking weeks and (b) introducing transcription errors that
silently corrupt every downstream claim. Mechanical application is not a convenience here;
it is the *only* way the recovery is trustworthy at this scale.

The transferable principle: **a recovered map is an input to an automated, auditable
transform, not a thing you apply by hand.** And the transform must obey three disciplines
that this chapter is really about:

1. **Match only the syntactic form you mean.** `FUN_00012a40` *followed by* `(` is a call
   site (annotate it). `FUN_00012a40` mentioned in a Ghidra comment ("could not recover
   jumptable near FUN_00012a40") is *not* a call (leave it alone). One regex lookahead is
   the entire difference, and getting it wrong puts a `/*=PyList_Append*/` comment
   *inside another comment* — which both lies and, in C, can prematurely close the
   comment. (The Exercise makes you reproduce exactly this failure.)
2. **Key the lookup in the address space the text actually uses.** The decomp prints
   Ghidra-rebased addresses (`DAT_0015df9c`); your ELF-derived table also carries the raw
   ELF address (`0x0014df9c`). Annotate against the wrong column and *nothing matches* —
   you "lose" a map that is correct. (Chapter 3, §7, named this the address-space gotcha;
   here it becomes a column choice.)
3. **Never overwrite the ground truth.** Annotation writes to a *new* directory. The raw
   decomp stays byte-for-byte as Ghidra emitted it, so every annotation is forever
   auditable against the un-annotated original — and if a map entry turns out wrong (we
   got 5 of 13 thunks wrong on the first pass — Chapter 5, "we caught them"), you re-run
   the pass; you never have to *undo* edits buried in the only copy.

---

## 2. The raw material — two maps, two passes

We arrive at this chapter holding two TSVs, produced by the prior chapters:

- **`evidence/2026-05-28_plt_thunks.tsv`** — the `FUN_` → API map. Column 0 is the
  function address; column 1 is the resolved CPython/Cython name. Its real header and a
  few rows, verbatim (`evidence/2026-05-28_plt_thunks.tsv:17-24`):

  ```text
  # Columns: fun_addr  resolved_name  confidence  body_evidence  notes
  #
  fun_addr	resolved_name	confidence	body_evidence	notes
  00026bb0	Py_DECREF	CONFIRMED	RETRY_FUN_00026bb0	*rc-=1; if (rc-1==0) _Py_Dealloc(). Exact Py_DECREF macro. 731 calls in cmd_AUTO_APAX.
  00027a8c	Py_INCREF	CONFIRMED	RETRY_FUN_00027a8c	*rc+=1. Exact Py_INCREF macro. 257 calls.
  00026ad8	__Pyx_GetAttrStr	CONFIRMED	RETRY_FUN_00026ad8	dispatches tp_getattro (type+0x48) else PyObject_GetAttr. Cython getattr-by-str. 205 calls.
  00027104	Py_XDECREF	CONFIRMED	RETRY_FUN_00027104	if (p!=0) Py_DECREF(p). Exact Py_XDECREF. 153 calls.
  ```

  Note the shape the annotator depends on: **column 0 is the key, column 1 is the value,
  and the rest is human notes** the annotator must ignore.

- **A `__pyx_string_tab` TSV** — the `DAT_` → identifier map from Chapter 3, in the
  format `slot_ghidra(0)  slot_elf(1)  str_addr(2)  length(3)  string(4)`. Critically it
  carries **two address columns**; the annotator must pick the one the decomp prints.

The two passes are run **in a fixed order — thunks first, then DAT strings** — into the
same growing output. The reason for the order is in §6 (it is not arbitrary). The end
product is the **`_annotated` tree** that *every* later chapter reads:
`evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/` (the 557-file full decomp,
including the 123 KB `FUN_0001ed38@0001ed38.c` module-init and the 66 KB / 24 KB monster
functions) and `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/` (the 3
retry-budget giants — `cmd_AUTO_APAX`, `probe_outlier_check`, and `FUN_000ddc1c` —
re-decompiled at a raised budget per Chapter 6, then annotated).

---

## 3. Pass 1 — the thunk annotator, in full

Here is the entire pass-1 script, `scripts/annotate_thunks.py`, verbatim (lines 1–63).
It is short on purpose; the whole point of a defogger is that it is small enough to be
*obviously* correct.

```python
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
```

Read it as four moves, each of which is a landmark we walk in §5:

- **Map-build prologue (lines 22–37).** Reads the TSV, skips `#` comments and the
  `fun_addr` header row, and normalizes the key with
  `parts[0].strip().lower().removeprefix("0x").rjust(8, "0")` — lowercase, no `0x`, exactly
  8 hex. That normalization is *the* reason a hand-typed `0x26BB0` in the TSV still matches
  the decomp's `FUN_00026bb0`.
- **The call-site regex (line 41):** `re.compile(r"FUN_([0-9a-fA-F]{8})(?=\()")`. The
  `(?=\()` is a *lookahead* — it requires a `(` to follow but does **not** consume it.
  This is the load-bearing line of the whole chapter.
- **The replacement (lines 48–54):** look the captured address up (lowercased) in the map;
  if present, splice `/*=NAME*/` *between the symbol and the `(`*; otherwise return the
  match unchanged so unknown thunks pass through verbatim.
- **The non-destructive write (lines 44–61):** read from `in_dir`, write the rewritten text
  to `out_dir` under the **same basename**. Originals in `in_dir` are never opened for
  writing.

### The same logic in PowerShell — proving it's the *method*, not the language

The repo ships the identical transform in PowerShell (`scripts/annotate_thunks.ps1`), and
its core is worth seeing so you trust the *move* rather than one language's regex engine
(`scripts/annotate_thunks.ps1:34-48`, verbatim):

```powershell
    $text = [System.IO.File]::ReadAllText($f.FullName)
    # Match only call-site uses: FUN_xxxxxxxx followed by `(` to avoid hitting
    # address-only references in comments. The annotation goes between the
    # symbol and the open paren.
    $newText = [regex]::Replace($text, 'FUN_([0-9a-fA-F]{8})(?=\()', {
        param($m)
        $hex = $m.Groups[1].Value.ToLower()
        if ($map.ContainsKey($hex)) {
            $script:annotatedRefs++
            "FUN_$hex/*=$($map[$hex])*/"
        } else {
            $m.Value
        }
    })
    [System.IO.File]::WriteAllText((Join-Path $OutDir $f.Name), $newText, [System.Text.Encoding]::UTF8)
```

Same `(?=\()` lookahead, same lowercased key, same "write to a new dir" discipline. When
two independent implementations of a transform agree on the regex *and* the output, the
transform is the thing you understand — exactly the golden-rule cross-check Volume 101
demands, here applied to tooling rather than to a claim.

---

## 4. Pass 2 — the DAT-string annotator, in full

Pass 2 (`scripts/annotate_decomp.py`, lines 1–61) is the Chapter-3 counterpart: it
annotates `DAT_` globals with the interned identifier strings.

```python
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
```

Three differences from pass 1, each deliberate:

1. **Key on column 0 — the *Ghidra* slot — not column 1 (the ELF slot)** (line 31:
   `slot = parts[0]...`). The decomp text prints Ghidra-rebased addresses; column 0 is the
   `slot_ghidra` value (Chapter 3, §7 — the `+0x10000` rebase). Picking `parts[1]` here
   would build a correct-but-useless map keyed in the ELF space, and *zero* `DAT_` would
   match. This is the address-space gotcha re-appearing as a one-character column index.
2. **No `(?=\()` lookahead** (line 36: `re.compile(r"DAT_([0-9a-fA-F]{8})")`). A `DAT_` is
   a *global read*, not a call — it has no syntactic suffix to anchor on. A bare `DAT_`
   token is unambiguous enough that we annotate every occurrence. (This is also why pass 2
   *must not run first* — see §6.)
3. **Comment-safety hygiene** (line 47): the recovered string is a value, and values
   contain hostile characters. `*/` inside a string would *close the C comment early*, so
   it is escaped to `*\/`; embedded newlines become literal `\n`; and the whole thing is
   truncated to 60 chars (`s[:57] + "..."`) so a 200-character error message doesn't blow
   one decomp line to the width of the screen. Pass 1 needs none of this because an API
   *name* has no `*/` or newlines in it.

---

## 5. Landmark walkthrough — the four signposts that make this safe

### Landmark A — the `(?=\()` lookahead: call site vs comment mention

This is the one line that separates a useful pass from a corrupting one. Consider the real
helper `FUN_00026ad8`. Ghidra's *raw* decomp of it
(`evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_00026ad8@00026ad8.c`, verbatim, whole
function — it's tiny):

```c
/* FUN_00026ad8 @ 00026ad8 — 1800s budget, took ~0s */

void FUN_00026ad8(int param_1)

{
  code *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = *(code **)(*(int *)(param_1 + 4) + 0x48);
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00026ae8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)();
    return;
  }
  PyObject_GetAttr();
  return;
}
```

Notice two kinds of `FUN_`-shaped token a naive pass might hit: the function's own
**header line** `/* FUN_00026ad8 @ 00026ad8 ... */` (which is *inside a comment*) and — in
the bodies of *callers* of this helper — the **call sites** `FUN_00026ad8(...)`. The
header `FUN_00026ad8` is followed by a space, not a `(`; the call site is followed by `(`.
The `(?=\()` lookahead annotates the second and skips the first. After pass 1, the header
becomes the annotated form (`evidence/2026-05-28_handle_resault_impl_annotated/FUN_00026ad8@00026ad8.c`,
verbatim head):

```c
/* FUN_00026ad8 @ 00026ad8 (depth 1) */

void FUN_00026ad8/*=__Pyx_GetAttrStr*/(int param_1)
```

Look closely: the **definition's** `FUN_00026ad8` *was* annotated — because in the function
signature it is immediately followed by `(int param_1)`, i.e. a `(`. The lookahead is doing
exactly what it promises: "is there a `(` next?" The *signature* qualifies (it's the
clearest place to label "this function is `__Pyx_GetAttrStr`"); the *header comment line*
`/* FUN_00026ad8 @ ... */`, where the token is followed by a space, does **not**, so it
stays clean. That is the precise behavior you want, and it falls straight out of one
zero-width assertion.

### Landmark B — address-space normalization: lowercase, zero-pad, strip `0x`

Both scripts run the key through the *same* normalizer
(`annotate_thunks.py:33`, `annotate_decomp.py:31`):

```python
addr = parts[0].strip().lower().removeprefix("0x").rjust(8, "0")
```

The decomp always prints `FUN_` / `DAT_` addresses as **8 lowercase hex digits, no `0x`**.
A human-maintained TSV is messier: `0x26bb0`, `26BB0`, `0026bb0`. The normalizer collapses
all of those to `00026bb0` so the dict lookup hits. The replacement side closes the loop by
lowercasing the *matched* token too (`h = m.group(1).lower()`). Normalize **both ends to the
same canonical form** or your map silently half-misses — and a half-applied map is worse
than none, because it *looks* done.

### Landmark C — the Ghidra-slot vs ELF-slot column choice (pass 2)

The strtab TSV carries `slot_ghidra` (col 0) **and** `slot_elf` (col 1) precisely because
those two address spaces differ by Ghidra's `+0x10000` rebase (Chapter 3, §7). The decomp
text — the thing we are annotating — is Ghidra output, so it prints `DAT_0015df9c`
(Ghidra), not `DAT_0014df9c` (ELF). Pass 2 therefore keys on **column 0**
(`annotate_decomp.py:31`, `slot = parts[0]...`). Had the author keyed on column 1, the map
would be internally correct yet match nothing in the text. The lesson generalizes: when
your map carries an address in more than one space, *the annotator must select the space
the target text is written in* — not the space that's "more canonical."

### Landmark D — immutable originals: annotate to a NEW directory

Both scripts read from `in_dir` and write to `out_dir` (`os.makedirs(out_dir, ...)` at the
top; the write at the bottom joins `out_dir` with `os.path.basename(path)`). The input is
never opened in write mode. Why this is non-negotiable:

- **Auditability.** Every annotation can be diffed back against the raw decomp
  (`diff raw/F.c annotated/F.c` shows *only* `/*=...*/` insertions). If a reviewer doubts a
  label, the ground truth is one directory over, unmutated.
- **Idempotent re-runs after a map fix.** We got **5 of 13** thunks wrong on the first hand
  pass (Chapter 5). The fix was: correct the TSV, **re-run pass 1 from the raw decomp.** If
  the pass had edited in place, "re-run" would mean "annotate already-annotated text" — you
  would be matching `FUN_00026bb0/*=WrongName*/(` and producing nested-comment garbage.
  Sourcing from immutable raw makes a re-run a clean regeneration, every time.

---

## 6. The pass order, and why it is not arbitrary

The two passes are chained — **thunks first, then DAT** — exactly as Chapter 8's recipe
records (`course/08_thunks_and_helpers.md:97-100`, verbatim):

```bash
py -3 scripts/annotate_thunks.py thunks.tsv  raw_decomp/   /tmp/step1/
py -3 scripts/annotate_decomp.py strtab.tsv  /tmp/step1/   out_annotated/
```

Pass 1 reads the **raw** decomp and writes `step1/`; pass 2 reads **`step1/`** (the output
of pass 1) and writes the final `out_annotated/`. The order matters because of how the two
regexes interact with the comments each pass *inserts*:

- Pass 1's regex (`FUN_...(?=\()`) is anchored on a following `(`. The `/*=...*/` comments
  that *pass 2* inserts are for `DAT_` globals and contain no `FUN_...(` pattern, so running
  pass 1 over pass-2 output would still be safe — but it would also be pointless, and worse,
  pass 1 over already-DAT-annotated text means the `FUN_` regex must skip past
  `DAT_xxxxxxxx/*=string*/` fragments mid-line, which is fragile if a recovered string ever
  contained the literal substring `FUN_00012a40(`.
- Run thunks-first and the recovered *strings* (pass 2) can mention `FUN_`-looking text all
  they like — pass 2's `DAT_` regex never matches it, and pass 1 already ran on the clean
  raw text where no inserted comment existed yet. The thunk pass therefore always sees
  **pristine decomp**, which is the state its `(?=\()` lookahead was designed against.

In short: **annotate the call sites while the text is still raw, then layer the string
globals on top.** Reverse the order and you invite a pass to match a pattern that a prior
pass *created*.

---

## 7. The payoff — one real span, before and after both passes

Here is the single most convincing artifact in the chapter: the *same* span of the *same*
function, raw and then fully annotated. The function is `cmd_BED_MESH_CALIBRATE`'s impl
`FUN_000ddc1c` (re-decompiled at raised budget per Chapter 6).

**Before** — the raw decomp around line 178
(`evidence/2026-05-28_ghidra_bed_mesh_cal/RETRY_FUN_000ddc1c@000ddc1c.c:177-181`, verbatim):

```c
  else {
    *(undefined4 *)(local_a0 + 0x10) = param_1;
    FUN_00027a8c(param_1);
    pppppppuVar1 = (undefined4 *******)FUN_00026ad8(param_2,DAT_0015e890);
    local_60 = pppppppuVar1;
```

Three opaque references on those two middle lines: `FUN_00027a8c`, `FUN_00026ad8`, and
`DAT_0015e890`. You cannot read intent.

**After both passes** — the identical lines from the annotated tree
(`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:177-181`,
verbatim):

```c
  else {
    *(undefined4 *)(local_a0 + 0x10) = param_1;
    FUN_00027a8c/*=Py_INCREF*/(param_1);
    pppppppuVar1 = (undefined4 *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e890/*=get*/);
    local_60 = pppppppuVar1;
```

Now it reads: store `param_1` into a struct field, **`Py_INCREF`** it (pass 1, thunk map),
then **`__Pyx_GetAttrStr`** (pass 1) of `param_2` for the attribute named **`get`** (pass 2,
strtab map). Translated to Python that is `local_60 = param_2.get`. The two opaque `FUN_`
became C-API names; the opaque `DAT_` became the attribute literal — and **the raw form one
directory over is unchanged**, so the annotation is fully auditable.

That this composes is the entire thesis. A few lines further down, the same two maps turn a
chain of `__Pyx_GetAttrStr(x, DAT_...)` calls into a *readable attribute walk* — verbatim
from the same annotated file (`...bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`,
selected lines 642, 1092, 1149):

```c
                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_a0 + 0x10),DAT_0015e098/*=printer*/);
...
                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_a0 + 0x10),DAT_0015dd04/*=toolhead*/);
...
                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppuVar23,DAT_0015e548/*=get_max_accel*/);
```

`self.printer`, `self.toolhead`, `toolhead.get_max_accel` — the high-level method calls
fall straight out of the two-pass output, which is *exactly* the input Chapter 9 reads to
follow a 30,000-line function. (The Chapter 3 exemplar set this up at one call site:
`FUN_00026ad8(local_58, DAT_0015e42c)` → `local_58.mesh_min`; this chapter is that same
transform applied 8,511 times by machine.)

And the canonical small before/after from Chapter 8, for completeness — a list append with
a nested item-get, both named in one pass (`course/08_thunks_and_helpers.md:83-89`, verbatim):

```c
FUN_00012a40(local_2c, FUN_00013b10(p, 1));
```
becomes
```c
FUN_00012a40/*=PyList_Append*/(local_2c, FUN_00013b10/*=__Pyx_GetItemInt*/(p, 1));
```

---

## 8. Diagram — the two-pass dataflow

```{mermaid}
flowchart LR
  RAW["raw_decomp/<br/>557 .c files<br/>(immutable Ghidra output)"]
  THTSV["plt_thunks.tsv<br/>FUN_addr → API name<br/>(Ch.4–5 map)"]
  STRTSV["strtab.tsv<br/>slot_ghidra → identifier<br/>(Ch.3 map)"]

  RAW --> P1
  THTSV --> P1["<b>Pass 1: annotate_thunks.py</b><br/>regex FUN_([0-9a-f]{8})<b>(?=\()</b><br/>only CALL SITES"]
  P1 --> STEP1["step1/<br/>FUN_ call sites named"]

  STEP1 --> P2
  STRTSV --> P2["<b>Pass 2: annotate_decomp.py</b><br/>regex DAT_([0-9a-f]{8})<br/>bare GLOBAL reads + */ escaping"]
  P2 --> OUT["out_annotated/<br/>FUN_ + DAT_ both named<br/>(what Ch.9 reads)"]

  subgraph CALLOUT["one line, transformed by both passes"]
    direction TB
    L0["FUN_00027a8c(param_1);<br/>...FUN_00026ad8(param_2,DAT_0015e890)"]
    L1["pass 1 →<br/>FUN_00027a8c/*=Py_INCREF*/(param_1);<br/>...FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e890)"]
    L2["pass 2 →<br/>...(param_2,DAT_0015e890/*=get*/)<br/><b>≡ param_2.get</b>"]
    L0 --> L1 --> L2
  end

  OUT -. "raw never mutated — diff to audit" .-> RAW
  classDef key fill:#def,stroke:#369
  class P1,P2 key
```

The two side conditions the figure encodes: pass 1's regex carries the **`(?=\()`**
lookahead (call sites only) while pass 2's does not (bare global reads); and the dashed
arrow back to `raw_decomp/` is the immutable-originals discipline — `out_annotated/` is
always diff-able against ground truth.

---

## 9. Recreate-anywhere recipe

The maps and the token syntax change per tool; the *pipeline shape* does not.

1. **Hold two things: a name map and a body of text.** The map is `address → name` (from
   whatever table-reading you did — Chapter 3's string-tab, Chapter 5's thunk IDs, a
   `.dynsym` dump, a Go `pclntab`, …). The text is the decompiler/disassembler's dump of
   the whole target.
2. **Decide the *syntactic form* each map annotates.** A function name preceding `(` is a
   call. A bare data label is a global read. A type name after `class`/`new` is a
   construction. Write the regex to match **only** that form — prefer a zero-width
   lookahead (`(?=...)`) over consuming the delimiter, so the inserted text lands exactly
   where you want and you don't have to re-emit the delimiter.
3. **Normalize the key on both ends.** Canonicalize case, radix prefix, and width
   identically when *building* the map and when *matching* in the text. Mismatched
   canonical forms are the #1 cause of "my map is right but nothing annotates."
4. **Pick the address space the *text* uses.** If your tool rebases (Ghidra `+0x10000`,
   IDA imagebase, a PIE load bias), the map must be keyed in the *displayed* space. Emit
   both spaces in your map TSV and choose the right column at annotate time.
5. **Make the comment hostile-input-safe.** If the annotation embeds recovered *strings*
   (not just identifiers), escape the host language's comment terminator (`*/` → `*\/`),
   flatten newlines, and truncate — so a malicious or merely long string can't break the
   file you're producing.
6. **Write to a new directory; never edit in place.** This buys auditability (diff vs raw)
   and clean re-runs when the map is corrected.
7. **Order multiple passes so each sees text the prior passes didn't fabricate a match
   into.** Run the pass whose regex is most sensitive to surrounding syntax *first*, on the
   pristine dump; layer looser passes after.

What changes off-target: a **disassembly** (not decompilation) annotates operands of
`bl`/`call` instructions rather than C call sites — the "form" regex becomes
`bl\s+(0x[0-9a-f]+)`. **IDA/Binary Ninja** users would rename via the tool's API instead of
text-rewriting, but the discipline (match the form, key the space, keep an audit trail) is
identical; text annotation wins when you want a *grep-able, diff-able* artifact independent
of the tool's database. A **64-bit** target widens the hex field (`{16}` not `{8}`), and a
tool that prints `0x`-prefixed addresses changes the literal in the regex.

---

## 10. Pitfalls

- **Dropping the `(?=\()` lookahead in the thunk pass.** Without it, `FUN_00026ad8`
  *anywhere* — including inside `/* WARNING: ... at 0x...FUN_00026ad8 ... */` comment text —
  gets a `/*=__Pyx_GetAttrStr*/` spliced in, producing a **comment-inside-a-comment**. In
  C, the inner `*/` then *closes* the outer comment early, and everything after it on the
  line is suddenly "code." Symptom: annotated files that no longer parse / look syntactically
  broken near Ghidra warning comments. Fix: keep the lookahead; annotate call sites only.
  (This is the Exercise.)
- **Annotating in place / over already-annotated text.** Re-running a pass on its own output
  matches `NAME/*=...*/(` and double-annotates or nests comments. Symptom: `/*=X*//*=X*/`
  doubling, or broken comments. Fix: always source from immutable raw; write to a fresh dir.
- **Keying the DAT pass on the ELF slot (column 1) instead of the Ghidra slot (column 0).**
  Map builds fine, *zero* matches. Symptom: `annotated 0 files (0 DAT refs)` despite a
  populated TSV. Fix: key on the column whose addresses match the decomp text (Ghidra slot
  here).
- **Forgetting to escape `*/` in recovered strings.** A recovered string containing `*/`
  (rare but real in error messages) closes the C comment mid-annotation. Symptom: one
  mangled line per offending string. Fix: the `replace("*/", "*\\/")` already in
  `annotate_decomp.py:47` — don't remove it when porting.
- **Case/width drift between map and text.** A TSV row `0x26BB0` won't match `FUN_00026bb0`
  unless both are normalized. Symptom: a handful of "obviously present" names never appear.
  Fix: the `.lower().removeprefix("0x").rjust(8,"0")` normalizer on both ends.
- **Believing a label because the pass applied it.** The annotator is *mechanical* — it
  faithfully stamps whatever the map says, *including wrong entries*. The 5-of-13 first-pass
  thunk errors (Chapter 5) were stamped 8,511 times before being corrected. The annotation
  pass is a *force multiplier for the map, not a check on it*; verify the map (Chapter 5's
  body-matching), then apply.

---

## 11. Exercise

You have both scripts (`scripts/annotate_thunks.py`, `scripts/annotate_decomp.py`), the
thunk map (`evidence/2026-05-28_plt_thunks.tsv`), and a directory of raw decomp
(`evidence/2026-05-28_ghidra_full_thunks/` for a small set, or
`evidence/2026-05-28_ghidra_bed_mesh_cal/` for the one big function).

1. **Run both passes** on a small raw directory into a fresh `step1/` then `out/`:
   ```bash
   py -3 scripts/annotate_thunks.py evidence/2026-05-28_plt_thunks.tsv \
       evidence/2026-05-28_ghidra_full_thunks/  /tmp/step1/
   py -3 scripts/annotate_decomp.py <your_strtab.tsv> /tmp/step1/  /tmp/out/
   ```
   Confirm pass 1 prints `loaded N FUN->name entries` and a non-zero
   `annotated … FUN call sites` count.
2. **Diff against the originals.** `diff -u evidence/2026-05-28_ghidra_full_thunks/RETRY_FUN_00026ad8@00026ad8.c /tmp/out/RETRY_FUN_00026ad8@00026ad8.c`
   — confirm the *only* changes are inserted `/*=...*/` comments and that the raw file is
   byte-unchanged. (This is the auditability property in action.)
3. **Break pass 1 on purpose.** Copy `annotate_thunks.py`, delete the `(?=\()` from its
   regex (making it `re.compile(r"FUN_([0-9a-fA-F]{8})")`), and re-run on the raw
   `RETRY_FUN_00026ad8@00026ad8.c`. **Find the annotation that landed inside a comment**
   instead of a call site — it will be the file's header line
   `/* FUN_00026ad8 @ 00026ad8 ... */`, now mangled to
   `/* FUN_00026ad8/*=__Pyx_GetAttrStr*/ @ ... */`. Explain, in one sentence, why the inner
   `*/` corrupts the C: it terminates the outer comment early. Then put the lookahead back
   and confirm the header is left clean — that is *why the lookahead is load-bearing.*
4. **Generalize the order.** Run pass 2 *before* pass 1 on a file whose recovered strings
   you've checked, and argue from §6 why thunks-first is the safe default even if, on this
   particular input, both orders happen to produce identical output.

> **Checkpoint:** you can now turn a *map* (Chapters 3–5) into an *applied, auditable
> annotation* across an entire decomp tree — matching only the syntactic form you mean,
> keying in the address space the text uses, escaping hostile string content, and keeping
> the raw decomp as immutable ground truth. The 557-file `_annotated/` tree this produces
> is the readable substrate the next volume stands on. Next chapter: what to do when the
> map itself is in jeopardy — the `DAT_` half of it depends on a string table that
> Ghidra's tool-assisted extractor returned **zero** entries for. Chapter 8 is the
> back-story to Chapter 3's reloc-walk: how to recognize a disassembler's data-view
> failure and fall back to parsing the ELF section-header and relocation tables yourself,
> the structural method that guaranteed the name map this pipeline stamps was complete.
