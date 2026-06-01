# Bench-validation plan — prtouch_v3 RE + mainline port

Status as of 2026-05-28. The RE and the mainline port are code-complete; what
remains is validation against the physical K2 Plus. SSH **read-only** access to
the printer is authorized (no command execution without per-step approval). This
doc is the turnkey plan for the next working session.

## Access

- SSH: **hostname `k2plus`**, user **root**, **the standard default credentials for
  this machine type** (dropbear, shell `/bin/ash`). Read-only SSH is authorized.
- The static `network` config shows `127.0.0.1` (so the unit is on **DHCP**) —
  resolve `k2plus` on the LAN at connect time.
- klippy log: `$PRINTER_LOGS_DIR/klippy.log` (per `/etc/init.d/klipper`), normally
  `~/printer_data/logs/klippy.log`.
- **Constraint**: read-only operations only (cat/grep/tail of logs + configs).
  No gcode execution, no flashing, until explicitly approved per step.

## Findings from read-only log mining (2026-05-28)

Pulled all 6 klippy logs (live + 5 daily rotations, ~2 GB) to `scratch/_logs/`
via `catfetch.py` and grepped locally. Results:

- **MCU wiring (corrects the config template):** the toolhead board is on an
  **on-board UART**, not USB/CAN. Stock config: `[mcu]` main → `/dev/ttyS2`,
  `[mcu nozzle_mcu]` → **`/dev/ttyS3`**, `[mcu rpi]` → `/tmp/klipper_host_mcu`.
  Both config templates updated to `serial: /dev/ttyS3`.
  MCU fw (from the three `Loaded MCU` lines, `scratch/_logs/klippy_tail_E.txt:14273`):
  **main `mcu` = `1.1.0.48-...20241220`** and **nozzle `nozzle_mcu` = `1.1.0.48-...20241220`**
  (both GD32, identical build), while **`rpi` host-process MCU = `K2_1.1.3.2-22-...20260113`**.
  CORRECTION (2026-06-01): an earlier draft of this line mislabeled the `rpi` host MCU's
  `K2_1.1.3.2` string as "main" — it is the Linux `[mcu rpi]` host process, NOT the main board;
  the real main board reports `1.1.0.48`, same as the nozzle. These per-component Klipper build
  strings are independent of the **system/OTA umbrella version 1.1.5.5**
  (`tina.112052.20260508`, the version the printer UI and the OTA `.img` filename show). The
  unit was on system 1.1.5.5 for all bench captures — so the in-repo OTA
  `CR0CN240110C10_R_202605081127_ota_img_V1.1.5.5.img` is a faithful restore of that system,
  and `rootfs/usr/share/klipper/fw/F008/noz0_130_G30-noz0_021_000.bin` is the stock nozzle
  image it ships.
- **prtouch_v3 config confirmed** exactly matches the deliverable/template:
  `pres_cfg_regs=60`, `pres_cs0_pin=nozzle_mcu:PB13,PB14`,
  `pres_swap_pin=nozzle_mcu:PA15` ↔ `step_swap_pin=!PC7`,
  `pres_tri_hold=4000,10000,500`, `prth_max_chps=8`, `z_offset=.2`,
  fall_comp diagonal (5 vals) + axis (9 vals), `high_low_temp_leveling=True`.
- **Stock load-cell probe repeatability baseline:** 90 `probe at 175,175 is z=`
  results across the logs; per consecutive 6-sample burst **σ ≈ 0.008–0.011 mm**
  (span ~0.02–0.045 mm). This is the metric the port's `G28 σ < 0.01 mm` target
  must match — the stock probe sits right at it.
- **Validation-target code paths NEVER RAN in the 6-day window:**
  `BED_MESH_FALL_COMP` = 0, `Generating new bed mesh` = 0, `AUTO_APAX` = 0,
  persisted `sys_pavl`/`[prtouch default]` = 0. So there is **no historical
  ground-truth block** to validate fall_comp / apax / outlier / precise-G28
  against. Those require a **fresh `BED_MESH_CALIBRATE` (and `AUTO_APAX`)** to be
  run — a gcode execution (needs explicit approval), after which the block lands
  at the tail of the live log and Tier 0a/0b below proceed.

Tooling left in place for the next session: `scratch/ssh_ro.py` (read-only command
runner), `scratch/catfetch.py` (cat-over-exec file pull; dropbear has no SFTP),
`scratch/_logs/` (the pulled logs). Creds via env `SSHPASS`/`K2_HOST`/`K2_USER`.

## Bench run results — 2026-05-28 (heated `BED_MESH_CALIBRATE`, read-only capture)

A heated standalone `BED_MESH_CALIBRATE` was run (bed → 60.8 °C) and live-tailed to
`scratch/_logs/tail_capture2.txt`. The cal completed (250 s, 81-pt grid, saved to
profile `[default]`). Findings:

- **fall-comp is gated on CHAMBER temperature, not bed temp** (corrects the earlier
  guess). At cal end the firmware logged
  `chamber_temp_now is [26.66, 26.59], self.start_print_temp is 26.62` — chamber ≈
  start_print_temp (ambient), so the "use comp mesh" branch was **skipped**: zero
  `[BED_MESH_FALL_COMP]` lines even with a hot bed. fall-comp only applies when the
  **chamber is heated above the print-start temp** — i.e. during a real enclosed
  print, not a standalone cal. → To validate the fall-comp transform we need a
  cal run with the chamber actively heated (or a print). → Port implication: my
  `bed_mesh_fall_comp` applies unconditionally when configured; Creality gates it on
  chamber>start_print_temp (documented; mainline-port can keep it always-on/opt-in).
- **`tri_time = 0.000` confirmed in all 204 probe events** — validates the decomp
  finding that `get_bst_time` emits a literal-0 tri_time.
- **`bst_zoft = bst_pose − tri_pose` confirmed** (0.920−0.900=0.020; 0.880−0.875=0.005)
  — resolves the open `get_bst_zoft` math residual (§10.5).
- **`get_bst_time` does nontrivial processing** (not a plain argmin): for one probe
  `best_indx=53` while the filtered-waveform argmin was 65, and `FTR_TIME[best_indx]
  ≠ best_time` — consistent with the atan-de-rotation + baseline pipeline. The full
  pipeline (SRC→FTR→best_indx) is logged per-probe (`PRES_DATA_CH0_SRC_WAVE`/
  `FTR_WAVE` + `PRES_TIME_CH0_SRC/FTR`, 204 sets) for a future full reproduction.
- **wave-debug tag names match the port**: the firmware emits `PRES_DATA_CH0_SRC_WAVE`,
  `FTR_WAVE`, `PRES_TIME_CH0_SRC`, etc. — exactly the tags `load_cell_wave_debug.py`
  uses. Validated.
- **probe/step indexing confirmed**: `step_bst_indx=52` → `STEP_TIME[52]=-0.0040` =
  reported `step_bst_time`.

### Additional runtime validations (4 cals: cold, bed-hot, chamber 32.8°, chamber 39.6°)

- **`z_compensation = bst_zoft = bst_pose − tri_pose` — 169/169 probes (100%).** The
  per-probe `z_compensation` field IS `bst_zoft`; the mesh point uses the refined
  `tri_pose` (= raw `bst_pose` − `bst_zoft`). Fully validates the get_bst_time →
  mesh-point refinement chain (and resolves the `get_bst_zoft` math: it's the
  bst_pose−tri_pose delta).
- **fall-comp gate proven unreachable standalone.** `start_print_temp` re-captures the
  current chamber temp at every cal start — confirmed across 4 chamber states:
  26.6/26.6, 26.6/26.6, 32.83/32.83, **39.58/39.58** (chamber_temp_now / start_print_temp
  always equal). So `chamber_temp_now > start_print_temp` is structurally never true for
  a standalone `BED_MESH_CALIBRATE`. fall-comp is exclusively a print-time feature
  (start_print_temp set cold at print start, chamber rises over a long enclosed print,
  later re-mesh sees the delta). No standalone cal can trigger it regardless of heating.
- **outlier/abnormal-retry behavior**: 169 probe events over 88 positions — 81 grid
  points double-tapped, +7 extra probes at nudged offsets (e.g. 217.25,302.75 vs
  217.5,302.5) = `probe_abnormal_retry` rechecks; none needed >2 retries. Consistent
  with the 5-row policy-matrix nudge in `load_cell_outlier_check`.

Captures: `scratch/_logs/tail_capture{,2,3}.txt`. Still NOT runtime-validated: the
fall-comp diagonal/axis MATRIX transform firing — print-only (above). The fix itself
remains decomp-verified (FUN_000516f0/00054250).

## Tier 0 — zero flashing, validates the RE + the fall-comp fix (do first)

The stock Creality firmware is the ground-truth oracle. It runs with
`prth_msg_show: True` and emits `logging.info` for the fall-comp transform, so the
inputs and outputs are already in klippy.log — no flashing, no risk.

### 0a. fall_comp closed-loop (validates the one port fix made this round)

The active config: 9×9 mesh, `bed_mesh_fall_comp_diagonal` = 5 values
`-0.045,-0.045,-0.025,-0.025,-0.02`, `bed_mesh_fall_comp_axis` = 9 values
`-0.055,-0.055,-0.035,0,0,0,-0.025,-0.025,-0.035`.

1. (User) run `BED_MESH_CALIBRATE` on stock firmware.
2. (Read-only) capture klippy.log lines matching `BED_MESH_FALL_COMP`:
   - `z_matrix = ` (raw 9×9 probed matrix — INPUT)
   - `comp_value = ` (the diagonal, then axis vectors)
   - `rotated_matrix = `, `after comp rotated_matrix = `, `after comp rotated_matrix 90 = ` (OUTPUTS)
   - `use comp mesh !!!`
3. (Claude) feed the logged `z_matrix` + `comp_value` through the fixed
   `mainline_klipper/klippy/extras/bed_mesh_fall_comp.py` `_apply_diagonal` /
   `_apply_axis` and confirm the output equals the logged comp'd matrix.
   - **This also resolves the two items flagged "validated-pending-bench":**
     the `rotated_matrix` vs `after comp rotated_matrix 90` lines give the exact
     rotate-back direction; comp_value (5 entries) on a 9-wide matrix confirms
     the pad-to-N resize.
   - A ready harness can be staged: parse the two matrices from the log text,
     run the Python, assert elementwise equality (tol 1e-6).

### 0b. Confirm the documented divergences (still no flashing)

- `AUTO_APAX RUN_TYPE=1` → capture `run_cnt=… up_cnt=… up_pas=… down_pas=…` + the
  final `SET_PRESSURE_ADVANCE` line. Confirms the **bisection** (vs my port's
  linear sweep) and the persist-to-`[prtouch default]` behavior.
- `BED_MESH_CALIBRATE` with a deliberately bad cell (thin shim under one point) →
  capture the outlier-reprobe log. Confirms the **global mean±err_vari·std +
  err_dead floor** criterion and the 5-row retry policy.
- 20× stock precise-home (G28 Z) → capture repeatability + the convergence log.
  Confirms `abs(median Z) ≤ g28_prec` and the `prth_max_chps`(=8) delta filter.

These confirm the RE behind the `NOTE` blocks in `load_cell_pa_tune.py`,
`load_cell_outlier_check.py`, `load_cell_g28_precise.py` before deciding whether
to adopt Creality's exact algorithm in the port.

## Deployment mechanism + the GD32 gate (2026-06-01)

How the port actually reaches the printer — established from the in-repo OTA
`CR0CN240110C10_R_202605081127_ota_img_V1.1.5.5.img` + the expanded `rootfs/` +
the mainline checkout. Full proof: `evidence/2026-06-01_deploy_flash_mechanism.md`
(belief ledger: `understanding/` migration 0016).

- **Host side (12 of 13 modules + config) — deliver via a rebuilt OTA; reversible.**
  The OTA is a SWUpdate cpio (u-boot + kernel + rootfs, A/B; **no MCU payload**).
  Signing is **not enforced** (no `-k` at `swupdate_cmd.sh:53`; `sbin/swupdate` lacks
  signature-enforcement symbols; the vendor image ships unsigned/unhashed yet installs).
  → we can rebuild the cpio (+ regenerate `cpio_item_md5`) and the printer accepts it.
  **Rollback = reflash this stock OTA** (and it's the same system that did the bench
  prints — system 1.1.5.5 — so it's a faithful restore, not "newer stock").
- **MCU flash = `/usr/bin/mcu_util` over on-board UART** (NOT CanBoot/USB/CAN — that path
  does not exist here). `etc/init.d/mcu_update` (S13) flashes from `fw/F008/<hw>*.bin`,
  version-gated. F008/K2 Plus serials: main `mcu0`=`/dev/ttyS2`, nozzle `noz0`=`/dev/ttyS3`,
  `bed0`=`/dev/ttyS4` (skipped), `rs485`=`/dev/ttyS5`. Baking our bin into `fw/F008/` makes
  `mcu_update` the **delivery mechanism**; `FORCE=noz0` is the deterministic stock-restore lever.
- **MCU bin format is a non-issue** — stock `noz0`/`mcu0` bins are **raw Cortex-M images**
  (vector table at offset 0; no Creality wrapper/CRC/signature), so a Klipper-built `.bin`
  is the same kind of artifact `mcu_util` already flashes.
- **BLOCKER — mainline Klipper has no GD32 target.** At the pinned commit `b7c0329`, `src/`
  has no `gd32` arch / `MACH_GD32` (chips are `gd32f303xb`/`xe`). So the CS1237 **MCU** driver
  cannot be built as INSTALL.md describes. Decide: (a) build under the **STM32F103** target
  (GD32F303 ≈ STM32F103, community-run, **unvalidated on this chip** → HYPOTHESIS), or
  (b) keep Creality's GD32 firmware on the MCU and run only the host on mainline (needs the
  host to speak Creality's prtouch MCU protocol). **The flash mechanism/format are fine; this
  is the open risk for the MCU half.**

## Tier 1 — port bring-up (flashing, reversible; needs explicit approval)

Validates the part that cannot be checked from stock: the **CS1237 MCU driver**
and the port loading.

Pre-reqs:
- **RESOLVE the GD32 build gate first** (above) — no mainline MCU build exists yet.
- **Stock-firmware backup: HAVE IT.** The in-repo OTA V1.1.5.5 restores host+kernel+u-boot;
  `rootfs/usr/share/klipper/fw/F008/noz0_130_G30-noz0_021_000.bin` is the stock nozzle image,
  re-flashable via `FORCE=noz0` (assumes Creality's serial bootloader stays resident).
- Flash transport = **`mcu_util` over `/dev/ttyS3`** (nozzle) — NOT USB/CAN/CanBoot.
- Confirm load-cell pins (template assumes `sclk=nozzle_mcu:PB13, sdo=PB14` from
  `pres_cs0_pin`).

Steps (per `mainline_klipper/INSTALL.md`, once the GD32 build path is settled):
1. Apply `cs1237_load_cell.patch`, build for the GD32F303 (STM32F103 target, pending §gate),
   flash **nozzle MCU only** via `mcu_util -i /dev/ttyS3 -u -f <bin>` (main untouched).
2. `LOAD_CELL_DIAGNOSTIC` — samples flow, no overflow warnings.
3. `LOAD_CELL_CALIBRATE GRAMS=<known weight>` — sign + magnitude correct.
4. `LOAD_CELL_TEST_TAP` — triggers at `trigger_force`, no spurious idle triggers.
5. `G28`×20 — σ < 0.01 mm.
6. `BED_MESH_CALIBRATE` end-to-end — clean, no inter-point triggers.

## Tier 2 — differential acceptance

Run identical operations under stock vs the port; diff meshes / probe-Z / PA.
This is the real acceptance test for "drop-in on stock Klipper."

## Open items this validates

| Item | Tier | Oracle |
|---|---|---|
| fall_comp diagonal+axis fix (+ rotate-back dir, resize) | 0a | stock klippy.log |
| apax bisection / persist | 0b | stock AUTO_APAX log |
| outlier criterion (mean±k·std, dead-band floor) | 0b | stock mesh-cal log |
| precise-G28 convergence + max_chps | 0b | stock G28 log |
| CS1237 driver (sensor_cs1237.c) | 1 | flashed nozzle MCU |
| full port drop-in parity | 2 | stock vs port diff |
