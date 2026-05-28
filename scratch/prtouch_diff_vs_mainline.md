# prtouch_v3 vs mainline Klipper load_cell, and vs prtouch v1 (Step 3)

Mainline sources (WebFetched 2026-05-27):
- `klippy/extras/load_cell.py` and `klippy/extras/load_cell_probe.py` @ Klipper3d/master.

## A. prtouch_v3 vs mainline load_cell / load_cell_probe

### Kept the same (conceptually)
- Trigger decision happens **on the MCU**, not the host (both designs stream filtered
  load-cell samples and trigger in firmware for low latency).
- On-MCU digital filtering of the load-cell stream before thresholding.
- 24-bit load-cell ADC over a clocked serial interface.

### Renamed but functionally similar
- Mainline `trigger_force` (grams) ≈ prtouch `min_hold`/`pres_tri_hold` (raw counts).
- Mainline tare/baseline ≈ prtouch v1 `read_base` / v3 baseline in pres_tri_check.
- Mainline filters (drift high-pass, buzz low-pass, notch via `MCU_SosFilter`) ≈
  prtouch T/H/L filters (`ned_tftr` despike, `ned_hftr` RC high-pass, `ned_lftr` EMA).

### Actually different (the proprietary delta)
- **No gram calibration in prtouch.** Mainline calibrates `counts_per_gram` and works in
  fractional grams (`FRAC_GRAMS_CONV=32768`, `trigger_force=75g`, `force_safety_limit`).
  prtouch works in raw ADC counts with empirical `min/max/add_hold` thresholds.
- **ADC support set differs.** Mainline: hx71x (HX711/HX717), ADS1220, ADS131M0x — NOT
  CS1237. prtouch_v3 actively uses **CS1237** (HX711 as fallback). CS1237 is non-mainline.
- **Filter math differs.** Mainline uses a proper second-order-sections (biquad) filter
  chain incl. a notch for mains/resonance; prtouch uses simple RC/EMA + a min-|Δ| despike
  and a hand-rolled monotonic-rise gate — cruder, no notch.
- **Probe model differs.** Mainline = generic gcode `probe` via TappingMove/TapSession
  with one sensor. prtouch_v3 = three custom MCU objects (pres/step/apax) + a hardware
  **swap-pin** inter-MCU trigger line, plus its own G28/G29/bed-mesh override logic.
- **No mainline analog for prtouch extras:** thermal/chamber compensation
  (`SET_TEMP_NOT_LINEAR`, cumulative heating time), bed-mesh fall/sag compensation,
  `PRTOUCH_PLATFORM_DET`, probe outlier check, nozzle-clean routine, `apax`.
- **Command vocab is bespoke** (`config/start/stop/read/cont_prtouch_pres|step|apax`,
  `resault_*`, `ack_prtouch`) vs mainline's sensor modules (e.g. hx71x.py commands).

### Conclusion
prtouch_v3 is a **separate lineage**, not derived from mainline load_cell. A mainline
replacement would need: a CS1237 sensor module (new), gram calibration, and porting the
prtouch-specific compensation/platform-detection features (or dropping them).

## B. prtouch v3 vs v1 (intra-Creality evolution)

| Aspect | v1 (readable prtouch.py + hx711s/dirzctl) | v3 (.so + prtouch_v3.o) |
|---|---|---|
| Host code | plain Python (readable) | compiled Cython `.so` (stripped) |
| MCU code | none — uses generic hx711s + dirzctl oids | custom `prtouch_v3.o` (pres/step/apax) |
| ADC | HX711 (`config_hx711s`/`query_hx711s`) | CS1237 (HX711 fallback) |
| Trigger location | **host** (`_check_trigger` slope-rotation in Python) | **MCU** (`pres_tri_check`) |
| Trigger→stop | host polls, then `dirzctl` stop (slow) | hardware **swap pin** GPIO (fast) |
| Filters | host RCTFilter/RCHFilter/RCLFilter | same three, ported into MCU `pres_hftr_cal`+IIR |
| Z motion | `dirzctl run_dirzctl` step bursts | `prtouch_step` synchronized X/Y/Z |
| Compensation | none | thermal/chamber + bed-mesh fall comp |
| gcode | PRTOUCH_TEST/READY, NOZZLE_CLEAR, CHECK_BED_MESH, MEASURE_GAP_TEST | + PLATFORM_DET, SAFE_MOVE_Z, BED_MESH_*, TEST_*, PRES/APAX cmds |

Heavy ancestry confirmed: the v3 MCU filter/trigger is a direct port of the v1 host-side
`filter.py` math (despike + EMA) plus a hold-threshold gate.
