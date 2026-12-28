# Building

## Requirements

- LineageOS 14.1 (Android 7.1.2) sources.
- Java 8 (OpenJDK 8) with TLSv1/TLSv1.1 enabled (`java.security`: `jdk.tls.disabledAlgorithms`), otherwise the Jack server fails on old repositories.
- Enough RAM for Jack (`-Xmx6g`); on low memory build with `-j4..-j8`.
- In a container/root environment set `export USER=root` so Jack does not fail with `USER: unbound variable`.

## Source layout

Copy the directories from this repository into the LineageOS tree:

```bash
cp -a device/huawei/hws8701        $LOS/device/huawei/
cp -a device/huawei/msm8610-common $LOS/device/huawei/
cp -a vendor/huawei/hws8701        $LOS/vendor/huawei/
cp -a vendor/huawei/msm8610-common $LOS/vendor/huawei/
```

## Kernel

The base kernel is `LineageOS/android_kernel_motorola_msm8610`, commit `1f33ddf2`.
See [kernel/README.md](../kernel/README.md) for details. In short:

```bash
mkdir -p $LOS/kernel/huawei
git clone https://github.com/LineageOS/android_kernel_motorola_msm8610.git $LOS/kernel/huawei/msm8610
cd $LOS/kernel/huawei/msm8610
git checkout 1f33ddf2
git apply /path/to/repo/kernel/tracked.patch
tar xzf /path/to/repo/kernel/untracked.tar.gz
```

## Building images

```bash
cd $LOS
source build/envsetup.sh
lunch lineage_hws8701-userdebug
mka -j8 bootimage
mka -j8 systemimage
```

Outputs:

- `out/target/product/hws8701/boot.img`
- `out/target/product/hws8701/system.img`
- `out/target/product/hws8701/dt.img`

## Main device changes

- `device/huawei/msm8610-common/BoardConfigCommon.mk`: `WITHOUT_CHECK_API := true`, `KERNEL_HAS_FINIT_MODULE := false`, `WIFI_DRIVER_MODULE_PATH := /system/lib/modules/wlan.ko`, `log_buf_len=4M`.
- `device/huawei/msm8610-common/rootdir/etc/init.qcom.rc`: mounts the modem partition at `/firmware`, prepares Wi-Fi, `wlan.driver.config`, `wlan.driver.ath=0`, starts `wcnss-service`.
- `device/huawei/hws8701/ramdisk/fstab.qcom`: fixed `/data` path (`by-name/data`).
- `device/huawei/msm8610-common/libshims/camera_shim.c`: shim for the stock Huawei `camera.vendor.msm8610.so`.
- `device/huawei/msm8610-common/camera/CameraWrapper.cpp`: HAL wrapper; for `hws8701` forwards calls to the stock Huawei HAL.
- `vendor/huawei/msm8610-common/proprietary/bin/rmt_storage`: patched to read raw `/boot/modem_fsg` instead of Motorola GZFSG (see `scripts/patch_rmt_storage.py`).
- `vendor/huawei/msm8610-common/proprietary/bin/{oeminfo_server,rmt_oeminfo,libqmi_oem_main,ATFWD-daemon}` and `lib/{liboeminfo.so,libfwoeminfo*.so,libqmi_oem_api.so,libqmi_nv_api.so}`: stock Huawei QMI/OEMINFO/ATFWD modem services.
- `vendor/huawei/msm8610-common/proprietary/bin/mm-qcamera-daemon` and `vendor/huawei/hws8701/proprietary/lib/hw/camera.vendor.msm8610.so`: stock Huawei binaries instead of incompatible victara ones.

## Container build notes

In the `los-build` container the following was used:

- `source build/envsetup.sh && lunch lineage_hws8701-userdebug`
- `export USER=root`
- `mka -j8 bootimage` (~40–60 s after the first build cycle)
- `mka -j8 systemimage` (~5 minutes when `build.prop` changes; better run in background)

If Jack fails with `USER: unbound variable`, export `USER=root` in the same shell.
