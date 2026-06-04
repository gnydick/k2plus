# CFS — resume anchor: deploy `cfs.py` + try feeding (write-path validation)

**Status 2026-06-03 (end of session).** The CFS RS485 RE is **complete** and the **read path is
validated on live hardware**; the **next operation is to deploy `cfs.py` to the live printer and
attempt a controlled feed** (the first write-path test). Stopped for the night before deploying.

## Where we are (done)
- Protocol fully decoded (host blob + **cfs0 slave firmware**): frame/CRC/addressing/catalog +
  motor/speed/encoder semantics. See `deliverables/cfs_rs485.md`, `scratch/cfs0_slave_decode.md`,
  migrations 0019-0024.
- `mainline_klipper/klippy/extras/cfs.py` implements the open control layer (primitives +
  `CFS_FEED` Model-B loop), compiles, unit-tested (`scratch/test_cfs.py`).
- **Read-path VALIDATED on the live rig**: 1401 captured frames, 100% CRC-OK; two decoders fixed
  from real data (GET_REMAIN_LEN = 4 per-lane bytes; GET_BOX_STATE = temp/humidity block).
- **4 CFS boxes attached + online** (addr 0x01-0x04, model "R582").

## ⚠️ Crash caveat (learned this session — DO NOT repeat)
Running **stock box gcode ad-hoc from the console crashes Klipper.** `BOX_INFO_REFRESH ADDR=1`
(no NUM) -> `BOX_SET_PRE_LOADING` -> `TypeError: &=: 'NoneType' and 'int'` in the stock blob ->
`invoke_shutdown` -> wedged MCU (needs a **power cycle**, a Firmware Restart won't clear it). The
blob's commands assume the blob's own orchestration context. **Do not run stock `BOX_*` commands
for testing.** Use the param-validated `cfs.py` instead (once deployed). Printer was power-cycled
and is fine.

## NEXT: deploy + feed test (needs user at the printer + write authorization)
1. **Verify deploy mechanics** (read-only first): is `/usr/share/klipper/klippy/extras/` writable
   (squashfs+overlay)? If not, find the writable path / overlay approach. Active config dir
   `/mnt/UDISK/printer_data/config/` IS writable.
2. **Deploy:** write `cfs.py` to klippy/extras; add a `[cfs]` test config (keep `[serial_485
   serial485]` + `[auto_addr]`); **temporarily disable the stock `[box]`** (comment `[include
   box.cfg]` or the `[box]` section) so they don't fight the bus. **Back up the config + note the
   one-line revert.** Restart Klipper.
3. **Read-validate through cfs.py (no motor):** `CFS_PING`, `CFS_STATUS` -> confirms the deploy +
   transport + reads work end-to-end.
4. **Connect handshake if needed:** `CFS_SEND ADDR=1 CMD=0x01` (CREATE_CONNECT) — disabling stock
   box means we may need to establish the connect ourselves (open question).
5. **Discover the direction sign (don't trust the guess):** a tiny watched pulse —
   `CFS_SEND ADDR=1 CMD=0x09 DATA=0,0,50 I_UNDERSTAND=1` (material motor, dir0, low pwm),
   `CFS_RESET_ENCODER ADDR=1`, `CFS_SEND ADDR=1 CMD=0x06 DATA=0x01,1 I_UNDERSTAND=1` (lane A, act1),
   watch encoder + **filament direction**, `CFS_SEND ADDR=1 CMD=0x06 DATA=0x01,0 I_UNDERSTAND=1`
   (STOP). -> set `feed_act` (1 if act1 feeds OUT, else 2).
6. **Small feed:** set `encoder_counts_per_mm` (rough), `motor_constants_verified: 1`, then
   `CFS_FEED ADDR=1 LANE=0 DIST=20`. Loop auto-stops on stall/timeout and always stops the motor.

## Open questions for the feed test
- extras-path writability / deploy mechanism; bus coexistence (disable stock `[box]`);
  CREATE_CONNECT/auth prerequisite for motor commands; the direction sign (act1 = feed or retract);
  pick a box+lane with filament that can safely nudge ~20 mm (tip in buffer/hub, NOT against the
  cold extruder).

## Access (for resume)
- Printer: `k2plus` (192.168.0.130), root / **`creality_2024`** (dropbear). Read-only pulls via
  `py -3 scratch/catfetch.py _ <local> '<remote read cmd>'` (env `K2_HOST/K2_USER/SSHPASS`).
- Config `/mnt/UDISK/printer_data/config/printer.cfg` (includes `box.cfg`); log
  `/mnt/UDISK/printer_data/logs/klippy.log`. Live box frames log as `Serial_485: got {...}`.
- Git push: ssh-agent (bighoss keys); remote `git@github.com:gnydick/k2plus.git`, branch
  `re/cfs-rs485-protocol`.
- Local recon pulls are gitignored (`scratch/_k2_*`).
</content>
