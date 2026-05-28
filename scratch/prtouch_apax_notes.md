# prtouch_v3 `apax` — load-cell dynamic Pressure Advance

Evidence keys as in `deliverables/prtouch_v3.md`. `[INTRO]` = prior project runtime
`dir()`/help dump `i:/IdeaProjects/k2plus_re/re/introspection/module_dump.json` (authoritative
for host-visible help text).

## What apax is
**APAX = automatic / dynamic Pressure Advance (PA) calibration using the load cell.** Not bed
probing. It correlates nozzle back-pressure against extruder velocity to find (or continuously
adjust) the `pressure_advance` value.

Decisive sources:
- `[INTRO]` `cmd_AUTO_APAX_help`: "The **dynamic pa detection** starts (RUN_TYPE=0:Stop,
  =1:Only run e before print, =2:Run xyze before print, =3:Run in printing)".
- `[INTRO]` `cmd_WAVE_APAX_help`: "Real-time reading and drawing pressure waveform on the host."
- `[INTRO]` `cmd_TEST_APAX_help`: "Test the apax and save data!".
- `[STR]` literals: `SET_PRESSURE_ADVANCE ADVANCE=%.3f` (333), `pressure_advance` (607),
  `AUTO_APAX RUN_TYPE=%d CUT_CONT=%d` (352), `apa_limt` (1130), `apax_sys_pavl` (737),
  `apax_run_limt` (740), `AUTO_APAX_UPAS`/`AUTO_APAX_DPAS` (673/674), `ch_espd`/`fifo_espd_temp`/
  `espd_min_indx`/`APAX_CH%d_CHART`.

## MCU side (first-party `[GH]`)
- `command_config_prtouch_apax@000112f4`: stores `pr_apax.oid` and **`pr_apax.oid_estp`**
  (the extruder stepper's oid).
- `command_start_prtouch_apax@00011304`: resets per-channel **three** zip buffers (tick, data,
  espd — stride 0xa0, each 0x50), clears `buf_pres` (0xda0), stores `cfg_regs` (CS1237 reg) and
  `acq_tick`; ACKs via `ack_prtouch`.
- `prtouch_apax_task@00011428`: per channel `< sen_cont`, same CS1237 reg-handshake / read as
  pres, then writes THREE synchronized streams:
  - `prtouch_write_zip(zip,   timer_read_time())`          → `ticks`
  - `prtouch_write_zip(zip+4, <load-cell sample>)`         → `datas`  (nozzle force)
  - `prtouch_write_zip(zip+8, step_prtouch_get_ivt(oid_estp))` → `espds` (extruder step interval = velocity)
  Flushes at >0x29 bytes via `resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s`.
- **No trigger detection** in apax (contrast `pres_tri_check`): apax is pure synchronized
  capture. `step_prtouch_get_ivt` (extern @ .o 0x1405c) returns the extruder stepper's current
  step interval.

## Host side (`PrtouchApax`, from `[STR]`/`[INTRO]`; `.so` is stripped → logic not decompiled)
- gcode: `AUTO_APAX RUN_TYPE=<0..3> [CUT_CONT=<n>]`, `WAVE_APAX RUN=<0|1>`, `TEST_APAX`, `PRES_CHECK`.
- `_handle_resault` consumes `resault_prtouch_apax`, decompresses the 3 streams (cf
  `prtouch_read_zip`), and correlates pressure vs extruder speed. `get_bst_time` ("best time")
  picks the optimal point. Then applies `SET_PRESSURE_ADVANCE ADVANCE=%.3f`.
- RUN_TYPE: 0 stop · 1 run E only before print · 2 run XYZE before print · 3 run during print
  (real-time/dynamic PA). `WAVE_APAX RUN=1/0` toggles streaming the pressure waveform to a host
  GUI; channels logged as `PRES_TIME/DATA_CH%d_SRC/FTR/CAL_WAVE`, `APAX_CH%d_CHART`.
- Config-ish literals (host): `apa_limt`, `apax_sys_pavl`, `apax_stp_base`, `apax_spx_cont`,
  `apax_run_limt`, `AUTO_APAX_UPAS`/`DPAS` (likely PA up/down step bounds for the search).

## Relation to mainline
Mainline Klipper has NO load-cell-based PA auto-cal. Closest mainline is manual PA tuning
towers / `SET_PRESSURE_ADVANCE`. apax is a Creality-only feature with no mainline analog; a
port would reimplement the pressure↔velocity correlation host-side.

## Remaining apax unknowns
- Exact PA-search math in `_handle_resault`/`get_bst_time` (host `.so` stripped).
- `CUT_CONT` meaning (HYP: cut/continuous or sample-count); `apax_sys_pavl`/`apa_limt` units.
- Which MCU runs apax (extruder stepper side). HYP nozzle MCU (toolhead extruder). Confirm by
  which MCU the host binds `oid_estp` / the apax oid to in `[CFG]` (no explicit apax line seen
  in F008 printer.cfg yet — may be auto-configured).
