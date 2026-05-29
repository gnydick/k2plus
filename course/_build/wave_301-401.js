export const meta = {
  name: 're-textbook-wave',
  description: 'Author + fabrication-verify a batch of chapters (specs baked in)',
  phases: [
    { title: 'Author', detail: 'write each chapter to full depth from real excerpts' },
    { title: 'Verify', detail: 'adversarial fabrication check against the repo' },
  ],
}

const chapters = [
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "02_headless-ghidra.md",
  "num": 2,
  "title": "Driving Ghidra Headlessly: Reproducible Batch Decompilation",
  "objective": "Stand up a reproducible headless Ghidra pipeline that imports a binary once, runs analysis, and dumps every function's decompiled C to disk in a re-runnable, logged way — and diagnose the difference between a decompiler timeout and a payload-buffer overflow.",
  "concept": "Reverse engineering at scale must be scripted, not clicked: a GUI session is not a record, and a 30k-line function is not read in a scroll pane. The transferable skill is wrapping a decompiler's batch/headless entry point so that (a) one import+analysis is cached and reused, (b) each run's invocation and output are captured as evidence, and (c) per-function resource limits (timeout AND output-buffer cap) are tuned for monster functions. A failure that 'looks like a timeout' is often a buffer-size limit — the classic misdiagnosis.",
  "real_artifacts": [
   "scripts/ghidra_headless.sh:1-17 (the one-line launcher wrapper; the git-bash forward-slash path gotcha)",
   "course/06_ghidra_headless.md:1-110 (why headless always; the two-phase import-then-process model; the scripts table; the buffer-trap fix)",
   "ghidra_scripts/HeadlessDecompile.java:1-52 (dump one .c per function, dir as script arg, 300s default)",
   "ghidra_scripts/DecompileAllToFolder.java (bulk dump-all-functions script referenced in course/06)",
   "evidence/2026-05-28_ghidra_full_thunks.log:106,133-134 (Phase-1 'scanned 557 functions, 284 thunks'; FUN_000ddc1c '-> FAILED after 859s: Response buffer size exceeded')",
   "evidence/2026-05-28_ghidra_bed_mesh_cal.log:1,104 ('@ 512MB payload'; same FUN_000ddc1c '-> OK after 860s (32591 lines)')",
   "ghidra_scripts/DumpThunksAndRetryDecomp.java:103-114 (setMaxPayloadMBytes(512), timeoutSec=1800 — the fix in code)"
  ],
  "landmarks": [
   "the import-once / process-many phase split",
   "the forward-slash-path gotcha in the bash wrapper under MSYS",
   "the 50MB default vs 512MB raised payload cap",
   "the FAILED@859s 'Response buffer size exceeded' vs OK@860s for the identical function (buffer, not clock)",
   "the evidence-log convention tying every claim to a run"
  ],
  "diagram": "Pipeline flow: ghidra_headless.sh -> analyzeHeadless -import (auto-analyze, KEEP project) -> -process -postScript HeadlessDecompile/DecompileAllToFolder -> per-function .c files + evidence log; an inset comparing the SAME function FUN_000ddc1c across two runs (default cap -> FAILED@859s; 512MB cap -> OK@860s/32591 lines).",
  "exercise": "Run a headless dump of any stripped .so to a folder, then deliberately induce the buffer trap: pick the largest function, set an absurdly small payload cap, observe the 'buffer size exceeded' error, then raise the cap and the timeout and recover the full body — and write the symptom->fix rule you just proved."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "04_plt-thunks-and-dynsym.md",
  "num": 4,
  "title": "Resolving the Call Side I — PLT Thunks and Surviving Dynamic Imports",
  "objective": "After name recovery names the DAT_ (data) side, name the FUN_ (call) side for every call that leaves the module: enumerate the PLT/GOT thunks, bind each to the external symbol the loader resolves it to, and propagate that name to all call sites.",
  "concept": "A stripped shared object still must call its dependencies by name at load time, so the dynamic symbol table (.dynsym) and the PLT/GOT machinery survive stripping — exported and imported names are 'free.' The transferable skill is walking the thunk layer (each tiny stub jumps through a GOT slot the loader fills) and producing an authoritative `stub_addr -> bound_symbol` table, which turns 'C that calls opaque pointers' into 'C that calls PyList_Append.' This is the complement to chapter 3: chapter 3 recovered DAT_ identifiers from a runtime table; this recovers FUN_ names from the linkage tables.",
  "real_artifacts": [
   "ghidra_scripts/DumpThunksAndRetryDecomp.java:38-96 (Phase 1: enumerate every function, classify isThunk/isExternal, resolve getThunkedFunction + getExternalLocation, emit plt_imports_full.tsv)",
   "evidence/2026-05-28_ghidra_full_thunks.log:106 (Phase 1 result: 'scanned 557 functions, 284 thunks, 0 externals, 285 emitted')",
   "course/08_thunks_and_helpers.md:1-30 (what a PLT thunk is; GOT slots; the 284-entry table; the two-phase script)",
   "evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:1-40 (the .dynsym import names: PyErr_SetString, PyObject_SetAttr, PyDict_Size, PyList_Append, ... — the survivors)",
   "evidence/2026-05-28_plt_thunks.tsv:1-16 (the LAYER NOTE distinguishing the raw 0x18xxx/0x15fxxx PLT table from the 0x2xxxx Cython-helper layer, and that the helper layer is the one that matters for reading the decomp)"
  ],
  "landmarks": [
   "isThunk vs isExternal classification in Phase 1",
   "getThunkedFunction(true) following the stub to its target",
   "getExternalLocation().getLabel()/getLibraryName() yielding the bound symbol",
   "the 284-thunk count as a reproducible census",
   "the LAYER NOTE: two address ranges, only one matters for reading"
  ],
  "diagram": "Linkage chain: call site `FUN_x(...)` -> PLT stub -> GOT[slot] (loader-filled at load) -> external symbol in libpython3.9; overlaid with the two distinct layers (raw PLT thunk table at 0x18xxx+0x15fxxx vs Cython-helper layer at 0x2xxxx) and which one the decomp actually calls into.",
  "exercise": "On a stripped .dynsym-bearing Linux library, dump exported+imported names with `readelf --dyn-syms`, then in Ghidra list its thunks and match each to a .dynsym entry; argue which names were 'free' (linkage tables) and which still require chapter-3-style table reading (the internal statics)."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "05_cython-helpers-vs-source.md",
  "num": 5,
  "title": "Resolving the Call Side II — Identifying Cython __Pyx_* Helpers Against CPython Source",
  "objective": "Identify the statically-compiled runtime helpers that have NO import name (Py_INCREF/Py_DECREF macros, __Pyx_GetAttrStr, __Pyx_PyObject_CallOneArg, __Pyx_GetItemInt, ...) by reading each helper's decompiled body and matching it to the documented CPython 3.9.12 implementation — and treat every match as a hypothesis until the body confirms it.",
  "concept": "A compiler inlines its runtime's hot helpers into the target, so they have addresses but no symbols and no import to bind — you must identify them by SHAPE. The transferable skill is body-fingerprinting: read the tiny decompiled function, recognize the canonical implementation (a refcount increment with no branch is Py_INCREF; decrement-then-conditional-dealloc is Py_DECREF; tp_slot dispatch with a fallback is a getattr/call helper), and CONFIRM against the runtime's own published source — never label from the call pattern alone. This is the chapter where 'I got 5 of 13 wrong' is taught as the normal, recoverable failure mode.",
  "real_artifacts": [
   "evidence/2026-05-28_plt_thunks.tsv:18-31 (the verified helper table: Py_DECREF '*rc-=1; if(rc-1==0) _Py_Dealloc()', Py_INCREF '*rc+=1', __Pyx_GetAttrStr 'dispatches tp_getattro (type+0x48) else PyObject_GetAttr', Py_IS_TYPE, __Pyx_GetItemInt, __Pyx_PyObject_Call2Args/OneArg/Call — each with body_evidence + call counts)",
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_00026ad8@00026ad8.c (the actual __Pyx_GetAttrStr body: '*(code**)(*(int*)(param_1+4)+0x48)' tp_getattro slot, else PyObject_GetAttr — the verbatim shape that confirms the name)",
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_00026bb0@00026bb0.c (Py_DECREF body), FUN_00027a8c@00027a8c.c (Py_INCREF body)",
   "evidence/2026-05-28_ghidra_full_thunks.log:107-134 (Phase-2 retry decompiling each helper at 1800s: FUN_00026bb0..FUN_000269c4 'OK after 0s (N lines)' — the run that produced the bodies)",
   "course/08_thunks_and_helpers.md:30-58 (identifying helpers against real CPython source; the 5-of-13-wrong story; HYPOTHESIS-until-matched discipline)",
   "evidence/2026-05-28_plt_thunks.tsv:1-9 (GROUND-TRUTH header: every entry decompiled directly, cross-checked at reference/Python-3.9.12/)"
  ],
  "landmarks": [
   "the +4 refcount field and +0x48 tp_getattro / +0x40 tp_call / +0x4c tp_setattro type-object offsets as fingerprints",
   "Py_INCREF/Py_DECREF being CPython MACROS (absent from the PLT table) so they MUST be body-identified",
   "the 'OK after 0s' tiny-body retries vs the giant-function retry in the same run",
   "the call-count column (731 Py_DECREF, 257 Py_INCREF...) as corroboration that the ID matters",
   "Py_IS_TYPE (pointer equality) vs PyObject_IsInstance (subclass walk) — a wrong-label trap caught by reading the body"
  ],
  "diagram": "Helper-ID loop: pick FUN_ -> decompile body (Phase 2) -> match shape to CPython 3.9.12 source -> {match: CONFIRMED, record body_evidence + call count} | {no match: reject, try next candidate}; with three worked fingerprints (Py_INCREF no-branch, Py_DECREF dealloc-on-zero, __Pyx_GetAttrStr tp_getattro@+0x48).",
  "exercise": "Decompile three unnamed sub-20-line helpers from a stripped Cython .so, write your hypothesis name for each from the body shape, then open the matching function in your interpreter's C source and confirm or reject; record which you'd have mislabeled from call-pattern alone."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "06_method-tables-and-pyx-wrappers.md",
  "num": 6,
  "title": "Following Method Tables — Reaching Functions With No Symbol and No String Xref",
  "objective": "Recover and decompile functions that the bulk pass missed entirely because Cython reaches them through a relocated PyMethodDef rather than a string reference: walk module-init to the method table, read the ml_meth function pointer (struct+4, clearing the Thumb bit), decompile the __pyx_pw_ wrapper, and chase its tail-call to the __pyx_pf_ implementation at a computed address.",
  "concept": "Some functions are invisible to both symbol- and string-driven discovery because they are reached only through a runtime dispatch table whose pointers are filled by relocations. The transferable skill is dispatch-table chasing: find the table (here PyMethodDef arrays referenced from module init), decode each record's function-pointer field for the target's bitness/ISA (here +4 on 32-bit, with the ARM Thumb low-bit set), define a function at that address even if the tool didn't, and follow the wrapper->implementation indirection (Cython's __pyx_pw_ arg-unpacker tail-calling the __pyx_pf_ body). It closes the gap between 'every function the disassembler found' and 'every function that actually runs.'",
  "real_artifacts": [
   "ghidra_scripts/DecompileMethodDefs.java:51-75 (read ml_meth at mdef+4, clear Thumb bit '& ~1L', define function if absent, decompile + recurse into callees depth 2)",
   "ghidra_scripts/DecompileFuncAddr.java:47-66 (decompile by RAW entry address, createFunction for computed-call targets that show up as func_0x..., depth-limited callee recursion)",
   "ghidra_scripts/DecompileStringXrefs.java:16-60 (the complementary discovery: find a string, decompile its referencing functions — how PrtouchApax._handle_resault was first located via 'resault_prtouch_apax'/'espds')",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:237-247 (Unknown #2 recovery narrative: module-init FUN_0001ed38 L1921 -> &DAT_001559f4 paired with name 'PrtouchApax._handle_resault'; DecompileMethodDefs 1559f4 -> __pyx_pw wrapper FUN_00041f84 -> __pyx_pf impl at computed 0x0003ac20)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:1-30 (the module-init function head — entry point of the table walk; the re-init guard)",
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c (the recovered __pyx_pf impl body, 193KB, reached only by this technique)",
   "course/RE-301-compiled-protections/03_name-recovery.md:131-150 (the wrapper/impl split landmark: __pyx_pw FUN_00041f84 tail-calling func_0x0003ac20 — context this chapter delivers on)"
  ],
  "landmarks": [
   "module-init as the root that references the method tables",
   "the PyMethodDef record layout (ml_name, ml_meth@+4) on 32-bit",
   "the ARM Thumb low-bit (& ~1) on the function pointer",
   "createFunction() at a computed address Ghidra left as func_0x...",
   "the __pyx_pw_ (arg-unpack wrapper) vs __pyx_pf_ (real body) two-function pattern",
   "DecompileStringXrefs as the alternate route in when a string DOES exist"
  ],
  "diagram": "Indirection chase: module-init FUN_0001ed38 -> PyMethodDef array (&DAT_001559f4) -> record { ml_name -> 'PrtouchApax._handle_resault' (from chapter-3 strtab), ml_meth@+4 -> FUN_00041f84 (__pyx_pw, Thumb bit cleared) } -> tail-call to computed 0x0003ac20 (__pyx_pf impl) -> DecompileFuncAddr defines+decompiles it.",
  "exercise": "In a stripped Cython .so, find one PyMethodDef array from module-init, decode a method's ml_meth pointer by hand (read struct+4, clear the ISA call-bit), confirm it lands on a __pyx_pw_-shaped arg-unpacker, and follow its tail call to the implementation; verify the qualname literal in the impl matches the ml_name you started from."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "07_annotation-pipeline.md",
  "num": 7,
  "title": "Industrializing Recovery — The Two-Pass Annotation Pipeline",
  "objective": "Turn the DAT_ name map (chapter 3) and the FUN_ name map (chapters 4-5) into a repeatable two-pass text-rewriter that annotates an entire directory of decompiled .c in place-of-comment form — defogging thousands of call sites and global references at once while keeping the raw decomp as immutable evidence.",
  "concept": "Hand-renaming does not scale to thousands of files and ~8,500 call sites; the recovery only pays off when it is applied mechanically and reproducibly. The transferable skill is building a non-destructive annotation pass: a regex that matches ONLY the syntactic form you want (a FUN_ immediately followed by '(' is a call site; a bare DAT_ is a global read), a map lookup keyed in the right address space, and an inline `/*=name*/` comment that lands exactly where the reader's eye is — with originals preserved so the annotation is always auditable against ground truth.",
  "real_artifacts": [
   "scripts/annotate_thunks.py:1-63 (FUN_xxxxxxxx(=>annotate; the (?=\\() lookahead so only call sites are touched; 8-hex-lowercase key normalization; originals untouched, copies to OutDir)",
   "scripts/annotate_decomp.py:1-61 (DAT_xxxxxxxx => /*=string*/ from the strtab TSV column 0 (Ghidra slot); 60-char truncation; */ escaping)",
   "course/08_thunks_and_helpers.md:59-102 (the before/after: 'FUN_00012a40(local_2c, FUN_00013b10(p,1))' -> '...PyList_Append.../...__Pyx_GetItemInt...'; run order: thunks first, then DAT strings; the resulting _annotated tree is what Ch.9 reads)",
   "course/RE-301-compiled-protections/03_name-recovery.md:316-331 (annotate_decomp core regex + the payoff: thousands of DAT_ -> named accesses)",
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_00026ad8@00026ad8.c (a real annotated output: 'FUN_00026ad8/*=__Pyx_GetAttrStr*/' — the pipeline product)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/ (the full annotated decomp tree — pipeline output at scale, including the 123KB FUN_0001ed38 and the 24KB/66KB functions)"
  ],
  "landmarks": [
   "the (?=\\() lookahead distinguishing call site from comment mention",
   "address-space normalization (lowercase, zero-pad, strip 0x) so keys match the decomp text",
   "the Ghidra-slot (column 0) vs ELF-slot choice when keying DAT annotations",
   "the immutable-originals discipline (annotate to a NEW dir)",
   "the strict pass ORDER (thunks then DAT) and why"
  ],
  "diagram": "Two-pass dataflow: raw_decomp/ + thunks.tsv --annotate_thunks.py--> step1/ (FUN_ call sites named) + strtab.tsv --annotate_decomp.py--> out_annotated/ (DAT_ globals named); a callout showing one line transformed at both passes from `func_0x...(DAT_...)` into `self.mesh_min`-style readable C.",
  "exercise": "Run both passes on a small raw-decomp directory and diff against the originals; then break one pass on purpose (drop the lookahead from annotate_thunks) and find an annotation that landed inside a comment instead of a call site — explain why the lookahead is load-bearing."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "08_reloc-walk-when-ghidra-fails.md",
  "num": 8,
  "title": "When the Tool Fails — Reloc-Walking the String Table Without Ghidra's Data View",
  "objective": "Recognize when the disassembler's own data-typing fails to expose a metadata table, and fall back to reading the raw ELF structurally — proven by the real case where Ghidra's ExtractCythonStringTab.java emitted ZERO entries while the stdlib relocation-walker recovered 1,335.",
  "concept": "Tool-assisted recovery (asking the disassembler 'which defined data references this string?') depends on the tool having correctly typed the relevant bytes as data — and on a stripped, undefined table it often hasn't. The transferable skill is knowing the two recovery strategies (reference-based via the tool's analysis vs structure-based via raw container parsing) and choosing structure when the tool's analysis is incomplete: parse the ELF section headers and relocation table yourself, with no dependency on what the disassembler decided to define. This chapter pairs the FAILED tool run with the SUCCESSFUL raw-parser run on the identical binary.",
  "real_artifacts": [
   "ghidra_scripts/ExtractCythonStringTab.java:42-87 (the reference-based approach: iterate getDefinedData, follow getReferencesTo, slot = fromAddr-4, length sanity == content.length() — depends on the strings being DEFINED data)",
   "evidence/2026-05-27_prtouch_v3_so_strtab.log (tail) (the FAILED result: 'ExtractCythonStringTab: scanned 1484 strings, emitted 0 (slot,string) entries' — the tool found 1484 strings but bound ZERO to slots)",
   "scripts/extract_strtab_relocs.py:40-176 (the structure-based fallback: parse section header table by hand, v2f translator skipping SHT_NOBITS, index .rel.dyn r_offset->addend for types 23/2, scan 4-aligned slots for the adjacent-reloc triad)",
   "course/RE-301-compiled-protections/03_name-recovery.md:240-310 (the exemplar's run output: 'wrote 1335 entries', the sections line, relocations 3140/3187 — the SUCCESS the fallback achieves)",
   "evidence/2026-05-27_prtouch_v3_so_strtab.tsv:1-30 (the 1,335-row product of the structural parser the tool could not produce)",
   "scripts/extract_strtab.ps1 (the earlier PowerShell variant referenced as a parallel implementation — context for the reproduction discipline)"
  ],
  "landmarks": [
   "'scanned 1484 strings, emitted 0' — the tool saw the strings but could not bind them to slots",
   "the dependency on getDefinedData being correctly typed (the failure root cause)",
   "v2f skipping SHT_NOBITS (.bss has no file bytes) in the raw parser",
   "indexing reloc r_offset->addend instead of trusting tool xrefs",
   "the same 1,335 number reproduced by an independent (PowerShell) implementation"
  ],
  "diagram": "Two paths to the same table side by side: (A) Ghidra getDefinedData -> getReferencesTo -> slot=ref-4 ==> 0 entries (strings never defined as data); (B) raw ELF: section headers -> .rel.dyn types 23/2 -> adjacent-reloc triad + strlen==n ==> 1,335 entries; arrow showing both target the identical __pyx_string_tab.",
  "exercise": "On any stripped PIE where your disassembler's auto-analysis leaves a metadata table undefined, write a 30-line raw-container parser that recovers it from relocations/section boundaries alone, and compare its row count to whatever the tool's reference-based extractor produced — explain the gap."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "09_reading-recovered-handle-resault.md",
  "num": 9,
  "title": "Reading a Recovered Function End to End — _handle_resault from FUN_ to Python",
  "objective": "Combine every recovery layer (DAT_ names, FUN_ helper names, the wrapper/impl split) to read a real method back to its Python signature and body, and state honestly which parts are CONFIRMED and which remain INFERRED.",
  "concept": "Name recovery is not the goal; READING is. The transferable skill is reading a fully-annotated decompiled function as the source it was compiled from — using the qualname literal to fix identity, the arg-count dispatch to recover the signature, the named helpers to read each statement as a Python operation, and the per-channel buffer extends to recover the data flow — while keeping the verification discipline that a reconstructed body is a hypothesis cited to specific decomp lines. This is the chapter where the volume's recovered map produces a Python function the reader can defend line-by-line.",
  "real_artifacts": [
   "course/RE-301-compiled-protections/03_name-recovery.md:36-150 (the verbatim FUN_00041f84 __pyx_pw wrapper: arg-count dispatch on ob_size@+8, args@+0xc/+0x10, the qualname literals, the kwargs path via _PyDict_GetItem_KnownHash on DAT_0015d314/DAT_0015d348, tail-call to func_0x0003ac20 — the exemplar's worked function this chapter continues into the impl)",
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c (the annotated __pyx_pf implementation body — read here with all maps applied)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:255-277 (the CONFIRMED reconstructed Python: def _handle_resault(self, params): ch=params['ch']; unzip_data x3 at L139/423/642; clock32_to_clock64->clock_to_print_time at L887/907/924/944/951; apax_time/data/espd[ch].extend at L1519/1614/1709; the 'pure stream-ingestion' role; line-cited)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:249-254 (MCU-side ground truth: resault_prtouch_apax oid/ch/len/ticks/datas/espds — the second source the host read is triangulated against)",
   "evidence/2026-05-28_handle_resault_impl.log:1 (the run that produced the 189KB/5595-line impl decompile)",
   "course/threads.yaml:17-51 (the registered threads this chapter follows: self/params/impl_body/tick_stream/data_stream/espd_stream/qualname across forms)"
  ],
  "landmarks": [
   "the qualname literal fixing identity before any body is read",
   "ob_size@+8 arg-count dispatch recovering arity (2 args: self, params)",
   "the kwargs DAT_ keys resolving to 'self'/'params' (chapter-3 product in action)",
   "the three unzip_data + clock-conversion + per-channel extend as the body's skeleton",
   "the MCU resault_prtouch_apax field list as the triangulating second source",
   "the explicit 'closes cleanly — raw streams, no lossy math' verdict vs other unknowns"
  ],
  "diagram": "Layered de-fog of one function: FUN_00041f84(param_1,param_2,param_3) --[ch.3 DAT names + ch.5 helpers + ch.6 impl chase]--> def _handle_resault(self, params): unzip_data(ticks/datas/espds) -> clock32_to_clock64 -> clock_to_print_time -> apax_time/apax_data/apax_espd[ch].extend; with CONFIRMED vs INFERRED tags on each statement and the MCU wire fields feeding the three streams.",
  "exercise": "Take the annotated __pyx_pf impl and write the Python body yourself, citing a decomp line for each statement; then mark every statement CONFIRMED (two sources agree) or INFERRED (structure only) and justify each tag — matching the discipline in the workflow-findings reconstruction."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "10_verifying-the-recovered-map.md",
  "num": 10,
  "title": "Verifying a Recovered Map — Self-Consistency, Reproduction, and the Limits of Static Recovery",
  "objective": "Treat every recovered name/algorithm as a hypothesis and discharge it with at least two independent checks — structural self-consistency, byte-for-byte re-implementation agreement, cross-source triangulation — and recognize honestly when static recovery cannot close (the deferred-numeric-repro case).",
  "concept": "A recovered table or transcribed algorithm is a claim, and claims need verification or they silently corrupt downstream work. The transferable skill is the verification toolkit for recovered metadata: (1) self-consistency invariants the data must satisfy (strlen==n on every emitted row), (2) independent re-implementation producing byte-identical output, (3) triangulation against a second source (CPython source, MCU dictionary, runtime trace, mainline), and (4) the maturity to mark a recovery DEFERRED/UNDETERMINED when no available source can settle it — rather than guessing to fill the gap.",
  "real_artifacts": [
   "course/RE-301-compiled-protections/03_name-recovery.md:353-365 (the §8 verification: self-consistency 'every emitted row required strlen==n'; reproduction 'a second language produced a TSV byte-for-byte identical, all 1,335 rows')",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:1-11 (the multi-agent extract+verify run that caught 6 major errors; CONFIRMED vs INFERRED tagging defined)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:211-235 (Unknown #1 get_bst_time: CLOSED at spec level but 'Byte-exact numeric reproduction DEFERRED (not achievable from captured data)' — the honest non-closure)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:322-462 (high_low_temp_leveling: a single-source port model REFUTED by the binary, then bounded by binary+config+bench, ending UNDETERMINED — the full refute->infer->refute->undetermined arc)",
   "evidence/2026-05-28_plt_thunks.tsv:1-9 (the GROUND-TRUTH header: 'every entry decompiled directly ... verified against the actual function body, not inferred from call pattern ... cross-checked at reference/Python-3.9.12/')",
   "course/08_thunks_and_helpers.md:48-58 (the 5-of-13-wrong story as the verification motivation)"
  ],
  "landmarks": [
   "strlen==n as a per-row falsifiable invariant",
   "byte-for-byte cross-language reproduction as the strongest static check",
   "the 6-errors-caught and 5-of-13-wrong counts as evidence that first passes fail",
   "the explicit DEFERRED verdict on get_bst_time numeric repro (in-place mutation of unlogged state)",
   "the UNDETERMINED verdict on high_low_temp_leveling after cold+hot+print A/Bs all came back inert"
  ],
  "diagram": "Verification lattice: recovered claim -> {self-consistency invariant (strlen==n) | independent re-impl (byte-identical TSV) | triangulation (CPython src / MCU dict / mainline / bench)} -> CONFIRMED; with the escape edge -> DEFERRED/UNDETERMINED when no source closes it (get_bst_time numeric repro; high_low role).",
  "exercise": "Re-run the strtab extractor and confirm 1,335 rows; then loosen the length test to accept only strlen (drop the +1 case), diff, and explain exactly which rows vanish and why — demonstrating a self-consistency invariant catching a convention error. Then pick one INFERRED claim from the workflow findings and write the second source that would promote it to CONFIRMED or refute it."
 },
 {
  "code": "301",
  "dir": "RE-301-compiled-protections",
  "filename": "11_transfer-other-toolchains.md",
  "num": 11,
  "title": "Transfer — The Same Move on Go, C++, .NET, and Swift/ObjC",
  "objective": "Generalize the whole volume's method (find the name-bearing table the runtime must keep, recover its record layout, read it structurally, re-attach names, verify) to any compiled-language target by knowing which table each toolchain emits and what changes for its bitness/endianness/PIE-ness.",
  "concept": "The specific table changes per toolchain; the MOVE does not. The transferable skill is the toolchain-to-table map: Cython/CPython -> __pyx_string_tab + PyMethodDef; Go -> pclntab/moduledata + .gopclntab; C++ -> RTTI type_info + vtables; .NET -> #Strings/#US metadata streams; Swift/ObjC -> __swift5_*/__objc_* sections; any dynamic lib -> .dynsym (free). Plus the structural-recovery deltas: 64-bit doubles pointer-field offsets, big-endian flips your reads, non-PIE stores absolute pointers directly (no relocations to follow).",
  "real_artifacts": [
   "course/RE-301-compiled-protections/03_name-recovery.md:367-396 (the §9 Recreate-anywhere recipe and the explicit off-target table list: Go pclntab, C++ RTTI, .NET #Strings/#US, Swift/ObjC sections, .dynsym; plus the 64-bit/big-endian/non-PIE deltas)",
   "course/05_cython_so.md:42-73 (why Cython output is uniquely tractable — the CPython-API-is-public + string-table leverage that generalizes to 'find the table the runtime keeps')",
   "scripts/extract_strtab_relocs.py:1-20 (the header comment generalizing the entry layout and the PIE/reloc reasoning that ports to other 32-bit PIE targets)",
   "evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:1-12 (.dynsym survivors as the 'free' cross-toolchain recovery anchor)",
   "course/02_getting_artifacts.md:39-86 (the file-triage step that begins the generalized recipe for any unknown artifact)"
  ],
  "landmarks": [
   "the runtime-must-keep-a-table principle as the unifying idea",
   "the per-toolchain table identities",
   ".dynsym as the always-free baseline",
   "the 64-bit pointer-offset doubling (records at +0/+8/+16)",
   "non-PIE = read pointers directly, no relocations to walk"
  ],
  "diagram": "Toolchain->table mapping fan-out: target --file/triage--> {Cython:__pyx_string_tab+PyMethodDef | Go:.gopclntab | C++:RTTI+vtables | .NET:#Strings/#US | Swift/ObjC:__swift5_/__objc_ | any-dynlib:.dynsym}; each table -> 'recover layout -> read structurally -> re-attach -> verify' loop; sidebar with bitness/endianness/PIE deltas to the reader code.",
  "exercise": "Pick a toolchain you have NOT studied (Go or .NET), download a stripped sample binary, identify its name-bearing table from the map in this chapter, and recover at least ten symbol names from it — then write the one structural difference that made its reader code unlike the Cython relocation-walker."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "02_strings-as-table-of-contents.md",
  "num": 2,
  "title": "The Table of Contents Hiding in .rodata: String and Named-Call Landmarks",
  "objective": "After this chapter you can derive the phase structure of a giant function purely from its embedded string literals and recovered call names — turning grep output into a chapter outline of the algorithm before reading any control flow.",
  "concept": "Compilers cannot strip the strings a program must print or compare, and (post-301 annotation) named calls survive as inline comments. The ordered set of string references and named attribute/method calls is a literal table of contents: error messages mark abort points, log strings mark phase boundaries, gcode it emits marks side effects, and the SEQUENCE of recovered method calls is the algorithm skeleton. You build the outline first, then zoom only into spans that matter for your spec.",
  "real_artifacts": [
   "deliverables/prtouch_v3.md:176-207 (the shipped 'cmd_BED_MESH_CALIBRATE orchestration sequence' table — the exact line→step map this chapter teaches the reader to reproduce)",
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:6613 (isCalibrateFlg=True), :13010 (high_low_temp_leveling), :18608 (probe_outlier_check), :18990-19082 ([BED_MESH_FALL_COMP] target_temp log), :20099 (use comp mesh), :20187 (bed_mesh_fall_comp_diagonal), :20304 (bed_mesh_fall_comp_axis), :25603 (isCalibrateFlg end), :29686 (get_z_now_comp), :29798 (prec_get_zeor_z)",
   "course/09_giant_functions.md:22-61 (the landmark-technique source notes + worked skeleton)"
  ],
  "landmarks": [
   "`DAT_0015e5ac/*=isCalibrateFlg*/` written True at L6613 and read at L25603 — bracketing the calibration region",
   "`DAT_0015ec3c/*=[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s*/` (L18990) — a log string that names the exact phase",
   "`DAT_0015d604/*=probe_outlier_check*/` (L18608) and `DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/` (L20187) as the named-call skeleton",
   "`DAT_0015ec4c/*=[BED_MESH_FALL_COMP] use comp mesh !!!*/` (L20099) — the gate that says fall-comp is about to run"
  ],
  "diagram": "A flowchart of cmd_BED_MESH_CALIBRATE built ONLY from grep'd landmarks: isCalibrateFlg=True (L6613) → high_low_temp_leveling read (L13010) → probe_outlier_check (L18608) → [BED_MESH_FALL_COMP] log (L18990) → fall_comp_diagonal (L20187) → fall_comp_axis (L20304) → get_z_now_comp (L29686) → prec_get_zeor_z (L29798), each arrow tagged with its line.",
  "exercise": "Using only Grep against the annotated `FUN_000ddc1c`, reconstruct the orchestration table from scratch (line, step). Then state which TWO landmarks prove that outlier-check runs BEFORE fall-comp (the ordering the port had to preserve), citing your line numbers, and compare your table to deliverables/prtouch_v3.md:184-199."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "03_ordered-call-graph.md",
  "num": 3,
  "title": "From Skeleton to Spec: Reconstructing the Ordered Call Graph",
  "objective": "After this chapter you can turn the landmark outline into a defensible, deliverable-grade orchestration spec — a line-ordered call graph with each step cited — and you know the honest limits of a line-order reconstruction in deeply nested code.",
  "concept": "Landmarks give you WHAT happens; ordering them by source line gives you a first-approximation of WHEN. In Cython output, real method calls are attribute lookups (`__Pyx_GetAttrStr(self, \"name\")`) followed by a call, NOT direct `FUN_` edges — only nested-local closures call directly. A line-ordered call graph is a strong hypothesis, but deeply-nested branches can execute out of textual order, so the chapter teaches both the reconstruction and the explicit caveat that ships with it.",
  "real_artifacts": [
   "deliverables/prtouch_v3.md:176-183 (the explicit methodological caveat: 'the multi-agent extraction of this fn failed... so this is the solo line-ordered call graph; deep-nested-branch order may differ slightly' — the honesty framing this chapter preserves)",
   "deliverables/prtouch_v3.md:184-207 (the orchestration table + 'Order that matters' paragraph)",
   "evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c:108-130 (lead-in showing the attribute-lookup-then-call shape, e.g. `FUN_00027ffc(DAT_0015cc74,DAT_0015d10c,0)` and `FUN_00027a8c/*=Py_INCREF*/`)",
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:1-60 (the port whose hook order — set_mesh wrap vs probe_finalize wrap — encodes the recovered ordering)"
  ],
  "landmarks": [
   "Attribute-lookup-then-call pattern: `__Pyx_GetAttrStr(self,\"probe_outlier_check\")` resolves the method, a later call invokes it",
   "Nested-local closures (e.g. get_regional_cal_data, `FUN_000570c0`) called directly, distinguishing inlined closures from method dispatch",
   "The gating log `use comp mesh !!!` (L20099) that proves fall-comp is conditional, not unconditional"
  ],
  "diagram": "A two-column Mermaid: left = textual line order of the landmark calls; right = the actual nesting/conditional structure (e.g. fall_comp gated behind 'use comp mesh', high_low branch), showing where line-order and execution-order can diverge.",
  "exercise": "Take three adjacent landmark calls from your Ch.2 table and, for each, classify it as (i) a self-method dispatch via GetAttrStr, or (ii) a direct nested-closure call. Cite the line. Then write the one-sentence caveat you would attach to your reconstructed spec to keep it honest about branch ordering."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "04_boxed-arithmetic-idiom.md",
  "num": 4,
  "title": "Boxed Arithmetic: Reading PyNumber_* Back Into Operators",
  "objective": "After this chapter you can read a chain of `PyNumber_Add/Subtract/Multiply/TrueDivide/Power` calls on boxed PyObjects and recover the exact arithmetic expression — every operator and constant — that the original Python wrote.",
  "concept": "Cython compiles `a + b` into `PyNumber_Add(a_obj, b_obj)`, `x/2` into `PyNumber_TrueDivide(x, two_obj)`, and `v**0.5` into `PyNumber_Power(v, half_obj, None)`. The values are boxed (`PyFloat_FromDouble`, `PyLong_From*`) — the skill is to note the VALUE and ignore the box, then reassemble the operator tree from the nesting of calls. Constants hide in `DAT_` float slots; you read them via their IEEE low word (with the documented caveat that a low word can be ambiguous).",
  "real_artifacts": [
   "evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:8851 (PyNumber_Add a+b), :8863 (PyNumber_TrueDivide by DAT_0015d0b4 i.e. /2), :8876 (GetAttrStr oft_rest), :8887 (PyNumber_Add +oft_rest), :8898 (SetAttrStr sys_pavl) — the bisection midpoint",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_000c26f0@000c26f0.c:10125 (PyNumber_Power(x, DAT_0015db10, &_Py_NoneStruct) = std-dev `var**0.5`)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:28-44 (the verified bisection-midpoint arithmetic with line cites) and :86-100 (the std-dev / dead-band arithmetic)",
   "scratch/apax_extract_workflow.js:37-39 (the LEGEND mapping PyNumber_* to + - * / % ** -x)"
  ],
  "landmarks": [
   "`PyNumber_TrueDivide(puVar8, DAT_0015d0b4)` (L8863) where DAT_0015d0b4 is the boxed literal 2 — the /2 of the bisection",
   "`PyNumber_Add(puVar11,puVar8)` after a GetAttrStr of `oft_rest` (L8887) — the +self.oft_rest term",
   "`PyNumber_Power(...,DAT_0015db10,&_Py_NoneStruct)` (L10125) — the exponent-0.5 box that is a square root",
   "The RichCompare-vs-0 clamp (workflow_findings L31) that turns `mid<0 → 0`"
  ],
  "diagram": "An expression-tree diagram for the apax bisection midpoint: PyNumber_Add(a,b) → PyNumber_TrueDivide(sum, 2) → PyNumber_Add(mid, oft_rest) → clamp<0, annotated with the real line numbers (L8851/8863/8887/8922).",
  "exercise": "From FUN_0011a248 lines 8851-8922 reconstruct the full Python expression for `sys_pavl` and write it as one line. Identify the boxed constant DAT_0015d0b4 and explain how you know it is 2 and not, say, 2.0-vs-0.5. State which part of the workflow_findings line cites confirm your reading."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "05_attribute-and-item-idioms.md",
  "num": 5,
  "title": "Method and Attribute Idioms: GetAttrStr / SetAttrStr / GetItemInt",
  "objective": "After this chapter you can read the `__Pyx_GetAttrStr / __Pyx_SetAttrStr / __Pyx_GetItemInt / __Pyx_SetItemInt` family on sight and rewrite them in place as `obj.attr`, `obj.attr = v`, `seq[i]`, recovering both the data model (which fields the object has) and the read/write direction.",
  "concept": "Object-oriented Python compiles to a small vocabulary of accessor helpers whose name was recovered by decompiling the helper body (301 Ch.8). Each carries its identifier in a `/*=name*/` comment. Reading them is mechanical once you trust the legend — and crucially, the set of attribute names you see IS the reconstructed class layout (the cdef field list). Distinguishing a read (GetAttrStr) from a write (SetAttrStr) is what tells you which way data flows, e.g. baseline capture vs restore.",
  "real_artifacts": [
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:41-119 (Py_IS_TYPE dict check, PyObject_GetItem(param_2, DAT_0015d344/*=ch*/), `FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/)` at L119)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:3748 (SetAttrStr sys_pavl baseline capture), :5921 (GetAttrStr sys_pavl), :932 (GetAttrStr run_cont), :1214 (SetAttrStr run_cont)",
   "scratch/apax_extract_workflow.js:25-45 (LEGEND: GetAttrStr=obj.attr, SetAttrStr=obj.attr=v, GetItemInt=seq[i], conventions param_1=self)",
   "deliverables/prtouch_v3.md:478-482 (the worked read of `FUN_000265b0/*=PyObject_SetAttrString*/(self, DAT_0015ed84/*=sys_pavl*/, puVar18)` ⇒ `self.sys_pavl = puVar18`)"
  ],
  "landmarks": [
   "`FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1, DAT_0015d30c/*=prtouch*/)` (FUN_0003ac20 L119) — a self.attr read of `prtouch`",
   "`FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1, DAT_0015ed84/*=sys_pavl*/, ...)` (FUN_0011a248 L3748/8898) — the baseline write",
   "`PyObject_GetItem(param_2, DAT_0015d344/*=ch*/)` vs the FUN_00029448 path gated by Py_IS_TYPE(&PyDict_Type) (FUN_0003ac20 L41-46) — dict vs non-dict argument access"
  ],
  "diagram": "A reconstructed class diagram of PRTouchEndstopWrapper showing the attributes recovered purely from GetAttrStr/SetAttrStr call sites (sys_pavl, oft_rest, run_cont, err_vari, err_dead, enable_accu_g28, ...), with read/write arrows.",
  "exercise": "Scan FUN_0003ac20 lines 41-130 and list every distinct attribute/item access with its direction (read/write) and the recovered name. Then assemble the partial signature `def _handle_resault(self, params)` and explain how the Py_IS_TYPE(&PyDict_Type) branch at L41 chooses between `params['ch']` and a positional fetch."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "06_branch-and-guard-idioms.md",
  "num": 6,
  "title": "Branch Dispatch and Guard Idioms",
  "objective": "After this chapter you can recognize integer-equality dispatch ladders (the compiled form of `if mode == 0 / 1 / 2`), truthiness gates (`__Pyx_PyObject_IsTrue`), and exact-type checks (`Py_IS_TYPE`), and recover the original conditional logic — including the precise comparison operator, which is where summaries most often go wrong.",
  "concept": "Control flow compiles to a small set of recognizable shapes: a cascade of `==` comparisons is mode dispatch; an `IsTrue` after a GetAttrStr is `if self.flag:`; `Py_IS_TYPE(obj,&PyXxx_Type)` is an EXACT `type(x) is Xxx` (not isinstance); a numeric guard with a domain threshold is a real precondition. The trap is operator direction (`<` vs `>`, `==` vs `<`) and exact-vs-subtype — both verified in this project to have flipped a first-pass reading.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:16-27 (RUN_TYPE dispatch via EQ at L1308/2640/5172/5262; heat guard CONFIRMED at L2545) and :115-124 (the STATE==default Py_EQ gate, explicitly CORRECTED from STATE<default)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/FUN_0011a248@0011a248.c:2233 (NOZ_TEMP), :2498 (min_extrude_temp), :932 (run_cont read), :1214 (run_cont persist)",
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:41 and :70 (`FUN_00027688/*=Py_IS_TYPE*/(*(param_2+4),&PyDict_Type)` exact-type check)",
   "scratch/apax_extract_workflow.js:34-36 (LEGEND: IsTrue=bool() NOT len; Py_IS_TYPE=exact type, not isinstance)"
  ],
  "landmarks": [
   "The EQ-comparison ladder for RUN_TYPE (workflow_findings L17-18, decomp dispatch points)",
   "`Py_IS_TYPE(...,&PyDict_Type)` at FUN_0003ac20 L41/L70 — exact-type, choosing the kwargs-dict path",
   "The heat guard at FUN_0011a248 around L2233-2498 (NOZ_TEMP vs min_extrude_temp)",
   "The CORRECTED STATE==default gate (workflow_findings L116) as a cautionary operator-direction landmark"
  ],
  "diagram": "A decision diagram of cmd_AUTO_APAX's RUN_TYPE dispatch (0=stop / 1=E-only / 2=XYZE / 3=adjust-during-print) plus the heat guard (RUN_TYPE>=1 AND NOZ_TEMP < min_extrude_temp → heat-wait branch), with line cites.",
  "exercise": "Locate the NOZ_TEMP and min_extrude_temp references in FUN_0011a248 and state the heat-guard condition as a Python `if`. Then, using the workflow_findings record, give one concrete example from this project where a first-pass reading had the comparison operator backwards, and describe the discipline that would have caught it before it shipped."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "07_loops-and-epilogues.md",
  "num": 7,
  "title": "Loop Backbones and the Refcount/Error Epilogue",
  "objective": "After this chapter you can find the real loop backbones in a goto-laden decompile, separate the algorithmic body from the per-iteration Py_INCREF/Py_DECREF/Py_XDECREF cleanup, and recognize the Cython error-propagation epilogue so you never mistake cleanup boilerplate for logic.",
  "concept": "Cython emits enormous amounts of refcount and exception-cleanup code that balloons a 10-line Python `if/else` into ~700 decompiled lines (documented in this project). The skill is to mask it out: Py_INCREF/Py_DECREF/Py_XDECREF are boilerplate to IGNORE; the `do {} while` / labeled-goto backbones are the loops; and the recurring 'all roads lead here on failure' epilogue (the traceback helper with the qualname + source line) marks the abort path, so the OTHER path is the happy path. Counting how much a branch balloons is itself a signal.",
  "real_artifacts": [
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:49-118 (three consecutive null-checks each followed by the identical ~15-line local-zeroing + `goto LAB_0003ae50` epilogue — the boilerplate pattern shown verbatim)",
   "evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:21-62 (the compact error epilogue `FUN_00028ae4(\"...PrtouchApax._handle_resault\", uVar2, 0x1a9, \"klippy/extras/prtouch_v3_wrapper.py\")` — qualname + source line abort path)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:350-356 (the documented '~10-line if/else balloons to ~700 decompiled lines of refcount/exception cleanup' observation)",
   "scratch/apax_extract_workflow.js:26 (LEGEND: Py_DECREF/Py_INCREF/Py_XDECREF = IGNORE as boilerplate)",
   "deliverables/prtouch_v3.md:466-469 (Py_DECREF 731x, Py_INCREF 257x, Py_XDECREF 153x call-count evidence that quantifies the boilerplate volume)"
  ],
  "landmarks": [
   "The repeated `goto LAB_0003ae50` cleanup target (FUN_0003ac20 L68/96/117) — the single abort sink",
   "`FUN_00028ae4(\"extras.prtouch_v3_wrapper.PrtouchApax._handle_resault\", uVar2, 0x1a9, ...)` (FUN_00041f84 L60) — traceback epilogue carrying qualname + line 0x1a9",
   "The per-null-check local-zeroing blocks (FUN_0003ac20 L50-67) as ignorable refcount/state reset"
  ],
  "diagram": "A before/after of one branch: left = ~30 lines of decompiled refcount-zeroing + goto LAB_xxx cleanup; right = the 3-line Python `if local_64 is None: error(...)` it actually represents, with the boilerplate greyed out.",
  "exercise": "In FUN_0003ac20 lines 41-118 identify the single shared abort label and the three guards that jump to it. Rewrite those three guards as Python (`if X is None: <error>`), and explain why the ~15 lines of `local_xx = 0` after each guard are safe to ignore. Estimate the boilerplate-to-logic ratio for this span."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "08_in-place-mutation.md",
  "num": 8,
  "title": "In-Place Mutation Across Stages: the Idiom That Defeats Reproduction",
  "objective": "After this chapter you can track a single logical buffer as it is rewritten in place across multiple algorithm stages, recognize that a variable's meaning at line 6000 is not its meaning at line 800, and decide honestly when a spec-level reconstruction is possible but a byte-exact numeric reproduction is not.",
  "concept": "Real algorithms mutate their working buffers in place — feature-scale, then de-rotate, then min-filter, then trim-mean — so the SAME storage holds different logical quantities at different stages. Reading such code requires staging: identify each transform and the order, never assume `local_1f8` is one thing. The hard limit, demonstrated in this project: when intermediate states are never logged, you can recover the algorithm SPEC but cannot reproduce the exact numbers from captured I/O — and saying so is part of the deliverable.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:211-235 ('Unknown #1 get_bst_time CLOSED at spec level' — the exact transcribed pipeline with line cites L5577/6162/6208, K=1.2 PINNED, and the explicit 'Byte-exact numeric reproduction DEFERRED' paragraph)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0010d360@0010d360.c:5506 (GetAttrStr atan), :5588 (FUN_000abbb0 divide by DEN), :5633 (PyNumber_Multiply by DAT_0015db1c = ×K), :5672 (sin), :5751 (cos) — the de-rotation stage",
   "course/09_giant_functions.md:64-77 (the in-place-mutation pitfall source note)"
  ],
  "landmarks": [
   "`__Pyx_GetAttrStr(...,DAT_0015eddc/*=atan*/)` (FUN_0010d360 L5506) — start of the de-rotation stage",
   "`PyNumber_Multiply(puVar4,DAT_0015db1c)` (L5633) — the ×K step where K=DAT_0015db1c (low word 0x33333333, pinned to 1.2 by file-scan, with −0.6 ruled out)",
   "`sin` (L5672) / `cos` (L5751) GetAttrStr pair — the rotation kernel whose sin/cos assignment was CORRECTED by the verifier",
   "The in-place replace of pres_data at L6162 (cited in workflow_findings) — the mutation that breaks numeric repro"
  ],
  "diagram": "A pipeline diagram of get_bst_time's in-place pres_data mutation: raw → min-max feature-scale → atan de-rotation (θ=atan(dy/DEN)*K, K=1.2) → in-place replace (L6162) → argmin pick, with a callout that the rotation reads an UNLOGGED intermediate (why numeric repro is deferred).",
  "exercise": "Trace pres_data through get_bst_time and list the stages in order with one line cite each. Then explain, in two sentences, why feeding the logged SRC/FTR waveforms into the recovered formula reproduces only ~2/380 probes, and write the exact 'numeric repro DEFERRED' caveat you would put in a deliverable. Preserve the K=1.2 framing as PINNED (with −0.6 ruled out), not asserted."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "09_pymethoddef-table.md",
  "num": 9,
  "title": "The Method Table: Finding Implementations the Decompiler Never Named",
  "objective": "After this chapter you can locate a runtime's method-dispatch table, read a table entry to recover both a function's source-level name and the address of its callable, and thereby reach implementations that have NO string xref and so never appeared in a bulk decompile.",
  "concept": "Some implementations are reachable only through a table the runtime walks at dispatch time — for CPython/Cython that is the `PyMethodDef` array (`{ml_name, ml_meth, ml_flags, ml_doc}`). The name string and the function pointer sit in adjacent fields, so reading one entry gives you BOTH the identity and the entry address. This is the structural counterpart to 301's string-tab: instead of names→data, it's names→CODE. The module-init function builds the table, and its construction calls carry the recovered method names inline.",
  "real_artifacts": [
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_0001ed38@0001ed38.c:1413 (PrtouchPres._handle_resault methoddef build), :1921 (`FUN_0002d54c(&DAT_001559f4,DAT_0015de1c/*=PrtouchApax._handle_resault*/,...)`), :2157 (cmd_AUTO_APAX methoddef), :2262-2271 (PyType_Type / PyDict_SetItem registering PrtouchApax)",
   "ghidra_scripts/DecompileMethodDefs.java:1-76 (the exact tool: reads ml_meth at struct+4, clears ARM thumb bit, decompiles target + callees to reach the __pyx_pf impl)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:237-247 ('Unknown #2 RESOLVED: the method wasn't in the bulk decompile set because Cython reaches it through a relocated PyMethodDef, not a string xref' — walked from module-init FUN_0001ed38 L1921 → &DAT_001559f4)"
  ],
  "landmarks": [
   "Module-init `FUN_0001ed38` as the table-builder, with each `FUN_0002d54c(&DAT_00155xxx, name, ...)` call naming one method (L1921 = PrtouchApax._handle_resault)",
   "The `&DAT_001559f4` struct address = the PyMethodDef entry whose ml_meth+4 holds the wrapper pointer",
   "`DecompileMethodDefs.java` ml_meth read at `mdef.add(4)` and `entry = fn & ~1L` thumb-bit clear (lines 64-68)"
  ],
  "diagram": "A memory-layout diagram of the PyMethodDef build site in module-init: `FUN_0002d54c(&DAT_001559f4, name=\"PrtouchApax._handle_resault\", ...)` → the struct at 0x1559f4 → ml_meth at struct+4 → the __pyx_pw wrapper FUN_00041f84, with the ARM thumb low-bit clear noted.",
  "exercise": "From FUN_0001ed38, list three method-table build sites and the method name each registers, with line cites. Then explain, using DecompileMethodDefs.java lines 63-72, exactly how the script turns a struct address like 0x1559f4 into a decompilable function entry — including why it ANDs off the low bit."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "10_pyx-pw-wrapper.md",
  "num": 10,
  "title": "The __pyx_pw Wrapper: Argument Unpacking and the Computed Tail-Call",
  "objective": "After this chapter you can read a Cython `__pyx_pw` argument-unpacking wrapper end to end — positional vs keyword dispatch, the kwargs-dict fetch by pre-hashed key, the argument-count check — and identify the COMPUTED tail-call that hands control to the hidden real implementation, an address the decompiler left as `func_0x...`.",
  "concept": "Cython splits every method into a thin `__pyx_pw` wrapper (parses args) and a `__pyx_pf` implementation (the body). The wrapper is the bridge between the method table (Ch.9) and the real code: it reads `len(args)` from the tuple `ob_size`, branches on positional count, falls back to `_PyDict_GetItem_KnownHash(kwargs, key, hash)` for keyword args, and then makes a COMPUTED call to the impl. That computed target (`func_0x0003ac20`) is the door 401 walks through that 301 only pointed at.",
  "real_artifacts": [
   "evidence/2026-05-28_handle_resault/FUN_00041f84@00041f84.c:1-63 (the FULL wrapper, verbatim: ob_size read at +8 L12, positional fetch at +0xc/+0x10 L17-18, `_PyDict_GetItem_KnownHash(param_3,DAT_0015d314,...)` L39 and DAT_0015d348 L43, the computed `func_0x0003ac20(iStack_20,iStack_1c)` at L55, error epilogue with line 0x1a9 L60)",
   "course/RE-301-compiled-protections/03_name-recovery.md:36-150 (301's worked read of this exact wrapper — the chapter 401 explicitly continues; 301 spots the computed call, 401 walks through it)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:241-247 (the recovered chain: __pyx_pw FUN_00041f84, 2 args, source def 0x1a9=L425, tail-calls __pyx_pf at computed 0x0003ac20)",
   "ghidra_scripts/DecompileFuncAddr.java:1-67 (the tool that DEFINES a function at a computed `func_0x...` target so it can be decompiled — `createFunction(fa, null)`, thumb-bit clear)"
  ],
  "landmarks": [
   "`iVar3 = *(int *)(param_2 + 8)` (L12) — len(args) from tuple ob_size",
   "`*(int*)(param_2+0xc)` / `+0x10` (L17-18) — args[0]/args[1] positional",
   "`_PyDict_GetItem_KnownHash(param_3, DAT_0015d314/self, ...)` (L39) and `DAT_0015d348/params` (L43) — keyword path",
   "`func_0x0003ac20(iStack_20,iStack_1c)` (L55) — the computed tail-call into the impl",
   "`FUN_0002b674(...,0x155da8,...)` (L53) — the generic argtuple-parse against the method's keyword table"
  ],
  "diagram": "An annotated control-flow of FUN_00041f84: `iVar3 = ob_size@+8` → branch on ==2/==1/==0 → positional `args[0]/args[1]` at +0xc/+0x10 OR kwargs `_PyDict_GetItem_KnownHash(self/params)` → arg-count validate → `func_0x0003ac20(iStack_20, iStack_1c)` tail-call → impl.",
  "exercise": "Read FUN_00041f84 fully and write the Python signature it implements plus a 4-line pseudocode of its arg dispatch. Identify the computed-call target address and, using DecompileFuncAddr.java lines 49-63, give the exact invocation you'd run to decompile that hidden impl (outDir, depth, hex addr). State what the `0x1a9` in the epilogue tells you about the source."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "11_reading-the-hidden-impl.md",
  "num": 11,
  "title": "Inside the Hidden Impl: Reading __pyx_pf End to End",
  "objective": "After this chapter you can take a freshly-decompiled `__pyx_pf` body (reached via Ch.9-10), apply every idiom from Movement B, and produce a verified Python-equivalent of a real method — including cross-checking its behavior against the MCU wire protocol it consumes.",
  "concept": "Once you have the impl, all the idiom skills converge: attribute/item accessors give the data model, boxed arithmetic gives the math, loop backbones give the structure, the epilogue marks aborts. The final triangulation step is to confirm the recovered behavior against an INDEPENDENT source — here the nozzle-MCU data dictionary that defines the exact wire fields (ticks/datas/espds) the impl unpacks — so the spec rests on two agreeing sources, not one reading.",
  "real_artifacts": [
   "evidence/2026-05-28_handle_resault_impl_annotated/FUN_0003ac20@0003ac20.c:1-120 (impl prologue, depth-2 header, dict/positional arg fetch, first GetAttrStr of prtouch)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:255-277 ('Confirmed body' Python with line cites into FUN_0003ac20: unzip_data x3 at L139/423/642, clock conv L887/907/924/944/951, apax_time/data/espd extend at L1519/1614/1709, per_step_mm L3169)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json (the MCU wire definition `resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s` — the independent second source)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:249-254 (the MCU-side ground-truth quote of the apax stream definition)"
  ],
  "landmarks": [
   "The three `unzip_data` calls (L139/423/642) — one per MCU stream (ticks/datas/espds)",
   "The clock conversion chain clock32_to_clock64 → clock_to_print_time (L887-951) — MCU 32-bit tick to host print-time",
   "The three `extend` sites apax_time[ch] (L1519), apax_data[ch] (L1614), apax_espd[ch] (L1709) — per-channel accumulation",
   "The MCU dict line as the cross-check that exactly three streams exist and what each carries"
  ],
  "diagram": "A data-flow diagram of _handle_resault: MCU `resault_prtouch_apax oid/ch/len/ticks/datas/espds` → unzip_data×3 → clock32_to_clock64 → clock_to_print_time → apax_time[ch] / apax_data[ch] / apax_espd[ch] extend, mapping each MCU field to its host buffer.",
  "exercise": "Using the impl excerpts and the MCU dict, write the verified Python body of `_handle_resault(self, params)` and label each line CONFIRMED (two sources) or INFERRED (one). Then state which fact comes from the binary AND the MCU dict (triangulated) versus which comes only from the decompile, and why that distinction belongs in the deliverable."
 },
 {
  "code": "401",
  "dir": "RE-401-reading-at-scale",
  "filename": "12_spec-vs-port-divergence.md",
  "num": 12,
  "title": "Indirection Meets Ground Truth: Validating the Recovered Spec Against the Port",
  "objective": "After this chapter you can take a spec extracted from a giant function and an independent re-implementation of it, and rigorously identify behavioral divergences — confirming the matches and, more importantly, catching the places where the port and the binary disagree.",
  "concept": "Reading at scale is only useful if the result is checkable. The discipline that closes the loop: extract the algorithm from the decomp, then compare it line-for-behavior against an independent port, classifying each point as match / cosmetic / behavioral / critical divergence. Divergences flow BOTH ways — sometimes the port is wrong (the 3×3-grid fall_comp that was actually per-column), sometimes the decomp reading was wrong (operators flipped). This is the bridge into RE Masters.",
  "real_artifacts": [
   "scratch/transcriptions/workflow_findings_2026-05-28.md:142-159 (fall_comp_axis 'NOT a 3×3 axis grid (CORRECTED)' + fall_comp_diagonal confirmed) and :162-174 (the full Port-divergence summary table: apax search bisection-vs-sweep, outlier criterion, thermal clamp, etc.)",
   "evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/FUN_00054250@00054250.c (fall_comp_axis decomp — the per-column-fit body) and FUN_000516f0@000516f0.c (fall_comp_diagonal decomp — the rot90+resize body)",
   "mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:1-217 (the corrected port whose behavior must match the decomp)",
   "scratch/apax_extract_workflow.js:86-98 (the PORTCHECK_SCHEMA: divergences/matches/severity none|cosmetic|behavioral|critical — the exact rubric this chapter teaches)"
  ],
  "landmarks": [
   "The 'CORRECTED — verifier independently grep-confirmed zero floor/reshape/rotate/quantize' note (workflow_findings L143-145) — a port refuted by the binary",
   "The Port-divergence summary table rows (L165-174) as the canonical match/divergence classification",
   "FUN_00054250 per-column addend body vs bed_mesh_fall_comp.py's implementation — the concrete decomp-vs-port comparison",
   "The PORTCHECK_SCHEMA severity enum as the grading rubric"
  ],
  "diagram": "A side-by-side divergence table rendered as a Mermaid graph: for fall_comp_axis, decomp behavior (per-column z[:,j]+=fit(comp)[j]) vs original port (3×3 quantised grid) → FIXED; arrows colored match/behavioral/critical, sourced from the port-divergence summary.",
  "exercise": "Pick one row from the port-divergence summary (e.g. fall_comp_axis or outlier criterion). Read the corresponding decomp function and the matching span of bed_mesh_fall_comp.py / load_cell_outlier_check.py, and write a PortCheck record (matches[], divergences[], severity) in the schema's shape — substantiating each divergence from BOTH sources, not just one."
 }
];

const CONTRACT = `
You are authoring a rigorous reverse-engineering TEXTBOOK from a REAL project in this
repo (Creality K2 Plus prtouch_v3). Depth bar + structure: course/CURRICULUM.md. Gold
exemplar: course/RE-301-compiled-protections/03_name-recovery.md. Each volume's chapter
01 (already written) sets the voice — READ the relevant ch01 + the exemplar first.

=== ANTI-FABRICATION (non-negotiable) ===
Every decompiled excerpt, address, byte, tool output, file path, and line number MUST
come from a file you ACTUALLY READ in this repo (Read/Grep/Glob), and be cited. NEVER
invent or paraphrase decompiled code, addresses, or output. If you cannot find a real
excerpt for a point, use a different real one or omit it. Preserve HYPOTHESIS/INFERRED/
unknown framing where the repo uses it.

=== WHERE THE REAL MATERIAL IS ===
deliverables/prtouch_v3.md; scratch/transcriptions/workflow_findings_2026-05-28.md;
CLAUDE.md; evidence/2026-05-27_ghidra_prtouch_v3/*.c (MCU .o decomp, tracked);
evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/ & _thunks_annotated/ &
evidence/2026-05-28_handle_resault_impl_annotated/ & evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/
(large host .so decompiles, on local disk); evidence/*.tsv / *.dict.json / *.log;
scripts/*; ghidra_scripts/*; mainline_klipper/.

=== DEPTH (CURRICULUM.md 7-part contract) ===
Objective; Concept (target-agnostic); Worked example with large, context-rich VERBATIM
excerpts (read the real files; show lead-in/lead-out so the reader can orient; note what
is elided); landmark walkthrough of whatever landmarks exist; a Mermaid diagram
(triple-backtick mermaid fenced); a Recreate-anywhere recipe (what changes for other
toolchains/arches); Pitfalls; an Exercise. Show real tool output and the actual scripts.
No one-line excerpts torn from context; no prose-summaries of code instead of the code.

=== THREADS ===
Do NOT add color markup; the build colors registered objects from course/threads.yaml.
Use real identifiers verbatim. In 'threads_proposed', suggest objects worth tracking.
`

const AUTHORED_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    chapter_file: { type: 'string' }, title: { type: 'string' },
    word_count_est: { type: 'integer' },
    excerpts_used: { type: 'array', items: { type: 'string' } },
    diagram_included: { type: 'boolean' },
    threads_proposed: { type: 'array', items: { type: 'string' } },
    unknowns: { type: 'array', items: { type: 'string' } },
  },
  required: ['chapter_file', 'excerpts_used', 'diagram_included'],
}
const VERIFY_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    chapter_file: { type: 'string' },
    verdict: { type: 'string', enum: ['clean', 'minor_issues', 'fabrication_found'] },
    fabrications: { type: 'array', items: { type: 'string' } },
    unverified: { type: 'array', items: { type: 'string' } },
    confirmed_excerpts: { type: 'integer' },
    depth_ok: { type: 'boolean' },
    fixes: { type: 'array', items: { type: 'string' } },
  },
  required: ['chapter_file', 'verdict', 'depth_ok'],
}

log(`wave: authoring ${chapters.length} chapters`)
phase('Author')
const results = await pipeline(
  chapters,
  (ch) => agent(
    `${CONTRACT}

TASK: AUTHOR and WRITE **course/${ch.dir}/${ch.filename}** (use the Write tool).
RE ${ch.code} chapter ${ch.num}: "${ch.title}".
Objective: ${ch.objective}
Concept seed: ${ch.concept}
Draw VERBATIM excerpts (read these first; cite them): ${(ch.real_artifacts||[]).join('  ;  ')}
Landmarks to teach: ${(ch.landmarks||[]).join('  ;  ')}
Diagram: ${ch.diagram}
Exercise direction: ${ch.exercise}
Also Read course/CURRICULUM.md, course/${ch.dir}/01_*.md (voice + what the reader knows),
and course/RE-301-compiled-protections/03_name-recovery.md (the bar). Reference the prior
chapter where natural for continuity. Meet the full 7-part depth contract.`,
    { label: `author:${ch.code}.${ch.num}`, phase: 'Author', schema: AUTHORED_SCHEMA }
  ).then(authored => ({ ch, authored })),
  ({ ch, authored }) => {
    if (!authored || !authored.chapter_file) return { ch, authored, verify: null }
    return agent(
      `${CONTRACT}

You are an ADVERSARIAL VERIFIER. Read **${authored.chapter_file}** and check it against
the REAL repo. For EVERY decompiled excerpt, address, tool-output block, and cited path,
confirm it appears verbatim (Grep/Read the source). Unconfirmable => 'fabrications' with
the search you ran. Judge the depth contract (context-rich excerpts, Mermaid diagram,
recipe, exercise). Default to skepticism.`,
      { label: `verify:${ch.code}.${ch.num}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verify => ({ ch, authored, verify }))
  }
)

const done = results.filter(Boolean)
return {
  authored: done.filter(r => r.authored && r.authored.chapter_file).length,
  chapters: done.map(r => ({
    code: r.ch.code, num: r.ch.num, file: r.authored && r.authored.chapter_file,
    verdict: r.verify && r.verify.verdict, depth_ok: r.verify && r.verify.depth_ok,
    fabrications: ((r.verify && r.verify.fabrications) || []).length,
    threads_proposed: (r.authored && r.authored.threads_proposed) || [],
  })),
}
