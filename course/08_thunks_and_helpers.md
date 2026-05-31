> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 8 — Resolving PLT thunks and Cython helpers with the CPython source

After Chapter 7 you can name the *Python-level* identifiers. But the decompiled C is
still full of calls to unnamed library functions: `FUN_00012a40(piVar3)`,
`thunk_FUN_...`. Many of these are calls **out of the `.so`** into libpython or into
Cython's own runtime helpers. Resolving them is what turns "C that manipulates opaque
pointers" into "C that does `x.append(y)`."

## What a PLT thunk is

When a shared object calls an external function (e.g. `PyList_Append` in libpython),
it doesn't call it directly — it calls a tiny stub in the **PLT** (Procedure Linkage
Table) that jumps through a **GOT** (Global Offset Table) slot the loader fills in.
In Ghidra these stubs show up as little `FUN_x`/`thunk_FUN_x` that just branch
through a `DAT_x` pointer. Resolve "which external symbol does this GOT slot bind to"
and you've named the thunk — and *every* call site that uses it.

## The two-phase thunk script

`ghidra_scripts/DumpThunksAndRetryDecomp.java` does two jobs in one run:

- **Phase 1 — dump the thunk table.** Walk the PLT/GOT, and for each stub record
  `(stub addr, GOT slot, bound symbol if known)`. This produced the authoritative
  **284-entry** thunk table for this `.so`. Output is a TSV.
- **Phase 2 — retry the giant functions** at a raised budget
  (`setMaxPayloadMBytes(512)`, 1800 s) — see Chapter 6. This is where
  `FUN_000ddc1c` finally decompiled to 32,592 lines.

## Identifying helpers against the *real* CPython source

Some thunks resolve to a named import directly. Others — Cython's own inlined runtime
helpers (`__Pyx_GetItemInt`, `__Pyx_PyObject_CallOneArg`, refcount helpers) — are
*statically compiled into the `.so`* and have no import name. You identify those by
**reading their decompiled body and matching it to a known shape**, cross-checked
against the CPython 3.9.12 source we keep in `reference/Python-3.9.12/`.

Worked examples (the fingerprints to memorize):

- **`Py_DECREF`**: decrement a refcount field at `+4`, and *if it hits zero* call a
  destructor through a function pointer in the type object. Shape: `if (--*(int*)(p+4)
  == 0) (*dealloc)(p);` → that inner call is `_Py_Dealloc`.
- **`Py_INCREF`**: just `*(int*)(p+4) += 1;` with no branch.
- **`PyList_GET_ITEM` / `__Pyx_GetItemInt`**: load `ob_item` then index — a
  double-deref with a bounds check in the `__Pyx_` wrapper.
- **`__Pyx_PyObject_CallOneArg`**: builds a 1-tuple (or uses the fast-call path) then
  `PyObject_Call`.

The discipline (golden rule again): a helper ID is a HYPOTHESIS until its body matches
the documented CPython implementation **and** the call sites make sense in context.

## We got 5 of 13 wrong on the first pass — and caught them

The first hand-identification of 13 thunks had **5 errors**. They were caught by
going back and decompiling the helper bodies and comparing to CPython source — the
fingerprints above didn't match for those five. This is exactly the failure mode
Chapter 0 warns about: a plausible label, believed too early. The fix was mechanical
verification, not cleverness.

## Annotating the decompiled C in bulk

Once you have a verified `FUN_addr → name` map (a TSV), don't rename by hand across
thousands of files. `scripts/annotate_thunks.py` rewrites a whole directory of
decompiled `.c` files, inserting an inline comment at every matching call site:

```python
# For every call `FUN_xxxxxxxx(` whose addr is in the map, rewrite it to
# `FUN_xxxxxxxx/*=Py_API_name*/(` — originals left untouched, output to a new dir.
pat = re.compile(r"FUN_([0-9a-fA-F]{8})(?=\()")

def repl(m):
    h = m.group(1).lower()
    if h in addr2name:
        return "FUN_%s/*=%s*/" % (m.group(1), addr2name[h])
    return m.group(0)

new_text = pat.sub(repl, text)
```

Note the regex requires a following `(` — it only annotates **call sites**, not
address-only mentions in comments, so the annotation lands exactly where you read it.
Run it and the decompiled C goes from:

```c
FUN_00012a40(local_2c, FUN_00013b10(p, 1));
```
to
```c
FUN_00012a40/*=PyList_Append*/(local_2c, FUN_00013b10/*=__Pyx_GetItemInt*/(p, 1));
```

There's a companion `scripts/annotate_decomp.py` that does the same for the
`__pyx_string_tab` name map from Chapter 7 (DAT slots → identifiers). Run them in
sequence — thunks first, then DAT strings — and the output directory is decompiled C
annotated with *both* Python names and C-API names; that annotated tree
(`evidence/..._annotated/`) is what you actually read in Ch. 9:

```bash
py -3 scripts/annotate_thunks.py thunks.tsv  raw_decomp/   /tmp/step1/
py -3 scripts/annotate_decomp.py strtab.tsv  /tmp/step1/   out_annotated/
```

Next: [Chapter 9 — Reading 30,000-line functions](09_giant_functions.md)
