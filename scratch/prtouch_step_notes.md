# prtouch_v3 `step` — hardware-synchronized Z capture (main MCU)

Evidence keys as in `deliverables/prtouch_v3.md`. All decomp first-party `[GH]`
(`evidence/2026-05-27_ghidra_prtouch_v3/`).

## Role
`step` is the **main-MCU** half of the v3 probe. It records Z-stepper position vs MCU tick in
a ring buffer during a probing move, while watching the inter-MCU **swap pin** that the nozzle
MCU's `pres` asserts on contact. It is the hardware-synchronized replacement for v1's host-side
`_cal_min_z` tick→Z interpolation.

Bound to the main MCU on K2 Plus via `[CFG] step_swap_pin: !PC7` (no `nozzle_mcu:` prefix).
Stepper oids: `oid_xstp/ystp/zstp` = X/Y/Z (`oid_xyzs[0..2]`).

## MCU functions (offsets are `.o`-relative, pre-link)
- `command_config_prtouch_step@00011014`: store oid + `oid_xyzs[0..2]`; **`swp_pin =
  gpio_in_setup(pin, 1)`** → swap pin is an INPUT with pull-up here (vs OUTPUT on the pres/nozzle
  side). ACK via `ack_prtouch`. Confirms the inter-MCU trigger-line direction.
- `command_start_prtouch_step@00011054`: `acq_tick = args[1]` (sample interval; cmd field is the
  typo'd `aqc_tick`), `memset(buf_step, 0, 0x200)` (64-deep FIFO of {tick,zpos} = 64×4 + 64×4),
  reset `dly_step`. ACK.
- `prtouch_step_task@00011280` (main loop):
  - Active while `acq_tick != 0`.
  - **Sample trigger: `(elapsed >= acq_tick) OR (gpio_in_read(swp_pin) == 0)`** — i.e. on the
    timed interval, or immediately when the swap pin reads LOW (contact asserted by nozzle MCU).
  - On sample: shift the 64-deep FIFO; store `buf_tick[0x3f] = timer_read_time()`,
    `buf_zpos[0x3f] = step_prtouch_get_pos_v65(oid_xyzs[2])` (Z stepper position).
  - **Halt logic: read swap pin again; if HIGH (≠0) keep acq_tick, if LOW (==0) set
    acq_tick = 0 → stop.** So a swap-low latches a final Z sample and ends capture.
- `command_read_prtouch_step@00011118`: stream a window `[args[1], args[1]+args[2])` of the FIFO,
  delta-compress `buf_tick`→`ticks` and `buf_zpos` (`puVar6[0x40]`)→`datas`, flush at >0x29,
  send `resault_prtouch_step ... buf_len=0x40 idx len ticks=%.*s datas=%.*s`. So step `datas`
  = Z positions.
- `command_cont_prtouch_step@00011238`: send `resault_prtouch_step_cnt cnt_x cnt_y cnt_z` using
  `step_prtouch_get_cnt(oid_xyzs[0..2])` — instantaneous per-axis step counts.
- `command_stop_prtouch_step@00011094`: `acq_tick = 0`; ACK carries `gpio_in_read(swp_pin)` in
  the `err` field (host learns whether it stopped due to trigger) + status `0x47`.

## Extern stepper helpers (Creality additions to stepper.c, `.o` extern thunks ~0x14054)
- `step_prtouch_get_pos_v65(oid)` → stepper position (used for Z capture).
- `step_prtouch_get_cnt(oid)` → step count (used by `cont`).
- `step_prtouch_get_ivt(oid)` → step interval/velocity (used by `apax`).

## The full hardware-trigger loop (pres + step)
1. `pres` (nozzle MCU) streams the CS1237, runs `pres_tri_check`; on contact sets `acq_tick=0`
   and **drives `swp_out_pin` LOW** (`prtouch_pres_task@00010e50`).
2. `step` (main MCU) is recording {tick, Zpos}; its `swp_pin` input goes LOW → it takes a final
   sample and **stops** (`prtouch_step_task`).
3. Host (`PrtouchStep`/`PRTouchEndstopWrapper`, in the stripped `.so`) reads `pres`'s trigger
   tick (`resault_prtouch_pres`) and `step`'s {tick→Zpos} history (`resault_prtouch_step`), and
   interpolates the exact Z at the trigger tick → contact Z. Step counts via `cont`.

This removes the host from the timing-critical path (v1 polled samples on the host then stopped
`dirzctl`); v3's stop is a single GPIO edge between the two GD32 MCUs.

## Unknowns (step)
- Host-side tick→Z interpolation + `get_bst_zoft` ("best z offset") math is in the stripped
  `.so` (not decompiled).
- Physical net for the swap line between nozzle `PA15` (out) and main `!PC7` (in) — assumed a
  direct GPIO trace; not verified against a schematic.
- Why X/Y positions are only reported as counts (`cont`) but not in the Z FIFO — presumably the
  host already knows commanded XY; not confirmed.
