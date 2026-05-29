# RE 301 · Chapter 3 — Recovering Names from a Stripped Binary

> **Objective.** After this chapter you can take a *stripped, position-independent*
> shared object — where every function is `FUN_0001a2c4` and every global is
> `DAT_0014df9c` — and mechanically recover the original source-level identifiers
> (method names, attributes, string literals) by reading the metadata the compiler
> was *forced* to leave behind. You'll do it on a Cython `.so`, then generalize the
> move to any toolchain.

---

## 1. Concept

A "stripped" binary has had its symbol table (`.symtab`) removed, so a disassembler
has no names to show you. But **stripping ≠ erasing**: a program still has to *run*,
and running often requires the toolchain to embed name-bearing metadata that the
loader or runtime consumes. Find that metadata, understand its record layout, and you
can re-attach names without any symbols.

The transferable principle: **compilers and runtimes leave tables.** Symbol tables,
relocation tables, string tables, vtables, RTTI, import descriptors, language-runtime
type info. The skill is recognizing *which* table your target's toolchain emits and
reading it programmatically.

For our target the relevant table is **Cython's `__pyx_string_tab`** — an array Cython
generates to intern every identifier and string literal from the original `.pyx` at
module load. It survives stripping because the *running* module needs it.

---

## 2. What you are actually staring at

A one-line snippet can't convey the problem, so here is a *whole function* exactly as
Ghidra renders it from the stripped `.so` — `FUN_00041f84`, 56 lines, untouched:

```c
undefined4 FUN_00041f84(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iStack_20;
  int iStack_1c;

  iVar3 = *(int *)(param_2 + 8);
  iStack_20 = 0;
  iStack_1c = 0;
  if (param_3 == 0) {
    if (iVar3 == 2) {
      iStack_20 = *(int *)(param_2 + 0xc);
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x000420dc;
    }
code_r0x000420ec:
    FUN_00026680("_handle_resault",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x49f1;
    goto code_r0x000420a4;
  }
  if (iVar3 == 1) {
code_r0x00042028:
    iStack_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x00042028;
    }
    if (iVar3 != 0) goto code_r0x000420ec;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    iStack_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314,*(undefined4 *)(DAT_0015d314 + 0xc));
    if (iStack_20 == 0) goto code_r0x000420ec;
    iVar1 = iVar1 + -1;
code_r0x0004205c:
    iStack_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d348,*(undefined4 *)(DAT_0015d348 + 0xc));
    if (iStack_1c == 0) {
      FUN_00026680("_handle_resault",1,2,2,1);
      uVar2 = 0x49e0;
      goto code_r0x000420a4;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto code_r0x0004205c;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,0x155da8,&iStack_20,iVar3,"_handle_resault"), -1 < iVar3)) {
code_r0x000420dc:
    uVar2 = func_0x0003ac20(iStack_20,iStack_1c);
    return uVar2;
  }
  uVar2 = 0x49e4;
code_r0x000420a4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",uVar2,0x1a9,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}
```

This is the daily reality of a stripped binary: opaque names (`FUN_`, `DAT_`),
`goto`-laden control flow, integer offsets into unknown structs. Most of it is
*unreadable* — but it is not *featureless*. Train your eye on the **landmarks** that
survive stripping:

1. **The signature shape `(param_1, int param_2, int param_3)`.** Three args where the
   2nd and 3rd are pointers-as-ints is the fingerprint of a CPython C-method:
   `(self/module, PyObject *args, PyObject *kwargs)`. Recognizing calling conventions
   tells you what a function *is* before you read a line of its body.
2. **`iVar3 = *(int *)(param_2 + 8);`** — offset `+8` into a tuple object is
   `ob_size` on 32-bit CPython. So `iVar3` = `len(args)`. The branches on
   `iVar3 == 1 / == 2 / == 0` are **argument-count dispatch** — this is an arg-parsing
   prologue (Cython's `__pyx_pw_` wrapper).
3. **`param_2 + 0xc` and `param_2 + 0x10`** — the tuple's `ob_item[0]` and `ob_item[1]`.
   So `iStack_20 = args[0]`, `iStack_1c = args[1]`. **The function takes two arguments.**
4. **Inline string literals are FREE names.** `"_handle_resault"`,
   `"extras.prtouch_v3_wrapper.PrtouchApax._handle_resault"`, and
   `"klippy/extras/prtouch_v3_wrapper.py"` are *right there* in `.rodata` — Ghidra
   already inlined them. The qualname literal tells you this function **is**
   `PrtouchApax._handle_resault`, and `0x1a9` (= 425) is its source line. You haven't
   even started and you already know the function's identity and where it lives.
5. **`PyDict_Size`, `_PyDict_GetItem_KnownHash`** — these *did* resolve (they're
   imported, so their names survive in `.dynsym`). They reveal the kwargs path: when
   args come by keyword, the wrapper fetches them from the kwargs **dict** by a
   pre-hashed key. Those keys are `DAT_0015d314` and `DAT_0015d348`.
6. **The two `DAT_` globals are the keyword names — and they're what THIS chapter
   recovers.** `DAT_0015d314` and `DAT_0015d348` are interned strings in the string
   tab. Recovering them (§4–5) yields `self` and `params`, so the line
   `_PyDict_GetItem_KnownHash(param_3, DAT_0015d348, …)` reads as
   `kwargs['params']` — and the function's Python signature falls out:
   `def _handle_resault(self, params)`.
7. **The tail call `func_0x0003ac20(iStack_20, iStack_1c)`** — a *computed* call to an
   address Ghidra never turned into a function. That's the wrapper handing `(self,
   params)` to the **real implementation body** at `0x0003ac20`. (Chasing that hidden
   impl is the subject of Volume 401; spotting that it exists is a landmark here.)
8. **The error epilogue `FUN_00026680(…)` / `FUN_00028ae4(…)`** with the qualname and
   line number — Cython's argument-error and exception-propagation helpers. Recurring
   "all roads lead here on failure" calls are a structural landmark: they mark the
   abort path, so the *other* path is the happy path.

So the goal of name recovery is not to decode one line — it is to turn a **whole
function like this** from opaque to legible. This chapter recovers the `DAT_` side (the
interned identifiers: `self`, `params`, `mesh_min`, `cmd_NOZZLE_CLEAR`, …). The `FUN_`
helper side (`FUN_00026680` → `__Pyx_RaiseArgtupleInvalid`, etc.) is the next chapter;
the computed-call body is Volume 401. Stack all three and `FUN_00041f84` reads back as:

```python
def _handle_resault(self, params):   # __pyx_pw wrapper; impl at 0x0003ac20
    ...                               # parse 2 args positionally or by keyword
    return _impl_0x3ac20(self, params)
```

> **One more concrete target, to anchor the payoff.** Elsewhere in the module a single
> line reads `local_50 = (undefined *)FUN_00026ad8(local_58, DAT_0015e42c);`. After
> this chapter (`DAT_0015e42c → mesh_min`) and the next (`FUN_00026ad8 →
> __Pyx_GetAttrStr`) it becomes `local_50 = local_58.mesh_min`. The same recovery that
> de-fogs the function above de-fogs all ~8,500 call sites at once.

---

## 3. The data structure Cython emits

Cython builds its interned strings from a static array. On a 32-bit target each record
(`__Pyx_StringTabEntry`) is laid out like this:

```c
struct __Pyx_StringTabEntry {
    PyObject **target;     // +0x00  where the interned PyObject* will be stored (.bss/.data/.got)
    const char *s;         // +0x04  pointer to the raw C string bytes (.rodata)
    Py_ssize_t  n;         // +0x08  length: strlen(s) [Cython 0.29] or strlen+1 [3.x]
    const char *encoding;  // +0x0C  usually NULL
    char is_unicode, is_str, intern;  // flags
};
```

Two of those fields are **pointers**, and here is the lever: the `.so` is a **PIE**
(position-independent executable), so absolute addresses can't be baked in at link time
— the dynamic loader fills them in at load using **relocations** in `.rel.dyn`. So
every `target` and every `s` pointer leaves a relocation record. A string-tab entry is
therefore recognizable purely by its *relocation footprint*, with **no disassembly at
all**:

- a relocation at file/vaddr `V` whose addend points into **`.bss`/`.data`/`.got`** (that's `target`), **and**
- a relocation at `V+4` whose addend points into **`.rodata`** (that's `s`), **and**
- a 4-byte integer at `V+8` that **equals `strlen` of the string at `s`** (that's `n`).

Two adjacent relocations, with the right *target sections*, plus a length that matches
the bytes they point at — that triad is a string-tab entry with a vanishingly small
false-positive rate.

```{mermaid}
flowchart LR
  subgraph SO[".so — PIE, stripped"]
    direction TB
    REL[".rel.dyn<br/>reloc @ V  (R_ARM_RELATIVE)<br/>reloc @ V+4 (R_ARM_RELATIVE)"]
    LEN["int32 @ V+8 = n"]
  end
  REL -->|"addend @ V → .bss/.got slot"| TGT["PyObject** target<br/>(a global the code reads)"]
  REL -->|"addend @ V+4 → .rodata"| STR["C string bytes<br/>e.g. 'mesh_min'"]
  STR -->|"strlen == n ?"| LEN
  TGT -->|"+ 0x10000 (Ghidra rebase)"| DAT["DAT_0015e42c"]
  STR --> NAME["recovered name: 'mesh_min'"]
  DAT -. "annotate every reader" .-> USE["FUN_..(self, DAT_0015e42c)<br/>⇒ self.mesh_min"]
```

For ARM PIE, the relocation type is `R_ARM_RELATIVE` (type `23`) — and `R_ARM_ABS32`
(type `2`) with symbol 0 behaves identically — and the **addend is stored at the target
location**, so "read the addend" literally means "read the pointer the loader would
write."

---

## 4. Worked example — walk one real entry by hand

Take the recovered row for the gcode command `cmd_NOZZLE_CLEAR`. Final result (one line
of the output table we'll generate in §5):

```
slot_ghidra   slot_elf     string_addr  len  string
0x0015df9c    0x0014df9c   0x0012d348   39   PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR
```

Reconstruct *why* that row is valid, from the raw ELF:

1. The entry's `target` field lives at ELF vaddr **`0x0014df9c`**. `.rel.dyn` contains a
   relocation with `r_offset = 0x0014df9c`; its addend (the 4 bytes there) points into
   `.bss`/`.got` — the slot that will hold the interned `PyObject*`.
2. The entry's `s` field is at **`0x0014df9c + 4 = 0x0014dfa0`**. `.rel.dyn` has a second
   relocation there; its addend is **`0x0012d348`**, which lands inside `.rodata`.
3. At **`0x0014df9c + 8 = 0x0014dfa4`** sits the static length `n = 39`.
4. Read the NUL-terminated bytes at `0x0012d348`: `PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR`
   (38 chars; `n = 39 = strlen + 1`, the Cython 3.x convention).

Length matches → it's a genuine entry → the global at Ghidra address **`0x0015df9c`**
(= `0x0014df9c + 0x10000`, see §7) is the interned name `cmd_NOZZLE_CLEAR`. Anywhere the
decompilation reads `DAT_0015df9c`, the code is referencing that identifier.

---

## 5. Worked example — do it programmatically

Walking one entry by hand proves the method; a real module has thousands. Here is the
core of `scripts/extract_strtab_relocs.py` (pure-stdlib Python, no `pyelftools`), with
the exact logic from §3.

**Parse the section header table** to locate the sections and build a vaddr→file-offset
translator (`.bss` has no file bytes — `SHT_NOBITS` — so it's skipped):

```python
def v2f(v):                       # vaddr -> file offset
    for s in sections:
        if s["type"] == SHT_NOBITS:      # .bss: no bytes on disk
            continue
        if s["vaddr"] <= v < s["vaddr"] + s["size"]:
            return s["fileoff"] + (v - s["vaddr"])
    return None
```

**Read `.rel.dyn`** (each entry is `r_offset` + `r_info`, 8 bytes), keep the PIE types,
and index `r_offset → addend` (the addend is the 4 bytes at that offset):

```python
for i in range(reldyn["size"] // 8):
    h = reldyn["fileoff"] + i * 8
    r_off, r_info = u32(h), u32(h + 4)
    if (r_info & 0xFF) in (23, 2):        # R_ARM_RELATIVE / R_ARM_ABS32(sym0)
        rel_addend[r_off] = u32(v2f(r_off))
```

**Scan every 4-aligned writable slot** and apply the §3 triad test (note: increment the
cursor *first*, so a `continue` can never spin forever):

```python
v = start_v
while v < end_v:
    this_v = v
    v += 4
    add_a = rel_addend.get(this_v)          # candidate `target`
    add_b = rel_addend.get(this_v + 4)      # candidate `s`
    if add_a is None or add_b is None:
        continue
    if not (bss_lo  <= add_a < bss_hi):  continue   # target → .bss/.data/.got
    if not (rodata_lo <= add_b < rodata_hi): continue   # s → .rodata
    declared_len = u32(v2f(this_v + 8))
    s = read_str(add_b)
    if not s or (declared_len != len(s) and declared_len != len(s) + 1):
        continue                            # length must match strlen (or strlen+1)
    emit(this_v, add_a, add_b, declared_len, s)
```

Run it and read the **exact output**:

```text
$ py -3 scripts/extract_strtab_relocs.py binaries/prtouch_v3_wrapper.cpython-39.so out.tsv
sections: .rodata 0x12be7c+33845; .data 0x145000+31724; .bss 0x14cbf0+9176; .rel.dyn @file 0x2158 (25496 bytes)
relocations of interest: 3140 / 3187
scanning vaddr 0x00144d00 .. 0x0014efc8
wrote 1335 entries -> out.tsv
```

**1,335 identifiers recovered** from a binary with zero symbols. A sample of real rows
(`slot_ghidra  slot_elf  string_addr  len  string`):

```text
0x0015df9c  0x0014df9c  0x0012d348  39  PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR
0x0015cc80  0x0014cc80  0x0012fd4d  14  pres_cfg_regs
0x0015cfbc  0x0014cfbc  0x0012ecca  23  high_low_temp_leveling
0x0015d060  0x0014d060  0x0012e283  28  regional_prtouch_percentage
```

Every one is a name the decompilation was hiding behind a `DAT_`.

---

## 6. Worked example — apply the map to the decompilation

The TSV maps `DAT_<addr> → identifier`. A ~20-line script (`scripts/annotate_decomp.py`)
regex-replaces `DAT_([0-9a-fA-F]{8})` in the decompiled `.c` with an inline comment when
the address is in the map:

```python
pat = re.compile(r"DAT_([0-9a-fA-F]{8})")
def repl(m):
    h = m.group(1).lower()
    return "DAT_%s/*=%s*/" % (m.group(1), slot2str[h]) if h in slot2str else m.group(0)
new_text = pat.sub(repl, text)
```

That turns the unreadable line from §2 into the annotated form — and across the module,
turns thousands of `DAT_` references into named attribute/string accesses. This is the
input the next chapter (resolving the `FUN_` side) and Volume 401 (reading the giant
functions) build on.

---

## 7. Pitfall — the address-space gotcha that "loses" your findings

We work in **raw ELF vaddrs**, but **Ghidra rebases the image by `+0x10000`** for
display. So the entry whose ELF `target` is `0x0014df9c` is `DAT_0015df9c` *in Ghidra*.
Paste the wrong one and you'll "lose" a global that's right in front of you. The script
emits **both** columns (`slot_ghidra` and `slot_elf`) for exactly this reason. Rule:
always know which address space a number is in before you act on it.

Other real pitfalls:

- **Length convention.** Cython 0.29.x stores `n = strlen`; Cython 3.x stores
  `n = strlen + 1` (the `sizeof`). Accept *both* or you drop half your entries. (We
  saw `n=39` for a 38-char string above — the `+1` convention.)
- **Non-ASCII bytes.** A few strings are Chinese error messages. Decode as ASCII with
  bytes ≥ 0x80 mapped to `?` — keeps the addresses/lengths exact and the table clean.

---

## 8. How do you know you're *right*? (verification)

A recovered table is a hypothesis until checked. Two independent confirmations here:

- **Self-consistency**: every emitted row required `strlen(bytes@s) == n`. Garbage pairs
  don't satisfy that, so the 1,335 survivors are structurally sound.
- **Reproduction**: re-implemented from scratch in a second language, the parser produced
  a TSV **byte-for-byte identical** (all 1,335 rows) to the prior run. When two
  independent implementations of an extractor agree to the byte, the ELF arithmetic is
  right. (This is the golden rule from Vol 101: a claim is solid when two independent
  sources agree.)

---

## 9. Recreate-anywhere recipe

The specific table changes per toolchain; the *move* does not.

1. **Identify the toolchain & format.** `file the.bin`; note arch, bitness, endianness,
   PIE vs fixed, and what produced it (Cython `.so`, Go binary, C++ with RTTI, .NET,
   a game engine, …).
2. **Ask: what name-bearing table must this runtime keep?** Examples:
   - **Cython / CPython C-API** → `__pyx_string_tab` (this chapter).
   - **Go** (stripped) → the `pclntab` / moduledata holds function names; `.gopclntab`.
   - **C++** → RTTI (`type_info` names) and vtables recover class names.
   - **.NET** → the metadata streams (`#Strings`, `#US`) are full identifier tables.
   - **Swift/ObjC** → `__swift5_*` / `__objc_*` sections carry demangleable names.
   - **Any dynamic lib** → `.dynsym` survives stripping (exported names are free).
3. **Recover the record layout** — from the runtime's source/headers (best), or by
   reversing one record by hand (§4). Note field sizes for the target's bitness.
4. **Find each record cheaply.** Prefer structure over disassembly: relocations, fixed
   magic, section boundaries, or a length/CRC field that must self-consistently match.
5. **Read the table programmatically**, emitting `address → name`. Emit *every* address
   space you might paste into (raw vs tool-rebased).
6. **Re-attach** the names to the disassembly/decompilation (rename in the tool's API,
   or annotate the text dump as in §6).
7. **Verify** by a second method (self-consistency + an independent re-implementation,
   or cross-check a handful against `.dynsym`/known strings).

What changes off-target: 64-bit doubles the pointer fields (records at `+0,+8,+16`);
big-endian flips your `u32`; non-PIE binaries store absolute pointers *directly* (no
relocations to follow — read the pointer fields straight); a different runtime means a
different table from step 2.

---

## 10. Exercise

You have `binaries/prtouch_v3_wrapper.cpython-39.so` and the script.

1. Run the extractor and confirm you get **1,335** rows.
2. Pick any row and **verify it by hand** as in §4: open the `.so` at `string_addr`
   (`xxd -s $((0x...)) -l 48 the.so`) and confirm the bytes match the recovered string
   and that `len` equals `strlen` (or `strlen+1`).
3. **Find a row the parser missed.** Loosen the length test to accept `±0` only, re-run,
   and diff — which entries vanish, and why? (Answer: the `strlen+1` Cython-3 rows.)
4. **Generalize**: take any stripped `.dynsym`-bearing Linux binary on your machine and
   recover its *exported* names with `readelf --dyn-syms` — then argue why that's the
   "free" version of this chapter and what's still hidden (the *static* internal names,
   which need the table-reading you just did).

> **Checkpoint:** you can now turn a wall of `DAT_xxxxxxxx` into named identifiers on a
> stripped PIE, and you can state the general procedure for doing the same on a Go, C++,
> or .NET target. Next chapter: the `FUN_` side — resolving library/runtime calls
> against the runtime's own source.
