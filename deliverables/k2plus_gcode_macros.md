# K2 Plus — gcode macro & command reference

**Source:** live printer `k2plus` (192.168.0.130), pulled read-only 2026-06-04 from
`/mnt/UDISK/printer_data/config/`. Macro bodies are verbatim from the active configs;
binary-command attributions are verified against the local unsquashed wrappers in
`rootfs/usr/share/klipper/klippy/extras/` (`strings` on each `*_wrapper.cpython-39.so`), and
cross-checked against the **live** registered-command map (`gcode/help`) in **Appendix C** —
which surfaces a key finding: the entire stock CFS control surface is registered *hidden* from
`HELP`.

**What counts as a "macro":** a `[gcode_macro NAME]` (or `[delayed_gcode]`) section in the
Klipper config. There are **94 gcode_macros + 1 delayed_gcode**, across four included files
(count cross-checked two ways: config grep = 94; live HELP = 89 "G-Code macro" + 5 with a custom
`description:` — Appendix C).
Most are thin orchestrators — the real work lives in **compiled commands** registered by
Creality's Cython wrappers (`box_wrapper`, `motor_control_wrapper`, `filament_rack_wrapper`,
`prtouch_v3_wrapper`) and the readable `custom_macro.py`. Those commands are **not macros**;
they are catalogued in Appendix A so "what each macro is used for" is fully resolvable.

## Load order

`printer.cfg` includes, in order:

| file | macros | role |
|------|-------:|------|
| `sensorless.cfg`     | 7  | sensorless-homing chain + `[homing_override]` (intercepts `G28`) |
| `gcode_macro.cfg`    | 72 (+1 delayed) | the bulk: print lifecycle, pause/resume, leveling, fans, M-code shims |
| `printer_params.cfg` | 1  | `product_param` (+ `[custom_macro]`, `[fan_feedback]` config) |
| `box.cfg`            | 14 | CFS / "box" multi-material change macros + `M8200` + `[box]`/`[serial_485]`/`[auto_addr]` |
| `motor_control.cfg`  | 0  | closed-loop stepper defs only (registers `MOTOR_*` via `[motor_control]`) |

---

## A. Parameter holders (variable-only; empty `gcode:`)

These define `variable_*` read by other macros and the UI/Moonraker; they do nothing when called.

| macro | holds / used for |
|-------|------------------|
| `PRINTER_PARAM` | global limits & tuning: `max_{x,y,z}_position`, `fan{0,1,2}_min`, `bed_steady_temp/time`, `z_safe_pause/g28`, fan/hotend scratch vars. Read everywhere. |
| `product_param` | product envelope: `bed_size_{x,y,z}=350`, `nozzle_temp=350`, `bed_temp=120`, `chamber_temp=60`. |
| `MAINTENANCE_ITEM_PARAM` | maintenance-interval thresholds (cut count, shaper/belt/lube hours, nozzle grams, CFS teflon/desiccant). |
| `MAINTENANCE_ITEM` | empty hook (UI maintenance entry point). |
| `AUTOTUNE_SHAPERS` | `variable_autotune_shapers='zv','mzv','ei'` — shaper set for auto-tune. |
| `xyz_ready` | homing-state flags `x_ready/y_ready/z_ready/xy_moved/z_moved/safe_z` (set by the homing chain). |

---

## B. Print lifecycle

| macro | used for |
|-------|----------|
| `START_PRINT` | **Main print entry.** `BOX_START_PRINT`; preheat (bed + 140 °C nozzle); `G28`; `NOZZLE_CLEAR`; heat to target; `BOX_NOZZLE_CLEAN`; precise Z home (`NEXT_HOMEZ_NACCU`,`G28 Z`); go to extrude pos; reset feedrate/PA/limits. Honours a `prepare` flag to skip re-homing. |
| `PRINT_PREPARED` | set `START_PRINT.prepare=1` (mark prep already done). |
| `PRINT_PREPARE_CLEAR` | clear the `prepare` flag. |
| `END_PRINT` | **Normal end.** restore limits/PA; `BOX_END`+`BOX_END_PRINT`; `Qmode_exit`; `EXCLUDE_OBJECT_RESET`; heaters off; fans off; park + cooldown (`WAIT_TEMP_START`). |
| `END_PRINT_POINT` | retract + lift to a safe Z proportional to current height (end-of-print park move). |
| `END_PRINT_POINT_WITHOUT_LIFTING` | retract + park X/Y at max, minimal Z lift (variant used when already high). |
| `END_PRINT_Z_SAFE` | lift Z 2 mm if not near `max_z` (collision-safe lift only). |
| `CANCEL_PRINT` | **User cancel.** runs `END_PRINT`, then `CANCEL_PRINT_BASE`, then `CLEAR_EEPROM_INFO`. |
| `MOTOR_CANCEL_PRINT` | lightweight cancel (no homing): reset limits/feedrate, heaters+fans off, `BOX_SET_CURRENT_BOX_IDLE_MODE`, `CANCEL_PRINT_BASE`. Used on the motor/error abort path. |

## C. Pause / resume

| macro | used for |
|-------|----------|
| `PAUSE` | renames stock `PAUSE`→`PAUSE_BASE`; if not already paused, `PAUSE_BASE`+`PAUSE_EXTERNAL`. |
| `PAUSE_EXTERNAL` | the real pause body: save hotend target, drop nozzle to 140 °C, retract, safe-Z lift, park, `BOX_GO_TO_EXTRUDE_POS`/`BOX_NOZZLE_CLEAN`/`BOX_MOVE_TO_SAFE_POS`, save+kill fans. |
| `RESUME` | renames stock `RESUME`→`RESUME_BASE`; runs `RESUME_EXTERNAL_PROCESS` then `RESUME_BASE`. |
| `RESUME_EXTERNAL_PROCESS` | `BOX_ERROR_RESUME_PROCESS` then `RESUME_EXTERNAL`. |
| `RESUME_EXTERNAL` | restore hotend temp + fans, `BOX_GO_TO_EXTRUDE_POS`, prime (`G1 E` long purge), `BOX_NOZZLE_CLEAN`, restore limits. Skipped if `resume_err`. |
| `FIRST_FLOOR_PAUSE` | first-layer pause: retract, safe-Z, park, save+kill fan2 (so a first-layer pause doesn't ruin adhesion). |
| `FIRST_FLOOR_PAUSE_POSITION` | move to the first-layer pause park position (X=max+1, Y=mid, Z0.2) at the saved g28 temp. |
| `FIRST_FLOOR_RESUME` | restore fan2, re-prime extruder, `RESUME_BASE`. |

## D. Homing & bed leveling

| macro | used for |
|-------|----------|
| `G29` | **Full auto-level.** disable runout sensor; preheat; `G28 X Y`; `G28 Z`; `Z_TILT_ADJUST`; `NEXT_HOMEZ_NACCU`; `BED_MESH_CALIBRATE`; park; `CXSAVE_CONFIG`; heaters off. |
| `BED_MESH_CALIBRATE_START_PRINT` | pre-print homing+mesh (the leveling half of `START_PRINT`, callable standalone). |
| `Z_AXIS_CALIBRATION` | recalibrate Z-max: home, Z-tilt, `NEXT_HOMEZ_NACCU`, `ZDOWN_SWITCH` photo-home. |
| `BED_MANUAL_CAL` | re-derive Z-max after a **manual bed adjustment** (no mesh). `_START`/`_END` are info-only hooks. |
| `ACCURATE_G28` | thin alias → `ACCURATE_HOME_Z` (precise load-cell Z home). |
| `PRINT_CALIBRATION` | → `CX_PRINT_LEVELING_CALIBRATION` (app-side leveling entry; runs `CHECK_BED_MESH AUTO_G29=1`). |
| `WAIT_BED_STABLE_POS` | home if needed, park at safe pos, raise Z45 (hold position while bed thermally stabilises). |
| `IF_NEED_HOME` | `G28` only if not already homed. |
| `ZDOWN_SWITCH_SET` | wrapper around `ZDOWN_SWITCH ENABLE=<VALUE>` (photo-switch Z-down homing toggle). |
| **sensorless.cfg homing chain** (invoked by `[homing_override]` on every `G28`): | |
| `_HOME_X` / `_HOME_Y` | sensorless X/Y home: pre-move off-endstop, `G28 X`/`Y`, back off 10 mm, set ready flag. |
| `_HOME_Z` | move to bed-mesh center, `G28 Z`, raise Z5, set ready flag. |
| `_IF_HOME_Z` | Z pre-home guard (power-loss / position checks; force-move scaffolding mostly commented out). |
| `_IF_MOVE_XY` | XY pre-move guard before homing. |
| `LEAVE_FLUSH_AREA` | `FORCE_MOVE stepper_y +100` — shove the toolhead out of the CFS flush/waste area. |
| `TEST_HOME` | dev: `G28` ×100 (homing endurance). |

## E. CFS / "box" multi-material change

The CFS (4 boxes × 4 lanes = "T1A".."T4D"). Two macro families wrap the compiled `box_wrapper`:
the **`BOX_*` change sequences** (box.cfg) and the **`M8200` low-level dispatcher**.

| macro | used for |
|-------|----------|
| `M8200` | **Universal filament-change dispatcher**, decoded by param letter: `P`→`CR_BOX_PRE_OPT` (prepare to change); `C`→`CR_BOX_CUT` (cut); `R [E=len]`→`CR_BOX_RETRUDE` (retract spool, optional length); `L I=<idx>`→ compute `TNN = 'T'+(I//4+1)+['A','B','C','D'][I%4]`, then `CR_BOX_EXTRUDE TNN=` + `CR_BOX_WASTE` (load lane *idx*); `W`→`CR_BOX_WASTE` (waste-chute check); `F`→`CR_BOX_FLUSH TNN=` (purge/flush, consumes the saved tnn); `O`→`CR_BOX_END_OPT` (finish). Holds `variable_tnn` across the L→F steps. |
| `BOX_LOAD_MATERIAL` | full **load** sequence: `_HEATING`→`_CUT_MATERIAL`→`_RETRUDE_MATERIAL`→`_EXTRUDE_MATERIAL`→`_MATERIAL_FLUSH`→`_END`. |
| `BOX_LOAD_MATERIAL_HEATING` | go to extrude pos + `BOX_SET_TEMP`. |
| `BOX_LOAD_MATERIAL_CUT_MATERIAL` | `BOX_CUT_MATERIAL` + `BOX_SAVE_FAN`. |
| `BOX_LOAD_MATERIAL_RETRUDE_MATERIAL` | extrude pos, set temp, `BOX_MODE_WAIT`, `BOX_RETRUDE_MATERIAL`. |
| `BOX_LOAD_MATERIAL_EXTRUDE_MATERIAL` | `BOX_MODE_WAIT` + `BOX_EXTRUDE_MATERIAL [TNN=]`. |
| `BOX_LOAD_MATERIAL_MATERIAL_FLUSH` | `BOX_EXTRUDER_EXTRUDE [TNN=]` + `BOX_MATERIAL_CHANGE_FLUSH`. |
| `BOX_LOAD_MATERIAL_END` | `BOX_RESTORE_FAN` + `BOX_MOVE_TO_SAFE_POS`. |
| `BOX_QUIT_MATERIAL` | full **unload** sequence: `_HEATING`→`_CUT_MATERIAL`→`_RETRUDE_MATERIAL`→`_END`. |
| `BOX_QUIT_MATERIAL_HEATING` | extrude pos; set temp only if filament present. |
| `BOX_QUIT_MATERIAL_CUT_MATERIAL` | `BOX_CUT_MATERIAL`. |
| `BOX_QUIT_MATERIAL_RETRUDE_MATERIAL` | extrude pos, set temp (if present), `BOX_RETRUDE_MATERIAL`. |
| `BOX_QUIT_MATERIAL_END` | `BOX_MOVE_TO_SAFE_POS`. |
| `BOX_INFO_REFRESH` | refresh one lane's info: `BOX_SET_PRE_LOADING ADDR=.. NUM=..` + `BOX_GET_RFID` + `BOX_GET_REMAIN_LEN` (M400-separated). ⚠️ **Crashes Klipper if run ad-hoc without `NUM`** — the stock blob hits `&=: NoneType` → `invoke_shutdown` (needs power-cycle). See `scratch/cfs_resume_feed_test.md`. |
| `LOAD_MATERIAL` | **single-spool rack** load (uses `FILAMENT_RACK_*`, not the box): `_HEATING`→`_MATERIAL_FLUSH`→`_END`. |
| `LOAD_MATERIAL_HEATING` | save state, `BOX_GO_TO_EXTRUDE_POS`, `FILAMENT_RACK_SAVE_FAN`/`_PRE_FLUSH`/`_SET_TEMP`. |
| `LOAD_MATERIAL_MATERIAL_FLUSH` | `FILAMENT_RACK_FLUSH` (if filament present). |
| `LOAD_MATERIAL_END` | `FILAMENT_RACK_RESTORE_FAN`, `SET_COOL_TEMP`, `BOX_MOVE_TO_SAFE_POS`, restore state. |
| `LOAD_MATERIAL_CLOSE_FAN2` / `LOAD_MATERIAL_RESTORE_FAN2` | save+kill / restore model fan (fan2) around a load. |
| `QUIT_MATERIAL` | single-spool **unload**: `_HEATING`→`_CUT_MATERIAL`→`_RETRUDE_MATERIAL`→`_END`. |
| `QUIT_MATERIAL_HEATING` | extrude pos + set temp (if present). |
| `QUIT_MATERIAL_CUT_MATERIAL` | `BOX_MOVE_TO_CUT` + `M400`. |
| `QUIT_MATERIAL_RETRUDE_MATERIAL` | `G0 E-40` retract (if present). |
| `QUIT_MATERIAL_END` | `BOX_MOVE_TO_SAFE_POS`, `SET_COOL_TEMP`, restore state. |

## F. Fans & chamber temperature (M-code shims)

| macro | used for |
|-------|----------|
| `M106` | fan on. Re-mapped to `output_pin fan{P}` with per-fan **min-PWM scaling** (`fan{0,1,2}_min`) and Qmode clamping. `P` selects fan (0 model / 1 side / 2 aux), `S` speed. |
| `M107` | fan off. `P<n>` off that fan; bare `M107` turns off fan0 **and** fan2. |
| `M141` | set chamber temp **no-wait**: `S>40`→chamber heater target; `0<S≤40`→chamber fan target; `S=0`→idle. |
| `M191` | set chamber temp **and wait** (same logic as M141 with `WAIT=1`). |
| `SET_CHAMBER_FAN` | nudge the chamber `temperature_fan` watermark so it re-engages after M141 changes (state-restore helper). |
| `CANCEL_CHAMBER_FAN_SWITCH` | `SET_TEMPERATURE_FAN_SWITCH chamber_fan VALUE=1` (re-enable chamber fan control). |
| `WAIT_TEMP_START` | start the cooldown watcher: full fan0 + arm `wait_temp`. |
| `WAIT_TEMP_END` | stop the watcher + fan0 off. |
| `wait_temp` *(delayed_gcode)* | poll loop: every 5 s, if extruder <40 °C call `WAIT_TEMP_END`, else re-arm (post-print cooldown). |

## G. Motion / speed / pin overrides

| macro | used for |
|-------|----------|
| `M204` | accel set; renamed stock→`M204.1`. Clamps S/P/T to `Qmode.max_accel` when quiet-mode is active. |
| `M205` | `X`/`Y` → `SET_VELOCITY_LIMIT SQUARE_CORNER_VELOCITY`. |
| `M900` | `K` (+optional `E`) → `SET_PRESSURE_ADVANCE` (Marlin-style PA). |
| `Qmode` | **enter quiet/quality mode**: stash current accel/vel/SCV/PA/speed-factor/fans, then force low accel(2500)/vel(150)/SCV(5)/PA(0.05)/M220 S50 + half-clamp fans; sets flag + writes `speed_mode` file via `SET_QMODE_FLAG`. |
| `Qmode_exit` | restore everything `Qmode` saved; clears the flag. |
| `SET_PIN` | renamed stock→`SET_PIN_BASE`; intercepts `fan0` to also drive its enable pin `fan0_en`, then passes through. |

## H. Temperature helper

| macro | used for |
|-------|----------|
| `PRINT_TEMP_SET` | preheat helper: model fan off, set bed, set nozzle to 140 °C warm-up; optional `WAIT_TEMP=1` to block on bed+nozzle. |

## I. Calibration & tuning

| macro | used for |
|-------|----------|
| `INPUTSHAPER` | resonance test: home, center, Z10, `SHAPER_CALIBRATE`, `CXSAVE_CONFIG` (toggles runout sensor around it). |
| `TUNOFFINPUTSHAPER` | zero the input shaper (`SHAPER_FREQ_X/Y=0`). |
| `BELT_TENSION` | belt-force check via `BELT_MDL_INFO`/`BELT_MDL_SET` (X and/or Y, target 140 N); resets the maintenance timer. |
| `BEDPID` | `PID_CALIBRATE heater_bed TARGET=100` + `SAVE_CONFIG`. |
| `NOZZLE_PID` | nozzle PID @230 °C (fan0 full) + `SAVE_CONFIG`. |
| `NOZZLE_PID_HIGH` | nozzle PID @320 °C (high-temp profile) + `SAVE_CONFIG`. |
| `CALIBRATE_CUT_POS` | calibrate the CFS **cutter** position: home, `MOTOR_SYS_PARAM` current bump, `MOTOR_CHECK_CUT_POS`, restore. |

## J. Diagnostics / factory test

| macro | used for |
|-------|----------|
| `EXTRUDE_TEST` | repeat `TIMES`×: move-to-cut, extrude 100 mm, blow (fan0), `BOX_NOZZLE_CLEAN` — extrusion/clean soak test. |
| `A_G28_test` | home `G28_COUNT`× (default 3000) then `TEST_REPROBE C=COUNT` — homing + probe-repeatability endurance. |
| `A_TriPress_STEP1` | `G28` + raise Z25 (set up for a press test). |
| `A_TriPress_STEP2` | `PROBE_ACCURACY PROBE_SPEED=5` (probe-repeatability). |
| `START_TIMER` / `END_TIMER` | stash/diff `system_stats.monotonic` to time a gcode segment (`END_TIMER NAME=`). |

---

## Appendix A — compiled commands the macros call (NOT macros)

Registered by the Cython wrappers / readable extras; verified via `strings` on each `.so`
and from `custom_macro.py`. These are the "leaves" most macros bottom out in.

### `box_wrapper.cpython-39.so` — `[box]` (the CFS host blob)
Sequencing used by macros: `BOX_START_PRINT`, `BOX_END_PRINT`, `BOX_END`, `BOX_GO_TO_EXTRUDE_POS`,
`BOX_MOVE_TO_SAFE_POS`, `BOX_MOVE_TO_CUT`, `BOX_NOZZLE_CLEAN`, `BOX_CUT_MATERIAL`, `BOX_SET_TEMP`,
`BOX_MODE_WAIT`, `BOX_RETRUDE_MATERIAL`, `BOX_EXTRUDE_MATERIAL`, `BOX_EXTRUDER_EXTRUDE`,
`BOX_MATERIAL_CHANGE_FLUSH`, `BOX_SAVE_FAN`/`BOX_RESTORE_FAN`, `BOX_CHECK_MATERIAL_REFILL`
(runout), `BOX_SET_CURRENT_BOX_IDLE_MODE`, `BOX_ERROR_RESUME_PROCESS`, `BOX_SET_PRE_LOADING`,
`BOX_GET_RFID`, `BOX_GET_REMAIN_LEN`, and the `CR_BOX_*` change primitives
(`PRE_OPT/CUT/RETRUDE/EXTRUDE/WASTE/FLUSH/END_OPT` + `_EXTRA`).
**Low-level box primitives also exposed as gcode** (relevant to the open-Python `cfs.py` port —
these are the stock equivalents of our `CFS_*`): `BOX_CREATE_CONNECT`, `BOX_COMMUNICATION_TEST`,
`BOX_SEND_DATA`, `BOX_MEASURING_WHEEL`, `BOX_CTRL_CONNECTION_MOTOR_ACTION`, `SET_MOTOR_SPEED`,
`BOX_GET_BOX_STATE`, `BOX_GET_BOX_MODE`, `BOX_GET_BUFFER_STATE`, `BOX_GET_FILAMENT_SENSOR_STATE`,
`BOX_GET_HARDWARE_STATUS`, `BOX_GET_VERSION_SN`, `BOX_TIGHTEN_UP_ENABLE`, `BOX_CUT_HALL_TEST/ZERO`,
`BOX_ENABLE_CFS_PRINT`, `BOX_ENABLE_AUTO_REFILL`, `BOX_POWER_LOSS_RESTORE`, `BOX_FIRST_POWER_ON_PRELOAD`,
`BOX_TEST_MAKE_ERROR`, plus TNN bookkeeping (`BOX_MODIFY_TN*`, `BOX_GET_GCODE_USED_TNN`, …).
*(box_wrapper also re-registers `BED_MESH_CLEAR`, `SET_LIMITS`/`RESTORE_LIMITS`, `SET_PRE_LOADING`,
`SET_BOX_MODE`, `SET_MOTOR_SPEED`, `MOTOR_LOAD_ERR`.)*

### `motor_control_wrapper.cpython-39.so` — `[motor_control]` (closed-loop steppers)
Used by macros/homing: `MOTOR_SYS_PARAM` (per-motor param write, e.g. cut-current),
`MOTOR_CHECK_CUT_POS`, `MOTOR_STALL_MODE`, `MOTOR_CHECK_PROTECTION_AFTER_HOME`,
`MOTOR_CANCEL_PRINT`, `CXSAVE_CONFIG`, `ZDOWN_FORCE_STOP`. Full surface also includes
`MOTOR_CONTROL/GET/SET_ADDR/READ_*`, `MOTOR_ELEC_OFFSET_CALIBRATE[_ALL]`,
`MOTOR_ENCODER_CALIBRATE_OFFICIAL`, `MOTOR_FLASH_PARAM`, `MOTOR_REBOOT/BOOT`, `MOTOR_VERSION`, etc.

### `filament_rack_wrapper.cpython-39.so` — `[filament_rack]` (single-spool rack)
`FILAMENT_RACK_SAVE_FAN`, `FILAMENT_RACK_PRE_FLUSH`, `FILAMENT_RACK_SET_TEMP`,
`FILAMENT_RACK_FLUSH`, `FILAMENT_RACK_RESTORE_FAN`, `FILAMENT_RACK_MODIFY`, `SET_COOL_TEMP`.

### `prtouch_v3_wrapper.cpython-39.so` — `[prtouch_v3]` (load-cell probe + leveling)
`NOZZLE_CLEAR`, `NEXT_HOMEZ_NACCU`/`NEXT_HOMEZ_UNACCU`, `PRES_CHECK`, `BED_MESH_CALIBRATE`,
`BED_MESH_CLEAR`/`PROFILE`/`OUTPUT`, `SET_LIMITS`/`RESTORE_LIMITS`, `TEST_REPROBE`, plus the
`TEST_PRES*`/`TEST_APAX`/`PROBE_*`/`SET_TEMP_NOT_LINEAR` RE-test surface.

### `custom_macro.py` (readable) — `[custom_macro]`
`CX_PRINT_LEVELING_CALIBRATION` (→`CHECK_BED_MESH AUTO_G29=1`), `CX_ROUGH_G28`,
`CX_NOZZLE_CLEAR`, `CX_PRINT_DRAW_ONE_LINE` (purge line), `CX_CLEAN_CALIBRATION_FLAGS`,
`SET_QMODE_FLAG` (writes `speed_mode` file). Exposes `printer.custom_macro.{default_bed_temp=50,
default_extruder_temp=220, g28_ext_temp=140, leveling_calibration, qmode_flag}`.

### Other (mainline / additional extras)
`Z_TILT_ADJUST` (`[z_tilt]`/`[z_align]`), `PROBE_ACCURACY` (mainline `probe.py`),
`EXCLUDE_OBJECT_RESET` (`exclude_object.py`), `SHAPER_CALIBRATE`/`SET_INPUT_SHAPER`
(`resonance_tester`/`input_shaper`), `PID_CALIBRATE`, `SET_FILAMENT_SENSOR`,
`SET_TEMPERATURE_FAN_TARGET`/`_SWITCH`, `SET_HEATER_TEMPERATURE`, `BED_MESH_CALIBRATE`/`_CLEAR`/`_PROFILE`,
`BELT_MDL_INFO`/`_SET` (`belt_mdl`). A few names referenced but not in the four wrappers above
(`ACCURATE_HOME_Z`, `SET_G29_FLAG`, `ZDOWN_SWITCH`, `CHECK_BED_MESH`, `CXSAVE_CONFIG`,
`CLEAR_EEPROM_INFO`, `ENABLE_PRESSURE_ADVANCE`, `RESTORE_LIMITS`, `SET_MAINTENANCE_ITEM_VARIABLE`,
`NEXT_HOMEZ_NACCU`) belong to the leveling/eeprom/maintenance extras — registrant not individually
re-verified here.

## Appendix B — overridden / renamed standard gcodes

Creality replaces several builtins with macros (original kept under a `*_BASE`/`.1` name):

| gcode | renamed original | why |
|-------|------------------|-----|
| `PAUSE` → `PAUSE_BASE` | mainline pause | inject box park + fan save |
| `RESUME` → `RESUME_BASE` | mainline resume | inject box return + re-prime |
| `CANCEL_PRINT` → `CANCEL_PRINT_BASE` | mainline cancel | run `END_PRINT` first |
| `M204` → `M204.1` | mainline accel | Qmode accel clamp |
| `SET_PIN` → `SET_PIN_BASE` | mainline set_pin | drive `fan0_en` alongside `fan0` |
| `M106`/`M107`/`M141`/`M191`/`M205`/`M900`/`M8200` | (new) | fan min-PWM scaling, chamber temp, PA, CFS dispatch |

## Appendix C — live HELP cross-reference (2026-06-04)

Pulled the running printer's registered-command map via the Klipper API socket
(`gcode/help` over `/tmp/klippy_uds` — a pure read; **not** `gcode/script`, nothing executes).
Raw dump + cross-ref: `evidence/2026-06-04_k2_live_gcode_help.txt`,
`evidence/2026-06-04_k2_help_crossref.txt` (re-dump with the tracked tool
`scratch/klipper_help.py`; the cross-reference output is the committed crossref evidence).

**Counts (live):**
- **233** commands appear in `HELP` — i.e. registered *with* a description.
- **94** of those are our `[gcode_macro]` (89 labelled "G-Code macro" + 5 carrying a custom
  `description:` — `PAUSE`/`RESUME`/`CANCEL_PRINT`/`FIRST_FLOOR_PAUSE`/`FIRST_FLOOR_RESUME`; the
  `wait_temp` delayed_gcode is not a command). This exactly matches the config-grep count of 94.
- **5** renamed builtins (`*_BASE`, `M204.1`) — Appendix B.
- **139** described **non-macro** commands; **88** of them are **"direct-only"** — registered +
  described but **called by no macro** (the app/UI/diagnostic surface).

### KEY FINDING — the stock CFS control surface is HIDDEN from HELP
Klipper's `HELP` lists only commands registered *with* a `desc=`. `box_wrapper` registers its
**entire ~80-command surface with `desc=None`**, so **none of it appears in HELP** even though
every command is callable:

| wrapper | registered-but-hidden (callable, not in HELP) |
|---|---|
| `box_wrapper` | **80** — all `BOX_*` + the 9 `CR_BOX_*` change-primitives + `SET_MOTOR_SPEED`, `SET_PRE_LOADING`, `SET_BOX_MODE`, `MOTOR_LOAD_ERR` |
| `filament_rack_wrapper` | 7 — `FILAMENT_RACK_*`, `SET_COOL_TEMP` |
| `motor_control_wrapper` | 13 — introspection helpers (`MOTOR_MAP`, `MOTOR_NUM_TO_NAME`, `MOTOR_DATAS`, …) |
| `prtouch_v3_wrapper` | a few (`BED_MESH_VALS`, `MOTOR_ENABLE`, re-registered `BOX_*`) |

Consequences:
- **The macros ARE the public surface.** What's user/UI-facing is the `[gcode_macro]` layer
  (`M8200`, `BOX_LOAD_MATERIAL`, …); the ~80 box primitives underneath are internal orchestration
  the blob calls itself. This is exactly why our `cfs.py` re-exposes them as explicit,
  parameter-validated `CFS_*` commands.
- **It corroborates the crash caveat.** Those hidden primitives assume the blob's own state
  machine; invoking one ad-hoc (`BOX_INFO_REFRESH`→`BOX_SET_PRE_LOADING`) is what
  `invoke_shutdown`-crashed Klipper last session. `HELP` won't even hint they exist.
- **Enumerate both ways.** `strings` on the `.so` (the registration table) and live `HELP` give
  *different* answers; the delta (~100 commands) is the hidden surface — a finding, not noise.

### The 88 direct-only described commands (no macro calls them), grouped
- **prtouch / load-cell RE+test:** `AUTO_APAX`, `WAVE_APAX`, `TEST_APAX`, `READ_PRES`, `TEST_PRES`,
  `TEST_PRES_AMPLITUDE`, `SAFE_MOVE_Z`, `PRTOUCH_PLATFORM_DET`, `TEST_SWAP`, `SET_TEMP_NOT_LINEAR`,
  `BED_MESH_CAL_LOOP`, `TEST_BED_MESH_CAL` (+ `PRES_CHECK`/`TEST_REPROBE`, reached indirectly).
- **bed-mesh management:** `BED_MESH_MAP/OUTPUT/OFFSET/SAVE/RESTORE/SET_ENABLE/SET_DISABLE`.
- **closed-loop motor calibration/introspection:** `MOTOR_BOOT/REBOOT`, `MOTOR_GET`,
  `MOTOR_ELEC_OFFSET_CALIBRATE[_ALL]`, `MOTOR_ENCODER_CALIBRATE_OFFICIAL`, `MOTOR_READ_*`,
  `MOTOR_SET_ADDR`, `MOTOR_VERSION`, `MOTOR_CLEAR_ERR_WARN_CODE`, `MOTOR_AUTO_CHECK_PROTECTION`,
  `MOTOR_FLASH_PARAM`, `MOTOR_EXTRUDER_RETRY_PROCESS`.
- **EEPROM (bl24c16f):** `EEPROM_READ`, `EEPROM_WRITE_{BYTE,FLOAT,INT}`, `EEPROM_DEBUG_*`.
- **belt module:** `BELT_MDL_CALI/MOVE/TEST`. **fan feedback:** `QUERY_FAN_CHECK`, `QUERY_PTC_FAN_CHECK`.
- **CFS misc:** `SHOW_GCODE_FLUSH` (multi-color flush params).
- **mainline builtins, unused by macros:** `ACCELEROMETER_*`, `MEASURE_AXES_NOISE`,
  `TEST_RESONANCES`, `TUNING_TOWER`, `MANUAL_PROBE`, `PROBE_CALIBRATE`, `Z_OFFSET_APPLY_PROBE`,
  `QUERY_*`, `GET_POSITION`, `SET_KINEMATIC_POSITION`, `SDCARD_*`, `EXCLUDE_OBJECT_*`,
  `SYNC_*EXTRUDER*`, `TEMPERATURE_WAIT`, `RESTART`/`FIRMWARE_RESTART`, `STATUS`, `STEPPER_BUZZ`,
  `REMOVE_CONFIG_SECTION`, `SET_*` (display/idle/stepper/print-stats/…).
