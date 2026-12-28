# Huawei MediaPad T1 8.0 (hws8701) — LineageOS 14.1

LineageOS 14.1 (Android 7.1.2, API 25) port for the **Huawei MediaPad T1 8.0** tablet (`S8-701u`, board `hws8701`, Qualcomm MSM8212 / MSM8610).

| Parameter | Value |
|---|---|
| CPU | Quad-core Cortex-A7 1.2 GHz (MSM8212 / msm8610) |
| GPU | Adreno 302 |
| RAM | 1 GB |
| Display | 800 x 1280, 8.0", `CMI_NT35521_800P_VIDEO` |
| Touch | Synaptics RMI4 `S8YGFF-009` |
| Storage | 8 GB eMMC + microSD |
| Android | LineageOS 14.1, `lineage_hws8701-userdebug 7.1.2 NJH47F` |

All device-specific paths, the product name and properties are renamed to `hws8701` / Huawei.

## What works

- Booting Android 7.1.2, display, backlight, touchscreen.
- `/data`, `/cache` (ext4), USB ADB, Hardware Keystore.
- Wi-Fi: Huawei Prima 3.2.3.172 + Huawei WCNSS + Huawei `WCNSS_cfg.dat` / `WCNSS_qcom_cfg.ini` / NV; `wlan.ko` loaded through the framework, stock `wcnss-service` initialization.
- Audio: `msm8x10-snd-card`, output through `speaker`, verified by playing a speech WAV.
- Charging LED: red while charging, green when full, off when unplugged (`gpio-leds` + `hw-led`).
- Camera: `mm-qcamera-daemon` and `camera.vendor.msm8610.so` no longer crash and the HAL loads; kernel sensor drivers are still incomplete.
- Modem: EFS/`rmt_storage` fixed, Huawei QMI/OEMINFO/ATFWD services added; the modem loads and stays stable without watchdog resets, SIM is reported absent (`CARDSTATE_ABSENT`), baseband version `203050`; a SIM is required for calls/data.

## Main changes

### Device tree and build

- `device/huawei/hws8701`, `device/huawei/msm8610-common`, `vendor/huawei/hws8701`, `vendor/huawei/msm8610-common`.
- `BoardConfigCommon.mk`: `WITHOUT_CHECK_API := true`, `KERNEL_HAS_FINIT_MODULE := false`, `WIFI_DRIVER_MODULE_PATH := /system/lib/modules/wlan.ko`, `log_buf_len=4M`.
- `fstab.qcom`: fixed `/dev/block/platform/msm_sdcc.1/by-name/data` path.
- `init.qcom.rc`: mounts the modem partition at `/firmware`, prepares `/data/misc/wifi`, `wlan.driver.config`, `wlan.driver.ath=0`, starts `wcnss-service` and `hw-led`; `LD_SHIM_LIBS` with `libshim_camera.so` for `/system/lib/hw/camera.vendor.msm8610.so`.
- `device.mk`: `persist.sys.usb.config=adb`, `ro.adb.secure=0`, `ro.hardware.keystore=default`.

### Kernel (`/build/src/kernel_otus`)

- Display: removed `qcom,cont-splash-enabled`, fixed panel exit from cont-splash.
- Touch: ported Synaptics RMI4 settings from stock.
- Wi-Fi: Prima 3.2.3.172 and Huawei WCNSS driver, `CONFIG_PRONTO_WLAN=m`, disabled module whitelist, `MAX_CFG_INI_ITEMS=640`, MAC address via stub.
- Audio: DTS `qti,msm-pcm-dsp` / `qti,msm-pcm-low-latency`, added `qcom,msm-compress-dsp` and DAI `msm-dai-q6-incall-music-2-rx` (`0x8002`); removed duplicate `ADC1/2/3 Volume` controls in `msm8x10-wcd.c`; disabled `CONFIG_SND_SOC_TPA6165A2`.
- Audio info: ported `sound/hw_audio_info.c`, enabled `CONFIG_HUAWEI_AUDIO_INFO`; `/sys/bus/platform/drivers/hw_audio_info/hw_audio_info/product_identifier` returns `y530-u00`.
- Camera: added Huawei-compatible strings for `s5k4e1`/`ov5648`, updated `mt9v113` power sequences; the `hi542` driver is absent.
- Modem: the `qcom,mss@fc880000` node is enabled in the release boot v46; clean boot was verified: `rmt_storage`, `oeminfo_server`, `rmt_oeminfo`, `libqmi_oem_main` and `ATFWD-daemon` start from init, baseband `203050`, SIM `ABSENT`, no watchdog resets.

### Audio calibrations

- Speaker ACDB ID in `audio.primary.msm8610.so` changed to stock value 15.
- Stock `y530-u00` ACDB files are installed at `/system/etc/sound_param/y530-u00/` (and duplicated at `/system/etc/acdbdata/`).

### Camera

- `mm-qcamera-daemon` replaced with the stock Huawei binary (instead of the victara one with `module_drsd_init`).
- Stock `camera.vendor.msm8610.so` installed; added `libshim_camera.so` (`SCENE_MODE_HWAUTO`, SensorManager/VectorImpl).

### Modem

- `rmt_storage` (Lineage/victara) patched: bypass Motorola GZFSG, raw `/boot/modem_fsg`, correct `lseek(..., SEEK_SET)` and raw `read`; see `scripts/patch_rmt_storage.py`.
- Added stock Huawei modem services `oeminfo_server`, `rmt_oeminfo`, `libqmi_oem_main`, `ATFWD-daemon` and their libraries (`liboeminfo.so`, `libfwoeminfo*.so`, `libqmi_oem_api.so`, `libqmi_nv_api.so`).
- EFS no longer fails, the modem stays up after initialization, RIL responds: `gsm.version.baseband = 203050`, SIM absent (`CARDSTATE_ABSENT`) — a SIM is required for calls/data.

## Build

Container `los-build`:

```bash
export USER=root
cd /build/los
source build/envsetup.sh
lunch lineage_hws8701-userdebug
mka -j8 bootimage
mka -j8 systemimage
```

`USER=root` is required so the Jack server can build Java modules.
The kernel source is linked as:

```text
/build/los/kernel/huawei/msm8610 -> /build/src/kernel_otus
```

## Flashing

Use an old fastboot (platform-tools ~r21): modern fastboot hangs on flash. The rescue recovery is `recovery_hws8701_twrp.img`.

```bash
fastboot flash system system_hws8701_lineage14.1_v10.img
fastboot flash boot boot_hws8701_lineage14.1_v46.img
```

If `data`/`cache` cannot be formatted from fastboot, format them in TWRP (`mke2fs`).

## Artifacts

| File | Purpose |
|---|---|
| `boot_hws8701_lineage14.1_v46.img` | Current boot: audio, Wi-Fi, display, `hw_audio_info`, camera compatibles, modem enabled, QMI/OEMINFO/ATFWD services started from init |
| `system_hws8701_lineage14.1_v10.img` | Current system: ACDB, Wi-Fi, patched `rmt_storage`, QMI/OEMINFO/ATFWD services, camera HAL/shim |
| `recovery_hws8701_twrp.img` | TWRP rescue recovery |

## Known limitations

- Modem: works, SIM absent (`CARDSTATE_ABSENT`); cellular service becomes available with a SIM. Calling/data still need verification with a real SIM.
- Camera: `hi542` (rear) has no driver in the sources; `mt9v113` (front) still does not respond on I2C. The camera is not fully functional.
- The HAL logs ACDB warnings (`ACDB AudProc vol returned = -19`, `ACDB ANC`, `get asm topologies`); they do not affect audio.
- Root access is disabled by default in system settings; `adb root` works.
- The camera permission XML and shim library still contain `com.motorola.*` / `libmoto` names — dependencies of proprietary blobs.
