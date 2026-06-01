# Evidence — deployment / flash mechanism + OTA signing + MCU bin format + mainline GD32 gate

Captured 2026-06-01 from local read-only inspection of the in-repo OTA image, the
expanded `rootfs/`, the stock MCU firmware bins, and the mainline Klipper checkout.
All commands are reproducible from the workspace; nothing here touched the printer.

---

## 0. Version-namespace correction (fixes the bench-note mislabel)

The three `Loaded MCU` lines in `scratch/_logs/klippy_tail_E.txt:14273-14281` (repeated at
every Klipper restart):

```
Loaded MCU 'mcu'        111 commands (1.1.0.48-293-g493f9a0f-dirty-20241220_140327-ubuntu1804 / …)
Loaded MCU 'nozzle_mcu' 111 commands (1.1.0.48-293-g493f9a0f-dirty-20241220_143931-ubuntu1804 / …)
Loaded MCU 'rpi'        110 commands (K2_1.1.3.2-22-g6078d98aa-dirty-20260113_150121-PC3000372 / …)
```

- main board `mcu` (`/dev/ttyS2`) = **1.1.0.48** (20241220)
- nozzle board `nozzle_mcu` (`/dev/ttyS3`) = **1.1.0.48** (20241220) — identical to main
- `rpi` = the **Linux host-process MCU** (`[mcu rpi]` → `/tmp/klipper_host_mcu`) = **K2_1.1.3.2** (20260113)

`bench_validation_plan.md` previously labeled `K2_1.1.3.2` as "main" — wrong; it's the `rpi`
host process. These three are independent of the **system/OTA umbrella version 1.1.5.5**
(`tina.112052.20260508`, what the UI + the OTA `.img` filename show). The unit was on system
1.1.5.5 for all bench captures.

---

## 1. The OTA container (`CR0CN240110C10_R_202605081127_ota_img_V1.1.5.5.img`)

`file` → ASCII cpio archive (SVR4/CRC, magic `070702`). Parsed entries:

| entry | size (bytes) | role |
|---|---|---|
| sw-description | 3215 | SWUpdate manifest |
| uboot | 1,294,336 | Allwinner u-boot (`type = awuboot`) |
| kernel | 5,423,104 | → `/dev/by-name/bootA`\|`bootB` |
| rootfs | 135,659,520 | → `/dev/by-name/rootfsA`\|`rootfsB` |
| cpio_item_md5 | 171 | integrity (md5 list) |
| TRAILER!!! | 0 | cpio end |

**Host-only A/B system image** (u-boot + kernel + rootfs). **No MCU firmware payload** and
**no `sw-description.sig`**. sw-description images carry `installed-directly = true` with NO
`sha256` hash. So the MCU firmware is NOT delivered by the OTA itself — it ships inside the
rootfs and is flashed by the host (see §2).

---

## 2. MCU flash mechanism — `mcu_util` over on-board UART (NOT CanBoot/USB/CAN)

`rootfs/etc/init.d/mcu_update` (boot service, `START=13`; rc.d symlinks `S13`/`K90`):

- Flasher binary: **`/usr/bin/mcu_util`** (`:8`), RS485 slaves via `/usr/bin/mcu_util_485` (`:9`).
- Per-board serial map for `CR0CN240110C10` (`:281-285`):
  - `mcu0` (main) = **`/dev/ttyS2`**, `noz0` (nozzle) = **`/dev/ttyS3`**,
    `bed0` = `/dev/ttyS4`, `rs485` = `/dev/ttyS5`.
  - matches the bench klippy.log `[mcu]`→ttyS2 / `[mcu nozzle_mcu]`→ttyS3 wiring — **double-confirmed**.
- For model `F008` (= K2 Plus): `skip_bed0=true`, `need_extruder=true` (`:294-296`); the
  extruder sub-MCU is reached through `noz0` via `mcu_util -t`/`-e` transparent mode (`:181,218`).
- `mcu_util` CLI (decoded from the script): `-c` handshake (`:34`), `-g` get version (`:51`),
  `-u -f <bin>` flash (`:140`), `-n` flash-without-startup (`:158`), `-s` start app (`:122`),
  `-t`/`-e` enter/exit transparent mode.
- **Version-gated auto-flash** (`compare_version`, `:77-115`): for a board whose running
  version (`${version:18:7}`) differs from the version encoded in the staged
  `fw/<model>/<hw>*.bin` filename (`${tmp:18:7}`), or on force, or if the version string is
  malformed, it flashes the staged bin. So a stock system **self-heals** from `fw/F008/`.
- **`FORCE` env lever** (`:333,381`): `FORCE=noz0` forces a nozzle reflash regardless of
  version → the deterministic stock-restore lever (assumes the Creality serial bootloader is
  still resident).

`fw/F008/` (model→dir from `etc/init.d/hostname`: `"F008") model="K2Plus"`) holds the stock
images: `noz0_130_G30-noz0_021_000.bin` (nozzle), `mcu0_140_G32-mcu0_022_000.bin` (main), etc.

---

## 3. OTA signing — NOT enforced (the img is rebuildable)

Three signals agree:

1. `sbin/swupdate_cmd.sh:53` invokes `swupdate -v $check_version_para $swu_param -e "$sw,$mode"`
   — **no `-k`/public-key argument**.
2. `sbin/swupdate` (stripped ARM ELF) strings contain the *checksum/hash* machinery
   (`Checksum verification failed for %s`, `hash verification not enabled but hash supplied
   for %s`) and config keywords (`public-key-file`, `encrypted`, `VERIFIED`) but **none of the
   signature-enforcement strings / OpenSSL CMS-PKCS7-RSA symbols** a `CONFIG_SIGNED_IMAGES`
   enforcing build would carry. "hash verification not enabled but hash supplied" is swupdate's
   message *when signing is off*.
3. **Decisive:** the shipping OTA itself has no `.sig` and no per-image `sha256`, yet the
   printer installs it — an enforcing swupdate would reject its own vendor image.

→ We can regenerate the cpio (+ the `cpio_item_md5` integrity list, an md5 we recompute) and
the printer will accept it. **Host-side port delivery via a rebuilt OTA is viable + reversible.**

---

## 4. Stock MCU bins are raw Cortex-M images (no proprietary wrapper)

`file` → `data`. First/last 32 bytes:

```
noz0_130_G30-noz0_021_000.bin  (30872 B)
  0000: 00 80 00 20  f9 33 00 08  f5 33 00 08 …   SP=0x20008000  reset=0x080033f9  default=0x080033f5
mcu0_140_G32-mcu0_022_000.bin  (30948 B)
  0000: 00 00 01 20  f9 33 00 08  f5 33 00 08 …   SP=0x20010000  reset=0x080033f9  default=0x080033f5
```

- Word0 = initial MSP in SRAM (`0x20008000`=32KB nozzle, `0x20010000`=64KB main — two GD32F303
  SRAM variants). Word1 = reset handler in the `0x08000000` flash region (Thumb, odd). Vector
  table sits at file offset 0 → image loads at flash base.
- No ASCII magic, no prepended length/CRC/signature header; the footer is structured pointer
  data (`0x08007570`, `0x08006b81`, …), not a high-entropy signature blob.

→ `mcu_util` flashes a **plain firmware image**. A Klipper-built `.bin` is the same KIND of
artifact, so the proprietary-container risk is **eliminated**. (Recovery is also robust: a
GD32 ROM ISP path exists via the BOOT pin even if the app is bad.)

---

## 5. Mainline Klipper has NO GD32 target (the real MCU-side gate)

`reference/klipper` HEAD = **`b7c0329f1dcc159bb20148afa65b113a34c51efa`** (the INSTALL.md target commit).

- `src/` arch dirs: `ar100 atsam atsamd avr generic hc32f460 linux lpc176x pru rp2040 simulator stm32`
  — **no `gd32`**.
- `grep -rIi gd32 src/` → **0 hits**.
- `src/Kconfig` MACH choices: AVR, ATSAM, ATSAMD, LPC176X, STM32, HC32F460, RPXXXX, PRU,
  AR100, LINUX, SIMU — **no `MACH_GD32`**.
- Our driver fragment `mainline_klipper/src/Kconfig.cs1237`: `config WANT_CS1237 … depends on
  HAVE_GPIO` — MCU-agnostic; the driver has no GD32 dependency, but there is **no mainline arch
  to build it onto for the GD32F303 nozzle MCU**.
- Course corroboration (independent): `course/04_mcu_and_cs1237.md:59` and
  `RE-201-static-analysis/04_klipper-data-dict.qmd:255,354` document the chips as `gd32f303xb`
  (nozzle) / `gd32f303xe` (main).

→ The port's "enable CS1237 → make → flash" cannot be built as written. Realistic paths:
(a) build under mainline's **STM32F103** target (GD32F303 ≈ STM32F103, community-run with
caveats: flash wait-states, ADC/timing, USB) — **HYPOTHESIS, unvalidated on this chip**; or
(b) keep Creality's GD32 Klipper firmware on the MCU and run only the **host** on mainline
(requires the host to speak Creality's prtouch MCU protocol — which the port was built to avoid).