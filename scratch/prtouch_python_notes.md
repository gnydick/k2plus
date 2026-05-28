# prtouch_v3 — Python host-side notes (Step 2)

Status: in progress. Working notes, NOT a deliverable. Hypotheses marked `HYPOTHESIS:`.

Evidence sources cited inline:
- `prtouch.py` = readable v1 source (819 lines) — the algorithmic ancestor.
- `hx711s.py`, `dirzctl.py`, `filter.py` = readable v1 helper/protocol modules.
- `evidence/2026-05-27_prtouch_v3_wrapper_strings.txt` = strings dump of the compiled v3 module (cited as `STR:<line>`).
- `rootfs/.../config/F008/printer.cfg` = active K2 Plus config (cited as `CFG:<line>`).

---

## 0. Which module is actually live on the K2 Plus

- `F008/printer.cfg:303` has `[prtouch_v3]` → the active host module is **`prtouch_v3.py`**, a 631-byte shim that instantiates `prtouch_v3_wrapper.PRTouchEndstopWrapper(config)` and registers it as both `probe` and `axis_twist_compensation`.
- All real v3 logic is in **`prtouch_v3_wrapper.cpython-39.so`** — `ELF 32-bit LSB ARM EABI5, dynamically linked, stripped`. This is a **Cython-compiled** native module (note `PyInit_prtouch_v3_wrapper`, `__pyx_*` symbols at STR:168/187), NOT `.pyc` bytecode → `uncompyle6`/`decompyle3` do NOT apply. RE path = strings + Ghidra.
- `prtouch.py` (v1) and `prtouch_v2.py` (a `pr_version` dispatcher → `prtouch_v1_wrapper.so`/`prtouch_v2_wrapper.so`) are NOT loaded on F008. v1 source is retained as the readable reference only.

HYPOTHESIS: F008 is the K2 Plus profile. Basis: F008 is the base profile, ships `box.cfg` (CFS) which K2 Plus has. Confirm against the model-selection logic / os-release board code `t113_i-CR0CN240110C10`. Other profiles present: F008_CR0CN240319C13, F012_CR0CN200400C10, F021_CR0CN200400C10.

---

## 1. v1 architecture (readable, from prtouch.py + helpers)

Two independent MCU helper objects, each its own oid on `use_mcu`:

### hx711s.py — load-cell ADC driver (v1)
- Config cmds: `config_hx711s oid=%d hx711_count=%d`; per channel `add_hx711s oid=%d index=%d clk_pin=%s sdo_pin=%s` (hx711s.py:48,53).
- Query cmd: `query_hx711s oid=%c times_read=%hu` (hx711s.py:55). Older form (commented) carried `is_ck_con=%c`.
- Responses registered: `debug_hx711s`, `result_hx711s` (hx711s.py:31-32). Result params: `nt` (tick), `vd`, `it`, `v0..v3` (per-channel sample minus baseline) (hx711s.py:86-93).
- 1–4 channels (`count`), `mcu_freq` from MCU constant `CLOCK_FREQ`.
- gcode: `READ_HX711 C=<n>`.
- `read_base()` collects baseline avg, trims min/max outliers, applies TFT then LFT filters (hx711s.py:145-186).

### dirzctl.py — direct Z stepper driver (v1)
- Config: `config_dirzctl oid=%d z_count=%d`; per stepper `add_dirzctl oid=%d index=%d dir_pin=%s step_pin=%s dir_invert=%d step_invert=%d` (dirzctl.py:52,55).
- Run cmd: `run_dirzctl oid=%c direct=%c step_us=%u step_cnt=%u` (dirzctl.py:58). Older form had `is_ck_con=%c`.
- Responses: `debug_dirzctl`, `result_dirzctl` (params: `tick`, `step`) (dirzctl.py:17-18,73-76). Exactly 2 result params expected per run (start + end), used to bound the trigger Z.
- `step_base` config multiplier (default 2). gcode: `DIRZCTL DIRECT= STEP_US= STEP_CNT=`.

### filter.py — DSP (shared v1/likely v3)
- `RCTFilter.ftr_val`: 3-tap min-|abs| despike (de-glitch) (filter.py:13-27).
- `RCHFilter`: RC high-pass, `coff = rc/(rc+1/acq)`, `rc=1/(2π·cut_hz)` (filter.py:30-42).
- `RCLFilter`: RC low-pass / EMA `out = out·(1-k1) + in·k1` (filter.py:45-54).
- Config: `hft_hz` (def 5), `lft_k1` (0.8), `lft_k1_oft` (0.8), `lft_k1_cal` (0.8). Acq freq hard-coded 80 Hz in `cal_filter_by_vals` (filter.py:102).

### v1 probe algorithm (prtouch.py)
- `probe_by_step()` (619): `read_base` → `query_start(pi_count*2)` → `dirzctl.check_and_run(dir=0 down)` → poll `get_vals` → `filter.cal_offset_by_vals` + `cal_filter_by_vals` → `_check_trigger` per channel → on trigger stop stepper, drain samples, `_cal_min_z`.
- `_check_trigger()` (199): rotates the normalized sample window by the end-to-start slope angle, finds the min index, then applies monotonic-rise + min/max-hold gating. Multi-rule.
- `_cal_min_z()` (583): interpolates exact contact Z from the two dirzctl tick/step params vs the hx711 sample tick of `out_index`. Tick wrap handled at 2^32.
- Homing: `run_G28_Z` (660), bed mesh `run_G29_Z` (727). gcode: `PRTOUCH_TEST`, `PRTOUCH_READY`, `NOZZLE_CLEAR`, `CHECK_BED_MESH`, `MEASURE_GAP_TEST`.
- Error codes (JSON in command_error): key501 bed-mesh err, key502 stepper-z status, key503 read/step-lost, key504 homing/bed-mesh invalid.

---

## 2. v3 architecture (from strings + active config)

v3 **replaces** the split hx711s+dirzctl protocol with a unified `prtouch` MCU module exposing three sub-objects (host classes `PrtouchPres`, `PrtouchStep`, `PrtouchApax` — STR:565-567, plus `PRTouchEndstopWrapper`):

### v3 MCU command vocabulary (clear-text format strings in the .so)
Config (host→MCU, `%d`):
- `config_prtouch_pres oid=%d idx=%d swp_pin=%s clk_pin=%s sdo_pin=%s` (STR:321)
- `config_prtouch_step oid=%d oid_xstp=%d oid_ystp=%d oid_zstp=%d swp_pin=%s` (STR:238)
- `config_prtouch_apax oid=%d oid_estp=%d` (STR:239)

Runtime (host→MCU, `%c`):
- `start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u` (STR:224)
- `start_prtouch_step oid=%c aqc_tick=%u` (STR:223)
- `start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u` (STR:225)
- `cont_prtouch_step oid=%c` (STR:454)
- `stop_prtouch_pres oid=%c sta_swap=%c` (STR:221); `stop_prtouch_step oid=%c` (STR:446); `stop_prtouch_apax oid=%c` (STR:447)
- `read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c` (STR:231); `read_prtouch_step oid=%c idx=%c len=%c` (STR:230)

Responses (MCU→host):
- `resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s` (STR:229)
- `resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s` (STR:227)
- `resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i` (STR:228)
- `resault_prtouch_apax ...` (STR:509); `ack_prtouch oid=%c err=%c expar0=%u expar1=%u` (STR:243)

Note Creality's signature misspelling **`resault`** (= result) — useful fingerprint for locating these in the MCU binary.

Interpretation (HYPOTHESIS unless noted):
- `pres` = pressure/load-cell ADC channel. `step` = synchronized X/Y/Z stepping with tick capture (`oid_xstp/ystp/zstp`). `apax` = ? — associated with extruder stepper (`oid_estp`) and `cmd_WAVE_APAX/TEST_APAX/AUTO_APAX`; HYPOTHESIS: nozzle-tap / resonance ("apex"?) routine. Needs decomp.
- `swp_pin` = "swap" pin shared with normal endstop/step path (config `step_swap_pin`, `pres_swap_pin`).
- `cfg_regs` present in both `start_prtouch_pres` and the config → ADC configuration register (see §3).

### v3 active config (CFG, F008/printer.cfg:303+)
```
[prtouch_v3]
z_offset:0  speed:5  samples:1  samples_result:average
samples_tolerance_retries:5  samples_tolerance:0.5
step_swap_pin: !PC7                       # main MCU
pres_swap_pin: nozzle_mcu:PA15            # NOZZLE MCU
pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14   # clk + sdo (2-wire), NOZZLE MCU
pres_tri_hold: 4000, 10000, 500           # -> min_hold, max_hold, add_hold
pres_cfg_regs: 60                         # CS1237 reg: "60(1280/128) 44(640/128)" = SPS/gain
prth_tmp_comp: 26,300,0,0.0115            # temp compensation curve
prth_max_chps: 8
bed_mesh_fall_comp_diagonal: -0.045,-0.045,-0.025,-0.025,-0.02
bed_mesh_fall_comp_axis: -0.055,-0.055,-0.035,0,0,0,-0.025,-0.025,-0.035
horizontal_move_z_quick: 1
prth_msg_show: True
#prth_dbg_ippt: 172.23.211.214            # UDP wave-debug target (cf v1 tri_wave_ip:21021)
```

### ADC = CS1237 (not HX711) on K2 Plus
- Error string STR:248 "The GPIO port of the ADC or CS1237 must be specified."
- Config toggle `pres_use_hx711` (STR:652) and generic `pres_adc%d_pin` (STR:653).
- `pres_cfg_regs: 60` with comment mapping reg value → sample-rate/gain. **HX711 has no config register** (gain set by clock-pulse count); **CS1237 does** (register sets gain + 10/40/640/1280 SPS). Two-wire `clk_pin`+`sdo_pin` matches both, but the cfg-register path confirms CS1237 is the active part.
- CONCLUSION (multi-source: config value + comment + command `cfg_regs` field + error string): K2 Plus prtouch_v3 uses **CS1237** as the load-cell ADC on the nozzle MCU; HX711 retained as alternate via `pres_use_hx711`.

### v3 features with no v1 analog (the RE delta)
- **Thermal compensation**: `cmd_SET_TEMP_NOT_LINEAR` (not_linear_a/b/c, STR:771-773), `cmd_SET_CUMULATIVE_HEATING_TIME`, chamber temp comp (`register_chamber_temp_comp`, `_handle_check_chamber_temp_comp`, `chamber_temp_comp_status`, `elevated_chamber_temp`, `chamber_comp_inc`). Config `prth_tmp_comp`. `temperature_sensor chamber_temp` consumer.
- **Bed-mesh fall/sag compensation**: `bed_mesh_fall_comp_diagonal` / `bed_mesh_fall_comp_axis` (matrix rotation logic, STR:347-372).
- **Platform detection**: `cmd_PRTOUCH_PLATFORM_DET` / `PRTOUCH_PLATFORM_DET` (prozs_bed/slot idxs, ZMAX_DIST — STR:303/361/362).
- **Probe outlier check**: `probe_outlier_check` with `exten_matx` matrix extension + genexpr (STR:202-204).
- **Homing event hooks**: `_handle_home_rails_begin/end`, `_handle_homing_move_begin/end`, `_handle_motor_off` (STR:214-216,298-299).
- **New gcode** (vs v1): `SAFE_MOVE_Z`, `BED_MESH_CAL_LOOP`, `BED_MESH_PROFILE`, `BED_MESH_CALIBRATE` (overridden), `NEXT_HOMEZ_NACCU`, `TEST_SWAP`, `TEST_REPROBE`, `TEST_PRTOUCH`, `TEST_BED_MESH_CAL`, `PRTOUCH_MOVE`; Pres: `TEST_PRES`, `READ_PRES`, `TEST_PRES_AMPLITUDE`, `PRES_CHECK`; Apax: `WAVE_APAX`, `TEST_APAX`, `AUTO_APAX`.
- `PRTOUCH_V3_VERSION` constant exists (STR:568) — value not yet extracted (decomp target).

---

## 3. MCU-side targets (Step 4 input)

- `pres` (load cell, CS1237) is on the **nozzle MCU** → implementation in **`fw/F008/noz0_130_G30-noz0_021_000.bin`** (and F012/K1 variants). Commands to find in that binary: `config_prtouch_pres`, `start_prtouch_pres`, `resault_prtouch_pres`, `read_prtouch_pres`, `stop_prtouch_pres`, `ack_prtouch`.
- `step`/`apax` reference `oid_xstp/ystp/zstp/estp` and `step_swap_pin: !PC7` (main MCU) → likely main MCU **`fw/F008/mcu0_140_G32-mcu0_022_000.bin`**. CONFIRM which MCU each command class registers on (which binary contains which `*_prtouch_*` string).
- All MCU binaries are `.bin` (no ELF) → load address must be recovered (vector table @0 / u-boot / linker). Arch from rootfs: ARM Cortex-A7 host, but MCUs are separate (STM32-class, `CLOCK_FREQ`/72 MHz default in v1 helpers → likely 72 MHz STM32F0/G0 class; verify per binary).

---

## 4. Open questions / next steps
- Confirm F008 == K2 Plus (vs a sibling). 
- Extract `PRTOUCH_V3_VERSION` string value.
- Decompile (Ghidra) the .so to recover the v3 trigger algorithm (is it still the slope-rotation + hold-gating of v1 `_check_trigger`, or changed?).
- Map `apax` semantics.
- Identify CS1237 register meaning of `cfg_regs=60` precisely (SPS + gain bits).
- Find the prtouch_pres command handlers in noz0 binary; confirm ADC bit-bang timing (clk/sdo GPIO) and 24-bit read.