# prtouch_v3_wrapper.cpython-39.so — first-party decomp + DAT→identifier map

Status: host `.so` decompiled and annotated. Math is now readable at the source level;
fully transcribing every function is out of scope, but every method is now navigable.

## What's been produced (under `evidence/`)
- `2026-05-27_ghidra_prtouch_v3_so/` — 557 raw Ghidra decomp `.c` files (60s budget).
- `2026-05-27_ghidra_prtouch_v3_so_retry/` — 3 timeout victims re-run with 300s budget:
  - `FUN_0011a248` (cmd_AUTO_APAX impl) — **27,874 lines** ✓
  - `FUN_000c26f0` (**probe_outlier_check** impl) — 19,828 lines ✓
  - `FUN_000ddc1c` — IDENTIFIED 2026-05-28 as `cmd_BED_MESH_CALIBRATE` (impl), the
    top-level mesh orchestrator (32,592 lines — largest fn in the binary). Earlier
    "timeout" was a 50MB decompiler-buffer overflow; decompiled OK at 512MB payload.
    See deliverables §10 item 5b. Annotated: `evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/`.
- `2026-05-27_prtouch_v3_so_strtab.tsv` — **1,335-entry DAT→Python-identifier map**.
- `2026-05-27_ghidra_prtouch_v3_so_annotated/` and `…_retry_annotated/` — same `.c` files
  with every `DAT_xxxxxxxx` inlined as `DAT_xxxxxxxx/*=<identifier>*/`.

## How the map was made
The `.so` is PIE 32-bit ARM, stripped. Cython's `__pyx_string_tab[]` array binds each
Python identifier to a PyObject* slot in `.bss`. On PIE all such pointers are filled in
by **dynamic relocations** (`.rel.dyn` R_ARM_RELATIVE / R_ARM_ABS32) at load time, so the
table addresses don't exist as static bytes — they must be read from the relocation
addends.

`scripts/extract_strtab_relocs.ps1` parses the ELF headers, walks `.rel.dyn`, and for each
4-byte-aligned vaddr V in writable memory checks whether V and V+4 are both relocated
with addends pointing into (`.bss`/`.data`/`.got`, `.rodata`) respectively. The 4 bytes at
V+8 (static, not relocated) carry the declared string length — used as a sanity gate.

Layout notes the script handles:
- Ghidra rebases the image by **+0x10000** vs raw ELF vaddrs. The TSV emits both forms.
- The length field follows the **Cython 3.x `sizeof = strlen + 1` convention** here
  (e.g. entry `"k"` declares `n=2`); the script accepts either Cython 0.29 or 3.x.

Annotator: `scripts/annotate_decomp.ps1` regex-replaces every `DAT_xxxxxxxx` in the
decomp `.c` files with `DAT_xxxxxxxx/*=<string>*/`. 88 of 560 `.c` files actually carry
Python identifiers (the rest are CPython API thunks and Ghidra internals).

## Method → implementation address map (built from Cython traceback anchors)
Sized by lines of decomp; the larger of each pair is the `__pyx_pf_*` implementation.

| Cython qualified method | impl FUN | lines |
|---|---|---|
| `PrtouchPres.get_bst_time` | `0010d360` | 10144 |
| `PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR` | `00065888` | 10510 |
| `PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data` | `000570c0` | 5895 |
| `PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP` | `0004aec4` | 4397 |
| `PRTouchEndstopWrapper.prec_get_zeor_z` | `000854f8` | 4235 |
| `PrtouchPres.cmd_TEST_PRES_AMPLITUDE` | `000af5a4` | 3987 |
| `PRTouchEndstopWrapper._handle_homing_move_end` | `00093034` | 2747 |
| `PrtouchApax.cmd_PRES_CHECK` | `000b8dd0` | 2466 |
| `PrtouchPres.cmd_READ_PRES` | `000abcf8` | 2465 |
| `PrtouchPres._handle_resault` | `00045720` | 2176 |
| `PrtouchApax.cmd_WAVE_APAX` | `000bbeac` | 2111 |
| `PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.probe_abnormal_retry` | `0005e430` | 1689 |
| `PrtouchStep.build_config` | `000b6ba0` | 1609 |
| `PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal` | `000516f0` | 1564 |
| `PrtouchPres._build_config` | `00048ae8` | 1260 |
| `PrtouchPres.cmd_TEST_PRES` | `000b4f74` | 1012 |
| `PRTouchEndstopWrapper.probe_outlier_check.exten_matx` | `00037858` | 1036 |
| `PRTouchEndstopWrapper.cmd_SET_TEMP_NOT_LINEAR` | `0002e788` | 995 |
| `PRTouchEndstopWrapper.probe_finish` | `0008f660` | 968 |
| `PRTouchEndstopWrapper.bed_mesh_fall_comp_axis` | `00054250` | 964 |
| `PRTouchEndstopWrapper._handle_home_rails_begin` | `000919d4` | 870 |
| `PRTouchEndstopWrapper.get_z_now_comp` | `00032fa4` | 851 |
| `PRTouchEndstopWrapper.probe_prepare` | `000beeb8` | 767 |
| `PRTouchEndstopWrapper.cmd_SET_CUMULATIVE_HEATING_TIME` | `000306a4` | 714 |
| `PRTouchEndstopWrapper.cmd_TEST_SWAP` | `00031f50` | 559 |
| `PRTouchEndstopWrapper.gcode_move` | `0008b314` | 505 |
| `PRTouchEndstopWrapper.disturb_ctl` | `00036bcc` | 482 |
| `PRTouchEndstopWrapper.check_reise` | `00035b90` | 266 |
| `PRTouchEndstopWrapper.run_script_from_command` | `00036228` | 159 |
| `PRTouchEndstopWrapper.platform_board_state_get` | `00031a68` | 135 |
| `PRTouchEndstopWrapper.multi_probe_begin` | `000393ac` | 101 |
| `PrtouchPres.cmd_READ_PRES.lambda1` | `00044eb8` | 179 |
| `PrtouchPres._handle_resault.lambda` | `00045444` | 156 |
| `PRTouchEndstopWrapper.cmd_AUTO_APAX` impl (300s retry) | `0011a248` | **27874** |
| `PRTouchEndstopWrapper.probe_outlier_check` impl (300s retry) | `000c26f0` | **19828** |

Wrappers (small `__pyx_pw_*`, ~60-90 lines) live at sibling addresses; the traceback-anchor
map in this scratch's full-list section identifies every one.

## What the annotation enables
Reading the annotated `cmd_AUTO_APAX` (`FUN_0011a248`) is now informative. Cross-checked
anchors confirm the algorithm matches the inferred APAX characterization:
- arg parsing near top: `CUT_CONT` references at lines 1003-1158 (4 refs, all in the
  gcmd kwargs branch);
- `sys_pavl` reads/writes at lines 3748, 5921, 7162, 7234, 8898-9002, 27315 — the current
  PA value is read once near the start and rewritten in multiple branches;
- `apa_limt` (upper-bound) checks at lines 11342-17685 — repeated guards across the
  search state machine;
- `AUTO_APAX_UPAS` constant assigned to a state slot near the end (lines 26956-26990) —
  indicates a finalized search state, not a tight loop. Search is upward only (no
  `AUTO_APAX_DPAS` in this impl);
- Helper refs: `get_int` (4), `get_float` (3), `run_cont` (6), `run_limt` (4),
  `pressure_advance` (1), `ned_hold` (1).

The 27K-line function is too large to fully transcribe in this pass, but it is now fully
*navigable* — any specific section can be read with all identifiers visible.

## Out-of-scope this round (next reads)
- `PrtouchPres.get_bst_time` @ `0010d360` (10144 lines) — EXTRACTED 2026-05-28: it is a
  force-waveform **trigger-point extractor** (min-max scaling → atan de-rotation →
  window min-filter → trimmed-mean baseline → argmin), NOT a tick→Z linear interp as
  earlier guessed. See `scratch/transcriptions/workflow_findings_2026-05-28.md` §3.
- `bed_mesh_fall_comp_diagonal/axis` (1564/964) — the matrix-rotation comp math.
- `cmd_SET_TEMP_NOT_LINEAR` @ `0002e788` (995) — the thermal-comp polynomial.
- `probe_outlier_check` impl @ `000c26f0` (19828) — the outlier-rejection matrix logic.
- `cmd_AUTO_APAX` impl line-by-line (27874) — exact PA-search arithmetic.

`FUN_000ddc1c` (third timeout victim) still wasn't decompiled at 300s; it appears to be a
related helper, not on the critical path. A future run at 600-900s would clear it.
