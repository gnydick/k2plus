# prtouch_v3 — Creality K2 Plus load-cell bed probe (subsystem writeup)

Date: 2026-05-27. Target spec: `TARGETS.md`. Method: `CLAUDE.md`.

**Evidence key** (files under `evidence/` unless noted):
- `[GH]` first-party Ghidra decomp of `binaries/prtouch_v3.o` →
  `evidence/2026-05-27_ghidra_prtouch_v3/<fn>@<addr>.c` (run log: `..._ghidra_prtouch_v3.log`).
  Addresses are **offsets inside the relocatable `.o`** (Ghidra image base 0x10000), **not**
  absolute MCU flash addresses (the `.o` is pre-link).
- `[NOZ]`/`[MCU]` = inflated firmware dictionaries `2026-05-27_{noz0,mcu0}_F008_klipper_dict.json`.
- `[STR]` = `2026-05-27_prtouch_v3_wrapper_strings.txt` (strings of the host `.so`).
- `[SRC]` = Creality source shim `i:/k2_series_klipper/.../src/prtouch_v3_compile.c`.
- `[CFG]` = `rootfs/usr/share/klipper/config/F008/printer.cfg`.
- `[PY]` = readable v1 host `rootfs/.../klippy/extras/{prtouch.py,hx711s.py,dirzctl.py,filter.py}`.
- `[PRIOR]` = annotated decomp from prior project `i:/IdeaProjects/k2plus_re/re/decompiled/prtouch_v3_decompiled.c` (corroborating, author-annotated).
- `[DS]` = CS1237 datasheet (public).

---

## 1. Overview & role

prtouch_v3 is Creality's strain-gauge ("load cell") bed-probe subsystem for the K2 Plus.
The nozzle/toolhead is pressed into the bed; a load-cell ADC on the nozzle board detects
contact; the firmware reports the trigger and the exact tick of contact, from which the
host computes Z. It replaces a conventional Z endstop and drives G28 Z, G29 bed mesh, and
related routines.

- Host entry: `prtouch_v3.py` (631-byte shim) instantiates `prtouch_v3_wrapper.PRTouchEndstopWrapper`
  and registers it as both `probe` and `axis_twist_compensation`. Active on the K2 Plus:
  `[prtouch_v3]` is present in `[CFG]`.
- All real host logic is in `prtouch_v3_wrapper.cpython-39.so` (Cython, **stripped** ARM ELF).
- MCU logic is in `prtouch_v3.o` (GD32 firmware object; **not stripped**, has debug_info).
- Version: **`PRTOUCH_V3_VERSION = 71`** `[SRC]:19`.

**F008 = K2 Plus, confirmed.** `/etc/init.d/klipper:copy_config()` does
`case $model in "F008") …` where `$model` comes from EEPROM via
`get_sn_mac.sh model` (which reads via `keybox`). The script then selects
the printer-config sub-directory based on board id + structure version:
- model=F008 + board=`CR0CN240110C10` + struct_ver=0 → `F008_CR0CN240319C13`
- model=F008 + board=`CR0CN240319C13` + struct_ver=0 → `F008_CR0CN240319C13`
- model=F008 + board=`CR0CN240319C13` + struct_ver=1 → `F008_CR0CN240319C13_1`
- model=F008 + board=`CR0CN240319C14` + struct_ver=0 → `F008_CR0CN240319C13`

Our rootfs's os-release reports board `CR0CN240110C10`, so the actual
runtime config is **`config/F008_CR0CN240319C13/printer.cfg`** (not plain
`F008/printer.cfg`, which is a fallback). The `prtouch_v3` pin assignments
(`pres_cs0_pin`, `pres_swap_pin`, `step_swap_pin`, `pres_cfg_regs`) are
identical between the two profiles — the differences are in
Creality-specific extras (non-linear temp compensation enable, quick lift
speed, etc.) that are dropped in the mainline integration anyway.

## 2. Public interface

### gcode commands

All names verified via Cython traceback anchors in the decompiled `.so`
(`evidence/2026-05-27_ghidra_prtouch_v3_so_annotated/`). Each method's
implementation address is in `scratch/prtouch_v3_so_decomp_notes.md`.

**PRTouchEndstopWrapper:** `PRTOUCH_PLATFORM_DET`, `TEST_PRTOUCH`,
`PRTOUCH_MOVE`, `NOZZLE_CLEAR`, `SAFE_MOVE_Z`, `BED_MESH_CALIBRATE`
(overrides mainline), `BED_MESH_CAL_LOOP`, `BED_MESH_PROFILE`,
`NEXT_HOMEZ_NACCU`, `SET_TEMP_NOT_LINEAR`, `SET_CUMULATIVE_HEATING_TIME`,
`TEST_SWAP`, `TEST_REPROBE`, `TEST_BED_MESH_CAL`.

**PrtouchPres:** `TEST_PRES`, `READ_PRES`, `TEST_PRES_AMPLITUDE`,
`PRES_CHECK`.

**PrtouchApax:** `WAVE_APAX`, `TEST_APAX`, `AUTO_APAX`.

(v1 for reference `[PY]`: `PRTOUCH_TEST`/`PRTOUCH_READY`, `NOZZLE_CLEAR`,
`CHECK_BED_MESH`, `MEASURE_GAP_TEST`.)

### `[prtouch_v3]` config keys (active values from `[CFG]:303`)
| key | active value | meaning |
|---|---|---|
| `z_offset` / `speed` / `samples` / `samples_result` | 0 / 5 / 1 / average | std probe params |
| `samples_tolerance` / `_retries` | 0.5 / 5 | std probe retry |
| `step_swap_pin` | `!PC7` (main MCU) | step-side swap/sync GPIO |
| `pres_swap_pin` | `nozzle_mcu:PA15` | pressure-side swap GPIO |
| `pres_cs0_pin` | `nozzle_mcu:PB13, PB14` | CS1237 ch0: clk_pin, sdo_pin |
| `pres_tri_hold` | `4000, 10000, 500` | → `min_hold, max_hold, add_hold` |
| `pres_cfg_regs` | `60` | CS1237 config register (rate/gain) |
| `prth_tmp_comp` | `26,300,0,0.0115` | temp-compensation curve |
| `prth_max_chps` | `8` | (host) max ? channels/chips [HYP] |
| `bed_mesh_fall_comp_diagonal` | 5 vals | bed-sag comp, diagonal |
| `bed_mesh_fall_comp_axis` | 9 vals | bed-sag comp, per-axis |
| `horizontal_move_z_quick` | `1` | probe lift height (mm) |
| `prth_msg_show` | True | verbose logging |
| `prth_dbg_ippt` | (commented) | UDP wave-debug target (cf v1 `tri_wave_ip`:21021) |

Additional keys seen in `[STR]` but not in the active F008 file (host-side, defaults
unknown): `pres_use_hx711`, `pres_adc%d_pin`, `regional_prtouch_percentage`,
`bed_mesh_add_comp`, `prth_min_fans`, `prth_gas_calr`, `self_z_offset`, plus the temp-comp
keys `not_linear_a/b/c`, chamber-temp keys. Full enumeration requires the `.so` decomp (Unknowns).

## 3. Host↔MCU protocol

Authoritative signatures from `[SRC]:21-32` (identical in `[NOZ]`/`[MCU]` dicts). Three MCU
sub-objects: **pres** (load cell), **step** (synchronised X/Y/Z), **apax** (extruder-related).

Commands (host→MCU):
```
config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u
start_prtouch_pres  oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u \
                    min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u
stop_prtouch_pres   oid=%c sta_swap=%c
read_prtouch_pres   oid=%c is_src=%c ch=%c idx=%c len=%c
config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u
start_prtouch_step  oid=%c aqc_tick=%u
stop_prtouch_step   oid=%c
read_prtouch_step   oid=%c idx=%c len=%c
cont_prtouch_step   oid=%c
config_prtouch_apax oid=%c oid_estp=%c
start_prtouch_apax  oid=%c cfg_regs=%c acq_tick=%u
stop_prtouch_apax   oid=%c
```
Responses (MCU→host) `[NOZ]`:
```
ack_prtouch              oid=%c err=%c expar0=%u expar1=%u
resault_prtouch_pres     oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s
resault_prtouch_step     oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s
resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i
resault_prtouch_apax     oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s
```
(`resault` = Creality's standing misspelling of "result"; `ticks`/`datas` are delta-compressed
blobs, see §5.)

### Ownership (which MCU runs which object)
The full command set is compiled into BOTH GD32 firmwares (`[NOZ]` ≈ `[MCU]`), so *presence
≠ ownership*. The host binds each object to an MCU via its config pins:
- **pres → nozzle MCU** (`gd32f303xb`, CLOCK_FREQ 120 MHz, `[NOZ]`): `[CFG]` pins are
  `nozzle_mcu:*`. The CS1237 is on the nozzle board.
- **step → main MCU** (`gd32f303xe`, 120 MHz, `[MCU]`): `[CFG] step_swap_pin: !PC7` (no prefix).
- **apax → ?** binds `oid_estp` (extruder stepper). HYPOTHESIS: nozzle MCU (extruder is toolhead-side).

## 4. Load-cell ADC — CS1237 (HX711 is a build-time fallback)

**Conclusion: the active K2 Plus part is the Chipsea CS1237** (24-bit, register-configured,
2-wire). Six independent sources agree:
1. `[GH]` `pres_csx_w_cfg@00010154` emits 7-bit opcode **`0x65`**; `pres_csx_r_cfg@000103e8`
   emits **`0x56`** — the exact CS1237 WRITE/READ register opcodes `[DS]`.
2. `[GH]` symbol/function names `pres_csx_w_cfg`/`pres_csx_r_cfg` = write/read a **config
   register**, which HX711 does not have.
3. `[CFG] pres_cfg_regs: 60` with the inline note `60(1280/128) 44(640/128)` = CS1237 config
   register selecting sample-rate / PGA gain.
4. `[STR]:248` error `"The GPIO port of the ADC or CS1237 must be specified."`
5. `[CFG]` toggle `pres_use_hx711` (default not set on F008) and generic `pres_adc%d_pin`.
6. `[PRIOR]` decomp shows the same `0x65`/`0x56` (independent decompile).

> Correction to prior work: `[PRIOR]`'s `ALGORITHMS.md` calls this "HX711-style." That is
> wrong for the K2 Plus active path — the `pres_csx_*` register opcodes are CS1237. HX711 is
> retained only as the `pres_use_hx711` build/config fallback.

### Read path `pres_get_datas@0001066c` `[GH]`
- `pr_pres.use_adcx == 0` (bit-bang CS1237): drive `clk_pin` low; wait DRDY (`sdi_pin` low)
  with a timeout of **600000 ticks (~5 ms @120 MHz)** else return `0x80000000` (busy);
  then clock **27 SCK pulses** (`iVar4 = 0x1b`), MSB-first; value = `data >> 3` (24-bit +
  3 trailing config clocks), sign-extend bit23 (`data*0x20 < 0 → | 0xff000000`).
- `use_adcx != 0`: read via GD32 internal ADC (`gpio_adc_sample`/`gpio_adc_read`, timeout
  `0x1f6`). This is the alternate analog path, selected when `clk_pin == adc_pin` in
  `config_prtouch_pres` (`[GH]` `command_config_prtouch_pres@000107dc`).
- Register program (`pres_csx_w_cfg`): read 24-bit, switch data line to output, send `0x65`
  (7 bits) + gap clock + 8-bit `cfg_regs`, switch back to input, finish clocks. `pres_csx_r_cfg`
  sends `0x56` then reads back 8 bits. `[GH], [PRIOR]:370-543`.
- The SCK half-period is a fixed ~10-iteration busy loop (`prtouch_delay_us`), not a true µs.

**`cfg_regs=60` bit decode (RESOLVED, see `mainline_klipper/docs/cs1237_protocol.md`):**
`0x3C = 0b00111100` per the CS1237 datasheet's register layout —
REFO(bit7)=0, SPEED(bits6:5)=11 → 1280 SPS, PGA(bits4:3)=11 → gain 128,
CH(bits2:1)=00 (single-channel), bit0=0 (reserved). Matches the `[CFG]`
inline note "60(1280/128) 44(640/128) 56(1280/64)" exactly. The active
F008_CR0CN240319C13 profile also uses `60`.

## 5. Trigger algorithm `pres_tri_check@00010be0` `[GH]`

Per-channel 64-deep FIFO of `{buf_tick, buf_data, ftr_data}`; new sample at index 0x3f after
shift. Three optional filter stages (enables come from `start_prtouch_pres`):
- `ned_hftr` (high-pass): 21-wide running-sum window + `pres_hftr_cal(buf_hftr+0x10,5)`,
  subtract `(sum_hftr>>4)` from the newest filtered sample.
- `ned_tftr` (despike): `pres_hftr_cal(ftr_data+0x3b,5)` — min-|Δ| de-glitch.
- `ned_lftr` (low-pass EMA): `ftr = ftr[0x3a]*(1-k) + ftr[0x3b]*k`, gated on `buf_indx>5` and
  `|k| > ~8.14e-4`.

`pres_hftr_cal@00010b78` = pick the sample of minimum |difference| from the previous
(de-glitch). These three are a direct on-MCU port of v1's `filter.py` `RCTFilter` (despike),
`RCHFilter` (RC high-pass), `RCLFilter` (EMA) `[PY]`.

Trigger gate (armed only after `buf_indx >= lmt_dead`):
- **`min_hold == max_hold` ⇒ no trigger**, raw streaming instead (see §6).
- `use_adcx` mode: trigger if the last `min_hold` filtered samples are all `>= max_hold`.
- bit-bang mode (the K2 Plus path): take last 5 filtered samples, extra `pres_hftr_cal`,
  invert if decreasing, then require a staged monotonic rise:
  `chk[2] <= chk[3] <= chk[4]` AND `chk[2] >= min_hold` AND `chk[3] >= min_hold+add_hold`
  AND `chk[4] >= min_hold+2*add_hold`; on pass set `tri_chxs |= 1<<ch`.

So `min_hold` is the base contact threshold, `add_hold` the required per-step rise, `max_hold`
the streaming/threshold selector, `lmt_dead` the arming dead-zone. (`[CFG] pres_tri_hold:
4000,10000,500` → min/max/add.) This **differs from v1's host-side slope-rotation trigger**
(`[PY] prtouch.py:_check_trigger`) but reuses v1's filter math.

## 6. Sampling loop & swap-pin hardware trigger `prtouch_pres_task@00010e50` `[GH]`

Runs from the MCU scheduler while `acq_tick != 0`. Per channel `< sen_cont`:
1. If `!use_adcx && reg_vals[0] != cfg_regs`: run the CS1237 register handshake — alternate
   `pres_csx_r_cfg`/`pres_csx_w_cfg` (selected by `sta_regs[0]&1`) until the read-back matches.
2. Else sample via `pres_get_datas`.
3. If `min_hold == max_hold`: **streaming** — `prtouch_write_zip` tick+data; when the two
   compressed sizes exceed `0x29` (41 B) flush via `command_sendf("resault_prtouch_pres …")`
   and reset the zip buffers. Else feed `pres_tri_check`.

After the channel loop, if `min_hold != max_hold` and any channel triggered:
```
pr_pres.acq_tick = 0;                       // stop sampling
gpio_out_write(pr_pres.swp_out_pin...);     // assert the swap GPIO  (value arg elided by decompiler)
```
i.e. the nozzle MCU **asserts the `swp_pin` in hardware on contact**. The main MCU's step
object watches `step_swap_pin (!PC7)` and halts the steppers without a host round-trip — the
core latency improvement over v1 (which polled samples on the host, then stopped `dirzctl`).
The step-side watch/halt is in `prtouch_step_task@00011280` — fully verified
in §6c (samples when `gpio_in_read(swp_pin) == 0`, latches final Z, sets
`acq_tick=0` to stop).

### Delta compression `prtouch_write_zip@0001006c` `[GH], [PRIOR]:284`
Per-sample delta vs last value, variable 1–4 byte field + 2-bit "tile" type codes (4/byte);
buffer flushed at >0x29 bytes. This is what fills the `ticks=%.*s datas=%.*s` response blobs.

## 6b. apax — load-cell dynamic Pressure Advance (not bed probing)

Full notes: `scratch/prtouch_apax_notes.md`. `apax` is a separate use of the same load cell:
**automatic / dynamic Pressure-Advance (PA) calibration**, confirmed by the runtime help text
`cmd_AUTO_APAX_help` = "The **dynamic pa detection** starts (RUN_TYPE=0:Stop, =1:Only run e
before print, =2:Run xyze before print, =3:Run in printing)" `[INTRO]` (prior-project `dir()`
dump `i:/IdeaProjects/k2plus_re/.../module_dump.json`), plus `.so` literals
`SET_PRESSURE_ADVANCE ADVANCE=%.3f`, `pressure_advance`, `apa_limt`, `apax_sys_pavl`,
`AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` `[STR]`.

- `command_config_prtouch_apax@000112f4` `[GH]`: binds `oid` + **`oid_estp`** (extruder stepper).
- `prtouch_apax_task@00011428` `[GH]`: per sample, captures and delta-compresses **three**
  synchronized streams — `ticks` (`timer_read_time`), `datas` (load-cell force),
  **`espds`** (`step_prtouch_get_ivt(oid_estp)` = extruder step interval ⇒ velocity) — and
  streams them via `resault_prtouch_apax …espds=%.*s`. **No trigger logic** (unlike `pres`).
- Host `PrtouchApax._handle_resault`/`get_bst_time` correlate nozzle force vs extruder velocity
  to pick PA, then issue `SET_PRESSURE_ADVANCE`. gcode: `AUTO_APAX RUN_TYPE=`, `WAVE_APAX RUN=`
  (stream waveform to a host GUI), `TEST_APAX`, `PRES_CHECK`. `RUN_TYPE=3` = adjust PA *during*
  printing. No mainline analog.

## 6c. step — hardware-synchronized Z capture (main MCU)

Full notes: `scratch/prtouch_step_notes.md`. `step` is the **main-MCU** half of the probe and
completes the swap-pin loop. All decomp first-party `[GH]`.

- `command_config_prtouch_step@00011014`: binds `oid_xyzs[0..2]` (X/Y/Z stepper oids) and sets
  **`swp_pin = gpio_in_setup(pin,1)`** — on the main MCU the swap line is an INPUT with pull-up
  (the pres/nozzle side drives it as OUTPUT, §6). Confirms the trigger-line direction.
- `command_start_prtouch_step@00011054`: `acq_tick` = sample interval; clears the 64-deep
  `{buf_tick, buf_zpos}` FIFO (0x200 B).
- `prtouch_step_task@00011280`: samples when `elapsed >= acq_tick` **OR `gpio_in_read(swp_pin)
  == 0`** (contact asserted low); pushes `{timer_read_time(), step_prtouch_get_pos_v65(Z_oid)}`;
  then if `swp_pin == 0` sets `acq_tick = 0` → **latches a final Z sample and halts**.
- `command_read_prtouch_step@00011118`: streams a FIFO window, `buf_tick`→`ticks`,
  `buf_zpos`→`datas` (Z positions), via `resault_prtouch_step`.
- `command_cont_prtouch_step@00011238`: `resault_prtouch_step_cnt cnt_x/y/z` from
  `step_prtouch_get_cnt` (per-axis step counts).
- `command_stop_prtouch_step@00011094`: `acq_tick=0`; ack carries the swap-pin state.

**Full hardware-trigger loop:** `pres` (nozzle MCU) detects contact → drives `swp_out_pin` low
(§6); `step` (main MCU) sees `swp_pin` low → records final Z and stops. Host then correlates the
`pres` trigger tick (`resault_prtouch_pres`) with the `step` tick→Z history
(`resault_prtouch_step`) to interpolate contact Z. This is the v3 hardware-synchronized
replacement for v1's host-side `_cal_min_z` (`[PY] prtouch.py:583`), removing the host from the
timing-critical path. Extern helpers `step_prtouch_get_pos_v65/_get_cnt/_get_ivt` (Creality
stepper.c additions) expose Z position / step count / step interval.

## 7. MCU-side implementation summary

`prtouch_v3.o`: ARM EABI5 relocatable, **not stripped, with debug_info**; 51 funcs decompiled
`[GH]`. Owning runtime binary on K2 Plus: nozzle `gd32f303xb` (`fw/F008/noz0_130_G30-noz0_021_000.bin`,
which embeds this object). Key functions and `.o` offsets (image base 0x10000, pre-link):

| function | `.o` offset | role |
|---|---|---|
| `command_config/start/stop/read_prtouch_pres` | 0x107dc/0x1087c/0x1098c/0x10a2c | pres cmd handlers |
| `command_*_prtouch_step` | 0x11014/0x11054/0x11094/0x11118/0x11238 | step cmd handlers |
| `command_*_prtouch_apax` | 0x112f4/0x11304/0x113b4 | apax cmd handlers |
| `pres_get_datas` | 0x1066c | CS1237/ADC read (§4) |
| `pres_csx_w_cfg` / `pres_csx_r_cfg` | 0x10154 / 0x103e8 | CS1237 reg write/read (§4) |
| `pres_tri_check` / `pres_hftr_cal` | 0x10be0 / 0x10b78 | trigger / filter (§5) |
| `prtouch_pres_task` / `_step_task` / `_apax_task` / `_task` | 0x10e50/0x11280/0x11428/0x11588 | scheduler tasks |
| `prtouch_write_zip` / `read_zip` / `reset_zip` | 0x1006c/0x10108/0x10054 | delta compression |
| `prtouch_delay_us` / `_ck_delay` / `_tick_intv_ms` | 0x1002c/0x10000/0x10020 | timing |

State globals: `pr_pres`, `pr_step`, `pr_apax` (`.bss`); `pr_pres` holds per-channel
`clk_pin[]/sdi_pin[]/sdo_pin[]/adc_pin[]`, `use_adcx`, `cfg_regs`, `min/max/add_hold`,
`lmt_dead`, `ned_tftr/hftr/lftr`, `acq_tick`, `swp_out_pin`, and `buf_pres` ring buffers.

## 8. Diff vs mainline & vs v1

See `scratch/prtouch_diff_vs_mainline.md`. Summary:
- **vs mainline `load_cell`/`load_cell_probe`:** separate lineage, not a fork. Both trigger
  on-MCU with filtered samples, but mainline calibrates to **grams** (`counts_per_gram`,
  `trigger_force=75g`, `FRAC_GRAMS_CONV=32768`) and uses a biquad SOS filter chain
  (drift/buzz/notch); prtouch_v3 works in **raw counts** with `min/max/add_hold` and simple
  RC/EMA + despike. Mainline supports HX711/HX717/ADS1220/ADS131M0x — **not CS1237**.
  prtouch_v3 adds three custom MCU objects, a hardware swap-pin trigger, thermal/chamber
  compensation, bed-mesh fall comp, platform detect, outlier check, nozzle clean, apax —
  none of which have mainline analogs.
- **vs v1:** v1 = pure-Python host with generic `hx711s`+`dirzctl` oids, **host-side** trigger
  (slope-rotation), HX711. v3 = custom `prtouch_v3.o`, **MCU-side** trigger, CS1237, hardware
  swap-pin stop, plus compensation features. Filter math is ported v1→v3.

## 9. Mainline-Klipper integration — full feature port

**Goal (per the project owner)**: drive the K2 Plus's existing load-cell probing
hardware from **stock upstream Klipper** with **every Creality feature preserved**.
Replaces `prtouch_v3.py`, `prtouch_v3_wrapper.cpython-39.so`, and `prtouch_v3.o`
with a small upstream-mergeable CS1237 sensor driver plus a suite of opt-in
Klipper extras that reproduce each Creality behaviour as a self-contained module.

Implementation lives in `mainline_klipper/`; full procedure in
`mainline_klipper/INSTALL.md`; PR cover letter in `mainline_klipper/PR_DESCRIPTION.md`;
config template covering every feature in `mainline_klipper/config/k2plus_full.cfg`.

### Architecture: two tiers

1. **Upstream-mergeable core** — fills the one real gap in mainline.
   - `src/cs1237.c` (~360 LoC) — 27-clock 2-wire CS1237 driver, register
     write `0x65` / read `0x56`, DRDY timeout, cfg write/verify state
     machine, sensor_bulk streaming.
   - `klippy/extras/cs1237.py` (~210 LoC) — host shim, sample_rate/gain
     → register-byte encoding, registers as a `load_cell` sensor type.
   - `klippy/extras/cs1237_register.py` (~55 LoC) — auto-adds CS1237 to
     `load_cell.py`'s sensor registry without source patches.
   This is the part proposed for upstream merge — see
   `mainline_klipper/PR_DESCRIPTION.md`.

2. **K2-Plus feature extras** — one Klipper module per Creality
   behaviour, depending only on the core + existing mainline
   infrastructure. Drop in, opt into via printer.cfg, omit any you
   don't want. Nothing in the RE is dropped.

### Feature → mainline-extra mapping

Every Creality `[prtouch_v3]` capability documented elsewhere in this
deliverable has a corresponding Klipper extra in `mainline_klipper/`:

| Creality feature (RE source)                                         | Mainline-Klipper port (this project)            | Section |
|---|---|---|
| Load-cell ADC (`pres_csx_*`, §4)                                     | `klippy/extras/cs1237.py` + `src/cs1237.c`      | `[cs1237 …]` |
| MCU trigger + swap-pin output (`prtouch_pres_task`, §6)              | `klippy/extras/load_cell_swap_trigger.py`       | `[load_cell_swap_trigger]` |
| Step-side swap watch (`prtouch_step_task`, §6c)                      | mainline `trsync` (no port needed) + the same `step_swap_pin` declared as the Z endstop input | (declared on `[stepper_z]`) |
| Thermal Z compensation (`get_z_now_comp`, `prth_tmp_comp`, §5/§10)   | `klippy/extras/load_cell_thermal_comp.py`       | `[load_cell_thermal_comp]` |
| Non-linear thermal coeffs (`temp_non_linaer_a/b/c`, `cmd_SET_TEMP_NOT_LINEAR`) | same module, `temp_non_linear: True` + coefficients | `[load_cell_thermal_comp]` |
| Cumulative-heating-time buckets (`cmd_SET_CUMULATIVE_HEATING_TIME`)  | same module, `cumulative_heating_time:` + parallel lists | `[load_cell_thermal_comp]` |
| Bed-sag compensation (`bed_mesh_fall_comp_diagonal/axis`)            | `klippy/extras/bed_mesh_fall_comp.py`           | `[bed_mesh_fall_comp]` |
| Probe outlier reprobe (`probe_outlier_check.exten_matx`)             | `klippy/extras/load_cell_outlier_check.py`      | `[load_cell_outlier_check]` |
| Precise G28 Z (`prec_get_zeor_z`, retry loop)                        | `klippy/extras/load_cell_g28_precise.py`        | `[load_cell_g28_precise]` |
| Hardware swap-pin loopback test (`cmd_TEST_SWAP`)                    | `klippy/extras/load_cell_test_swap.py`          | `[load_cell_test_swap]` |
| Repeated mesh-cal logging (`cmd_BED_MESH_CAL_LOOP`)                  | `klippy/extras/bed_mesh_cal_loop.py`            | `[bed_mesh_cal_loop]` |
| Regional gcode-aware mesh (`get_regional_cal_data`)                  | `klippy/extras/regional_mesh.py`                | `[regional_mesh]` |
| Platform detection (`PRTOUCH_PLATFORM_DET`)                          | `klippy/extras/load_cell_platform_det.py`       | `[load_cell_platform_det]` |
| Two-temperature levelling (`high_low_temp_leveling`)                 | `klippy/extras/high_low_temp_leveling.py`       | `[high_low_temp_leveling]` |
| Load-cell-aware nozzle clean (`cmd_NOZZLE_CLEAR`)                    | `klippy/extras/load_cell_nozzle_clean.py`       | `[load_cell_nozzle_clean]` |
| Fan disturbance suppression (`disturb_ctl`, `prth_min_fans`)         | `klippy/extras/load_cell_fan_disturb.py`        | `[load_cell_fan_disturb]` |
| UDP wave-debug (`prth_dbg_ippt`)                                     | `klippy/extras/load_cell_wave_debug.py`         | `[load_cell_wave_debug]` |
| Dynamic Pressure Advance (`cmd_AUTO_APAX`, `apax_*`, §6b)            | `klippy/extras/load_cell_pa_tune.py` + `src/load_cell_apax.c` | `[load_cell_pa_tune]` |

### Configuration

Full printer.cfg covering every section above lives at
`mainline_klipper/config/k2plus_full.cfg`. A reduced "basic probing only"
template (skipping the optional extras) is at
`mainline_klipper/config/k2plus_load_cell.cfg`.

The pres/step pins (`nozzle_mcu:PB13`/`PB14` for the CS1237;
`nozzle_mcu:PA15`/`!PC7` for the swap line) match both the active
`F008_CR0CN240319C13` profile and the fallback `F008` — confirmed
above (§1, §10.2). No pin remapping needed for any K2 Plus variant
running the firmware lineage covered by this RE.

### Calibration

`LOAD_CELL_TARE` → hang known weight → `LOAD_CELL_CALIBRATE GRAMS=<n>`
→ `SAVE_CONFIG`. Detailed walkthrough with troubleshooting in
`mainline_klipper/docs/calibration.md`.

### Suggested work order

1. CS1237 datasheet ↔ this RE: cross-check `0x65`/`0x56` opcodes, 27-clock read,
   and `cfg_regs:60 = 1280 SPS / gain 128` decoding.
2. Write + bench-test `src/cs1237.c` against a known load-cell rig.
3. Write `klippy/extras/cs1237.py`; verify `LOAD_CELL_READ` returns plausible
   counts.
4. Calibrate (`LOAD_CELL_CALIBRATE`) and verify `LOAD_CELL_TEST_TAP`.
5. Run G28 Z, then `BED_MESH_CALIBRATE` end-to-end.
6. (Optional) port any Creality extras you decide you need — none are required.

## 10. Unknowns

1. **apax semantics** — RESOLVED (see §6b): load-cell dynamic Pressure-Advance calibration.
   Residual: the host PA-search math (`_handle_resault`/`get_bst_time`) is in the stripped
   `.so`; `CUT_CONT` arg, and `apa_limt`/`apax_sys_pavl` units, undetermined; which MCU runs
   apax not pinned (HYP nozzle, via `oid_estp`).
2. **F008 == K2 Plus** — RESOLVED (see §1): `/etc/init.d/klipper:copy_config()` maps
   `model=F008` to the K2 Plus printer-config directories. The active runtime
   profile on board `CR0CN240110C10` is `F008_CR0CN240319C13` (not plain `F008`);
   pres pins are identical between the two so the mainline integration template
   is unaffected.
3. **`cfg_regs=60` bit fields** — RESOLVED (see §4 + `mainline_klipper/docs/cs1237_protocol.md`):
   `0x3C` = REFO=0, SPEED=11 (1280 SPS), PGA=11 (gain 128), CH=00, bit 0=0.
4. **Host `.so` is stripped** — RESOLVED structurally (math navigable, not transcribed):
   - 557 functions decompiled by Ghidra (60s budget) + 2 big impls re-run at 300s
     (`cmd_AUTO_APAX` 27874 lines, `probe_outlier_check` 19828 lines).
   - **1335-entry DAT→Python-identifier map** recovered by walking `.rel.dyn` relocations
     (`scripts/extract_strtab_relocs.ps1`) — turns every `DAT_xxxxxxxx` in the decomp into
     a named Python identifier. `evidence/2026-05-27_prtouch_v3_so_strtab.tsv`.
   - **88 decomp `.c` files annotated** with `DAT_xxxxxxxx/*=<identifier>*/` inline
     comments via `scripts/annotate_decomp.ps1` →
     `evidence/2026-05-27_ghidra_prtouch_v3_so{,_retry}_annotated/`.
   - **Method → impl address map** (Cython traceback anchors) for every public method.
   - **Algorithm anchor points** located by line in the annotated `cmd_AUTO_APAX` impl
     (CUT_CONT at L1003-1158, sys_pavl at L3748-9002, apa_limt at L11342-17685,
     AUTO_APAX_UPAS state at L26956-26990).
   See `scratch/prtouch_v3_so_decomp_notes.md` and `prtouch_v3_host_notes.md`.
   - **Python-equivalent transcriptions** of 15 small/medium methods (incl. `cmd_TEST_SWAP`,
     `cmd_SET_TEMP_NOT_LINEAR`, `cmd_SET_CUMULATIVE_HEATING_TIME`, `probe_prepare`,
     `get_z_now_comp`, `disturb_ctl`, `check_reise`, …) and **algorithm summaries** for the
     giants (`cmd_AUTO_APAX` 27,874 lines, `PrtouchPres.get_bst_time` 10,144 lines,
     `bed_mesh_fall_comp_*`, `probe_outlier_check.exten_matx`) live in
     `scratch/transcriptions/prtouch_v3_wrapper.py` with line-range anchors into the
     annotated decomp for every cited step.
   - Notable refinement: `cmd_TEST_SWAP` is a **hardware loopback test** (drives swap pin
     from pres, reads back via step), not a config-string compare as the prior
     reconstruction assumed.
   Residual: line-by-line transcription of the remaining huge impls (`get_bst_time` arith,
   `cmd_AUTO_APAX` regression details, the Pres/Step `_build_config` and `_handle_resault`
   bodies) — annotated decomp is the source of truth at that scale.
5. **Step-side swap watch** — RESOLVED (see §6c): `prtouch_step_task@00011280` samples on
   `swp_pin==0` and halts; `command_config_prtouch_step@00011014` sets swap as input pull-up.
   Residual: host-side tick→Z interpolation / `get_bst_zoft` math is in the stripped `.so`.
6. **`command_start_prtouch_pres` arg order** — RESOLVED (first-party `[GH]`
   `command_start_prtouch_pres@0001087c`). Definitive arg-index → field map:

   | arg | field | type | notes |
   |---|---|---|---|
   | args[0] | oid | uint8 | implicit (oid lookup) |
   | args[1] | `pr_pres.cfg_regs` | uint8 | CS1237 register byte |
   | args[2] | `pr_pres.acq_tick` | uint32 | sample interval in MCU ticks |
   | args[3] | `pr_pres.ned_tftr` | uint8 | despike enable / count |
   | args[4] | `pr_pres.ned_hftr` | uint8 | HF-filter enable / coeff |
   | args[5] | `pr_pres.ned_lftr` | uint32 | **divided by 1000.0 on MCU** → host packs `int(coef * 1000)` |
   | args[6] | `pr_pres.min_hold` | int32 | base contact threshold |
   | args[7] | `pr_pres.max_hold` | int32 | upper bound / streaming select |
   | args[8] | `pr_pres.add_hold` | int32 | staged-rise increment |
   | args[9] | `pr_pres.lmt_dead` | uint32 | dead-zone count; MCU clamps to `≥ 64` |

   Post-init the MCU drives `swp_out_pin` HIGH (ready to assert LOW on trigger),
   zeroes `pr_pres.{tri_chxs, buf_pres}`, then `ack_prtouch` returns
   `expar0=64` (the FIFO depth) and `expar1=0`.

   **Bug it caught:** my earlier transcription packed `ned_lftr` as
   `coef * 100`. Corrected in `scratch/transcriptions/prtouch_v3_wrapper.py`
   (`probe_prepare`).
7. **Absolute flash addresses** — all addresses here are `.o`-relative (pre-link); map to flash
   by analysing the linked `noz0` image if absolute addresses are needed. Not on the critical
   path for the mainline integration.
