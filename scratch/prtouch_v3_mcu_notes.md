# prtouch_v3 — MCU-side notes (Steps 4–6)

Working notes. Confidence tags: [SRC]=authoritative Creality source, [DICT]=firmware
data dictionary, [SYM]=.o symbol table, [DECOMP]=Ghidra decomp (prior project,
annotated), [DS]=CS1237 datasheet, [CFG]=printer.cfg, [HYP]=hypothesis.

## Ownership & hardware

- prtouch_v3 MCU commands are compiled into BOTH GD32 firmwares (identical command
  set) [DICT: noz0 & mcu0 dicts are near-identical]. Runtime ownership is set by
  host config pin-binding, NOT by presence:
  - `pres` → **nozzle MCU** = `gd32f303xb`, CLOCK_FREQ 120 MHz [DICT noz0; CFG `pres_cs0_pin: nozzle_mcu:PB13,PB14`].
  - `step` → **main MCU** = `gd32f303xe`, 120 MHz [DICT mcu0; CFG `step_swap_pin: !PC7` no mcu prefix].
  - `apax` → extruder stepper (`oid_estp`); MCU TBD [HYP nozzle, since extruder is toolhead-side].
- Both dicts: ADC_MAX 4095, STEPPER_BOTH_EDGE 1, SERIAL_BAUD 230400, Creality Klipper
  `1.1.0.48-...-20241220`. Static string `"noz0 ADC out of range"` / `"mcu0 ADC out of range"`.

## Authoritative interface (source + dict)

- `src/prtouch_v3_compile.c` [SRC] defines `#define PRTOUCH_V3_VERSION 71` and all 12
  `DECL_COMMAND`s verbatim (identical to [DICT]). The proprietary logic is in the
  redacted `src/prtouch_v3.o` (Creality ships .o, not .c — partial GPL source).
- `prtouch_v3.o` is `ELF32 ARM, with debug_info, not stripped` [SYM] — real function
  names recovered: command_{config,start,stop,read,cont}_prtouch_{pres,step,apax},
  prtouch_{task,pres_task,step_task,apax_task}, **pres_get_datas, pres_csx_w_cfg,
  pres_csx_r_cfg**, pres_tri_check, pres_hftr_cal, prtouch_{write,read,reset}_zip,
  prtouch_{delay_us,ck_delay,tick_intv_ms}; bss globals pr_pres/pr_step/pr_apax,
  zip_data/zip_tick.

## ADC = CS1237 (NOT HX711) — corrected vs prior ALGORITHMS.md

Prior project's ALGORITHMS.md labeled this "HX711-style"; that is WRONG for the active
path. Evidence the ADC is **CS1237/CS123x**:
1. [SYM] functions `pres_csx_w_cfg` / `pres_csx_r_cfg` = write/read a CONFIG REGISTER.
   HX711 has no register (gain set by pulse count); CS1237 does.
2. [DECOMP] `pres_csx_w_cfg` sends 7-bit cmd **0x65**, `pres_csx_r_cfg` sends **0x56**
   = exact CS1237 WRITE/READ register opcodes [DS].
3. [CFG] `pres_cfg_regs: 60 #60(1280/128) 44(640/128)` = CS1237 config reg (sample
   rate / gain); `pres_use_hx711` toggle; `pres_adc%d_pin`.
4. [STR] error "The GPIO port of the ADC or CS1237 must be specified."

### CS1237 protocol (from [DECOMP] prtouch_v3_decompiled.c:370-607, corroborated [DS])
- 2-wire: SCK (out), SDI/SDO shared data (in for read, switched to out for cmd).
- Normal read `pres_get_datas` (bit-bang path): wait DRDY (SDI low), **27 SCK pulses**,
  value = `data >> 3` (24-bit + 3 trailing clocks), sign-extend bit23. [DECOMP:552]
- `use_adc` path (clk_pin==adc_pin in config): uses GD32 internal ADC
  (gpio_adc_sample/read) instead of bit-bang. [DECOMP:556]
- Config write `pres_csx_w_cfg(ch,cfg)`: read 24-bit + 5, switch SDO out, send 0x65
  (7 bits MSB-first), gap pulse, send 8-bit cfg, switch SDI in, finish clocks. [DECOMP:370]
- Config read `pres_csx_r_cfg(ch,&reg)`: same preamble, send 0x56, read back 8-bit reg. [DECOMP:462]
- `prtouch_pres_task`: while `current_cfg != target_cfg`, alternates w_cfg/r_cfg until
  read-back matches (register handshake), then samples via pres_get_datas. [DECOMP:997]
- NOTE [HYP]: exact `prtouch_delay_us(1)` SCK half-period and ADC_TIMEOUT_TICKS=0x1F6
  values are decompiler-reported; verify against my Ghidra raw output + CS1237 timing.

## Trigger algorithm (on-MCU port of v1 host filters) — refutes ALGORITHMS.md pseudocode

`pres_tri_check(ch,tick,data)` [DECOMP:664]:
- 64-deep per-channel FIFO (SAMPLES_PER_CHANNEL=0x40): tick_data, raw_data, filtered_data.
- HF despike `pres_hftr_cal` over last 5 (FILTER_WINDOW): pick min-|Δ| sample = exactly
  v1 `filter.py RCTFilter.ftr_val`. [DECOMP:620; filter.py:13-27]
- IIR low-pass: `filt = prev*(1-α) + cur*α` = v1 `RCLFilter` (EMA). [DECOMP:696; filter.py:45-54]
- Two modes:
  - threshold (`trigger_out_low`): last `trigger_count` samples ≥ `trigger_threshold`.
  - pattern: invert if decreasing, require monotonic rise
    `c[4]≥thresh+2·delta && c[3]≥thresh+delta && c[2]≥thresh` and `first≤c[2]`. [DECOMP:746]
- Param map: start_prtouch_pres `min_hold`→trigger_threshold, `add_hold`→trigger_delta,
  `ned_tftr/ned_hftr/ned_lftr` → enable T/H/L filter stages, `acq_tick`→sample_interval,
  `cfg_regs`→target_cfg (CS1237 reg), `lmt_dead`→[HYP dead-zone limit]. [SRC sig; DECOMP:829]
- NOTE: prior decomp's arg indices in command_start_prtouch_pres are slightly ambiguous
  (e.g. filter_alpha vs interval) — treat arg-index precision as approximate; semantic
  wiring matches the DECL_COMMAND field order.

## Swap pin = hardware inter-MCU trigger (v3 latency win)

- On trigger, `prtouch_pres_task` does `gpio_out_write(pt->output_gpio, 0)` where
  output_gpio = the `swp_pin` from config_prtouch_pres. [DECOMP:1041]
- So the nozzle MCU asserts a GPIO line in hardware on contact; the main MCU's
  prtouch_step watches its `step_swap_pin (!PC7)` and halts steppers WITHOUT a host
  round-trip. v1 by contrast polled samples on the host and then told dirzctl to stop.
  [HYP for the step-side watch; confirm in command_*_prtouch_step decomp.]

## Data compression `prtouch_write_zip` [DECOMP:284]
- Delta vs last value, variable 1–4 byte fields + 2-bit type tiles, flush when
  tick+data sizes > 0x29 (41B). Sent as `resault/stream` `ticks=%.*s datas=%.*s`.

## Pending first-party confirmation
- My Ghidra headless run → `evidence/2026-05-27_ghidra_prtouch_v3/` (raw, unannotated)
  to confirm: 0x65/0x56 opcodes, 27-clock read, trigger gate, swap-pin write, and the
  command_start arg order. Log: `evidence/2026-05-27_ghidra_prtouch_v3.log`.
