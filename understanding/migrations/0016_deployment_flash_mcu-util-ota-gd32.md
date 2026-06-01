---
id: 0016
topic: deployment_flash
title: Deployment story resolved — host via rebuildable (unsigned) OTA; MCUs via mcu_util/UART (raw images); NEW gate = mainline has no GD32 target
date: 2026-06-01
branch: re/deploy-flash-mechanism
supersedes: none
status: applied
confidence: mechanism + OTA-unsigned + raw-image-format + no-mainline-GD32-target = FACT (each multi-source / direct inspection); the STM32F103-target-runs-on-this-GD32F303 fallback = HYPOTHESIS (unvalidated on this chip)
evidence:
  - evidence/2026-06-01_deploy_flash_mechanism.md — full capture (all sections below)
  - rootfs/etc/init.d/mcu_update:8,77-115,281-296,333,381 — mcu_util flasher, version-gate, F008 serial map, FORCE lever
  - scratch/_logs/klippy_tail_E.txt:14273-14281 — the three Loaded MCU version lines (main/nozzle=1.1.0.48, rpi=K2_1.1.3.2)
  - rootfs/sbin/swupdate_cmd.sh:53 (no -k) + sbin/swupdate strings (no signature-enforcement symbols) + the shipping OTA carrying no .sig/no sha256 yet installing — signing is OFF
  - rootfs/usr/share/klipper/fw/F008/noz0_130_G30-noz0_021_000.bin + mcu0_140_G32-…bin — raw Cortex-M vector tables (SP=0x20008000/0x20010000, reset=0x080033f9), no wrapper
  - reference/klipper @ b7c0329 — src/ has no gd32 dir, 0 gd32 refs, no MACH_GD32; course/04_mcu_and_cs1237.md:59 confirms chips are gd32f303xb/xe
affected_docs:
  - deliverables/bench_validation_plan.md — MCU-fw line corrected (main=1.1.0.48); new "Deployment mechanism + GD32 gate" section; Tier-1 pre-reqs fixed (mcu_util/UART, not USB/CAN; backup = the OTA)
  - mainline_klipper/INSTALL.md §Prereqs/Step4/Rolling-back — CanBoot/USB-CAN replaced with mcu_util/UART reality + GD32-target caveat
affected_course:
  - course/RE-PhD-ground-truth/12_honest-endpoints.qmd — DONE: dated callout after the Tier-1 quote (flash = mcu_util/UART not USB/CAN; backup = the OTA + staged noz0 bin; + the GD32 build-path gate, framed as the chapter's own "boundary moves" thesis)
  - course/RE-PhD-ground-truth/11_taxonomy-of-unknown.qmd — DONE: forward-pointer after the tier/oracle table (the CS1237-driver row gained a GD32 build-path blocker = category-drift away from closed)
  - course/12_bench_validation.md + course/04_mcu_and_cs1237.md — LEGACY flat draft, NOT in _quarto.yml (not in the rendered book); left as-is, covered by course_grep for any future cleanup
course_grep: 'flash.{0,20}(the )?mainline build|flash \*\*nozzle MCU|CanBoot|build,? flash'
---

## CLAIM (new HEAD this migration installs)
**Deploying the prtouch_v3 mainline port splits cleanly, and the in-repo OTA
`CR0CN240110C10_R_202605081127_ota_img_V1.1.5.5.img` is the deployment + rollback vehicle.**

- **Host side (12 of 13 modules + config): viable and reversible (FACT).** The OTA is a
  SWUpdate cpio (u-boot + kernel + rootfs, A/B; no MCU payload). SWUpdate signing is **not
  enforced** (no `-k` at the call site; the binary lacks signature-enforcement symbols; the
  vendor image itself ships unsigned/unhashed yet installs). So we can rebuild the OTA with our
  modified rootfs and the printer will accept it; rollback = reflash the stock OTA.
- **MCU flash mechanism (FACT, double-confirmed).** All MCUs are flashed at boot by
  `etc/init.d/mcu_update` (S13) driving **`/usr/bin/mcu_util` over on-board UART** —
  **no CanBoot / USB / CAN exists on this hardware.** For F008/K2 Plus: main `mcu0`=`/dev/ttyS2`,
  nozzle `noz0`=`/dev/ttyS3`, `bed0`=`/dev/ttyS4` (skipped), `rs485`=`/dev/ttyS5`; extruder
  sub-MCU via transparent mode through `noz0`. `mcu_util` is version-gated against the staged
  `fw/F008/<hw>*.bin`, so baking our bin in makes `mcu_update` the **delivery mechanism, not an
  adversary** (it only "fights" if stock bins are left staged). `FORCE=noz0` is the
  deterministic stock-restore lever.
- **MCU bin format is a non-issue (FACT).** Stock `noz0`/`mcu0` bins are **raw Cortex-M images**
  (vector table at offset 0, SP+reset into `0x08000000` flash, no header/CRC/signature wrapper),
  so `mcu_util` flashes a plain image and a Klipper-built `.bin` is the same kind of artifact.
- **THE GATE that remains (FACT + a HYPOTHESIS fallback): mainline Klipper has no GD32 target.**
  At the pinned commit `b7c0329`, `src/` has no `gd32` arch, zero `gd32` refs, no `MACH_GD32`.
  The nozzle/main MCUs are GD32F303 (`gd32f303xb`/`xe`). So the port's "enable CS1237 → make →
  flash" **cannot be built as written**. Realistic options: (a) build under the **STM32F103**
  target (GD32F303 ≈ STM32F103, community-run **with caveats** — HYPOTHESIS, unvalidated here);
  or (b) keep Creality's GD32 firmware on the MCU and run only the host on mainline (needs the
  host to speak Creality's prtouch MCU protocol — which the port was built to avoid). This is the
  blocker for the MCU half; the flash *mechanism/format* are not.

## UP — install this understanding
- `evidence/2026-06-01_deploy_flash_mechanism.md` — captured (§§0-5).
- `bench_validation_plan.md`: MCU-fw line corrected (done earlier 2026-06-01: main=1.1.0.48,
  K2_1.1.3.2=rpi host, system=1.1.5.5); add a dated "Deployment mechanism + the GD32 gate"
  section; fix Tier-1 pre-reqs (drop "USB or CAN"; backup = the OTA + `fw/F008/` bin; flash =
  `mcu_util`/UART; add the GD32-buildability blocker).
- `mainline_klipper/INSTALL.md`: replace the CanBoot/USB-CAN prereq + Step-4 flash + Rolling-back
  text with the `mcu_util`/UART mechanism, and add the GD32-target caveat to Step 4.
- Course: added dated forward-pointers in `RE-PhD-ground-truth/12_honest-endpoints.qmd` (callout
  after the Tier-1 quote) and `RE-PhD-ground-truth/11_taxonomy-of-unknown.qmd` (after the
  tier/oracle table) — flash mechanism corrected + GD32 build-path gate noted, framed as the
  volume's own "the boundary moves as evidence arrives" thesis. The top-level `course/NN_*.md`
  are a legacy flat draft (not in `_quarto.yml`, not rendered), left as-is.

## DOWN — revert to the prior understanding
New topic (`supersedes: none`). To revert: `git revert` the UP commit (restores INSTALL.md's
CanBoot wording + the bench-note Tier-1 pre-reqs and removes the deployment section), set 0016
`status: reverted`, and the topic disappears from STATE (no prior migration to restore).

## WHY (trigger + evidence)
The user asked whether we can flash the modified firmware, then supplied the stock OTA `.img`
and asked whether to fix docs or just build the image and "trust the printer." Investigating the
OTA + rootfs answered it: the printer DOES self-flash, which (a) made the manual-flash docs moot
and (b) forced confirming two gates — OTA signing and MCU-bin format — both of which PASS. But
inspecting the bins surfaced that they're GD32 builds, and the mainline checkout has no GD32
target, which moves the real risk from "how do we flash" to "can the MCU side even be built on
mainline." Each FACT is multi-source or direct inspection (script + klippy.log wiring agree on
the serial map; three independent signals on signing; two bins inspected byte-wise; mainline
src/ enumerated at the pinned commit). The STM32F103 fallback is community practice, not
validated on this specific GD32F303 → HYPOTHESIS.

## RESIDUALS after 0016
- **MCU-side buildability is OPEN (the new headline blocker).** Decide (a) STM32F103-target
  build (then validate on the chip) vs (b) mainline-host-only + keep Creality MCU fw. Until
  resolved, the CS1237 MCU driver cannot ship.
- **Course-sync DONE** for the canonical `.qmd` volumes (honest-endpoints + taxonomy-of-unknown);
  the legacy flat-draft `course/NN_*.md` (not in the build) left as-is.
- **`mcu_util` wire protocol UN-RE'd** — only its CLI/orchestration is known; flashing a custom
  image would exercise the protocol for real (and the bootloader-preservation assumption behind
  `FORCE=noz0` rollback is untested).
- **OTA rebuild not yet exercised** — cpio + `cpio_item_md5` regeneration is understood but
  unbuilt; no end-to-end OTA has been produced or installed.