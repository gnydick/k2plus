# CFS — resume anchor: deploy `cfs.py` + feed test (write-path validation)

**Status 2026-06-04 (checkpoint).** CFS RS485 RE is **complete**; the **read path is validated on
live hardware** (1401 frames). This session added the gcode-macro + live-HELP reference (committed
`77888ed`) and **fully pre-flighted the write-path deploy but did NOT execute it** — the
live-printer write was correctly blocked pending explicit per-step approval.
**The printer is still 100% stock / untouched**: no backups made, no `cfs.py` deployed, stock
`[box]` running. Everything done this session was read-only (catfetch pulls + read-only Klipper
API queries). Nothing to revert.

## Done (this session, committed `77888ed`)
- `deliverables/k2plus_gcode_macros.md` — all **94 `[gcode_macro]` + 1 delayed** grouped with
  per-macro purpose; Appendix A attributes the compiled commands each calls (box/motor_control/
  filament_rack/prtouch_v3 wrappers + `custom_macro.py`); Appendix B renamed builtins; Appendix C
  the **live `gcode/help` cross-reference**.
- **Finding:** `box_wrapper` registers its whole **~80-command CFS surface with `desc=None`** →
  hidden from `HELP` (233 described cmds live, 0 of them box). The **macros are the real public
  API**; corroborates the ad-hoc-`BOX_*` crash caveat + the `cfs.py` rationale. 88 described cmds
  are "direct-only" (no macro calls them).
- `course-cfs` ch.3 §2.5 (static-vs-live enumeration = the finding) + recipe/pitfall/exercise/
  curriculum; renders clean. Evidence: `evidence/2026-06-04_k2_live_gcode_help.txt`, `..._crossref.txt`.

## Tools built (tracked; base64-exec over paramiko — busybox has no sftp/base64)
- `scratch/catfetch.py` — READ pull (existing).
- `scratch/catpush.py` — WRITE push, sha256-verified  ← **NEW**
- `scratch/klipper_api.py` — Klipper API `/tmp/klippy_uds`: `info` / `query "objs"` / `gcode "SCRIPT"`
  (captures `respond_info`) / `restart` (FIRMWARE_RESTART)  ← **NEW**
- `scratch/klipper_help.py` — `gcode/help` dump (existing, committed).
- All run the device's `/usr/share/klippy-env/bin/python`.

## Pre-flight RESULTS — all green (read-only)
- **Deploy-path writability RESOLVED:** root is **overlayfs** (`/dev/root` squashfs `ro` lower +
  `/dev/mmcblk0p10` ext4 `rw` upper on `/overlay`) → `/usr/share/klipper/klippy/extras/` **IS
  writable**, no remount. `/mnt/UDISK` ext4 rw. (`scratch/_k2_mounts.txt`)
- **Printer IDLE** today: `print_stats.state=standby`, `idle_timeout=Ready`, server `state=ready`.
- `cfs.py` compiles (`py_compile`). **4 boxes online** (`0x01`–`0x04`, R582).
- `box.cfg` = `[serial_485 serial485]` (`/dev/ttyS5` @230400) · `[auto_addr]` · `[filament_rack]` ·
  `[box]` · `[load_ai]` + `BOX_*` macros + `M8200`. (live copy `scratch/_k2_boxcfg.txt`, gitignored)

## NEXT = execute the deploy (BLOCKED on write approval) → then feed test
**⚠ PERMISSION GATE:** live-printer writes need **explicit per-step approval**, or a Bash allow-rule
for `scratch/catpush.py` + `scratch/catfetch.py` + `scratch/klipper_api.py` (the auto-mode
classifier denied the unapproved write — correct per CLAUDE.md). Settle this with the user first.

Staged sequence — **all reversible, NO motor** (env: `K2_HOST=192.168.0.130 K2_USER=root SSHPASS=creality_2024`):

1. **Backup** (device): box.cfg is NOT auto-backed-up by SAVE_CONFIG, so this is essential.
   `py -3 scratch/catfetch.py _ scratch/_k2_bak.txt "cp $C/printer.cfg $C/printer.cfg.cfsbak-DATE; cp $C/box.cfg $C/box.cfg.cfsbak-DATE; ls -l $C/*.cfsbak-DATE"`  (`C=/mnt/UDISK/printer_data/config`)
2. **Deploy cfs.py** (inert until `[cfs]` exists):
   `py -3 scratch/catpush.py mainline_klipper/klippy/extras/cfs.py /usr/share/klipper/klippy/extras/cfs.py`
3. **Create + push `cfs_test.cfg`** (content below; `motor_constants_verified` left **False** → motor/feed BLOCKED).
4. **Edit + push** `printer.cfg` (add `[include cfs_test.cfg]` after `[include box.cfg]`) and
   `box.cfg` (comment **only** the `[box]`…`version: 1` section; keep serial_485/auto_addr/
   filament_rack/load_ai/macros). Edit the LOCAL copies, push whole files.
5. **Restart:** `py -3 scratch/klipper_api.py restart` (idle-checked). Poll readiness:
   `py -3 scratch/klipper_api.py query "webhooks"` → expect `state: ready`; confirm `[cfs]` loaded,
   no `[box]` (and no config error in `klippy.log`).
6. **Read-validate** (read-only effect):
   `py -3 scratch/klipper_api.py gcode "CFS_PING ADDR=1"` and `... gcode "CFS_STATUS ADDR=1"`.
   → confirms transport + reads work end-to-end with stock `[box]` off. **STOP here.**

`cfs_test.cfg`:
```ini
[cfs]
bus: serial485
default_addr: 1
# motor_constants_verified absent -> defaults False: ALL motor/feed commands stay
# BLOCKED until direction-sign + encoder_counts_per_mm are confirmed on a real box.
```

**One-shot REVERT:** `cp $C/printer.cfg.cfsbak-DATE $C/printer.cfg; cp $C/box.cfg.cfsbak-DATE $C/box.cfg; rm $C/cfs_test.cfg;` then `klipper_api.py restart`. (`cfs.py` may stay — inert without `[cfs]`.)

**Consequence of disabling `[box]`:** stock `BOX_*` gone → a *normal print* fails (START_PRINT/PAUSE
call them) until revert. Fine for the feed test.

## Then the MOTOR steps — need the USER AT THE PRINTER, ready to power-cut
5'. **Direction discovery** (tiny watched pulse): `CFS_RESET_ENCODER ADDR=1`;
    `CFS_SET_SPEED ADDR=1 MOTOR=0 DIR=0 PWM=50`; `CFS_SEND ADDR=1 CMD=0x06 DATA=0x01,1 I_UNDERSTAND=1`
    (lane A, act1); **watch the encoder + the physical filament direction**;
    `CFS_SEND ADDR=1 CMD=0x06 DATA=0x01,0 I_UNDERSTAND=1` (STOP). → set `feed_act` = 1 if act1 feeds
    OUT, else 2.
6'. Set `encoder_counts_per_mm` (rough) + `motor_constants_verified: 1`, then
    `CFS_FEED ADDR=1 LANE=0 DIST=20`. Loop auto-stops on stall/timeout and always stops the motor.
    **Pick a box+lane whose filament tip is in the buffer/hub, NOT against the cold extruder.**

## Open questions for the feed test
- **CREATE_CONNECT / auth** prerequisite for motor commands once stock `[box]` is off (open — the
  stock blob may do an init handshake we must reproduce: `CFS_SEND ADDR=1 CMD=0x01`).
- Direction sign (act1 = feed or retract) + `encoder_counts_per_mm` = the 2 one-time HW confirms.

## Access
- Printer `k2plus` / `192.168.0.130`, root / `creality_2024` (dropbear). Env `K2_HOST/K2_USER/SSHPASS`.
- Config `/mnt/UDISK/printer_data/config/{printer.cfg,box.cfg}`; log `…/logs/klippy.log`.
- Git: branch `re/cfs-rs485-protocol`; remote `git@github.com:gnydick/k2plus.git` (ssh-agent, bighoss keys).
- Local recon pulls are gitignored (`scratch/_k2_*`); recon TOOLS are tracked (`catfetch/catpush/klipper_api/klipper_help`).
