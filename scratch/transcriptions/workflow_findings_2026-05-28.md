# prtouch_v3 algorithm extraction — workflow findings (2026-05-28)

Source: multi-agent extraction + adversarial verification over the
ground-truth-annotated decomp (`evidence/2026-05-28_ghidra_prtouch_v3_so_*_annotated/`).
Run `wf_21d6d647-19d`; raw harvested payloads in `scratch/apax_harvest.json`
(596 payloads → 17 extractions + 15 verifications, deduped). The verifier
caught **6 major errors** in the first-pass extractions; the *corrected*
algorithms below reflect the verifier's findings where they conflict with the
extraction. Confidence tags: CONFIRMED = both agents agree + line-cited;
INFERRED = structure confirmed, exact constant/semantic not byte-verified.

---

## 1. cmd_AUTO_APAX (FUN_0011a248, 27,874 lines) — dynamic Pressure Advance

**Search is a BISECTION, not a linear sweep.**
- `RUN_TYPE` (CONFIRMED, embedded help string): 0=stop, 1=run E-only before
  print, 2=run XYZE before print, 3=adjust during printing. Dispatch via
  EQ comparisons (L1308/2640/5172/5262).
- `CUT_CONT` (RESOLVED — transcribed 2026-05-29): `self.run_cont = gcmd.get_int(
  'CUT_CONT', default=self.run_cont)` (read L932, store L1214). It is a **scalar int =
  the number of extrusion/measurement passes**, consumed as `range(self.run_cont)`
  (L18913→L18955, py 556) whose loop body does extruder-script + `M82` + `wait_moves`
  + `delay_s` per pass; also `range(ceil(run_cont/k))` (L14060/14096); reported as
  `run_cnt=%d` (L9301/L27035). **CORRECTION:** earlier text below called `run_cont` a
  list (`down_cnt = len(run_cont)-1`, L27054) — misread; that `len-1`/`sorted` is on the
  separate up/down candidate-PA lists (`local_110`/`local_128`), not `run_cont`.
- Baseline capture (CONFIRMED): `self.sys_pavl = extruder.extruder_stepper.pressure_advance`
  (L3748); `self.sys_limt` snapshots max_accel / requested_accel_to_decel /
  max_velocity / square_corner_velocity (L4042/4197/4284/4435) for restore.
- Heat guard (CONFIRMED): for RUN_TYPE>=1, if `NOZ_TEMP < extruder.heater.min_extrude_temp`
  take the heat-wait branch (L2545).
- **Bisection midpoint (CONFIRMED ops)**: `sys_pavl = (a + b)/2 + self.oft_rest`,
  then clamp `<0 → 0` (Add L8851, TrueDivide-by-2 L8863, Add oft_rest L8887,
  RichCompare-vs-0 L8922). This is binary search between an up-bound and a
  down-bound, not `pa += step`.
- **Candidate scoring reuses the get_bst_time de-rotation** (see §3): per-element
  `round((acc/idx)*(-sin θ) + round(item-acc)*cos θ)` (L26300-26390) — the same
  atan-derived rotation used to flatten the force waveform; the residual after
  de-rotation scores each PA candidate.
- Convergence/apply (CONFIRMED): reports `run_cnt/up_cnt/up_pas` (UPAS, L26908)
  and `run_cnt/down_cnt/down_pas` (DPAS, L27178), then
  `SET_PRESSURE_ADVANCE ADVANCE=%.3f % self.sys_pavl` (L27317) and — gated by a
  flag — `configfile.set("prtouch default", "sys_pavl", value)` + `SAVE_CONFIG`
  (L27554-27647). **apax persists the tuned PA to the `[prtouch default]` config
  section.**
- Search is **upward-and-downward** (both UPAS and DPAS candidates tracked) →
  consistent with bisection, contradicting the earlier "upward only" note.

NOTE: the *3-stream* (tick, pres, espd) apax MCU-response handler is
`PrtouchApax._handle_resault` — a DIFFERENT function not in this extraction set
(see §5). The function extracted as "_handle_resault" is the Pres handler.

## 2. (verify-flagged corrections applied above)
AUTO_APAX[2/5]: monotonicity do/while loops while `a_i <= b` (exits when `a_i > b`),
NOT the inverse the first pass wrote. AUTO_APAX[5/5]: `FUN_0002e468` is a subscript
helper, NOT PyNumber_Subtract; `down_cnt` uses the list `ob_size` (len) slot.

## 3. PrtouchPres.get_bst_time (FUN_0010d360, 10,144 lines)

> **SUPERSEDED — see "Unknown #1 ... CLOSED at spec level" at the end of this file.**
> The full transcription (2026-05-28) corrected this section: it is **argmin** (not
> argmax), there is **no round()** (helper is subtract-0/identity), the "mean" term is
> the **normalized index i/N**, and **K=1.2** (pinned). The section below is the
> earlier first-pass and is kept only for history.

**NOT a tick→Z linear interpolation** (the earlier `_get_linear2`-based
characterization was WRONG). It is a force-waveform **trigger-point extractor**:
1. **Min-max feature scaling** (CONFIRMED structure; min/max INFERRED):
   `t' = (v - min(list)) / (max(list) - min(list))` over the whole channel list
   (L5258/5294/5386/5396/5405).
2. **atan de-rotation** (tilt correction): `θ = atan(dy / DEN) * K` where
   `dy = pres_data[ch][-1] - pres_data[ch][0]` (atan L5506, FUN_000abbb0 L5588,
   ×K L5633; K = DAT_0015db1c, exact value unresolved — low word 0x33333333).
   **Rotation (sin/cos CORRECTED by verifier):**
   `val = round(mean,0)*sin(-θ) + round(p,0)*cos(-θ)` (mean×sin L6016, p×cos L6041).
   The first-pass extraction had sin/cos swapped — do NOT trust mean*cos+p*sin.
3. **Sliding-window min-filter**: `pd[i] = min(pd[i : i+cal_fter[0]])` (L9134-9242).
4. **Trimmed-mean baseline**: `baseline = sum(sorted(pd)[n//3 : 2n//3]) / len(slice)`
   (n//3 L7995, 2n//3 L8090, sum L8155, /len L8209) — middle-third average.
5. **argmin pick**: `best_indx = pd.index(min(pd))`; `best_time = pres_time[ch][best_indx]`.
6. **tri_time = literal 0** (L6427/6451) — CORRECTED; the first pass wrongly read
   `pres_time[ch][-1]`.
7. Optional **gain pass** (if `cal_fter[2]`): `pd[i] = pd[i-1] + pd[i-1]*cal_fter[2]`.

`cal_fter` is the filter config: `[0]`=window size, `[2]`=gain coefficient.
This explains the host-side contact detection on the raw force stream — it is
the v3 analog of v1's `_cal_min_z`/`_check_trigger`, not a Z interpolator.

## 4. probe_outlier_check (FUN_000c26f0, 19,828 lines)

- **Detection criterion uses GLOBAL mean + std-dev** (CONFIRMED), not a 3×3
  neighbourhood: `mean = sum(errs)/len`; `var = sum((x-mean)**2)/len`;
  `spread = var**0.5` (std-dev; exponent INFERRED 0.5).
- **Limits with dead-band as a FLOOR (CORRECTED — min/max were inverted):**
  `up_lim = max(mean + err_vari*spread, +err_dead)`,
  `dn_lim = min(mean - err_vari*spread, -err_dead)`.
  So `err_dead` is a **minimum band half-width** (prevents over-flagging when
  statistical spread is tiny), NOT a cap. A cell is an outlier if its residual
  is outside `[dn_lim, up_lim]`; flagged cells recorded as `(i, j, ext[i][j])`.
- Reprobe (outlier_check[3/4]): each retained outlier re-probed up to 5× with a
  hard-coded per-retry XY-nudge matrix; outer retry gated on `self.err_trys`
  (the exact `!= 0` vs other operator was contested — treat as INFERRED).
- exten_matx (FUN_00037858): border-reflection matrix extension — port matches.

## 5. PrtouchPres._handle_resault (FUN_00045720, 2,176 lines) — PRES amplitude

This is the **`cmd_TEST_PRES_AMPLITUDE` data path**, not the apax PA backend
(no `espd` stream; only ticks+datas). Carries the pressure-amplitude diagnostic:
- Ticks → host print-time: `pres_time[ch].extend(clock_to_print_time(clock32_to_clock64(t)) for t in unzip_data(ticks, signed=False)[1])`.
- Datas appended raw: `pres_data[ch].extend(unzip_data(datas, signed=True)[1])`.
- **Per-channel amplitude (CORRECTED — was min-max, is max-min):**
  `diff = max(pres_data[ch][:-n_skip]) - min(pres_data[ch][:-n_skip])` (positive
  peak-to-peak; L1358 max, L1420 min, Subtract L1432).
- Pass count: `pres_diff_isOK_cnt[ch] += 1 if diff < test_pres_amplitude_threshold else 0`.
- Diagnostic line (lambda FUN_00045444): `CFG,0x%02X,MIN,%.4f,MAX,%.4f,DIF,%.4f,AVG,%.4f`
  where `DIF = max(data) - min(data)`, `AVG = sum(data)/len(data)`.

## 6. cmd_SET_TEMP_NOT_LINEAR (FUN_0002e788, 995 lines)

- Reads `a,b,c` floats + `STATE` (default 0). **Gate is `STATE == default` (Py_EQ,
  hardcoded in helper FUN_00029ee4), NOT `STATE < default`** (CORRECTED). With
  default 0: `STATE==0 → preview` (caches now_comp only), else → apply (writes
  `temp_non_linaer_a/b/c`). My port's STATE=0 preview / STATE=1 apply is consistent.
- Polynomial `offset(T) = a*T*T + b*T + c` lives in `get_temp_compensate` (delegated).
- **now_comp clamp = `max(0.0, min(0.1, now_comp))`** (lower 0 CONFIRMED; upper
  bound 0.1 INFERRED from IEEE low-word 0x9999999a — could be another value
  sharing that low word). i.e. thermal Z comp may be capped at ~0.1 mm per apply.

## 7. prec_get_zeor_z (FUN_000854f8, 4,235 lines) — precise G28 Z

- `if not self.enable_accu_g28: return None` (CONFIRMED).
- Outer loop `for try_idx in range(self.accu_g28_retry_times)`; inner
  `for _ in range(param_2)` SAMPLES=1 PROBEs (each via a 3-substep do-loop +
  gcode_move). Nested, runs filter+converge **inside** each inner sample, not
  after collecting all.
- **Outlier filter (CORRECTED):** `valid = [x for x in deltas if x < self.max_chps]`
  (raw delta `< max_chps`, where `max_chps` = config `prth_max_chps`, default 8;
  Py_LT L2321). The appended value is `x+1` (FUN_0002a030), NOT `round(x,1)`.
- `bst_zps = [pro_results[v] for v in valid]`.
- **Central value:** `median(bst_zps)` if `len>=3`; `mean(bst_zps)` if `0<len<3`;
  `mean(pro_results)` if `len==0`.
- **Convergence:** `abs(bst_z) <= self.g28_prec` (Py_LE), NOT a spread test.
- Exhaustion: `try_idx >= int(self.accu_g28_retry_times)` → raise G28_Z_DETECTION_TIMEOUT.

## 8. bed_mesh_fall_comp_axis (FUN_00054250, 964 lines)

**NOT a 3×3 axis grid** (CORRECTED — verifier independently grep-confirmed zero
floor/reshape/rotate/quantize). Real signature:
`def bed_mesh_fall_comp_axis(self, matrix, comp_value)` (from caller FUN_00055aa8).
- `z_matrix = np.array(matrix, dtype=np.float64)` (the SEPARATE `matrix` arg, not
  the comp vector).
- `shape` must be a 2-element list/tuple (`M, N`); errors otherwise.
- Applies a **per-column addend** derived from a fit of `comp_value`:
  `z_matrix[:, j] += fit(comp_value)[j]`. The 9 config values
  (`bed_mesh_fall_comp_axis: ...` 9 floats) are `comp_value`, fit per-column —
  NOT a 3×3 quantised grid as my port implements.

## 9. bed_mesh_fall_comp_diagonal (FUN_000516f0, 1,564 lines)

CONFIRMED (verifier: confirmed/high, only a logging-message-count nit). The
diagonal rotation-and-band-add my port implements matches the decomp shape.

---

## Port-divergence summary (Creality vs mainline_klipper port)

| Feature | Creality (verified) | My port | Status |
|---|---|---|---|
| apax search | bisection `(a+b)/2`, up+down candidates, persist to `[prtouch default]` | linear sweep `pa+=step`, peak-vs-steady score | divergent — documented in `load_cell_pa_tune.py` NOTE, bench-validate |
| apax score | de-rotation residual (get_bst_time pipeline) | 95th-pct vs median | divergent — documented |
| PRES amplitude | `max-min` peak-to-peak + threshold-pass count | `max-min` percentile in `_score` | minor (sign confirmed) |
| **fall_comp_axis** | per-column `z[:,j] += fit(comp_value)[j]`, comp resized to N | ~~3×3 quantised grid~~ → **per-column resize-to-N** | **FIXED 2026-05-28** (`bed_mesh_fall_comp.py`) |
| **fall_comp_diagonal** | rot90(k=1/CCW) + per-column resize-to-N on rotated, rot90(k=-1/CW) back | ~~(i+j)%n modulo band~~ → **rot90 + per-column resize** | **FIXED 2026-05-28; rotate-back direction RESOLVED static 2026-05-31 (mig 0012) — CCW-fwd/CW-back; caught+fixed a reversed-vector port bug. §5m** |
| outlier criterion | global mean±(err_vari·std), dead-band FLOOR | 3×3 neighbourhood, fixed threshold | divergent — documented in `load_cell_outlier_check.py` NOTE |
| thermal now_comp | clamp `[0, ~0.1]` | clamp `≥0` + floor, no upper cap | minor (0.1 cap INFERRED) |
| precise G28 | `abs(median Z) <= g28_prec`; `delta<max_chps` outlier filter | spread `<= okthr`, no max_chps filter | divergent — documented in `load_cell_g28_precise.py` NOTE |
| STATE gate | `STATE==0 → preview` | `STATE==0 → preview` | matches |

## cmd_BED_MESH_CALIBRATE orchestration sequence (FUN_000ddc1c, 32,592 lines)

Recovered by call-site grep on the annotated decomp (the multi-agent extraction
of this fn failed — agents couldn't summarize 5.5k-line blind chunks — so this is
the solo line-ordered call graph; deep-nested-branch order may differ slightly).
Real method calls are attribute lookups (`__Pyx_GetAttrStr(self, "name")`), not
direct `FUN_` calls — only the nested-local closures call directly.

| line | step |
|---|---|
| L6613  | `self.isCalibrateFlg = True` (begin) |
| L8079  | `bed_mesh.set_mesh(...)` (clear/init) |
| L11489 | `get_regional_cal_data(...)` (nested local — regional-area filter) |
| L13010 | `self.high_low_temp_leveling` branch (two-temp logic; `chamber_temp`/`start_print_temp`) |
| L14692, L16719 | `probe_abnormal_retry(...)` (nested local — bad-point reprobe during grid) |
| L18608 | `self.probe_outlier_check(...)` (mesh outlier detect + reprobe) |
| L18990 | `[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s` log |
| L19483/19657/19795 | `build_mesh` / `set_mesh` (matrix assembled) |
| L20099 | `[BED_MESH_FALL_COMP] use comp mesh !!!` |
| L20187 | `self.bed_mesh_fall_comp_diagonal(matrix)` |
| L20304 | `self.bed_mesh_fall_comp_axis(matrix, comp_value)` |
| L25603 | `self.isCalibrateFlg` (end of cal region) |
| L29686 | `self.get_z_now_comp()` (thermal Z offset) |
| L29798 | `self.prec_get_zeor_z(...)` (precise final Z) |

**Order that matters for the mainline integration:** `probe_outlier_check` (L18608)
runs BEFORE `bed_mesh_fall_comp_*` (L20187/20304), and fall-comp runs on the built
matrix before the final mesh install. My port preserves this: `load_cell_outlier_check`
wraps `bmc.probe_finalize` (fires when the matrix is built) and `bed_mesh_fall_comp`
wraps `BedMesh.set_mesh` (fires at install, i.e. after probe_finalize) — so
outlier → fall-comp ordering is correct. **diagonal runs before axis** — my port
applies them in that order too.

---

## Unknown #1 — get_bst_time — CLOSED at spec level (2026-05-28, full transcription of FUN_0010d360)

Transcribed the exact algorithm structure (correcting three earlier errors):
```
dy = pres_data[ch][-1] - pres_data[ch][0]            # raw endpoints (L5577)
theta = atan( dy / DEN ) * K                         # K=1.2 (PINNED); DEN=DAT_0015db14 (divide via FUN_000abbb0)
for i, p in enumerate(pres_data[ch]):                # L5886 loop, N = len
    rot[i] = (i/N)*sin(-theta) + p*cos(-theta)       # NO round(); f=FUN_0002a26c is subtract-0 = identity
pres_data[ch] = rot                                  # in-place replace (L6162)
best_indx = rot.index( min(rot) )                    # ARGMIN (DAT_0015cc1c=min), L6208/6253/6269
```
Corrections to the first-pass extraction: it is **argmin** (not argmax); there is
**no round()** (the helper is subtract-0/identity); the "mean" term is the
**normalized index i/N**; K is **1.2** (file-scan {−0.6,1.2}; +1.2 fits, −0.6 ruled out).

**Output chain runtime-validated** (380 probes): `bst_zoft = bst_pose − tri_pose`,
`z_compensation = bst_zoft` (100%), mesh stores `tri_pose`, `tri_time = 0` (204/204).

**Byte-exact numeric reproduction DEFERRED (not achievable from captured data):** feeding
the formula the logged SRC/FTR waveforms gives ~2/380, because `get_bst_time` does
multi-stage **in-place mutation of pres_data** across its 10K lines — the rotation reads
an unlogged intermediate state, not the SRC/FTR snapshots. Full numeric closure would
require transcribing the entire 10,144-line pres_data pipeline; deemed not worth it
(the mainline port triggers on the MCU via trigger_analog, doesn't use get_bst_time).
Status: algorithm SPEC complete + corrected; output chain validated; numeric repro deferred.

## Unknown #2 — PrtouchApax._handle_resault — RESOLVED (decompiled 2026-05-28)

**How recovered:** the method wasn't in the bulk decompile set because Cython reaches
it through a relocated `PyMethodDef`, not a string xref. Walked the method table from
module-init `FUN_0001ed38` (L1921 → `&DAT_001559f4` paired with the recovered name
string `PrtouchApax._handle_resault`). `DecompileMethodDefs.java 1559f4` read the
`ml_meth` pointer at struct+4 → **`__pyx_pw` wrapper `FUN_00041f84`** (arg unpack: 2
args, source def `prtouch_v3_wrapper.py:0x1a9`=L425), which tail-calls the **`__pyx_pf`
impl at computed address `0x0003ac20`**. Decompiled that with `DecompileFuncAddr.java
… 2 3ac20` (189 KB / 5595 lines), then annotated with the thunk + strtab maps.
Evidence: `evidence/2026-05-28_handle_resault{,_impl,_impl_annotated}/`.

**MCU side (ground truth from the nozzle-MCU data dictionary,
`evidence/2026-05-28_noz_mcu_F008.dict.json`):**
`resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s`
→ 3 parallel packed streams per channel: ticks, datas (load-cell pressure), espds
(extruder speeds). (`start_prtouch_apax … cfg_regs=%c acq_tick=%u` starts it.)

**Confirmed body** (line cites into the annotated impl `FUN_0003ac20@0003ac20.c`):
```python
def _handle_resault(self, params):                 # py def L425
    ch    = params['ch']
    times = self.unzip_data(params['ticks'])        # L139  (unzip_data x3)
    datas = self.unzip_data(params['datas'])        # L423
    espds = self.unzip_data(params['espds'])        # L642
    # MCU 32-bit tick -> 64-bit -> host print-time seconds  (py L427)
    times = [self.mcu.clock_to_print_time(
                 self.mcu.clock32_to_clock64(t)) for t in times]   # L887/907/924/944/951
    self.apax_time[ch].extend(times)                # L1519-1558  (per-channel; py L448)
    self.apax_data[ch].extend(datas)                # L1614-1653
    self.apax_espd[ch].extend(espds)                # L1709-1748
    # + per_step_mm (L3169) e-speed steps->mm; optional APAX_CH%d_CHART debug rows
    #   "%.3f\t%d\t%.6f\n" -> dbg_file; chk_info(...) validation/err accounting (x19)
```

**Role:** pure **stream-ingestion / accumulation** handler — it unzips, time-converts,
and buffers the 3 streams *per channel*. The pressure-advance objective + bisection
search that consume `apax_time/apax_data/apax_espd` live in `cmd_AUTO_APAX`
(`FUN_0011a248`), not here. CONFIRMED matches the decompiled `PrtouchPres._handle_resault`
pattern (the 2-stream `resault_prtouch_pres` equivalent). Stream content is raw MCU
data; no lossy math here, so unlike #1 (`get_bst_time`) this closes cleanly.

## Unknown #5a — get_regional_cal_data — RESOLVED (transcribed 2026-05-28)

Nested local of `cmd_BED_MESH_CALIBRATE`, impl **`FUN_000570c0`** (5895 lines,
already in `…_fully_annotated/`). **Regional (model-bounded) mesh calibration:** opens
the active print's gcode file (`GCODE_FILE` param; `sdcard_dirname`+`join`+`open` via
`__enter__/__exit__`, `readline`), and for each header line tests
`line.startswith("; MINX =")` (and `MINY/MAXX/MAXY`), then `line.removeprefix("; MINX =")`
→ `float` to recover the **slicer's model XY bounding box** (L740–1362). It clamps that
box to the configured `bed_mesh.mesh_min/mesh_max` (L618/663/1592/1740), recomputes the
probe-point grid (`floor`, `get_probed_matrix`, L2784/3562), and **re-issues
`BED_MESH_CALIBRATE` restricted to the region** — building a `(True,
"BED_MESH_CALIBRATE", region)` invocation (L4029–4035), gated by `check_reise`
(L3992). On extraction failure / degenerate full-bed box it raises
`PR_ERR_CODE_REGION_G29` (L4004/4013). Log: `[MINX, MINY, MAXX, MAXY] = [%.2f …]`
(L5621). Tied to config `regional_prtouch_switch` / `regional_prtouch_percentage` /
`need_steady_regional`. **Purpose:** probe only where the model prints → faster
calibration. **No mainline port** — an added Creality feature we did not adopt
(documented, not ported).

## Unknown #5b — cmd_NOZZLE_CLEAR — RESOLVED (transcribed 2026-05-28)

PyMethodDef `0x155c74` → `pw` `FUN_00072fa0` (2 args self+gcmd, def
`prtouch_v3_wrapper.py:0x621`=L1569) → direct-call impl **`FUN_00065888`** (10510
lines, already annotated). **Nozzle/probe-tip cleaning routine:**
- Reads gcode args `HOT_MIN_TEMP`/`HOT_MAX_TEMP` (`get_float`, L181–574); requires
  homed XYZ else `PR_ERR_CODE_NEED_RESET_XYZ` (L2255/2263).
- Heats via `M104 S%d`/`M109 S%d` (L5887); manages part + aux fans
  (`M106 [P2] S{0,127,255}`); boosts accel `SET_VELOCITY_LIMIT ACCEL=5000
  ACCEL_TO_DECEL=30000` then `RESTORE_LIMITS` (backed up in `bak_acc`).
- Runs `clr_cnt` brushing passes at **`random.uniform(...)`-jittered positions**
  (L1339–1381) — spreads brush wear — delegating the physical motion to a
  **`BOX_NOZZLE_CLEAN` gcode macro** (L4159).
- Integrates probing (`PROBE`/`run_probe`, `tri_hold`) and mesh
  (`BED_MESH_PROFILE LOAD`, `BED_MESH_CLEAR`).

**Port comparison (`load_cell_nozzle_clean.py`):** matches on the heat bracket
(HOT_MIN/MAX gcode args), M104/M109, requires-homing, and a probe-for-ref-Z step.
**Divergences (documented in the port NOTE):** (1) port uses a *deterministic
serpentine* drag pattern vs firmware's `random.uniform` jitter; (2) port inlines
`toolhead.manual_move` motion vs firmware's `BOX_NOZZLE_CLEAN` macro delegation;
(3) port doesn't boost accel. All cosmetic/behavioral, not correctness — both clean
the tip before probing.

## Unknown #5c — high_low_temp_leveling — port model REFUTED (2026-05-28)

The mainline port `high_low_temp_leveling.py` was built on the model "run
BED_MESH_CALIBRATE at two bed temperatures (cold + hot), capture both matrices, fold
the per-cell delta into the active mesh." **The decomp does not support this.**

Ground truth: `high_low_temp_leveling` is referenced in only two places — the cdef
attribute-declaration helper `FUN_00019410` and exactly ONE consumer,
`cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), where it is read once as a boolean at
**decomp L13010 / py source L1857**. Crucially, `cmd_BED_MESH_CALIBRATE` contains:
- **NO bed-temp-setting** — zero `M190`/`M140`/`SET_HEATER`/`TEMPERATURE_WAIT` gcode
  and zero `heater.set_temp`/`set_temperature` calls; and
- **NO second mesh pass**.
It only *reads* `heater_bed.target_temp` (3×, tied to the log string
`[BED_MESH_FALL_COMP] self.heater_bed.target_temp is %s`) to feed the **fall_comp
gate**. So the real feature branches on the *current* bed target temperature
(high vs low) inside a single calibration — it never heats to two temps or re-meshes.

**Consequence:** the port's two-temperature double-mesh is a fabricated reconstruction.
Flagged prominently in the module header as HYPOTHESIS-grade / not-Creality-faithful.

**Deeper transcription (2026-05-28, "figure it out" pass) — what it actually is:**
- **Config ground truth:** `high_low_temp_leveling` is a boolean key, **default True**,
  and set `True` on the active K2 Plus profile
  (`rootfs/.../config/F008_CR0CN240319C13/printer.cfg:350`, also `GS_03_…`). It sits in
  the **thermal/region-leveling config cluster** — immediately above
  `bed_mesh_fall_comp_diagonal/axis` and beside `regional_prtouch_switch/_percentage`,
  `need_steady_regional`, `elevated_chamber_temp`. Not near any temperature setpoint.
- **Decomp ground truth:** the L13010 read is followed by `__Pyx_PyObject_IsTrue`
  (L13048); the conditional spans **py source lines 1857→1864→1866** (a ~10-line
  `if/else` that balloons to ~700 decompiled lines of refcount/exception cleanup). The
  branch's real operations are **mesh Y-bounds (`start_y`/`end_y`, py 1864)** and a
  **modulo `x % CONST`** (py 1866 — `FUN_0002d5b4` is a `PyNumber_Remainder`/small-int
  `%` helper; the `CONST` is a non-string PyLong I could not resolve statically). The
  `gcode_move`/`speed` accesses are function-wide, NOT part of this branch.
- **Verdict:** `high_low_temp_leveling` is a **single-pass probe-region/leveling MODE
  flag** evaluated in cmd_BED_MESH_CALIBRATE's grid-setup — most consistent with
  selecting probe rows/region (the modulo + start_y/end_y) for the temperature-aware
  leveling path, alongside the `regional_*` switches it's configured with. It is
  **definitively not** a two-temperature double-mesh (no temp-set, no 2nd pass).
- **Residual (HYPOTHESIS):** the exact True-vs-False difference (does True restrict the
  Y-band? change probe-row parity? widen the region?) is at the edge of reliable static
  transcription. Clean closure = a **bench A/B**: toggle `high_low_temp_leveling`, run
  `BED_MESH_CALIBRATE`, and diff the probed point set/order in klippy.log.

This is the golden rule working twice: a single-source (my own port's) model refuted by
the binary, then the binary + shipped config used to bound the real feature.

**BENCH A/B (2026-05-28, read-only) — flag is INERT in a cold standalone cal.**
Ran `BED_MESH_CALIBRATE` cold twice on the live K2 Plus: Run A with
`high_low_temp_leveling:True` (18:31–18:35), then flipped line 351 → `False`,
`FIRMWARE_RESTART` (verified False + Klipper healthy read-only), Run B (18:50–18:54).
Captured both from `klippy.log` (`scratch/_logs/highlow_run{A_true,B_false}.txt`).
Result — **no observable difference**:
- Probe grid IDENTICAL (81 points, same coords); probe ORDER identical (center-out spiral).
- `z_compensation` statistically identical: mean 0.01863 (True) vs 0.01817 (False) =
  Δ0.46 µm; per-point direction balanced (B>A at 29, A>B at 32 pts) → run-to-run noise.
- Cal structure identical (`PROBE_STEP_INFO`/`PRES_BEST`/`STEP_TIME` sequence); neither
  run logs any `high_low`/`region`/`MINX` marker.
- Only diffs = which point got a nudged abnormal re-probe (A near (5,5), B near (5,260))
  and per-point comp values — both vary run-to-run regardless of the flag.
Conclusion: the decomp branch (start_y/end_y + modulo, py 1857) is **gated on a
condition not met by a cold standalone cal** — most likely bed/chamber at *print* temp
and/or `regional_prtouch_switch` enabled (commented out in this config). For normal cold
meshing the flag does nothing. **Port consequence:** `high_low_temp_leveling.py` (already
refuted as two-temp) can be dropped/left-disabled with zero behavioral loss in the common
case. Remaining open (low priority): a *heated* A/B (bed ~60 °C) and/or `regional`-enabled
A/B to find the condition under which the branch actually diverges.

**HEATED A/B (2026-05-28, read-only) — flag STILL inert at high bed temp.**
Ran two more cals with the bed hot: Run C = ~100 °C + `False` (19:13–16), Run D = 110 °C
+ `True` (19:26–30; config verified True, bed 109 °C before probing). Captures
`scratch/_logs/highlow_run{C_false,D_true}_hot.txt`. Compared rigorously (pure 81-grid
points, nudged re-probes excluded):
- Probe **grid set IDENTICAL**; probe **ORDER IDENTICAL** (C vs D) — same as the cold
  pair. (An apparent "order differs at #37" was an artifact of nudged re-probes shifting
  list indices; pure-grid order is identical.)
- `z_compensation`: C mean 0.01895, D mean 0.02077 (+1.7 µm) — BUT confounded by the
  10 °C bed delta (D=110 vs C≈100) and, critically, the True−False delta shows **no
  spatial/region clustering** (per-Y-row deltas scattered, 39 pts up / 27 down). That's a
  uniform thermal shift + noise, not a region-selection signal.
Verdict: **high_low_temp_leveling has NO detectable effect on standalone
BED_MESH_CALIBRATE, cold OR hot (≤110 °C)** — never changes probed points, order, or
region. Its decomp branch (start_y/end_y + modulo) does not manifest in standalone
calibration; the only untested gate is `regional_prtouch_switch:True` (commented out).
**Port consequence (now confirmed cold+hot):** `high_low_temp_leveling.py` is safely
droppable/disabled, zero behavioral loss in normal use. Full A/B matrix
(A cold-True, B cold-False, C hot-False, D hot-True) in `scratch/_logs/highlow_*.txt`.

**BUILT THE REAL FEATURE (2026-05-28).** Decomp branch read (L13085-13260): when the
flag is **False** the code builds an args tuple with `start_y`/`end_y` at indices 3/4
and **calls a mesh routine** (`__Pyx_PyObject_Call`, DAT_0015cc04); when **True** it
skips that call → so `high_low_temp_leveling` is the **enable gate** for the region-aware
(`regional_prtouch`) path (INFERRED; the bench-inert result fits — standalone there's no
region, so both collapse to the full grid). Acted on it: mainline's `bed_mesh`
**already implements** the regional math natively (`set_adaptive_mesh()`:
region+margin+clamp-to-bounds+ratio-scaled probe count — identical to Creality's
`get_regional_cal_data`; only input source differs, exclude_object vs `; MINX/MAXX`
gcode headers). So built `mainline_klipper/klippy/extras/regional_bed_mesh.py` — a thin
shim: parse the `; MINX/MAXX` headers, compute the region, re-dispatch stock
`BED_MESH_CALIBRATE MESH_MIN/MESH_MAX/PROBE_COUNT` (reuses upstream's tested calibrate;
cmd `REGIONAL_BED_MESH_CALIBRATE`; gated by `regional_prtouch_switch`+`high_low_temp_leveling`).
Rewrote `high_low_temp_leveling.py` from the refuted two-temp fiction into a documented
no-op shim pointing at regional_bed_mesh. Both compile; all port .py compile.
**Validation PENDING:** a print-context run (sliced model with `; MINX/MAXX` headers,
PRINT_START → REGIONAL_BED_MESH_CALIBRATE) — region-restriction does nothing without a
model to restrict to. Region math = faithful; high_low gating role = INFERRED.

**PRINT-CONTEXT VALIDATED 2026-05-28 (read-only live print of a small off-center model):**
firmware logged `[GCODE_FILE][MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53],
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4, PB_CNT=3` and probed the 2×2 standard
grid points 217.5/260 × 132.5/175. **Decoded the exact algorithm + CAUGHT A PORT BUG:**
Creality SNAPS the model box to enclosing grid INDICES (SX=floor((MINX-mesh_min)/spacing),
EX=ceil(...), clamp [0,N-1]; grid coord = mesh_min + i*spacing) and probes that subset of
the configured grid — it does NOT build a fresh grid (which is what mainline `ADAPTIVE=1`
and my first port version did). Rewrote regional_bed_mesh.py to grid-snap; self-test
reproduces `[5,3,6,4]` + exact coords. Forced divergence: mainline BED_MESH_CALIBRATE
needs PROBE_COUNT≥3 so the 2×2 → 3×3. Capture: scratch/_logs/klippy_tail_E.txt.
ALSO observed (not part of the ported region-select; HYPOTHESIS = bed-plane anchoring):
the print-leveling does a repeated center Z-reference (175,175), a back strip
(155-161,355), and a front-left L-sweep (Y=5 row + X=5 col incl. the (5,5) corner) around
the regional patch. **GATE ROLE NOT YET VALIDATED:** this print had high_low=True AND
`regional_prtouch_switch` default-True, so the observed regional restriction does NOT
isolate high_low as the cause — `regional_prtouch_switch` (or the AND of both) could be
the actual driver. The gate claim remains INFERRED (decomp only). **Decisive test
(pending):** run a print with `high_low_temp_leveling:False` (switch left default-True);
if the mesh STILL restricts to the model → high_low is NOT the regional gate; if it
reverts to a full-bed mesh → it IS.

**GATE TEST DONE — DISPROVEN (Run F, 2026-05-28, read-only).** Flipped
`high_low_temp_leveling:False` (verified at line 351), `regional_prtouch_switch` left
default-True, FIRMWARE_RESTART, printed the same model. The mesh **still
regional-restricted identically** — log: `[MINX..MAXY]=[222.88,135.03,240.38,152.53],
[START_X,START_Y,END_X,END_Y]=[5,3,6,4], RE_CNT=4` (byte-identical to the True run).
Capture `scratch/_logs/highlow_runF_false_print.txt`. CONCLUSION: **`high_low_temp_leveling`
does NOT gate regional meshing** — `regional_prtouch_switch` (default True) is the driver.
Combined with the standalone-inert result, high_low has **no observable effect on bed
meshing in ANY tested condition** (standalone cold/hot, or print True/False); its real
role was left **UNDETERMINED** (its decomp branch affects something not visible in the mesh).
**Port corrected:** `regional_bed_mesh.py` now gates on `regional_prtouch_switch` only;
`high_low_temp_leveling.py` shim + configs updated to stop calling it a gate.

### §5d — high_low_temp_leveling — branch read (2026-05-29). **VERDICT DOWNGRADED by §5e (2026-05-31): see below.**

> **SUPERSEDED HEADLINE (2026-05-31).** The *branch read* in this section is correct
> and retained. What is **withdrawn** is the verdict that this is a *live* probe-order
> toggle that "explains the bench." §5e shows (a) the bench DID capture probe order and
> it was an identical concentric **spiral** True/False at cold AND hot — not a serpentine
> in either case — and (b) the function contains **no reorder** that could turn the
> branch's serpentine into the observed spiral. So the branch's effect was **never
> manifested in any capture**; role is **UNOBSERVED (HYPOTHESIS)**, not RESOLVED. Read
> §5d as "what the code constructs," then §5e for "what actually reaches the hardware."

Branch DETERMINED by reading both arms of `if (iVar3 == 0)` (decomp L13090) in
`FUN_000ddc1c`. The branch **constructs a probe-traversal-ORDER (serpentine) over the
configured bounds — it does NOT gate leveling and does NOT change the probed point set.**

- FALSE arm (`LAB_000e29a8`, py 1864/1866) = **Y-major serpentine**: outer
  `range(start_y, end_y+1)` (L13254, callable `DAT_0015cc04`=range); per-row `row % 2`
  (`FUN_0002d5b4(…,2)`, L13406) → forward `range(start_x, end_x+1)` (L13831) on even rows,
  reversed `range(end_x, start_x-1, -1)` (step `DAT_0015d11c`=PyLong(-1), L13642) on odd.
- TRUE arm (L14975-15643): reads `self.heater_bed.target_temp` (`DAT_0015e91c`→
  `DAT_0015dc84`, L14975/15018), then `PyObject_RichCompare(target_temp, DAT_0015dbe0, 0)`
  — op 0 = `Py_LT`; `DAT_0015dbe0 = PyLong_FromLong(0x50)` = **80** (`FUN_0001e2cc:161`).
  So the test is `target_temp < 80`. **If false (bed ≥ 80 °C): `goto LAB_000e29a8`
  (L15141)** = runs the identical Y-major code. Only `target_temp < 80` runs the
  **X-major serpentine** (axes transposed; inner Y direction by `col % 2`).
- `%2` is a direction-parity test, NOT an N>1 stride (effective stride 1). Both arms span
  the same inclusive `start_x..end_x`/`start_y..end_y`.

**Reconciles the entire bench saga:** a serpentine and its transpose visit the same (x,y)
set, so the 81-pt grid and the regional snap (which depend on the point *set*, not order)
are invariant; and on hot-bed legs (target ≥ 80) the TRUE path *is* the FALSE code. That
is why standalone cold/hot and print True/False all looked identical — the only thing the
flag can change is probe *order/orientation*, which our point-set/grid comparisons could
never reveal. **Corrects two bounding-stage reads:** the `heater_bed.target_temp` access
is the high_low TRUE-arm sub-guard (not merely the fall_comp gate), and the py-1866 modulo
is `%2` direction-parity (not a "probe-region selector"). Triangulated: agent transcription
+ independent re-grep of L13090/15059/15141 + module-init `=80`. Deliverable §10 item 7.
**Port note:** the `high_low_temp_leveling.py` no-op shim is correct for mesh *results*
(point set unchanged); it should document that it omits the real effect (probe order),
which can matter only via thermal-drift-during-probe. A definitive bench confirmation
would capture `heater_bed.target_temp` at calibrate time (klippy.log) on a flag=True run
to verify the `<80` vs `≥80` branch taken — order-only, never point selection.

### §5e — high_low_temp_leveling — VERDICT DOWNGRADED to UNOBSERVED/HYPOTHESIS (2026-05-31)

Effort branch `re/highlow-order-reconcile`. Two independent facts retire §5d's "live
order toggle / explains the bench" verdict. The §5d **branch read stands**; only the
implication that it reaches the hardware is withdrawn.

**Fact 1 — the bench already captured ORDER, and it did not change.** §5b/§5c record the
per-probe order for every True/False pairing: A(cold,True) vs B(cold,False) and
C(hot,False) vs D(hot,True) were all "probe ORDER identical (center-out **spiral**)"
(this doc L380, L400-402). Re-pulled from the raw logs 2026-05-31: `klippy_tail_E.txt`
(flag True) traces an 87-point **concentric spiral** — up the `X=90` column
(`90,132.5→90,302.5`), across the top row (`132.5,302.5→302.5,302.5`), down the right
column, across the bottom, up the far-left column — i.e. expanding rings, **not** a
corner-start serpentine. §5d predicts that at **cold** bed (`<80`) True should be
**X-major** and False **Y-major** (visibly different). The bench (A cold-True vs B
cold-False) saw **identical spiral**. That prediction is directly falsified by data we
already had. §5d's premise "order is the only thing it can change, which our comparisons
could never reveal" is **self-contradicted** by L380/L400 in this same document.

**Fact 2 — there is no reorder to hide a serpentine.** Static grep over the full 32,592-
line `FUN_000ddc1c` (`evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/RETRY_FUN_000ddc1c@000ddc1c.c`)
for `sort|Sort|reverse|spiral|hypot|sqrt|distance|argmin|nearest|PyList_Sort` → **zero
matches**. The serpentine arms (`range(start_y,end_y+1)` × `range(start_x,end_x+1)` with
`row%2` reversal, L13254/13406/13642/13831) produce a **boustrophedon**; a boustrophedon
cannot enumerate as concentric rings, and there is no sort to convert one to the other.
Separately, the primary probed list `self.probe_points` is read at **L9267**
(`__Pyx_GetAttrStr(self,"probe_points")`) — **before** the high_low branch at L13010 —
so the probed order is generated upstream/elsewhere, not by this branch.

**Conclusion.** This rules OUT the earlier "reading (1): branch reached, output re-sorted
to spiral" (no sort exists). It leaves **reading (2): the high_low serpentine is not the
probed order in any capture** — either the branch is unreached in these runs, or it
builds a secondary structure (regional/auxiliary) that never becomes the probe sequence.
Net: `high_low_temp_leveling`'s real runtime effect is **UNOBSERVED in all 5 captures**
(point set, z-values, AND physical probe order all flag-invariant; order is a spiral
regardless). Status reverts **RESOLVED → HYPOTHESIS**.

**Residuals (open):** (i) the identity of the spiral generator that feeds `probe_points`
(a dedicated Creality concentric-ring generator, or a helper called by FUN_000ddc1c —
note the no-reorder result is for FUN_000ddc1c's own body; a *called* helper could
reorder, but it would reorder the default list too, so it does not rescue §5d). (ii) the
outer guard that decides whether the serpentine block at L13010 is entered at all (is it
regional-only?). Both are static questions answerable from the binary, not the bench.
**The bench cannot add anything here** — order was already captured True/False at cold
and hot. Deliverable §10 item 7 + `high_low_temp_leveling.py` header downgraded to match.
Understanding-ledger migration: `understanding/migrations/0004_*`.

### §5f — high_low residuals investigated; probe order == list order (2026-05-31, migration 0005)

Effort branch `re/highlow-residuals`. Chasing §5e's two residuals via the **readable shipped
Python** (not the decomp) settled the mechanism question and added a third evidence line for the
0004 verdict (which is **unchanged**):

- **Probe order == list order (FACT).** `ProbePointsHelper._move_next`
  (`rootfs/usr/share/klipper/klippy/extras/probe.py:439-456`) probes
  `self.probe_points[len(self.results)]` strictly in sequence — no reorder in the helper — and
  the same helper emits the `"probe at %.3f,%.3f is z=…"` lines (probe.py:150-153). So the
  observed concentric spiral **is** exactly the order `cmd_BED_MESH_CALIBRATE` hands the helper.
  This **closes §5e's "is the order normalized downstream?" caveat**: it is not — the passed list
  order is probed verbatim.
- **Shipped Python yields a serpentine, not a spiral (FACT).** `bed_mesh._generate_points`
  (`bed_mesh.py:404-421`) is a Y-major serpentine (`for i in y_cnt / for j in x_cnt`, row reversed
  on `i%2`) — the **same shape** the high_low FALSE arm builds. Its only other reorder
  (`bed_mesh.py:423-439`, `is_reversed`) is faulty-region handling gated on `self.faulty_regions`,
  skipped in a normal cal, and still serpentine. So `bed_mesh.py`/`probe.py` never produce a spiral.
- **⇒ the spiral is imposed inside the `.so`** (in `cmd_BED_MESH_CALIBRATE` or a helper it calls),
  **inline and un-strtab-named** (the strtab has exactly one `probe_points` and no
  spiral/ring/generate identifier). This is the third independent line — after bench order-
  invariance (§5e) and the no-reorder grep (§5e) — that high_low's serpentine orientation never
  reaches the probe order. **Residual A narrowed** (in-`.so` inline reorder; exact site unpinned).

**Deliberately NOT guessed** (the §5d over-claim lesson): the exact inline spiral site in the
`.so`, and **Residual B** (the guard gating the L13010 serpentine block — goto/loop-nested,
needs a structured re-decompile). Both stay OPEN; neither is on a critical path. Deliverable §10
item 7 carries the matching "REFINED 2026-05-31 (0005)" note.

### §5g — Residual B CLOSED via structured CFG analysis (2026-05-31, migration 0006)

Effort branch `re/highlow-residual-B`. Rather than a bigger decompile (which can't de-goto
irreducible control flow), I ran a **listing-level dominator + reverse-reachability** analysis —
`ghidra_scripts/GuardOfBlock.java`, headless via `scripts/ghidra_headless.sh` (Ghidra 11.4.2),
report `evidence/2026-05-31_ghidra_guard/guard_FUN_000ddc1c.txt`. The rigorous test for "is this
read gated?" is **which dominators of the read have a successor that can no longer reach it** —
that separates a real guard from the textual `if`-nesting that misled §5d.

Result over all **2529 basic blocks** of `FUN_000ddc1c`:
- target = block #397 @ `000e15d4` (the `LAB_000e15d4` read of `high_low` slot `0x0015cfbc` at
  `000e15f8`); **target in loop = FALSE** (settles the earlier "goto-back = loop?" worry — it is
  a forward goto to a merge point, not a loop).
- **Not gated by `regional_prtouch_switch`:** its only dominating site (#242) is
  `GetAttrStr(self,regional_switch); subs r0,#0; bne` — a **NULL-check** (exception path), not an
  `IsTrue` truth-test. For the value to gate the read, its truth-test would have to dominate the
  read with an escaping successor; it does not ⇒ **both** truth-arms reach the read.
- **Not gated by `isCalibrateFlg`:** its dominating site (#241) is `bl 0x000265b0`
  =`__Pyx_SetAttrStr` — a **write** (`self.isCalibrateFlg = …`, the bracket-open), not a test.
- All **137** dominating conditionals are error/exception checks: ~130 escape into a regular
  Cython exception-cleanup ladder (`000ed5f4`→`000f4f18`); the rest are NULL-checks or
  `cmp a,b; b{eq,ne}` into a shared raise-handler (`000e6cfc`).

⇒ **Residual B CLOSED:** the high_low serpentine block is **reached unconditionally** on any
`BED_MESH_CALIBRATE` that doesn't raise — NOT regional-/isCalibrate-gated. Combined with
0004/0005 the verdict sharpens to **evaluated-every-calibrate-but-inert** (the serpentine it
builds never becomes the probed spiral order). Headline grade unchanged (runtime effect
HYPOTHESIS/UNOBSERVED). **Honest caveat:** a few `cmp;b{eq,ne}` guards (#272→`000e69dc`,
#344-346→`000e6cfc`) were classed as type/identity/raise checks by structure, not exhaustively
proven non-semantic — but none is a regional/isCalibrate truth-test, so none threatens the
conclusion. **Residual A** (exact in-`.so` spiral-generator site) is untouched, still narrowed.

### §5h — Residual A resolved: the spiral is a VISIT order, not a reorder (2026-05-31, migration 0007)

Effort branch `re/highlow-residual-A`. Chasing A with the Ghidra approach reframed it entirely:
**there is no list reorder.** The center-out spiral is the wrapper's own probe-grid *visit
order*. Chain of evidence (triangulated by elimination + wiring):

- **Re-verified the dependent variable (§5d rule):** standalone Run A
  (`scratch/_logs/highlow_runA_true.txt`) starts at bed center **(175,175)** and spirals
  outward — a center-out spiral, not the corner-start serpentine.
- **`probe_points` is READ 5× but WRITTEN 0× in the `.so`** (`SlotRefs.java` →
  `evidence/2026-05-31_ghidra_guard/slotrefs.txt`): the `.so` never rewrites the list, and the
  `points` slot appears only in the cdef-decl helper.
- **Raw `strings` on the `.so`:** has `run_probe`, `lookup_object`, `bed_mesh`, `bmc`,
  `probe_helper`, `get_mesh`/`set_mesh`, `bed_mesh_probe_finalize`; has **no** `start_probe`/
  `_move_next`/`update_probe_points`/`ProbePointsHelper`/`spiral`/`sort` (only `PyList_Sort`
  imported). ⇒ the wrapper bypasses `ProbePointsHelper`'s iterator and **drives `run_probe`
  itself**, so the order is its loop's, not the helper-list's.
- **Every `PyList_Sort` site is unrelated to the grid:** `cmd_AUTO_APAX` (PA candidates),
  `probe_outlier_check` (outlier cells), `get_bst_time`=`FUN_0010d360` (waveform trimmed-mean).
- **`"probe at"` is the per-point `_probe`/`run_probe`** (probe.py:150-155, *before*
  `ProbePointsHelper` at 405; Creality-modified — Chinese comment + axis_twist `z_compensation`),
  logged once per probe call with the actual `epos` XY.
- **`run_probe` is driven from a `cmd_BED_MESH_CALIBRATE` nested local:** grep over the decomp
  finds `run_probe` in `FUN_0005e430` = `probe_abnormal_retry` (deliverable §5b); `cal_bst_probe_z`
  (slot `0x0015d234`) is the per-point probe-Z nested local. The main `FUN_000ddc1c` accesses
  `bmc.probe_helper` (`probe_points`, decomp L6030) for the grid coords.
- **`bed_mesh._generate_points` is a serpentine** and `probe.py`'s helper preserves order —
  neither readable layer produces center-out.

⇒ **Residual A RESOLVED:** `cmd_BED_MESH_CALIBRATE` reads the serpentine grid and **visits it
center-out via inline index arithmetic, calling `run_probe` per point** — explaining every
negative (no sort, no list write, no helper iterator). This is consistent with high_low's
serpentine being a separate, order-irrelevant computation (0004-0006 unchanged). **Sub-residual
A′ (minor, open):** the exact center-out index formula in `FUN_000ddc1c` is not transcribed
(focused decomp read; not on a critical path). Deliverable §10 item 7 carries the matching note.

### §5i — A′ closed from the oracle: center-out concentric rings; high_low thread complete (2026-05-31, migration 0008)

Effort branch `re/highlow-residual-A-prime`. Closed A′ the §5d-safe way — read the order off the
**oracle**, not the goto-soup. Extracted the full 81-point standalone sequence
(`highlow_runA_true.txt`) and Chebyshev-classified it:

- **ring 0** = bed center **(175,175)** (1 pt) — this is also the print-leveling "center
  Z-reference" anchoring observation, now explained;
- **ring k** (k=1..4) = the **8k** points at Chebyshev distance k, each ring walked
  **clockwise** (top edge L→R → down right edge → bottom edge R→L → up left edge), rings entered
  outward; **ring 4** = bed edge (5 / 345). Counts: 1+8+16+24+32 = 81. ✓
- trailing `4.75,5.25` / `5.25,5.25` = `probe_abnormal_retry` jittered reprobes of corner (5,5).

Exact + reproducible. The decomp loop is located (probe section of `FUN_000ddc1c`, after the
`bmc.probe_helper` access @ L6031; `probe_points` read L9268; list-builds L8394/8973/9341), but
this annotation dir lacks range()/abs annotations, so the **literal Cython ring-index expression
is not cleanly readable — and is deliberately not transcribed** (the oracle is ground truth;
transcribing adds no behavior, only §5d risk). That is the genuine floor.

**high_low thread FULLY CLOSED (0001→0008):** two-temp(refuted) → undetermined →
order-toggle(over-claimed) → downgraded(unobserved) → probe-order==list-order → residual B
closed(unconditional/not gated) → residual A resolved(visit-order) → **A′ specified(center-out
rings)**. Net verdict: the high_low branch constructs a serpentine evaluated every calibrate but
**runtime-inert**; the actual probe order is this center-out ring walk, flag-independent.

**For the record — separate (non-high_low) open items:** (1) `bed_mesh_fall_comp` rotate-back
direction / per-column index — **bench-gated** (validated-pending-bench), not a static unknown;
(2) print-context "bed-plane anchoring" sweeps beyond the 81-grid — a separate untranscribed
feature (its center-Z-ref part is now explained as the ring-0 start). Neither belongs to high_low.

### §5j — bed-plane anchoring CHARACTERIZED (2026-05-31, migration 0009, new topic)

Effort branch `re/print-anchoring`. The print log has no gcode-command echoes, so I pinned it
from the ORACLE (Run F ordered sequence + per-point Z = the bed tilt) and the readable v1 ancestor.
**Run F phases, in order:**
1. **Back strip** — (≈140-146, **355**) ×3, +0.075 X, Z 0.005→0.057. Back datum / `PLATFORM_DET`-
   adjacent — **HYPOTHESIS** (not isolated; precedes the [GCODE_FILE] regional marker by ~1 min).
2. **Center Z-datum** — (175,175) **×6**, Z 0.0025→-0.019 (drifts down): early center Z reference.
   **Likely `prec_get_zeor_z`** (retry-loop shape) but **HYPOTHESIS** — a `prec_get_zeor_z` call
   also appears *last* in the static orchestration (RE-Masters Ch.10, L29798), so this early one
   may be the G28-Z home. Same point as migration 0008's ring-0 start.
3. **Regional patch** — (217.5/260 × 132.5/175) + 2 jittered reprobes = `get_regional_cal_data`
   (after the `[GCODE_FILE][MINX..]=[5,3,6,4]` lambda log).
4. **Front-left L** — front edge (Y=5: X 132.5→5) + left edge (X=5: Y 5→132.5); Z front-left low
   (-0.15) rising to +0.10 back-left = the global-tilt reference probes.

**Mechanism = v3 evolution of v1 `probe_ready` (readable, FACT):** v1 clears the mesh
(`set_mesh(None)`), probes the **4 corners ×3** into `rdy_pos` (prtouch.py:501-508), and
`get_best_rdy_z` (prtouch.py:314) **bilinearly interpolates a base Z-plane** from the corner refs
onto which the mesh sits. v3 keeps the shape (`.so` has `set_mesh`/`get_mesh`/
`bed_mesh_probe_finalize`) but samples center+edges/corners and places the **regional** patch on the
fitted plane. **Purpose:** fit the global bed plane/tilt from sparse refs, then refine locally with
the dense footprint patch (so a small regional mesh is tilted onto the true plane, not floating).

**Residuals:** back-strip identity (back datum vs `PRTOUCH_PLATFORM_DET` vs nozzle-station Z-check)
= HYPOTHESIS; the exact v3 plane-fit math + edge-coordinate driver = located to the
cmd_BED_MESH_CALIBRATE orchestration + `prec_get_zeor_z`, not transcribed. Deliverable §10.6 carries
the matching note.

### §5k — back strip reclassified: it's the nozzle-clean probe, not anchoring (2026-05-31, migration 0010)

Chasing §5j's back-strip residual closed it the cheap way — a grep of the **active config**:
`printer.cfg:332 prth_clr_probe_pos:150,355`. The "back strip" probes — (140.075/143.075/146.075,
**355**), a 3-point scan clustering on **(150,355)** — are the **nozzle-clean probe** at the
configured clean station, run first to clean the nozzle. Corroborated by the `.so` strings
`prth_clr_brush_pos` / `clr_brush_pos` / `BOX_NOZZLE_CLEAN` and the already-RE'd `cmd_NOZZLE_CLEAR`
(FUN_00065888, §10.6). **FACT** (config key + observed coords + clean-station strings).

⇒ It is **NOT** bed-plane anchoring. The print-leveling sequence is **[nozzle clean @150,355] →
center Z-datum (×6) → regional patch → front-left L sweep**; only the center datum + edge sweep
(+ the plane fit) are anchoring. The anchoring topic's only remaining residual is the **center×6
identity** (likely `prec_get_zeor_z`, possibly the G28-Z home — HYPOTHESIS; would need a standalone
G28-Z capture or the print-start call-path to isolate). Caught within one migration of mis-bucketing
a clean step as anchoring; the ledger made it a one-file supersede (0009→0010).

### §5l — center×6 resolved: it's the precise load-cell G28-Z home; anchoring closed (2026-05-31, migration 0011)

The last anchoring residual. The strtab carries the whole **G28-Z homing subsystem**:
`prec_get_zeor_z`, **`NEXT_HOMEZ_NACCU`/`NEXT_HOMEZ_UNACCU`** (multi-sample accumulate),
`_handle_homing_move_begin`/`_handle_homing_move_end` (`reprobe`+`avg`+`g28_retry_zthr`+`bst_cnt`),
`G28_RE_CHECK`, `G28_RETRY_TIMEOUT`, `ACCURACY G28 retry out of:{} times still error!!`,
`PR_ERR_CODE_G28_ACCU_FAILE`. `prec_get_zeor_z` is the documented precise G28-Z routine. ⇒ the
**center (175,175) ×6** (Z 0.0025→-0.019) is its accumulate/retry samples converging the Z=0 datum
— the **precise load-cell G28-Z home**. The earlier "`prec_get_zeor_z` vs G28-Z home" was a **false
dichotomy** (it IS the home). The center datum doubles as the anchoring center reference.

Full named sequence: **[nozzle clean @150,355] → precise G28-Z home/center datum ×6 → regional
patch → front-left L edge-reference sweep**. **`bed_plane_anchoring` is behaviorally closed**; only
the exact v3 plane-fit math (the `get_best_rdy_z` analog) is left — located in the orchestrator, not
transcribed, no behavioral value over the oracle (the same floor as high_low's literal ring math).
Project-level, the only remaining open item is `bed_mesh_fall_comp`'s rotate-back direction —
**which was then itself resolved statically** (§5m / migration 0012), contrary to the
"not statically closable" expectation here.

### §5m — fall_comp rotate-back direction RESOLVED statically + a port bug fixed (2026-05-31, migration 0012)

Option (a): a static pass at `FUN_000516f0` (bed_mesh_fall_comp_diagonal). Both `np.rot90` call
sites read cleanly:
- **forward (L248/L257):** `GetAttrStr(np,"rot90")` then `PyTuple_New(1)` = a positional-only
  1-arg call ⇒ `np.rot90(z)`, **k=1 / CCW**.
- **back (L1030, L1050-1051):** `GetAttrStr(np,"rot90")`, `PyDict_New`, `PyDict_SetItem(kwargs,
  DAT_0015e318="k", DAT_0015d11c)` ⇒ `np.rot90(result, k=DAT_0015d11c)`. `DAT_0015d11c =
  PyLong(-1)` (the same `-1` step from §5d) ⇒ **k=-1 / CW**.

So Creality is **CCW-forward / CW-back**. This **caught a port bug**: `bed_mesh_fall_comp.py`
`_apply_diagonal` had the opposite handedness (`_rot90`=CW forward, `_rot270`=CCW back). On a 2×2,
Creality adds `fit[i]` to row `i` while the old port added `fit[N-1-i]` — the comp vector
**reversed**. Since the port's `_rot270` == `np.rot90` default (CCW) and `_rot90` == `np.rot90(k=-1)`
(CW), the fix is to **swap** them: `_apply_diagonal` now does `_rot270(probed)` forward and
`_rot90(rotated)` back, bit-matching Creality (re-verified on the 2×2). The "per-column index" half
of the old residual is subsumed (correct rotation ⇒ the per-column add reproduces Creality).
**No longer bench-gated for correctness** — a bench log would only confirm end-to-end. Triangulated:
decomp k-args at both sites + the `-1` constant (two prior sources) + the 2×2 arithmetic check.
This is the "validated-pending-bench" risk closed *without* bench — the static read both resolved
the direction and found a real correctness bug.

## Unknown #4 — CUT_CONT — RESOLVED (transcribed 2026-05-29)

`CUT_CONT` (gcode arg; `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d`) binds to the cdef instance
attribute `self.run_cont` via `gcmd.get_int('CUT_CONT', default=self.run_cont)` (read
L932, store L1214; persistent default from config key `apax_run_cont`). **It is a
scalar integer = the number of extrusion/measurement passes the apax tuner performs.**
CONFIRMED by direct consumption: `run_cont` is read at L18913 and passed to `range(...)`
at L18955 (`__Pyx_PyObject_CallOneArg(DAT_0015cc04=range, run_cont)`, py src 556); the
loop body (L18955–~19600) issues `run_script_from_command` + the extruder gcode **`M82`**
(`DAT_0015ee50`) + `wait_moves` + `delay_s` each iteration — i.e.
`for _ in range(self.run_cont): <extrude / settle / capture pass>`. It is also used
numerically as `range(ceil(self.run_cont / k))` (L14060/L14096) and reported as the
`run_cnt=%d` status field (L9301/L27035) — all confirming a scalar int, not a list/flag.

**CORRECTION (catches a prior misread):** earlier notes (this doc §1 + deliverable
§10.1) called `run_cont` a list with `down_cnt = len(run_cont)-1`. Wrong — the `len-1`/
`sorted` operate on the separate up/down candidate-PA lists (`local_110`/`local_128`);
`run_cont` is the scalar pass-count. Residual (minor): the exact default integer of
`apax_run_cont` is not in the shipped config; a read-only `AUTO_APAX … CUT_CONT=2` vs
`=4` run would show it via the echoed `CUT_CONT=%d` / extrude-pass count (Tier-0 capture).
The transcription evidence is decisive regardless — the "always transcribe when there's
a legitimate chance" call upgraded this from HYPOTHESIS to CONFIRMED *and* fixed a bug.
