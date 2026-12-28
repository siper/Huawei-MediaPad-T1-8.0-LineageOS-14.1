# Flashing

## 1. Bootloader unlock

Complete [UNLOCK.md](UNLOCK.md) first. Without it fastboot will refuse `flash`.

## 2. Release files

The images `boot_hws8701_lineage14.1_v46.img`, `system_hws8701_lineage14.1_v10.img` and `recovery_hws8701_twrp.img` are attached to the GitHub Release (files larger than 100 MB are not stored in the git repository).

## 3. Old fastboot

On `hws8701` modern fastboot (37.x) hangs on `flash`. Use an old fastboot, for example from platform-tools ~r21 or the bundle included with the project.

## 4. Flashing images

No signature verification check needs to be disabled — the bootloader is already unlocked.

```bash
fastboot flash system system_hws8701_lineage14.1_v10.img
fastboot flash boot boot_hws8701_lineage14.1_v46.img
fastboot flash recovery recovery_hws8701_twrp.img
fastboot reboot
```

The order `system` then `boot` was verified on this device; after `flash system` you may need to reconnect USB if the process hangs.

If `data`/`cache` cannot be formatted from fastboot (`Partition table doesn't exist`):

1. boot TWRP: `fastboot boot recovery_hws8701_twrp.img`;
2. format the `data` and `cache` partitions as ext4 (`mke2fs` / Wipe in TWRP);
3. reboot into the system.

## 5. First boot

- The first boot after a clean install takes 1–2 minutes.
- Enable Wi-Fi in settings; the tablet supports 2.4 GHz (WCNSS).

## 6. Recovery

- TWRP: `fastboot boot recovery_hws8701_twrp.img`.
- If the system does not boot after experiments, re-flash `boot` and `system` from the release.
- If the unlock is broken (for example after flashing a stock full image), flash `unlock/combo4` via EDL again.

## Useful commands

```bash
adb devices
adb shell getprop sys.boot_completed
adb logcat -d | grep -iE 'wlan|WCNSS|msm8x10|rmt_storage|modem'
```

## Notes

- `boot` contains the modem settings in DTS; the release `boot` (v46) is built with the modem enabled. Clean boot of v46/v10 was verified: the modem is stable (baseband `203050`, SIM `ABSENT`), the `oeminfo_server`/`rmt_oeminfo`/`libqmi_oem_main`/`ATFWD-daemon` services start from init, Wi-Fi and audio work.
- `system` v10 includes patched `rmt_storage`, Huawei QMI/OEMINFO/ATFWD services and the camera HAL/shim.
- After updating an image do not forget to clean up old images on the host.
