# Huawei MediaPad T1 8.0 (hws8701 / S8-701u) — LineageOS 14.1

Unofficial LineageOS 14.1 (Android 7.1.2) port for the **Huawei MediaPad T1 8.0** tablet (`S8-701u`, board `hws8701`, Qualcomm MSM8212 / msm8610, 1 GB RAM).

The project also contains a verified bootloader unlock guide using EDL/TestPoint with patched `SBL1` and `ABOOT`.

## Status

| Component | Status |
|---|---|
| Booting LineageOS 14.1 | works |
| Display, backlight, Synaptics touchscreen | works |
| `/data`, `/cache`, USB ADB | works |
| Keystore | works (modem partition mounted at `/firmware`, `ro.hardware.keystore=default`) |
| Wi-Fi | works (Huawei Prima 3.2.3.172 + WCNSS, stock configs and NV) |
| Audio | works (`msm8x10-snd-card`, speaker verified by playing a speech WAV) |
| Charging LED | works: red while charging, green when full, off when unplugged (`gpio-leds` + `hw-led`) |
| Camera | partial: daemon and HAL load, but the `hi542` sensor driver and an `mt9v113` fix are still needed |
| Modem / cellular | works: EFS/`rmt_storage` fixed, Huawei QMI services `oeminfo_server`/`rmt_oeminfo`/`libqmi_oem_main` and `ATFWD-daemon` added; SIM is reported absent, baseband version `203050`; a SIM is required for calls/data |
| ACDB calibrations | warnings remain in logcat and do not affect audio playback |

## Repository layout

```text
device/huawei/hws8701/          — product device tree
device/huawei/msm8610-common/   — common platform device tree
vendor/huawei/hws8701/          — product makefile and blobs
vendor/huawei/msm8610-common/   — platform makefile and blobs
kernel/tracked.patch            — patch for the LineageOS msm8610 kernel
kernel/untracked.tar.gz         — new kernel files (DTS, drivers, defconfig)
kernel/README.md                — how to apply the kernel changes
unlock/                         — patched SBL1/ABOOT and EDL flash bundle
docs/UNLOCK.md                  — bootloader unlock guide
docs/BUILD.md                   — build guide
docs/FLASH.md                   — flashing and recovery
scripts/patch_rmt_storage.py    — rmt_storage patch for EFS/FSG
```

## Quick start

1. Unlock the bootloader: [docs/UNLOCK.md](docs/UNLOCK.md).
2. Build the images: [docs/BUILD.md](docs/BUILD.md).
3. Flash the images: [docs/FLASH.md](docs/FLASH.md).

## Important

- The `SBL1`/`ABOOT` patches apply only to `S8-701u` / `hws8701` (MSM8212). Do not apply them to other revisions without verification.
- Flashing a stock full firmware or stock `SBL1`/`ABOOT` removes the unlock — flash `unlock/combo4` via EDL again.
- The repository contains no Wi-Fi passwords or other secrets.
- Proprietary Huawei blobs come from the user firmware and are intended for personal device recovery only.
