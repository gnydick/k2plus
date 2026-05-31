# prtouch_v3 — Creality K2 Plus load-cell bed probe (subsystem writeup)

Date: 2026-05-27 (algorithm-extraction + port-fix pass 2026-05-28). Target spec:
`TARGETS.md`. Method: `CLAUDE.md`.

> **Validation status / next step:** RE is complete; the mainline port
> (`mainline_klipper/`) is code-complete and `bed_mesh_fall_comp.py` was corrected
> this round. The remaining work is **bench-validation against the physical K2 Plus**
> — see `deliverables/bench_validation_plan.md`. The cheapest first step (zero
> flashing) is the Tier 0 fall_comp closed-loop: run stock `BED_MESH_CALIBRATE`,
> capture the `[BED_MESH_FALL_COMP]` klippy.log block, and confirm the fixed
> `_apply_diagonal`/`_apply_axis` reproduce it. Read-only SSH to `k2plus` is authorized.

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
- **apax → nozzle MCU** CONFIRMED — apax shares the CS1237 hardware on `nozzle_mcu` (active
  printer.cfg `[prtouch_v3] pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14`; no separate
  `apax_*_pin` config keys exist). `oid_estp` is the extruder stepper's OID, not a separate
  apax-MCU pointer.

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
   - **`apa_limt` / `apax_sys_pavl`** — RESOLVED. Both are wrapper instance *attributes*,
     not `[prtouch_v3]` config keys. Verified by exhaustive grep across **every** K2-family
     printer.cfg in `rootfs/usr/share/klipper/config/` (F008, F008_CR0CN240319C13,
     F008_CR0CN240319C13_1, F012_CR0CN200400C10, F021_CR0CN200400C10, F025_CR0CN200400C10,
     F037_CR5NN251101C10, F038_CR4SNF038C01, GS_01_CR4CU220812S12, GS_03_CR0CN240319C13,
     GS_04_CR0CN200400C10, K1C_CR4CU220812S12, K1_CR4CU220812S{10,11,12}, K1_MAX_CR0CN240110C10,
     K1_MAX_CR4CU220812S{11,12}, K1_MAX_SE_CR4CU220812S12, PF027_CR0CN250701C10) — *none*
     declare `apa_limt`, `apax_sys_pavl`, `apax_*_pin`, or `AUTO_APAX` config keys. apax is
     gcode-only with no user-tunable config surface. Access pattern in the annotated decomp is
     `FUN_00026ad8(self, name)` (= `PyObject_GetAttrString`) for reads and
     `FUN_000265b0(self, name, value)` (= `PyObject_SetAttrString`) for writes —
     `evidence/2026-05-27_ghidra_prtouch_v3_so_retry_annotated/FUN_0011a248@0011a248.c`
     L3748-9002 (`sys_pavl`), L11342-17685 (`apa_limt`). **Units: seconds**
     (Klipper's `pressure_advance` is a duration). Roles:
       - `apax_sys_pavl` = baseline PA value captured at sweep start (the "system PA"
         to restore on abort).
       - `apa_limt`      = sweep upper bound / hard ceiling.
   - **apax MCU placement** — RESOLVED (was HYPOTHESIS). Active K2 Plus `[prtouch_v3]`
     has `pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14` and **no** separate
     `apax_*_pin` / `oid_estp` config keys. apax reuses the same CS1237 hardware on
     **nozzle MCU**; the `oid_estp` is the extruder stepper's OID, not a separate apax
     OID.
   - **`CUT_CONT` arg** — RESOLVED 2026-05-29 (see §10.1; was PARTIALLY RESOLVED). Format
     string `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` `[STR]` confirms it's an integer gcode arg
     to `AUTO_APAX`. Decomp anchor points
     (`FUN_0011a248@0011a248.c` L1003/1053/1108/1158) show `CUT_CONT`'s string value
     written into the result-buffer offsets `local_48[iVar9+3]` and `local_34[0]`
     (the array+3 offset means it's stored alongside `pas` and `i` per `FUN_00019410@00019410.c:320`
     — `(cut_cont, pas, i)` triples are the per-iteration record). **Semantics now CONFIRMED
     (no longer HYPOTHESIS):** `CUT_CONT`→`self.run_cont` is a **scalar integer = the number
     of extrusion/measurement passes**, consumed as `range(self.run_cont)` (L18913→L18955)
     driving an `M82`-extrude/settle/capture loop, also `range(ceil(run_cont/k))` (L14096)
     and reported as `run_cnt=%d` (L9301/27035). The promotion came from a *second
     independent lane within the decomp* — the value's **consumption sites** (the `range()`
     loop + the `%d` count report + the division), distinct from the `gcmd.get_int` relay
     that was the only lane the earlier bounding had read. (The "v1 prtouch.py has no apax
     precedent" note remains true but was never the only possible second source.)
   Residual: the host PA-search math (`_handle_resault`/`get_bst_time`) line-by-line —
   annotated decomp is the source of truth at the giant-function scale.
2. **F008 == K2 Plus** — RESOLVED (see §1): `/etc/init.d/klipper:copy_config()` maps
   `model=F008` to the K2 Plus printer-config directories. The active runtime
   profile on board `CR0CN240110C10` is `F008_CR0CN240319C13` (not plain `F008`);
   pres pins are identical between the two so the mainline integration template
   is unaffected.
3. **`cfg_regs=60` bit fields** — RESOLVED (see §4 + `mainline_klipper/docs/cs1237_protocol.md`):
   `0x3C` = REFO=0, SPEED=11 (1280 SPS), PGA=11 (gain 128), CH=00, bit 0=0.
4. **Host `.so` is stripped** — RESOLVED structurally (math navigable, not transcribed).
   **2026-05-28 update**: PLT-thunk → CPython API name mapping added, raising the
   decomp's named-call coverage from ~2% (Ghidra's auto-resolution alone, ~41 names)
   to **90% on cmd_AUTO_APAX** (1,757 of 1,943 call sites annotated). Mapping verified
   against the CPython 3.9.12 source tree at `reference/Python-3.9.12/` (Include/ headers
   give the actual function signatures); see `evidence/2026-05-28_plt_thunks.tsv` for
   the 13-entry table (8 HIGH confidence Py* APIs, 4 MEDIUM confidence Cython runtime
   helpers, 1 LOW). Annotator: `scripts/annotate_thunks.ps1`. Annotated output:
   `evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/` (171 files, 8,511 call
   sites named — across the full decomp dir) and
   `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/` (the 2 retry-budget
   functions: `cmd_AUTO_APAX`, `probe_outlier_check`). Top thunks:
   - `FUN_00026bb0` → `Py_DECREF` (731x in cmd_AUTO_APAX)
   - `FUN_00027a8c` → `Py_INCREF` (257x; observed `Py_INCREF(&_Py_NoneStruct)`)
   - `FUN_00026ad8` → `PyObject_GetAttrString` (205x)
   - `FUN_00027104` → `Py_XDECREF` (153x)
   - `FUN_00027688` → `PyObject_IsInstance` (135x; observed with `&PyList_Type`, `&PyTuple_Type`)
   - `FUN_000265b0` → `PyObject_SetAttrString`
   - `FUN_00026af0` → `PyImport_ImportModule` (`datetime`)
   - `FUN_000299c8` → `PyErr_ExceptionMatches` (iterator-end check via `PyExc_StopIteration`)
   - `FUN_0002d990` → `__Pyx_GetItemInt` (Cython compiled `seq[i]`)
   - `FUN_00030164` → `__Pyx_SetItemInt`
   - `FUN_00026a6c` → `PyObject_Length`
   - `FUN_00030290` → `__Pyx_PyObject_Call`
   This makes the annotated decomp readable enough to track the apax algorithm in real
   Python-ish form (e.g. `FUN_000265b0/*=PyObject_SetAttrString*/(self,
   DAT_0015ed84/*=sys_pavl*/, puVar18)` reads cleanly as `self.sys_pavl = puVar18`,
   confirming on the spot that `sys_pavl` is the baseline-PA restore target in apax's
   abort path).
   **2026-05-28 (later) — authoritative thunk table + layer correction.** A Ghidra
   re-import (`ghidra_scripts/DumpThunksAndRetryDecomp.java` via
   `scripts/ghidra_headless.bat`) dumped the program's full external-symbol table:
   **284 resolved PLT thunk entries** (≈142 unique CPython APIs, each appearing twice —
   the binary has two thunk regions, `.plt` at `0x18xxx` and `.plt.got` at `0x15fxxx`,
   the normal ELF lazy/eager split). Saved as
   `evidence/2026-05-28_ghidra_full_thunks/plt_imports_full.tsv`. This corrects the
   *layer* of the hand-built mapping above: the addresses I annotated (`0x26bb0`,
   `0x27a8c`, …) are **not** PLT thunks — they sit in the `0x2xxxx` Cython-helper range
   (cmd_AUTO_APAX makes 1,793 of its calls there, 0 to the raw thunk table). They are
   Cython-emitted wrapper/inline helpers that forward to (or inline) the real APIs.
   Notably `Py_INCREF`/`Py_DECREF` do **not** appear in the thunk table at all (they're
   CPython macros, not exported symbols — only their underlying `_Py_NewReference` /
   `_Py_Dealloc` are thunked), which positively confirms `FUN_00026bb0` (731 calls, one
   pointer arg) is the compiled inline of the `Py_DECREF` macro. So the functional
   annotations are correct; the precise helper→thunk forwarding is being captured by
   decompiling the 13 helper bodies (`evidence/2026-05-28_ghidra_full_thunks/RETRY_*.c`).
   **Helper bodies decompiled (ground truth) — 5 of 13 hand-IDs corrected:**
   `00026bb0`=`Py_DECREF`✓, `00027a8c`=`Py_INCREF`✓, `00026ad8`=`__Pyx_GetAttrStr`✓,
   `00027104`=`Py_XDECREF`✓, `000265b0`=`__Pyx_SetAttrStr`✓,
   `00027688`=`Py_IS_TYPE` (was IsInstance — body is bare `a==b`),
   `00026af0`=`__Pyx_GetModuleGlobalName` (was ImportModule — getattr-on-globals +
   NameError), `000299c8`=`PyErr_GivenExceptionMatches`,
   `0002d990`=`__Pyx_GetItemInt`✓, `00030164`=`__Pyx_PyObject_Call2Args` (was SetItemInt
   — builds a 2-tuple and calls), `00026a6c`=`__Pyx_PyObject_IsTrue` (was Length —
   True/False/None fast-path then `PyObject_IsTrue`), `00030290`=`__Pyx_PyObject_CallOneArg`,
   `000269c4`=`__Pyx_PyObject_Call`. Verified names + body evidence in
   `evidence/2026-05-28_plt_thunks.tsv`. Re-annotated decomp:
   `evidence/2026-05-28_ghidra_prtouch_v3_so_thunks_annotated/` (cmd_AUTO_APAX now 90%
   named, 1757/1943 call sites, with ground-truth names).

5b. **`FUN_000ddc1c` identified** (2026-05-28, supersedes the earlier "low-value helper,
   timed out" note). It is **`PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE` (impl)** — the
   top-level bed-mesh-calibration orchestrator, and the single main method that was absent
   from the address map (its nested locals `get_regional_cal_data` @ `000570c0`,
   `probe_abnormal_retry` @ `0005e430`, `cal_bst_probe_z`, and the
   `probe_abnormal_retry.<lambda>` *were* mapped). Identification is definitive: the
   `__pyx_pw_` arg-parse wrapper `FUN_001025e4` parses `self`+`gcmd`, emits the literal
   `"cmd_BED_MESH_CALIBRATE"` arg-count error string (via `FUN_00026680`), then tail-calls
   `FUN_000ddc1c(self, gcmd)`. The decompile is *not* timeout-bound — it fails with
   "Response buffer size exceeded" after ~859s at Ghidra's default 50 MB decompiler payload,
   i.e. the function's body is larger than `cmd_AUTO_APAX` (27,874 lines, which decompiles
   fine). Re-running with `DecompileOptions.setMaxPayloadMBytes(512)`
   (`ghidra_scripts/DumpThunksAndRetryDecomp.java`). Significance: this is the orchestrator
   that sequences G28 → tare → probe-grid → `probe_outlier_check` → `bed_mesh_fall_comp_*`
   → regional/high-low-temp — i.e. the control flow my mainline port reproduces as
   independent opt-in extras. Its probe-order is the reference the integration's
   `BED_MESH_CALIBRATE` hook chain must match.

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
   `get_bst_zoft` math — **RESOLVED + runtime-validated 2026-05-28**: `bst_zoft =
   bst_pose − tri_pose`, the per-probe Z refinement. Confirmed on the live printer:
   the logged per-probe `z_compensation` field equals `bst_zoft` in **169/169 probes
   (100%)**, and the mesh point stores the refined `tri_pose` (= raw `bst_pose` −
   `bst_zoft`). `tri_time` is a literal `0` (204/204 probes). See
   `deliverables/bench_validation_plan.md`. (Full get_bst_time waveform pipeline —
   SRC→FTR→atan-derotate→argmin producing `best_indx` — is nontrivial and captured
   per-probe for a future end-to-end reproduction; `best_indx` is not a plain argmin.)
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

8. **Source-level prior available** (added 2026-05-28). The rootfs ships *readable Python*
   source for the bed-probe / nozzle-clean / sampling ancestors of every v3 algorithm:
   - `rootfs/usr/share/klipper/klippy/extras/prtouch.py` — **818 lines, 46.6 KB** of v1
     algorithm in plain Python. Notable functions and their v3 counterparts:
     - `_get_linear2(p1, p2, po, is_base_x)` (line 185) — 6-line 2-point linear-
       interpolation primitive. Solves `po[2] = a·po[x|y] + b` where `(a, b)` is the
       line through `(p1, p2)`. **This is the primitive `get_bst_time` (v3) and
       `get_best_rdy_z` (v1) both build on** — bilinear interpolation in the spatial
       case (v1), temporal in the apax case (v3).
     - `get_best_rdy_z(rdy_x, rdy_y, base_pos)` (line 314) — 11-line **bilinear-Z**
       interpolation: 3 `_get_linear2` calls (left edge / right edge / mid-X).
       Same naming pattern as v3's `get_bst_time` but different domain (spatial vs
       temporal); the 10,144-line v3 decomp is mostly Cython boilerplate around a
       similar small amount of real arithmetic.
     - `_check_trigger(arg_index, fit_vals, unfit_vals, min_hold, max_hold)` (line 199)
       — ancestor of v3's MCU-side `pres_tri_check` algorithm.
     - `probe_by_step(rdy_pos, speed_mm, min_dis_mm, min_hold, max_hold, up_after)`
       (line 619) — ancestor of v3's step-side hardware-sync capture.
     - `clear_nozzle(hot_min_temp, hot_max_temp, bed_max_temp, min_hold, max_hold)`
       (line 353) — direct ancestor of v3's `cmd_NOZZLE_CLEAR`.
     - `measure_gap(zero_z)` (line 382), `_cal_min_z(start_z, hx711_vals)` (line 583).
   - `prtouch_v2.py` (26 lines) and `prtouch_v3.py` (18 lines) are thin loader shims
     — all v2/v3 logic lives in their `.so` wrappers, which were Cython-compiled from
     similarly-shaped Python source that Creality did NOT ship.
   - `prtouch.pyc` / `prtouch_v2.pyc` / `prtouch_v3.pyc` are bytecode duplicates of
     their `.py` companions (sizes ~match); no extra information would come from
     decompiling them with `decompyle3`.
   - **No apax/AUTO_APAX precedent in v1** — apax was added in v3 only. The .so wrapper
     is the only source for it.
   **Build context** (from opkg manifests): `Python 3.9.12` (`libpython3-3.9.control`,
   `python3-base.control`), OpenWrt SDK `kl_C4408_V2`,
   `Architecture: arm_cortex-a7_neon`.
   **Recommendation**: use `prtouch.py` (v1) as the source-level prior when refining the
   v3 decomp for any bed-probe / nozzle-clean / `pres_tri_check` algorithm. Cython
   preserves function names + control flow, so the v3 `.so` is essentially v1's `.py`
   with K2-Plus-specific extensions (apax, hardware swap-pin, axis_twist_compensation
   integration).

9. **Giant-function algorithms extracted + adversarially verified** (2026-05-28).
   A multi-agent extraction pass (run `wf_21d6d647-19d`) read the ground-truth-annotated
   decomp of the largest functions, each extraction independently re-checked by an
   adversarial verifier. The verifier caught **6 major first-pass errors** (inverted
   operators, a swapped sin/cos, a mislabelled argument). Full corrected writeup in
   `scratch/transcriptions/workflow_findings_2026-05-28.md`; raw payloads in
   `scratch/apax_harvest.json`. Net resolutions (corrections folded in):

   - **cmd_AUTO_APAX is a BISECTION search**, not a linear sweep. Midpoint
     `sys_pavl = (a+b)/2 + self.oft_rest`, clamp `<0→0` (L8851-8922); tracks both
     up (UPAS) and down (DPAS) candidates — supersedes the earlier "upward only" note.
     `RUN_TYPE` 0/1/2/3 = stop / E-only / XYZE / in-print (CONFIRMED, help string).
     Final: `SET_PRESSURE_ADVANCE ADVANCE=%.3f % sys_pavl` then (flag-gated)
     `configfile.set("prtouch default", "sys_pavl", v)` + `SAVE_CONFIG` — **apax
     persists the tuned PA to config.** Candidate scoring reuses the get_bst_time
     de-rotation residual.
   - **`CUT_CONT` — RESOLVED (transcribed 2026-05-29, was PARTIALLY/HYPOTHESIS).**
     `self.run_cont = gcmd.get_int('CUT_CONT', default=self.run_cont)` (read L932, store
     L1214; config default `apax_run_cont`, exact value not in shipped cfg). It is a
     **scalar integer = the count of extrusion/measurement passes** the tuner performs:
     consumed as `range(self.run_cont)` (`FUN_0011a248` L18913→L18955, py src 556) whose
     loop body issues an extruder script + **`M82`** + `wait_moves` + `delay_s` per
     iteration (L18955–19600) — i.e. `for _ in range(self.run_cont): <extrude/settle/
     capture pass>`. Also used numerically as `range(ceil(self.run_cont / k))` (L14060/
     14096) and reported as the `run_cnt=%d` field (L9301/27035), both confirming it is
     an int. **CORRECTION:** an earlier note here called `run_cont` a list with
     `down_cnt = len(run_cont)-1` — that was a misread; the `len-1`/`sorted` act on the
     separate up/down candidate-PA lists (`local_110`/`local_128`), not `run_cont`.
   - **`get_bst_time` is NOT a tick→Z linear interpolation** (corrects §10.5's
     residual and the earlier `_get_linear2` analogy). It is a force-waveform
     **trigger-point extractor**: min-max feature scaling → atan **de-rotation**
     (`val = round(mean,0)*sin(-θ) + round(p,0)*cos(-θ)`, sin/cos verifier-corrected)
     → sliding-window **min-filter** (`pd[i]=min(pd[i:i+cal_fter[0]])`) → **trimmed-mean
     baseline** (`sum(sorted(pd)[n//3:2n//3])/len`) → **argmin** to pick the contact
     index/time. `tri_time` is a literal `0` (not `pres_time[-1]`). `cal_fter` =
     filter config (`[0]`=window, `[2]`=gain). It is the v3 analog of v1's
     `_cal_min_z`/`_check_trigger`, host-side.
   - **`bed_mesh_fall_comp_axis` is per-column, NOT a 3×3 grid** (verifier
     grep-confirmed zero floor/reshape/rotate). Real signature
     `(self, matrix, comp_value)`: `z = np.array(matrix)`; `z[:,j] += fit(comp_value)[j]`.
     The 9 config floats are `comp_value`, fit per-column. **→ my mainline
     `bed_mesh_fall_comp._apply_axis` (3×3 quantised) likely diverges; see port-divergence
     table in the findings doc.**
   - **probe_outlier_check** uses a GLOBAL `mean ± err_vari·std` criterion with
     `err_dead` as a band-half-width **floor** (`up_lim=max(mean+k·std, +err_dead)`,
     `dn_lim=min(mean-k·std, -err_dead)`) — not the 3×3 fixed-threshold my port uses.
   - **prec_get_zeor_z**: outlier filter `[x for x in deltas if x < max_chps]`
     (`max_chps`=`prth_max_chps`, default 8); central value
     median/mean/fallback-mean by valid-count; convergence `abs(median Z) <= g28_prec`
     (not a spread test).
   - **cmd_SET_TEMP_NOT_LINEAR**: gate is `STATE == 0 → preview` (Py_EQ, helper
     FUN_00029ee4) — my port's STATE=0/1 matches. `now_comp` clamped to `[0, ~0.1]`
     (upper 0.1 INFERRED from IEEE low word).
   - **PrtouchPres._handle_resault** (FUN_00045720) is the **PRES amplitude** path
     (`cmd_TEST_PRES_AMPLITUDE`), 2 streams only — NOT the apax 3-stream handler.
     Amplitude `= max(window) - min(window)` (peak-to-peak); pass-count
     `+= 1 if diff < threshold`.
   - **PrtouchApax._handle_resault** (impl `FUN_0003ac20`, decompiled 2026-05-28 via
     PyMethodDef `0x1559f4` → `pw` `FUN_00041f84` → computed-call `pf` body) is the
     **apax 3-stream ingest**: unzip `ticks`/`datas`/`espds`, tick→print-time, and
     per-channel `apax_{time,data,espd}[ch].extend(...)`. Pure accumulation; the PA
     bisection that consumes the buffers is in `cmd_AUTO_APAX`. Matches the nozzle-MCU
     dict cmd `resault_prtouch_apax … ticks=%.*s datas=%.*s espds=%.*s`
     (`evidence/2026-05-28_noz_mcu_F008.dict.json`). See findings doc §"Unknown #2".

   **Port-divergence consequences** (full table + cmd_BED_MESH_CALIBRATE
   orchestration sequence in the findings doc):
   - **`bed_mesh_fall_comp` — FIXED 2026-05-28.** Both curves were wrong and are
     now corrected against the decompiled functions: `_apply_axis` 3×3-grid →
     per-column resize-to-N (`z[:,j]+=fit[j]`, FUN_00054250); `_apply_diagonal`
     `(i+j)%n` modulo-band → rot90 + per-column resize-to-N + rot90-back
     (FUN_000516f0). The comp vector is pad-0/truncated to the matrix dimension.
     **Rotate-back direction RESOLVED 2026-05-31 (migration 0012, static):** forward =
     `np.rot90(z)` k=1/CCW (L248/L257, 1-arg), back = `np.rot90(result, k=-1)`/CW
     (L1030, `PyDict_SetItem("k", DAT_0015d11c=-1)`). This **caught + fixed a port bug** —
     `_apply_diagonal` had the handedness backwards (CW-forward/CCW-back), which reverses the
     comp vector (adds `fit[N-1-i]` not `fit[i]`, verified on a 2×2); fixed by swapping to
     `_rot270` (CCW) forward / `_rot90` (CW) back, now bit-matching Creality. The per-column
     index is subsumed (correct rotation ⇒ the per-column add reproduces Creality). No longer
     bench-gated for correctness. See findings §5m + `understanding/migrations/0012_*`.
   - apax (bisection vs sweep), the outlier criterion (global mean±k·std + dead-band
     floor vs 3×3 fixed-threshold), and precise-G28 convergence (`abs(median)≤g28_prec`
     + `delta<max_chps` filter) diverge algorithmically; the ports remain behaviorally
     serviceable and each now carries an evidence-citing `NOTE` block pointing to the
     verified Creality algorithm and flagged for bench validation before adoption
     (`load_cell_pa_tune.py`, `load_cell_outlier_check.py`, `load_cell_g28_precise.py`).
   - **Orchestration order CONFIRMED to match**: Creality's cmd_BED_MESH_CALIBRATE runs
     probe-grid → `probe_outlier_check` → `bed_mesh_fall_comp_diagonal` → `_axis` →
     final mesh install; my integration's hook chain (`load_cell_outlier_check` on
     `bmc.probe_finalize`, then `bed_mesh_fall_comp` on `BedMesh.set_mesh`) preserves
     outlier→fall-comp and diagonal→axis ordering.
   - `fall_comp_diagonal` rotation approach, the STATE gate, and the PRES amplitude
     sign all CONFIRMED to match.

6. **`get_regional_cal_data` + `cmd_NOZZLE_CLEAR` — RESOLVED (transcribed 2026-05-28).**
   - **`get_regional_cal_data`** (`FUN_000570c0`, nested local of cmd_BED_MESH_CALIBRATE):
     regional model-bounded meshing. Opens the active print's gcode file, parses the
     slicer header comments `; MINX/MINY/MAXX/MAXY =` (`startswith`+`removeprefix`→float,
     L740–1362), clamps to `bed_mesh.mesh_min/max`, recomputes the probe grid, and
     re-issues `BED_MESH_CALIBRATE` restricted to that region (L4029–4035, gated by
     `check_reise`; `PR_ERR_CODE_REGION_G29` on failure). Config:
     `regional_prtouch_switch`/`_percentage`, `need_steady_regional`. **NOW PORTED
     (2026-05-28):** `mainline_klipper/klippy/extras/regional_bed_mesh.py` —
     `REGIONAL_BED_MESH_CALIBRATE` parses the `; MINX/MAXX` headers and re-dispatches the
     stock `BED_MESH_CALIBRATE MESH_MIN/MESH_MAX/PROBE_COUNT`, reusing mainline's tested
     calibrate. **PRINT-CONTEXT VALIDATED 2026-05-28 (read-only, live print):** the
     firmware logged `[MINX..MAXY]=[222.88,135.03,240.38,152.53]` →
     `[START_X,START_Y,END_X,END_Y]=[5,3,6,4]` (grid INDICES) and probed the standard grid
     points 217.5/260 × 132.5/175. This **caught + fixed a port bug**: Creality SNAPS the
     box to the enclosing cells of the configured grid (probes a subset of the standard
     points) — it does NOT build a fresh grid like mainline `ADAPTIVE=1`. The port was
     rewritten to grid-snap; a self-test reproduces `[5,3,6,4]` and the exact coords.
     Forced divergence: mainline needs PROBE_COUNT≥3, so Creality's 2×2 snap → 3×3.
     (Separately, the live print-leveling also does **bed-plane anchoring** around the patch —
     CHARACTERIZED 2026-05-31, migrations 0009/0010. From the oracle (Run F), the sequence is:
     **[nozzle clean] → center Z-datum → regional patch → front-left L sweep**. The first phase —
     3 probes at (≈143,**355**) — is **NOT anchoring**: it is the **nozzle-clean probe** at the
     configured clean station `prth_clr_probe_pos:150,355` (`cmd_NOZZLE_CLEAR`; strings
     `prth_clr_brush_pos`/`clr_brush_pos`/`BOX_NOZZLE_CLEAN`), run first to clean the nozzle. The
     **anchoring proper** is the **center Z-datum** (175,175 ×6 = the **precise load-cell G28-Z
     home**, `prec_get_zeor_z` with `NEXT_HOMEZ_NACCU` accumulate + G28 accuracy-retry —
     `_handle_homing_move_end`/`G28_RE_CHECK`/`ACCURACY G28 retry`; RESOLVED 0011, the "vs G28-Z
     home" split was false since `prec_get_zeor_z` IS that home; the datum doubles as the anchoring
     center reference) plus the **front-left L reference sweep** (front edge Y=5 + left edge X=5, Z
     mapping the global tilt), establishing the bed plane onto which the **regional patch**
     (`get_regional_cal_data`) is placed. This is the v3 evolution of v1's readable
     `probe_ready`/`get_best_rdy_z`: v1 clears the mesh, probes the 4 corners ×3 into `rdy_pos`, and
     bilinearly interpolates a base plane onto which the mesh sits; v3 samples center+edges/corners
     as the reference set (`.so` `set_mesh`/`get_mesh`/`bed_mesh_probe_finalize`) and places the
     regional patch on the fitted plane. **CLOSED — no open items** (migration 0014): the exact v3
     plane-fit numerics are formally CLOSED-accepted, not transcribed — the algorithm is the v1
     `get_best_rdy_z` bilinear analog (readable) and the port reuses mainline's tested calibrate, so
     there is no port-correctness stake. See findings §5j/§5k/§5l +
     `understanding/migrations/0009_*`–`0014_*`.)
   - **`cmd_NOZZLE_CLEAR`** (`FUN_00065888`, wrapper `FUN_00072fa0`, py L1569): nozzle/
     probe-tip clean — `HOT_MIN_TEMP`/`HOT_MAX_TEMP` gcode args, M104/M109 heat bracket,
     requires homed XYZ (`PR_ERR_CODE_NEED_RESET_XYZ`), `random.uniform`-jittered brush
     passes via a `BOX_NOZZLE_CLEAN` macro, accel boost (`SET_VELOCITY_LIMIT
     ACCEL=5000`)+restore, integrated probe/mesh. Port `load_cell_nozzle_clean.py` now
     carries an evidence-citing NOTE for the 3 divergences (random-anchor serpentine vs
     per-pass jitter; inlined motion vs macro; no accel boost). Findings doc §5a/§5b.

7. **`high_low_temp_leveling` — port model REFUTED (2026-05-28).** The port
   `high_low_temp_leveling.py` implemented a two-temperature double-mesh + delta. The
   decomp does NOT support it: `high_low_temp_leveling` has one consumer,
   `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`), read once as a boolean at decomp L13010 /
   py L1857; that function does **no** bed-temp-setting (no M190/M140/SET_HEATER/
   TEMPERATURE_WAIT, no `heater.set_temp`) and **no** second mesh pass — it only reads
   `heater_bed.target_temp` for the fall_comp gate. Bounded via decomp + shipped config:
   it's a boolean MODE flag (default True, set True on K2 Plus
   `config/F008_CR0CN240319C13:350`, in the fall_comp/regional cluster); the conditional
   (py source 1857→1864→1866) operates on mesh Y-bounds (`start_y`/`end_y`) and a modulo
   (`x % CONST`, probe-row/region selection) — i.e. a single-pass probe-region selector,
   NOT a two-temperature mesh. Port header flags HYPOTHESIS-grade.
   **BENCH A/B (2026-05-28, read-only): the flag is INERT in a cold standalone
   `BED_MESH_CALIBRATE`.** True vs False (config verified, `FIRMWARE_RESTART` between)
   gave an identical 81-point grid, identical center-out probe order, statistically
   identical compensation (mean 0.01863 vs 0.01817 mm = 0.46 um, per-point direction
   balanced 29:32 = run-to-run noise), and identical log structure (no `high_low`/region
   marker). So the branch gates on a condition absent in a cold standalone cal
   (print-temp bed/chamber and/or `regional_prtouch_switch`, commented out here).
   **HEATED A/B (2026-05-28): still inert at high bed temp.** Run C (~100 °C, False) vs
   Run D (110 °C, True): identical 81-pt grid AND identical probe order; the only comp
   difference (+1.7 µm) was a uniform shift with NO spatial clustering = the 10 °C bed
   delta + noise, not a region effect. So `high_low_temp_leveling` has no detectable
   effect on standalone `BED_MESH_CALIBRATE` cold OR hot; the lone untested gate is
   `regional_prtouch_switch:True`. Port consequence (confirmed cold+hot):
   `high_low_temp_leveling.py` no longer runs the refuted two-temp routine — **rewritten
   to a documented no-op shim** that records the RE story and points at the real feature.
   I inferred it was the **enable gate** for the region-aware path (decomp L13010:
   False→calls a start_y/end_y mesh routine, True→skips). **Bench-DISPROVEN (Run F,
   2026-05-28):** a print with `high_low_temp_leveling:False` (switch left default-True)
   STILL regional-restricted identically (`[5,3,6,4]`), so high_low does NOT gate
   regional — `regional_prtouch_switch` is the driver. Net across standalone (cold/hot)
   + print (True/False): high_low had **no observable effect on bed meshing**; role
   left UNDETERMINED. The real region-aware feature is in `regional_bed_mesh.py` (§10.6),
   gated on `regional_prtouch_switch` only. Findings doc §5a/§5c.

   **BRANCH READ 2026-05-29, then VERDICT DOWNGRADED 2026-05-31 (RESOLVED → HYPOTHESIS).**
   A line-by-line read of both arms of the `if (iVar3 == 0)` at decomp L13090 shows the
   branch **constructs** a serpentine raster: `high_low_temp_leveling` is **not a leveling
   gate and does not change which points are probed** — within this branch it selects a
   **probe-traversal-ORDER (serpentine raster orientation).** FALSE arm (`LAB_000e29a8`, py 1864/1866): **Y-major serpentine** — outer
   loop `range(start_y, end_y+1)` (L13254→`__Pyx_PyObject_Call(DAT_0015cc04=range,…)`),
   per-row `row % 2` (`FUN_0002d5b4(…,2)`, L13406) selects forward `range(start_x,end_x+1)`
   (L13831) vs reversed `range(end_x, start_x-1, -1)` (step `DAT_0015d11c`=PyLong(-1),
   L13642). TRUE arm (L14975-15643): reads `self.heater_bed.target_temp`
   (`DAT_0015e91c`→`DAT_0015dc84`, L14975/15018) and does
   `PyObject_RichCompare(target_temp, DAT_0015dbe0, 0)` — op 0 = `Py_LT`, and
   `DAT_0015dbe0 = PyLong_FromLong(0x50)` = **80** (`FUN_0001e2cc:161`), i.e.
   `target_temp < 80`. If that is **false (bed ≥ 80 °C) it executes `goto LAB_000e29a8`
   (L15141)** — the *identical* Y-major code. Only when `target_temp < 80` does it run
   the **X-major serpentine** (axes transposed: outer `range(start_x,end_x+1)`, inner Y
   with `col % 2` choosing forward/reversed Y). Both arms span the same inclusive
   `start_x..end_x` / `start_y..end_y`; the `%2` is a direction-parity test, **not** an
   N>1 stride (effective stride 1). **This is why the bench A/B saw nothing**: a
   serpentine and its transpose enumerate the same (x,y) set, so the 81-pt grid and the
   regional snap (which depend on the point *set*, not visit order) are invariant — and
   on any hot-bed leg (target ≥ 80) the TRUE path is literally the FALSE code.
   **Corrects two bounding-stage inferences above:** the `heater_bed.target_temp` read is
   the high_low TRUE-arm sub-guard (not "only the fall_comp gate"), and the py-1866 modulo
   is `%2` direction-parity (not a "probe-region selector"). Port consequence: the
   `high_low_temp_leveling.py` no-op shim is **correct for mesh *results*** (point set
   unchanged) but should note it omits the real effect — probe *order/orientation*, which
   can only matter via thermal-drift-during-probe, not point selection. Triangulated:
   agent transcription + my independent re-grep of L13090/15059/15141 + module-init
   constant `=80`. Findings doc Unknown high_low / §5d.

   **DOWNGRADE 2026-05-31 (RESOLVED → HYPOTHESIS; branch `re/highlow-order-reconcile`).**
   The branch read above stands; the *verdict that it is a live order toggle* is withdrawn.
   Two facts: (1) the bench **already captured probe order** and it did not change — A/B/C/D
   show an identical concentric **spiral** True vs False at cold AND hot (findings §5b/§5c,
   L380/L400-402); `klippy_tail_E.txt` (flag True) is an 87-point spiral, not a serpentine.
   §5d predicted X-major(cold,True) vs Y-major(False) — a *visible* difference — and the
   bench saw none, falsifying it. (2) A static grep of the full 32,592-line `FUN_000ddc1c`
   for `sort|reverse|spiral|hypot|sqrt|distance|argmin|nearest` returns **zero** — there is
   no reorder that could turn the branch's boustrophedon serpentine into the observed
   concentric spiral, and `self.probe_points` is read at L9267 (**before** the branch at
   L13010). So the serpentine the branch builds is **not** the probed order in any of the 5
   captures; the flag's runtime effect is **UNOBSERVED** (point set, z-values, and physical
   probe order all flag-invariant). Role reverts to **HYPOTHESIS**. Open (static, not bench):
   the spiral generator that feeds `probe_points`, and whether the L13010 serpentine block is
   reached at all (regional-only?). See findings §5e + `understanding/migrations/0004_*`.

   **REFINED 2026-05-31 (migration 0005; verdict unchanged).** Three FACTs from the readable
   shipped Python settle the mechanism (no decomp guessing): (1) **probe order == list order** —
   `ProbePointsHelper._move_next` probes `probe_points[len(results)]` strictly in sequence and is
   itself the emitter of the `"probe at …"` log lines (`rootfs/.../probe.py:439-456,150-153`), so
   the observed concentric spiral *is* exactly the order `cmd_BED_MESH_CALIBRATE` passes — this
   closes the earlier "is the order normalized downstream?" caveat (it is not). (2)
   `bed_mesh._generate_points` is a **Y-major serpentine** (`bed_mesh.py:404-421`), the same shape
   the high_low FALSE arm builds — yet the probed order is a spiral matching **neither**. (3) Hence
   the spiral is imposed **inside the `.so`** (inline, un-strtab-named — `bed_mesh.py`/`probe.py` do
   no spiral reorder, and the strtab has no spiral/ring/generate identifier). A third independent
   line confirming high_low's orientation never reaches the probe order. Residual A is **narrowed**
   (in-`.so` inline reorder, exact site unpinned); Residual B (the L13010 guard) stays open. See
   findings §5f + `understanding/migrations/0005_*`.

   **Residual B — RESOLVED 2026-05-31 (migration 0006).** A first-party Ghidra dominator +
   reverse-reachability analysis (`ghidra_scripts/GuardOfBlock.java` over all 2529 basic blocks;
   report `evidence/2026-05-31_ghidra_guard/guard_FUN_000ddc1c.txt`) shows the high_low read
   (block #397 @ `000e15d4`, slot read @`000e15f8`) is **not in a loop** and is **NOT gated** by
   `regional_prtouch_switch` or `isCalibrateFlg`: the only `regional_switch` dominator (#242) is a
   GetAttrStr **NULL-check** (not an `IsTrue` truth-test — so both truth-arms reach the read), and
   the `isCalibrateFlg` dominator (#241) is a `__Pyx_SetAttrStr` **write** (`self.isCalibrateFlg=…`).
   All 137 dominating conditionals are error/exception checks (~130 escaping into the Cython
   cleanup ladder `000ed5f4`→`000f4f18`). ⇒ the high_low serpentine block is **reached
   unconditionally** on any non-raising `BED_MESH_CALIBRATE`. With 0004/0005 this sharpens the
   verdict to **evaluated-every-calibrate-but-inert** (its serpentine never becomes the probed
   spiral order). Verdict grade unchanged (runtime effect HYPOTHESIS/UNOBSERVED). Residual A
   (exact in-`.so` spiral site) remains open. See findings §5g + `understanding/migrations/0006_*`.

   **Residual A — RESOLVED 2026-05-31 (migration 0007); "reorder" was the wrong frame.** There
   is no list reorder: the center-out spiral is the wrapper's **own probe-grid visit order**.
   `cmd_BED_MESH_CALIBRATE` reads the grid via `bmc.probe_helper` (`probe_points`, decomp L6030 —
   the Y-major serpentine from `bed_mesh._generate_points`) and **visits the points center-out**
   (inline index arithmetic), driving the per-point `run_probe` (probe.py `_probe`, the `"probe
   at"` emitter + axis_twist comp) via its nested locals `cal_bst_probe_z`/`probe_abnormal_retry`
   (`FUN_0005e430`). It does **not** use `ProbePointsHelper.start_probe`/`_move_next` and does not
   rewrite any list. Triangulated by elimination: the `.so` never `SetAttrStr`s `probe_points`/
   `points` (`evidence/2026-05-31_ghidra_guard/slotrefs.txt`); raw `strings` has `run_probe`/`bmc`/
   `probe_helper` but no `start_probe`/`update_probe_points`/`ProbePointsHelper`; the only sort
   primitive (`PyList_Sort`) is used solely for apax PA candidates, outlier cells, and the
   get_bst_time trimmed-mean — never the grid; and `bed_mesh._generate_points` is a serpentine
   (probe.py preserves order). Empirically, standalone Run A starts at center (175,175) and
   spirals out. **Sub-residual A′ (minor, open):** the exact center-out index formula inside
   `FUN_000ddc1c` is not transcribed. See findings §5h + `understanding/migrations/0007_*`.

   **A′ — CLOSED 2026-05-31 (migration 0008); high_low thread FULLY CLOSED.** The visit order,
   read exactly off the oracle (the 81-point standalone sequence), is **center-out concentric
   square (Chebyshev) rings**: ring 0 = bed center (175,175) — which is also the "center
   Z-reference" the print-leveling note flagged; ring k (k=1..4) = the 8k points at Chebyshev
   distance k, each ring walked **clockwise** (top L→R → down right → bottom R→L → up left),
   entered outward, ring 4 = bed edge (5/345). Reproducible and exact. (Trailing `4.75,5.25`/
   `5.25,5.25` = `probe_abnormal_retry` jittered reprobes of corner (5,5).) The decomp loop is
   located (probe section after `bmc.probe_helper` @ L6031); the literal Cython ring-index
   expression is **CLOSED-accepted, not transcribed** (migration 0013) — zero behavioral value over
   the oracle and **no port-correctness stake** (high_low is runtime-inert with a no-op-shim port).
   **high_low residuals: none remain** — the branch constructs a serpentine evaluated every
   calibrate but runtime-inert; the real order is this center-out ring walk, flag-independent. See
   findings §5i + `understanding/migrations/0008_*`,`0013_*`.

   **`CUT_CONT` — RESOLVED 2026-05-29** (see §10.1): `self.run_cont` is a scalar int =
   the number of extrusion/measurement passes (`for _ in range(self.run_cont)`,
   L18913→L18955, `M82`-extrude loop body), also `range(ceil(run_cont/k))` (L14096) and
   `run_cnt=%d` (L9301/27035). The earlier "`down_cnt = len(run_cont)-1`" note was a
   misread (that `len-1` is on the candidate-PA lists, not `run_cont`).
