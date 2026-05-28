# prtouch_v3 — host (`.so`) reference & string-extracted inventory

Status: written while my Ghidra decompile of the `.so` runs in background; treat the math
sections as inferred from string clusters + the prior reconstruction skeleton, and the
identifier/config-key inventories as high-confidence (binary-extracted strings).

Sources:
- `[STR]` = `evidence/2026-05-27_prtouch_v3_wrapper_strings.txt` (line numbers cited).
- `[RECON]` = `i:/IdeaProjects/k2plus_re/re/reconstructed/prtouch_v3_wrapper.py` (skeleton:
  structure/keys/defaults are extracted from binary; method *bodies* are largely stubs).
- `[GH-SO]` = pending — `evidence/2026-05-27_ghidra_prtouch_v3_so/` (background).

## Class layout (confirmed)
- `PRTouchEndstopWrapper` (main; loaded via `load_config` from the 631-byte shim
  `prtouch_v3.py`; registered as `probe` and `axis_twist_compensation`).
- Sub-objects (composed): `PrtouchPres`, `PrtouchStep`, `PrtouchApax`.
- Version constant referenced as `PRTOUCH_V3_VERSION` `[STR]:568` (MCU source defines = 71).

## gcode commands (registered by the host)
Confirmed string-anchored (active spellings):

| command | role |
|---|---|
| `BED_MESH_CALIBRATE` `[STR]:575` | overrides mainline; runs prtouch-driven mesh |
| `BED_MESH_PROFILE` `[STR]:620` | manage profiles |
| `BED_MESH_CAL_LOOP` `[STR]:600` | repeated calibration |
| `BED_MESH_OUTPUT` `[STR]:644` | export probed_matrix |
| `BED_MESH_CLEAR` `[STR]:672` | clear stored mesh |
| `BED_MESH_VALS` `[STR]:753` | dump mesh values |
| `RE_POINT_MESH` `[STR]:750` | reprobe specific points |
| `FTR_GAUSS_MESH` `[STR]:671` | apply Gaussian filter to the mesh |
| `SAFE_MOVE_Z` `[STR]:632` | guarded Z move |
| `NOZZLE_CLEAR` `[STR]:613` / `BOX_NOZZLE_CLEAN` `[STR]:619` | nozzle wipe |
| `NEXT_HOMEZ_NACCU` / `NEXT_HOMEZ_UNACCU` `[STR]:618,595` | non-accurate next G28 |
| `SET_TEMP_NOT_LINEAR` | enable thermal-compensation non-linear branch |
| `TEST_PRTOUCH` `[STR]:612` | end-to-end pres+step test |
| `TEST_BED_MESH_CAL` `[STR]:592` | bed mesh test |
| `TEST_SWAP` `[STR]:729` | verify pres/step swap pins reference same line |
| `TEST_REPROBE` `[STR]:611` | reprobe loop test |
| Pres: `READ_PRES`, `TEST_PRES`, `TEST_PRES_AMPLITUDE`, `PRES_CHECK` `[STR]:732,730,...,666` |
| Apax: `AUTO_APAX`, `TEST_APAX`, `WAVE_APAX` `[STR]:733,731,728` |
| `PROBE_PRES_INFO` / `PROBE_STEP_INFO` `[STR]:643,642` | diagnostic dumps |
| `PRES_BEST_CH%d` `[STR]:670` | per-channel "best" record |
| `G28_RETRY_TIMEOUT` `[STR]:597` | configurable retry timeout |

Host also issues these standard commands as scripts: `TURN_OFF_HEATERS`, `TEMPERATURE_WAIT
SENSOR=extruder MINIMUM=%d MAXIMUM=%d` `[STR]:249`, `SET_PRESSURE_ADVANCE ADVANCE=%.3f`
`[STR]:333`, `RESTORE_LIMITS`, `SET_KINEMATIC_POSITION` (hinted in `SAFE_MOVE_Z`).

## `[prtouch_v3]` config keys (host-readable)

### Probe / homing
`probe_speed` (2.0), `lift_speed` (5.0), `samples` (1), `sample_retract_dist` (2.0),
`prth_tri_zacc` (100.0; Z accel during trigger), `def_hmvz_quick`/`horizontal_move_z[_quick]`
(probe lift), `prth_g28_prec` (precision flag), `prth_g28_ahig` (above-Z high), `g28_retry_times`
(3), `g28_retry_zthr` (0.05), `g28_retry_okthr` (0.03), `enable_accu_g28`, `quick_lift_speed`,
`max_z_velocity`, `set_max_z_accel`.

### Pres (load-cell ADC)
`pres_use_hx711` (True default — but K2 Plus printer.cfg keeps CS1237 path), `pres_ver` (3),
`pres_swap_pin`, `pres_cfg_regs`, `pres_acq_tkms` (0.1; acquisition tick ms), `pres_ded_tkms`
(0.05; dead time ms), `pres_tri_hold` (3000 default; vs F008 `4000,10000,500`), `pres_tri_fter`
(100; trigger filter), `pres_chk_hold` (5000; check threshold), `pres_cal_fter` (50; cal filter),
`pres_adc%d_pin`, `pres_cs%d_pin`. State: `pres_bst_time`, `pres_bst_indx`.

### Step
`step_swap_pin`, `step_stp_base`, `step_acq_tkms`. State: `step_bst_time`, `step_bst_indx`.

### Apax (dynamic Pressure Advance)
`apax_acq_tkms`, `apax_apa_limt` (PA upper limit), `apax_max_pavl` (max PA value),
`apax_sys_pavl` (system/current PA), `apax_stp_base` (PA step size), `apax_run_cont` (iterations),
`apax_run_limt` (run-distance limit), `apax_run_frdo` (search freedom/tolerance — HYP),
`apax_spx_cont` (sample count per step), `apax_pos_star` (start position),
`apax_oft_rest` (offset rest), `apax_ned_hold` (needed hold threshold),
`apax_cal_fter` (cal filter), `apax_espd` (extrusion speed). Internal markers:
`AUTO_APAX_UPAS` / `AUTO_APAX_DPAS` (Up/Down PA Step states in search) `[STR]:673-674`.

### Compensation / chamber
`prth_tmp_comp` (e.g. `26,300,0,0.0115` on F008), `temp_non_linaer_a/b/c` (note Creality typo
"linaer") `[STR]:577-579`, `chamber_temp_now/max/list`, `chamber_comp_value/inc`,
`start_print_temp`, `smoothed_temp`. Top-level `temp_compensation` (boolean, default True
`[RECON]`).

### Bed-mesh extras (proprietary)
`bed_mesh_fall_comp_diagonal`, `bed_mesh_fall_comp_axis`, `bed_mesh_add_comp` (additive),
`regional_prtouch_percentage`, `slot_height_range`, `slot_left_pos`, `slot_mid_pos`,
`prozs_bed_idxs`, `prozs_slot_idxs`. Files: `bed_mesh_data.csv`, `probedata.csv`,
`home_probedata`, `rotated_matrix`, `probed_matrix`.

### Nozzle clean / brush
`prth_clr_zpre`, `prth_clr_tnoz` (nozzle temp), `prth_clr_rhld` (hold/return?),
`prth_clr_pose` (positions), `prtouch_clr_sped` (speed), `prtouch_clr_cnt` (count),
`clr_probe_pos`, `clr_brush_pos`. Mode: `BOX_NOZZLE_CLEAN`.

### Top-level
`prth_msg_show`, `prth_max_chps` (max channels/chips), `prth_min_fans` (min fan speed during
probe), `prth_gas_calr` (Gaussian filter std-dev; "gas_calr" ≈ Gaussian-σ for mesh smoothing),
`prth_dbg_ippt` (host:port for live wave-debug socket, e.g. `172.23.211.214`),
`prth_nag_zspd/zpos/zend` (negative-Z move parameters — HYP),
`prth_err_vari/trys/rhld/dead` (error-handling params).

## Key internal helpers (host)
- `calc_z(trigger_time, trigger_pos)` `[RECON]:530` — turns `pres` trigger tick + `step`
  position history into contact Z. Math = `[GH-SO] pending`.
- `linear_fitting` `[STR]:655` — likely the regression used by APAX (pressure↔espd) and/or
  bed-mesh outlier rejection.
- `check_triggered` / `check_min_range` / `check_max_range` `[STR]:633-635` — host-side guards.
- `cal_bst_probe_z` `[STR]:636` — pick the "best" probe-Z from a set (mesh point averaging).
- `prec_get_zeor_z` `[STR]:626` — precise zero-Z lookup.
- `probe_outlier_check` — uses `exten_matx` (matrix extension) + abs-deviation filter on the
  probed_matrix (`[RECON]:487-505` outline; real math pending `[GH-SO]`).
- `unzip_data` `[RECON]:587-594` — host-side cumulative inverse of MCU `prtouch_write_zip`:
  `out[i] = out[i-1] + data[i]` (delta-decode).
- `get_temp_compensate` / `get_temperature_compensate` — apply curve `prth_tmp_comp` + the
  `temp_non_linaer_{a,b,c}` quadratic when `temp_not_linear` is enabled. Real curve in
  `[GH-SO]` pending.
- `get_z_now_comp` — current Z + temp compensation.
- `get_bst_zoft` (PrtouchStep) — translate the latched step position to a Z offset; uses
  step_dist via the Z stepper's kinematics.
- `_handle_resault` (Pres/Apax) — decompress + buffer the streamed `ticks`/`datas`/`espds`.
- `bed_mesh_fall_comp_diagonal` / `bed_mesh_fall_comp_axis` — apply additive corrections to
  the rotated mesh matrix (5- and 9-element vectors on F008); strings `[BED_MESH_FALL_COMP]
  rotated_matrix = … comp_z_matrix = … comp_value = %s` confirm matrix-rotation flow.

## APAX algorithm (tighter characterization from the key set)
Combining MCU first-party + this key inventory, the search procedure is:
1. Host starts streaming via `AUTO_APAX RUN_TYPE=`. The MCU `prtouch_apax_task` captures
   `{tick, pressure, espd}` synchronized streams (no MCU trigger).
2. Host runs an E-only or XYZE move (RUN_TYPE=1/2) or in-print sampling (=3) at a sequence of
   extrusion speeds (`apax_espd`, `apax_run_cont` iterations, `apax_run_limt` distance).
3. For each PA value in `[0, apax_max_pavl]` stepped by `apax_stp_base` (or via the binary
   search states `AUTO_APAX_UPAS`/`DPAS`), `linear_fitting` regresses the pressure vs e-speed
   series; the best PA minimizes the regression residual or aligns the `data_min_indx`
   (low-pressure phase) with the `espd_min_indx` (low-speed phase). Tolerance from
   `apax_run_frdo`, upper guard from `apax_apa_limt`, hold gate from `apax_ned_hold`.
4. Host issues `SET_PRESSURE_ADVANCE ADVANCE=%.3f`.
HYPOTHESIS until `[GH-SO]` confirms the exact search/regression.

## Errors & diagnostics
- `PR_ERR_CODE_SWAP_PIN_DETECTI` — config mismatch: `pres_swap_pin != step_swap_pin` (the host
  configs must reference the same physical inter-MCU line) `[RECON]:691-701`.
- "!!!Swap Test ERROR!!!" / "---Swap Test Success---" `[STR]:639,593` — `TEST_SWAP` output.
- key501/502/503/504 JSON error codes (`prtouch.py` v1 lineage; v3 retains the pattern).
- `BED_MESH_FALL_COMP` log lines (rotated_matrix, comp_value, etc.).
- Wave-debug UDP socket: `prth_dbg_ippt` host:port for `PRES_TIME_CH%d_SRC/FTR`,
  `PRES_DATA_CH%d_SRC/FTR/CAL`, `APAX_CH%d_CHART` realtime telemetry.
- Persistent state: `creality/userdata/pres_test/` (PRES_DATA_PATH), `bed_mesh_data.csv`,
  `probedata.csv`, `home_probedata`.

## Pending — fill from `[GH-SO]`
- Exact `calc_z` tick→Z interpolation.
- Exact `linear_fitting` regression (least-squares vs robust?).
- Exact `get_temp_compensate` polynomial.
- Exact `bed_mesh_fall_comp_*` matrix math.
- Exact `probe_outlier_check.exten_matx` and threshold.
- Final APAX search loop body and convergence test.
