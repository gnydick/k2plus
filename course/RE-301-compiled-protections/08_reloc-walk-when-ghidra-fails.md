# RE 301 · Chapter 8 — When the Tool Fails: Reloc-Walking the String Table Without Ghidra's Data View

> **Objective.** After this chapter you can recognize the moment a disassembler's *own*
> data-typing has failed to expose a metadata table — the symptom is a tool-assisted
> extractor that scans the strings but **binds zero of them to slots** — and you can fall
> back to reading the raw container structurally: parse the ELF section header table and
> relocation table yourself, with no dependence on what the tool decided to define. You
> will see this proven on the *identical* binary, where Ghidra's
> `ExtractCythonStringTab.java` emitted **0** entries and the stdlib relocation-walker
> recovered **1,335**.

---

## 1. Concept

Chapter 3 recovered 1,335 interned identifiers from the stripped Cython `.so` by reading
the `__pyx_string_tab`. It presented the *structural* parser (`.rel.dyn` reloc-walk) as
the method. This chapter is the back-story that chapter glossed over: **the first attempt
used the tool, and the tool returned nothing.** The lesson isn't "the parser works" — you
already know that. The lesson is *why the obvious tool-assisted approach failed* and how
to recognize that failure fast enough to switch strategies before you waste a day blaming
your own arithmetic.

There are two ways to find every record of a table:

1. **Reference-based (tool-assisted).** Ask the disassembler the question it is *built*
   to answer: "which defined data references this string?" In Ghidra that is
   `getReferencesTo(strAddr)` over `getDefinedData()`. You follow each reference back to
   the record that points at the string. This is elegant, short, and uses the tool's
   whole analysis engine for free.

2. **Structure-based (raw container).** Ignore the tool's analysis entirely. Parse the
   container's own structure — section headers, the relocation table, segment boundaries
   — and reconstruct the records from invariants the *format* guarantees (a reloc here, a
   reloc there, a length that matches the bytes). No dependence on what the disassembler
   chose to call "data."

The transferable principle: **the reference-based approach silently assumes the tool
already typed the relevant bytes correctly as data.** On a stripped, undefined,
position-independent table, it frequently *hasn't* — the string-tab is a flat array of
pointers the auto-analyzer never recognized as a structure, so `getDefinedData()` returns
the *string literals* (which the ASCII analyzer did find) but the **pointer records that
reference them were never created as data**, so `getReferencesTo()` on each string returns
no defined-data referrer. The query is sound; the precondition is false. When you see
"the tool found the strings but bound zero to slots," that is the precondition failing,
and the fix is to stop asking the tool what it defined and start parsing the container
yourself.

> This pairs directly with Chapter 3. There you saw the *winning* parser and its output.
> Here you see the *losing* tool run on the same bytes, side by side, so you can recognize
> the failure mode the next time your disassembler hands you an empty table and a clean
> exit code.

---

## 2. The reference-based attempt — and why it *should* have worked

Here is the entire core of the Ghidra script, `ExtractCythonStringTab.java`, verbatim —
the loop that walks defined data, follows references, and applies the same `slot = ref-4`
and `len == content.length()` tests Chapter 3 described
(`ghidra_scripts/ExtractCythonStringTab.java:42-87`):

```java
            w.write("# slot_addr_hex\tstring_addr_hex\tlength\tstring\n");
            DataIterator it = listing.getDefinedData(true);
            while (it.hasNext()) {
                monitor.checkCanceled();
                Data d = it.next();
                if (d == null) continue;
                DataType dt = d.getDataType();
                String tname = dt.getName().toLowerCase();
                if (!(tname.contains("string") || tname.equals("char") || tname.equals("terminatedcstring"))) continue;
                Object value = d.getValue();
                String content;
                if (value instanceof String) content = (String) value;
                else continue;
                if (content == null || content.isEmpty()) continue;
                scannedStrings++;

                Address strAddr = d.getAddress();
                ReferenceIterator refs = rm.getReferencesTo(strAddr);
                while (refs.hasNext()) {
                    Reference ref = refs.next();
                    if (ref.isOffsetReference()) continue;
                    Address fromAddr = ref.getFromAddress();
                    Address slotRefAddr;
                    try { slotRefAddr = fromAddr.subtract(4); } catch (Exception e) { continue; }
                    int slotPtr;
                    try { slotPtr = mem.getInt(slotRefAddr); } catch (MemoryAccessException e) { continue; }
                    if (slotPtr == 0) continue;
                    // sanity: slotPtr must look like an address in the program
                    Address slotAddr;
                    try { slotAddr = defSpace.getAddress(slotPtr & 0xFFFFFFFFL); } catch (Exception e) { continue; }
                    if (!mem.contains(slotAddr)) continue;
                    // length sanity: 4 bytes after the str-ref should equal content.length()
                    int len;
                    try { len = mem.getInt(fromAddr.add(4)); } catch (Exception e) { continue; }
                    if (len != content.length()) continue;

                    String safe = content.replace("\\", "\\\\").replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r");
                    w.write(String.format("0x%08x\t0x%08x\t%d\t%s%n",
                            slotPtr & 0xFFFFFFFFL,
                            strAddr.getOffset() & 0xFFFFFFFFL,
                            len, safe));
                    emitted++;
                }
            }
        }
        println("ExtractCythonStringTab: scanned " + scannedStrings + " strings, emitted " + emitted + " (slot,string) entries → " + outFile.getAbsolutePath());
```

Read it the way you'd review it at a desk, before you knew the outcome — it is, on paper,
correct. Walk the landmarks:

1. **`DataIterator it = listing.getDefinedData(true);`** — the entry point, and the hidden
   load-bearing assumption. This iterates only over bytes Ghidra's analysis has **already
   typed as data**. The whole script's reach is bounded by what auto-analysis defined. If
   the string-tab records were never created as data, they are invisible to this loop
   before the first `if` even runs.
2. **The type filter `tname.contains("string") || … "char" || … "terminatedcstring"`** —
   keeps only string-typed defined data. The ASCII Strings analyzer (you saw it run in the
   headless log — `ASCII Strings 0.358 secs`) *does* find the `.rodata` literals, so this
   filter passes plenty of candidates. The strings are not the problem.
3. **`ReferenceIterator refs = rm.getReferencesTo(strAddr);`** — the pivot. This is the
   reference-based move: "who points at this string?" Its answer depends *entirely* on
   whether Ghidra created a reference from each record's `s` field to the string. For a
   reference to exist, the 4 bytes of the `s` field must have been **defined as a pointer**
   — which, on this PIE, they were not.
4. **`slotRefAddr = fromAddr.subtract(4)`** — the same `slot = referrer − 4` arithmetic
   from Chapter 3 §3 (the `target` field sits one word before the `s` field). Correct math.
5. **`len = mem.getInt(fromAddr.add(4)); … if (len != content.length()) continue;`** — the
   length-sanity triad test, again identical in spirit to the structural parser. Note it
   tests `== content.length()` *only* — strict equality, no `+1` tolerance. (Hold that
   thought; even if references *had* existed, this strict test would have dropped every
   Cython-3.x `strlen+1` row. The reference approach had a second latent bug it never got
   the chance to exhibit.)
6. **The closing `println(...)`** — the diagnostic that *tells you which of the two
   numbers matters*: `scanned … strings, emitted … entries`. That two-number summary is
   the single most useful line in the whole script, for one reason we'll see in §3: it
   separates "did the tool see the strings?" from "did the tool bind them to slots?"

Nothing in that review predicts failure. The arithmetic matches the structural parser line
for line. The bug is not *in* the loop — it is in the **precondition the loop never states
out loud**: that `getReferencesTo` on a `.rodata` string will return the record that points
at it. On a stripped PIE where the records are undefined bytes, it returns nothing.

---

## 3. The failed run — the landmark line

Run the script headlessly against the `.so` and read the log. The headless analyzer log
records the full import + auto-analysis + script invocation; here is the tail that matters
(`evidence/2026-05-27_prtouch_v3_so_strtab.log:99-101`, verbatim — the log is UTF-16, so
the spacing is the encoding artifact, not the content):

```text
 I N F O     R E P O R T :   A n a l y s i s   s u c c e e d e d   f o r   f i l e :   f i l e : / / / I : / e c l i p s e - w o r k s p a c e / K 2 P l u s / b i n a r i e s / p r t o u c h _ v 3 _ w r a p p e r . c p y t h o n - 3 9 . s o   ( H e a d l e s s A n a l y z e r )
 I N F O     S C R I P T :   I : \ e c l i p s e - w o r k s p a c e \ K 2 P l u s \ g h i d r a _ s c r i p t s \ E x t r a c t C y t h o n S t r i n g T a b . j a v a   ( H e a d l e s s A n a l y z e r )
 I N F O     E x t r a c t C y t h o n S t r i n g T a b . j a v a >   E x t r a c t C y t h o n S t r i n g T a b :   s c a n n e d   1 4 8 4   s t r i n g s ,   e m i t t e d   0   ( s l o t , s t r i n g )   e n t r i e s
```

De-spaced, that final line reads:

```text
ExtractCythonStringTab: scanned 1484 strings, emitted 0 (slot,string) entries
```

This is the entire diagnosis, and it is worth dwelling on because the **shape** of this
failure is what you must learn to recognize:

- **`Analysis succeeded` … exit clean.** Nothing crashed. No exception, no error. A naive
  reading is "it worked and the table is just empty." That reading is wrong, and the next
  two numbers prove it.
- **`scanned 1484 strings`** — the tool's data view *did* contain 1,484 string-typed
  data items. The ASCII Strings analyzer found the literals; `getDefinedData()` handed
  them over; the type filter passed them. **The strings are present.** (Cross-check: the
  structural parser independently sees a comparable string population — Chapter 3's run
  reports the table region holds 1,335 *bound* entries, a subset of all literals.) So the
  problem is *not* "Ghidra couldn't see the strings."
- **`emitted 0`** — for every one of those 1,484 strings, `getReferencesTo` yielded no
  referrer that survived the `slot = ref-4` + length test. **Zero strings were bound to a
  slot.** Not "a few were lost to the strict length test"; *all* of them. A partial
  failure (say, emitting ~700 and dropping the `strlen+1` half) would point at the length
  bug from §2 landmark 5. **Total** zero points at something more fundamental: the inner
  `while (refs.hasNext())` loop body essentially never executed, because `getReferencesTo`
  returned empty for every string.

That **`scanned N, emitted 0`** split is the signature. When the number of things the tool
*saw* is healthy but the number it could *bind/relate/type* is zero, the tool's analysis
recognized the leaves (strings) but never recognized the structure that references them
(the pointer records). The references don't exist because the records were never defined
as data — exactly the precondition §1 warned about.

> **Why "0 and clean" is more dangerous than "crash."** A crash forces you to look. A
> clean exit with an empty output file invites you to conclude the table isn't there, "fix"
> your math, or — worst — fabricate the entries you expected. The discipline is: *an
> empty result from a tool is a hypothesis about the tool, not a fact about the binary.*
> The binary demonstrably has the table (Chapter 3 read it). So the empty result indicts
> the tool's preconditions. Switch strategies; don't sand the script.

---

## 4. The structure-based fallback — parse the container yourself

The fix is to stop asking Ghidra what it defined and parse the ELF directly. The same
script Chapter 3 built, `scripts/extract_strtab_relocs.py`, is pure stdlib — no
`pyelftools`, no Ghidra, no dependence on any prior analysis. It reads the section header
table, builds a vaddr→file-offset translator, indexes `.rel.dyn`, and applies the triad
test. Here is the structural spine, verbatim, end to end
(`scripts/extract_strtab_relocs.py:40-176`):

```python
# --- ELF section header table walk -----------------------------------------
e_shoff   = u32(0x20)
e_shentsz = u16(0x2E)
e_shnum   = u16(0x30)
e_shstrndx = u16(0x32)
shstrtab_off = u32(e_shoff + e_shstrndx * e_shentsz + 0x10)


def ascii_str(raw):
    """Mimic .NET Encoding.ASCII.GetString: bytes >= 0x80 become '?'."""
    return "".join(chr(b) if b < 0x80 else "?" for b in raw)


def sec_name(name_off):
    p = shstrtab_off + name_off
    e = p
    while e < len(data) and data[e] != 0:
        e += 1
    return ascii_str(data[p:e])


SHT_NOBITS = 8
sections = []
for i in range(e_shnum):
    h = e_shoff + i * e_shentsz
    sections.append({
        "name":    sec_name(u32(h)),
        "type":    u32(h + 4),
        "vaddr":   u32(h + 0xC),
        "fileoff": u32(h + 0x10),
        "size":    u32(h + 0x14),
    })


def find_sec(name):
    for s in sections:
        if s["name"] == name:
            return s
    return None


rodata = find_sec(".rodata")
reldyn = find_sec(".rel.dyn")
bss    = find_sec(".bss")
dat    = find_sec(".data")
got    = find_sec(".got")
print("sections: .rodata 0x%x+%d; .data 0x%x+%d; .bss 0x%x+%d; "
      ".rel.dyn @file 0x%x (%d bytes)" % (
          rodata["vaddr"], rodata["size"], dat["vaddr"], dat["size"],
          bss["vaddr"], bss["size"], reldyn["fileoff"], reldyn["size"]))


def v2f(v):
    """vaddr -> file offset (None for .bss, which has no file bytes)."""
    for s in sections:
        if s["type"] == SHT_NOBITS:
            continue
        if s["vaddr"] <= v < s["vaddr"] + s["size"]:
            return s["fileoff"] + (v - s["vaddr"])
    return None


rodata_lo, rodata_hi = rodata["vaddr"], rodata["vaddr"] + rodata["size"]
# include .got + .data + .bss (any RW global slot)
bss_lo = got["vaddr"] if got else dat["vaddr"]
bss_hi = bss["vaddr"] + bss["size"]

# --- read relocations: entry = (r_offset u32, r_info u32) -------------------
rel_addend = {}   # r_offset (vaddr) -> addend (u32 read at that vaddr's file off)
rel_count = reldyn["size"] // 8
kept = 0
for i in range(rel_count):
    h = reldyn["fileoff"] + i * 8
    r_off  = u32(h)
    r_info = u32(h + 4)
    r_type = r_info & 0xFF
    if r_type in (23, 2):   # R_ARM_RELATIVE / R_ARM_ABS32(sym 0)
        f = v2f(r_off)
        if f is not None:
            rel_addend[r_off] = u32(f)
            kept += 1
print("relocations of interest: %d / %d" % (kept, rel_count))


def read_str(vaddr, maxlen=256):
    f = v2f(vaddr)
    if f is None:
        return None
    e = f
    while e < len(data) and data[e] != 0 and (e - f) < maxlen:
        e += 1
    return ascii_str(data[f:e])


# --- scan every 4-aligned RW slot for a string-tab entry --------------------
def esc(s):
    return (s.replace("\\", "\\\\").replace("\t", "\\t")
             .replace("\n", "\\n").replace("\r", "\\r"))


lines = ["# slot_addr_ghidra\tslot_addr_elf\tstring_addr_elf\tlength\tstring"]
emitted = 0
start_v = got["vaddr"] if got else dat["vaddr"]
end_v   = bss["vaddr"] + bss["size"]
print("scanning vaddr 0x%08x .. 0x%08x" % (start_v, end_v))
v = start_v
while v < end_v:
    this_v = v
    v += 4
    add_a = rel_addend.get(this_v)
    if add_a is None:
        continue
    add_b = rel_addend.get(this_v + 4)
    if add_b is None:
        continue
    if not (bss_lo <= add_a < bss_hi):
        continue
    if not (rodata_lo <= add_b < rodata_hi):
        continue
    len_off = v2f(this_v + 8)
    if len_off is None:
        continue
    declared_len = u32(len_off)
    s = read_str(add_b)
    if not s:
        continue
    # Accept Cython 0.29.x (n = strlen) or 3.x (n = strlen + 1 = sizeof).
    if declared_len != len(s) and declared_len != len(s) + 1:
        continue
    ghidra_addr = (add_a + 0x10000) & 0xFFFFFFFF
    lines.append("0x%08x\t0x%08x\t0x%08x\t%d\t%s" % (
        ghidra_addr, add_a, add_b, declared_len, esc(s)))
    emitted += 1

with open(out_path, "w", encoding="utf-8", newline="\n") as fh:
    fh.write("\n".join(lines) + "\n")
print("wrote %d entries -> %s" % (emitted, out_path))
```

Now walk the landmarks that make this *immune* to the failure that killed the Java script:

1. **The section-header walk reads ELF offsets directly — `e_shoff` at `0x20`,
   `e_shentsz` at `0x2E`, `e_shnum` at `0x30`, `e_shstrndx` at `0x32`.** These are
   structural constants of the 32-bit ELF header. No analysis, no auto-detection — the
   format *defines* these offsets, and a stripped binary cannot remove its own section
   header table without becoming unloadable. The parser starts from ground truth.

2. **`SHT_NOBITS` skip in `v2f`** — *this is the landmark to internalize.* `.bss` is
   declared in the section headers (it has a vaddr and a size) but **occupies no bytes on
   disk** (`sh_type == SHT_NOBITS`, the value `8`). If `v2f` tried to translate a `.bss`
   vaddr to a file offset using `fileoff + (v - vaddr)`, it would compute a bogus offset
   that aliases whatever section physically follows in the file, and you'd read garbage as
   if it were a length or a pointer. The `if s["type"] == SHT_NOBITS: continue` makes the
   translator skip `.bss` so any vaddr that falls in it returns `None` (no file bytes) —
   which is exactly right, because a `target` slot living in `.bss` is *uninitialized at
   rest* and its value comes from the **relocation addend**, not from on-disk bytes. The
   tool-based script never had to reason about this because it asked Ghidra for addresses;
   the structural parser must respect it explicitly. Mishandle `SHT_NOBITS` and your
   vaddr→file math silently corrupts on every `.bss`-resident field.

3. **Indexing `r_offset → addend` instead of trusting tool xrefs** — the
   `for i in range(rel_count)` loop reads each 8-byte `.rel.dyn` entry `(r_offset,
   r_info)`, keeps types `23` (`R_ARM_RELATIVE`) and `2` (`R_ARM_ABS32` with sym 0), and
   records `rel_addend[r_off] = u32(f)` — the addend is the 4 bytes the loader will fix up
   *at that very offset*. This is the philosophical inversion: the Java script asked "what
   does the tool's analysis say references this?"; the Python script asks "what does the
   **relocation table** — a structure the loader requires — say must be patched here?" The
   relocations exist whether or not any analyzer ever ran, because the dynamic loader
   consumes them. They are the ground-truth pointer records the tool's reference engine
   failed to materialize.

4. **The triad test, with `+1` tolerance.** The `__Pyx_StringTabEntry` record layout this
   tests against — the slot/string/length triad — was established in Chapter 3 §3; here we
   only apply it. A slot is an entry when `add_a` (the value at `this_v`) lands in
   `.got/.data/.bss` *and* `add_b` (the value at `this_v+4`) lands in `.rodata` *and* the 4
   bytes at `this_v+8` equal `strlen(s)` **or `strlen(s)+1`**. That last clause —
   `declared_len != len(s) and declared_len != len(s) + 1` — is the very tolerance the Java
   script lacked (`if (len != content.length()) continue;`, strict). So even setting aside
   the missing references, the structural parser is *also* the one that handles both Cython
   length conventions.

5. **`ghidra_addr = (add_a + 0x10000)`** — the `+0x10000` is the raw-ELF-vaddr→Ghidra
   rebase explained in Chapter 3 §7 (the address-space gotcha); it is not re-derived here.
   The parser still emits the Ghidra-rebased column so you can paste a `DAT_` straight into
   the tool that *couldn't extract* the table, to annotate it. Structure-based extraction,
   tool-based consumption: each does what it's good at.

The two scripts compute the *same* `slot = (referrer or this_v) − 4`-adjacent triad. The
only difference is **where the candidate records come from** — Ghidra's defined-data
references (empty) versus the ELF relocation table (full). That single substitution is the
whole chapter.

---

## 5. The successful run — the same table the tool couldn't produce

Run the structural parser on the identical binary. From Chapter 3's recorded run
(`course/RE-301-compiled-protections/03_name-recovery.md:292-308`, verbatim):

```text
$ py -3 scripts/extract_strtab_relocs.py binaries/prtouch_v3_wrapper.cpython-39.so out.tsv
sections: .rodata 0x12be7c+33845; .data 0x145000+31724; .bss 0x14cbf0+9176; .rel.dyn @file 0x2158 (25496 bytes)
relocations of interest: 3140 / 3187
scanning vaddr 0x00144d00 .. 0x0014efc8
wrote 1335 entries -> out.tsv
```

Set this against §3's failure line and read the contrast as a single before/after:

| | Reference-based (Ghidra) | Structure-based (stdlib reloc-walk) |
|---|---|---|
| input | `getDefinedData()` + `getReferencesTo()` | ELF section headers + `.rel.dyn` |
| strings seen | `scanned 1484 strings` | (reads `.rodata` directly via `read_str`) |
| records found | from defined-data xrefs → **none** | from `3140 / 3187` kept relocations |
| **bound to slots** | **`emitted 0`** | **`wrote 1335 entries`** |
| dropped `strlen+1` rows | yes (strict `==`) | no (`+1` tolerated) |

The structural run's `relocations of interest: 3140 / 3187` is the number the tool never
had: 3,140 PIE relocations of types 23/2, which the triad test pairs up into 1,335
two-reloc records. Those 3,140 relocations are precisely the pointer records Ghidra never
turned into defined data — so `getReferencesTo` had nothing to return, and `emitted` could
only be `0`.

The product is `evidence/2026-05-27_prtouch_v3_so_strtab.tsv`, 1,335 rows, every one a name
the decompilation was hiding behind a `DAT_`. Here is its head, verbatim, exactly as the
structural parser wrote it — the file the reference-based tool returned empty
(`evidence/2026-05-27_prtouch_v3_so_strtab.tsv:1-30`):

```text
# slot_addr_ghidra	slot_addr_elf	string_addr_elf	length	string
0x0015e7ac	0x0014e7ac	0x001318bc	2	,
0x0015edb8	0x0014edb8	0x0013187c	3	00
0x0015e4a8	0x0014e4a8	0x001318ba	2	1
0x0015e6fc	0x0014e6fc	0x00131879	3	10
0x0015e0f4	0x0014e0f4	0x00131872	7	{:.2f}
0x0015e498	0x0014e498	0x0013186d	5	%.3f
0x0015e24c	0x0014e24c	0x0013170c	5	+.3f
0x0015e160	0x0014e160	0x0013123b	14	%.3f\t%d\t%.6f\n
0x0015e714	0x0014e714	0x0012e39e	66	{},{:.4f},{:.4f},{:.4f},{:.4f},{:.4f},{:.4f},[x:{:.2f} y:{:.2f}],
0x0015d150	0x0014d150	0x001318b8	2	A
0x0015e7d8	0x0014e7d8	0x0012ddb1	49	ACCURACY G28 retry out of:{} times still error!!
0x0015e834	0x0014e834	0x00131233	8	AF_INET
0x0015e164	0x0014e164	0x0012f95b	16	APAX_CH%d_CHART
0x0015ed94	0x0014ed94	0x001308b8	10	AUTO_APAX
0x0015ef98	0x0014ef98	0x0012fb1c	15	AUTO_APAX_DPAS
0x0015ef88	0x0014ef88	0x00130252	13	AUTO_APAX_PA
0x0015e104	0x0014e104	0x0012dd8f	34	AUTO_APAX RUN_TYPE=%d CUT_CONT=%d
0x0015ef90	0x0014ef90	0x0012fb0d	15	AUTO_APAX_UPAS
0x0015e2b4	0x0014e2b4	0x0012f7cd	21	Average error: %.3f\n
0x0015d158	0x0014d158	0x001318b6	2	B
0x0015d090	0x0014d090	0x0012f492	19	BED_MESH_CALIBRATE
0x0015ea14	0x0014ea14	0x0012f666	18	BED_MESH_CAL_LOOP
0x0015e214	0x0014e214	0x0012fafe	15	BED_MESH_CLEAR
0x0015e364	0x0014e364	0x0012dd5a	53	[BED_MESH_FALL_COMP] after comp rotated_matrix = \n%s
0x0015e384	0x0014e384	0x0012c28b	56	[BED_MESH_FALL_COMP] after comp rotated_matrix 90 = \n%s
0x0015e34c	0x0014e34c	0x0012dd35	37	[BED_MESH_FALL_COMP] comp_value = %s
0x0015e3dc	0x0014e3dc	0x0012dd0c	41	[BED_MESH_FALL_COMP] comp_z_matrix = \n%s
0x0015e33c	0x0014e33c	0x0012dce2	42	[BED_MESH_FALL_COMP] rotated_matrix = \n%s
0x0015ec3c	0x0014ec3c	0x0012dfb1	55	[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s
```

Notice the format-string and gcode-command names (`BED_MESH_CALIBRATE`, `AUTO_APAX`,
`[BED_MESH_FALL_COMP] …`) all carrying their lengths — row `0x0015e364` declares `53` for
a 52-char string, the `strlen+1` convention the strict Java test would have rejected even
if the references had existed.

### The independent reproduction — the same 1,335, twice

The structural method has one more confirmation that the failed tool run can never get:
an *independent* implementation in a different language reproduces the count to the row.
`scripts/extract_strtab.ps1` is the earlier PowerShell variant of the same algorithm — it
predates the Python port (the Python file's own header says it is the "*Bash/Python port
of the original PowerShell implementation — same algorithm, same output format*"). It walks
the section headers the same way (`scripts/extract_strtab.ps1:48-59`):

```powershell
for ($i = 0; $i -lt $e_shnum; $i++) {
    $h = $e_shoff + $i * $e_shentsize
    $name = GetSecName (U32 $h)
    $vaddr = U32 ($h + 0x0C)
    $off   = U32 ($h + 0x10)
    $size  = U32 ($h + 0x14)
    switch ($name) {
        ".rodata" { $rodata_off=$off; $rodata_size=$size; $rodata_vaddr=$vaddr }
        ".data"   { $data_vaddr=$vaddr; $data_size=$size }
        ".bss"    { $bss_vaddr=$vaddr;  $bss_size=$size }
    }
}
```

The PowerShell variant takes a slightly different *route* to the records — instead of
indexing `.rel.dyn`, it harvests `.rodata` strings and scans the whole file at 4-aligned
positions for a little-endian occurrence of each string's vaddr, then validates the
trailing length and the preceding `target` slot (`scripts/extract_strtab.ps1:102-115`):

```powershell
for ($p = 0; $p -lt ($N - 8); $p += $step) {
    $v = [BitConverter]::ToUInt32($bytes, $p)
    if (-not $strings.ContainsKey($v)) { continue }
    # candidate: P points at the `s` field of an entry; (P-4) is target, (P+4) is length
    if ($p -lt 4) { continue }
    $slot = [BitConverter]::ToUInt32($bytes, $p - 4)
    if ($slot -lt $slot_lo -or $slot -gt $slot_hi) { continue }
    $len  = [BitConverter]::ToUInt32($bytes, $p + 4)
    $info = $strings[$v]
    if ($len -ne $info.Len) { continue }
    ...
}
```

Two independent structural parsers — one keying off relocations, one off raw `s`-vaddr
occurrences — both land on the **same 1,335 entries** (the cross-implementation agreement
Chapter 3 §8 records as byte-for-byte identical). That is the verification the empty Java
run structurally cannot offer: you can't reproduce, cross-check, or trust a result of zero.
Two structure-based implementations agreeing to the row is the golden-rule confirmation;
one tool-based run returning nothing is a null result you must *explain*, and the
explanation is its broken precondition.

---

## 6. Diagram — two paths to the identical table

```{mermaid}
flowchart TD
  SO["prtouch_v3_wrapper.cpython-39.so<br/>(stripped, PIE, ARM 32-bit)"]

  subgraph A["Path A — reference-based (Ghidra)"]
    direction TB
    A1["getDefinedData()"] --> A2["filter: string / char types<br/>→ 1484 strings seen"]
    A2 --> A3["getReferencesTo(strAddr)"]
    A3 --> A4["slot = fromAddr − 4<br/>len == content.length()"]
    A4 --> A5["<b>emitted 0</b><br/>(strings were never<br/>DEFINED as pointer records,<br/>so 0 references exist)"]
  end

  subgraph B["Path B — structure-based (stdlib reloc-walk)"]
    direction TB
    B1["parse section headers<br/>(e_shoff/.., v2f skips SHT_NOBITS)"] --> B2[".rel.dyn: keep types 23/2<br/>index r_offset → addend<br/>3140 / 3187 kept"]
    B2 --> B3["scan 4-aligned slots:<br/>add_a→.bss/.got, add_b→.rodata,<br/>len ∈ {strlen, strlen+1}"]
    B3 --> B4["<b>wrote 1335 entries</b>"]
  end

  SO --> A1
  SO --> B1

  A5 -. "target: same table" .-> TAB["__pyx_string_tab<br/>(the interned-identifier array)"]
  B4 -- "recovers" --> TAB

  PS["scripts/extract_strtab.ps1<br/>(independent PowerShell impl)"] -. "reproduces 1335 to the row" .-> B4

  classDef fail fill:#fde,stroke:#b36
  classDef win fill:#dfe,stroke:#3a6
  class A5 fail
  class B4 win
```

The figure's point: **both paths target the identical `__pyx_string_tab`.** Path A asks
the disassembler's analysis layer the question, and gets `0` because that layer never
defined the pointer records. Path B parses the container's own guaranteed structure
(section headers + relocations) and gets all 1,335 — and an independent implementation
confirms the count.

---

## 7. Recreate-anywhere recipe

The table and the relocation type change per toolchain; the *recognize-and-switch* move
does not.

1. **Try the tool-assisted extractor first — it's cheap when it works.** Ask the
   disassembler the reference question (`getReferencesTo` in Ghidra; xref APIs in IDA/Binary
   Ninja/radare2). If the table *was* auto-typed as data, you're done in ten lines.
2. **Read the two-number diagnostic, not just the exit code.** Always print *both* "things
   seen" and "things bound" (`scanned N strings, emitted M`). The failure you are hunting
   is **`N` healthy, `M` zero** with a clean exit. A clean exit and an empty file is a
   claim about the *tool*, never a fact about the *binary*.
3. **When `M` is zero (or implausibly low) but `N` is fine, suspect the precondition, not
   your arithmetic.** The reference query assumes the referencing records were typed as
   data/pointers. On a stripped, undefined, PIE metadata table they usually were *not*.
   Confirm by spot-checking one record in the hex view: if the bytes the tool should have
   referenced are still "undefined," that's your answer.
4. **Switch to structure-based parsing of the raw container.** Parse the format yourself:
   - **ELF (this chapter):** section header table → locate `.rodata`/`.data`/`.bss`/`.got`
     and `.rel.dyn`/`.rela.dyn`; index the relocation table's `r_offset → addend`; scan for
     the record's invariant (adjacent-reloc triad + length match). Skip `SHT_NOBITS`
     sections in any vaddr→offset translator.
   - **PE:** the `.reloc` directory + section table play the same role; base-relocation
     blocks list the fix-up RVAs.
   - **Mach-O:** `LC_DYLD_INFO`/`LC_DYLD_CHAINED_FIXUPS` rebase opcodes, or the classic
     relocation entries, plus the `__DATA`/`__TEXT` segment boundaries.
5. **Encode the record's structural invariant, not the tool's idea of it.** A record is
   "real" when format-guaranteed facts agree: a reloc where a pointer must be, a target
   landing in the right section, a self-consistent length/CRC. Accept *all* known layout
   variants (e.g. Cython `strlen` vs `strlen+1`) so you don't silently drop half.
6. **Verify by independent reproduction.** Re-implement the structural parser in a second
   language/tool and compare counts; structure-based results reproduce, null results don't.
7. **Feed the recovered map back into the tool that failed.** Emit the tool-rebased address
   column (Ghidra `+0x10000` here) so you can still annotate the disassembler — let the tool
   *consume* what it couldn't *extract*.

What changes off-target: 64-bit ELF moves the header field offsets (`e_shoff` at `0x28`,
section entries `0x40` bytes, relocs `RELA` = 24-byte with explicit addends — you read the
addend from the reloc, not from the target bytes); big-endian flips every `u32`; a non-PIE
image stores absolute pointers *directly* in the records (no relocations to walk — read the
pointer fields straight, and the reference-based tool is *more* likely to have typed them,
so it may actually succeed). The decision shape is constant: try the reference query, read
the two-number split, and if "seen but unbound," parse the container.

---

## 8. Pitfalls

- **Reading "0 entries, analysis succeeded" as "the table isn't there."** This is the
  central trap of the chapter. The binary provably *has* the table (1,335 entries). A clean
  exit with zero output indicts the tool's preconditions, not the binary. Symptom:
  `emitted 0` with `scanned 1484`. Fix: switch to structure-based parsing; do not "repair"
  the math of a script whose data source was empty to begin with.
- **Blaming the `slot = ref-4` arithmetic.** The Java and Python scripts use the *same*
  offset arithmetic; the Java one still emits zero. If your reference-based extractor
  returns nothing, the bug is almost never the arithmetic downstream of the reference — it
  is that **there are no references to iterate**. Verify by printing how many referrers
  `getReferencesTo` actually yielded *before* any `slot-4` logic runs.
- **Forgetting `SHT_NOBITS` in the vaddr→offset translator.** `.bss` has a vaddr and a size
  but no file bytes. If `v2f` doesn't skip `SHT_NOBITS`, a `.bss` vaddr maps to a wrong file
  offset and you read unrelated bytes as a length/pointer — producing either false entries
  or silent misreads. Symptom: a handful of nonsense rows, or a length that never matches.
  Fix: `if s["type"] == SHT_NOBITS: continue` (the `target` slot's value comes from the
  reloc addend, not disk).
- **Reading the addend from the wrong place.** For `R_ARM_RELATIVE`/`R_ARM_ABS32(sym0)` the
  addend is **stored at `r_offset`** (REL, implicit addend) — that's why the parser does
  `rel_addend[r_off] = u32(v2f(r_off))`. On `RELA` architectures (x86-64, AArch64) the
  addend is an **explicit field in the relocation entry**, not at the target. Read it from
  the right one or every pointer is wrong.
- **Strict length equality dropping half the table.** `if (len != content.length())`
  (strict) silently discards every `strlen+1` (Cython 3.x) record. Accept both `strlen` and
  `strlen+1`. (This bug was latent in the Java script and would have bitten even if its
  references had existed.)
- **UTF-16 log files corrupting your grep.** This Ghidra headless log is UTF-16LE; a naive
  byte-grep for `emitted 0` finds nothing because the bytes are `e\0m\0i\0…`. Symptom: "the
  log doesn't contain the line I can see in the editor." Fix: read it as UTF-16 (or note the
  interleaved-NUL spacing, as reproduced verbatim in §3).

---

## 9. Exercise

You have `binaries/prtouch_v3_wrapper.cpython-39.so`, the failing Ghidra script
(`ghidra_scripts/ExtractCythonStringTab.java`), and the structural parser
(`scripts/extract_strtab_relocs.py`).

1. **Reproduce the failure.** Run `ExtractCythonStringTab.java` headlessly against the
   `.so` (Chapter 2's invocation) and confirm the log's final line reads
   `scanned 1484 strings, emitted 0 (slot,string) entries`. Confirm the exit was clean —
   the *only* signal of failure is the two-number split.
2. **Reproduce the success.** Run `extract_strtab_relocs.py` on the *same* `.so` and confirm
   `relocations of interest: 3140 / 3187` and `wrote 1335 entries`. You have now seen one
   binary yield 0 and 1,335 depending solely on extraction strategy.
3. **Explain the gap in one paragraph.** Open the `.so` in a hex viewer at one
   `slot_addr_elf` from the TSV (e.g. `0x0014d090`, the `BED_MESH_CALIBRATE` entry) and read
   the two 32-bit words there (`target`, then `s`). Confirm a `.rel.dyn` relocation exists at
   each. Then argue why `getReferencesTo` on the `BED_MESH_CALIBRATE` string returned nothing
   in Ghidra (the `s`-field bytes were never *defined* as a pointer, so no reference was
   created), while the relocation walker found it (the loader's fix-up record is present
   regardless of analysis).
4. **Write your own 30-line structural parser.** On *any* stripped PIE where your
   disassembler leaves a metadata table undefined, write a from-scratch raw-container parser
   that recovers the table from relocations and section boundaries alone — no disassembler
   API. Compare its row count to whatever a reference-based extractor (xrefs to the table's
   strings/targets) produces on the same binary, and **explain the gap**: how many records
   did the tool's analysis fail to type as data, and why?
5. **Generalize the diagnostic.** Add a `scanned N, bound M` print to *every* extractor you
   write from now on, reference-based or structural. State the rule in one sentence: when
   `N` is healthy and `M` is zero, ____. (Answer: the tool saw the leaves but never typed
   the structure that references them — switch to parsing the container.)

> **Checkpoint:** you can now distinguish a tool returning an *empty* table from a binary
> *having* an empty table, and you can fall back from reference-based extraction (which
> depends on the disassembler having typed the records) to structure-based extraction (which
> depends only on the container format the loader is forced to honor). The previous chapters
> read the names the toolchain left behind; this one taught you what to do when your *tool*
> can't see them and the *bytes* still can.
