# Kernel

The changes are prepared against:

- repository: `https://github.com/LineageOS/android_kernel_motorola_msm8610.git`
- base commit: `1f33ddf2` (`wlan: Add sanity check to limit mgmt frames data len`)
- architecture: ARM, `msm8610` (MSM8212)

## Applying

```bash
git clone https://github.com/LineageOS/android_kernel_motorola_msm8610.git kernel/huawei/msm8610
cd kernel/huawei/msm8610
git checkout 1f33ddf2
git apply /path/to/repo/kernel/tracked.patch
tar xzf /path/to/repo/kernel/untracked.tar.gz
```

`tracked.patch` contains changes to existing files (DTS, sound, Wi-Fi Prima/WCNSS, touch, display, etc.). `untracked.tar.gz` contains new files: `arch/arm/boot/dts/msm8610-hws8701.dts`, `arch/arm/configs/lineage_hws8701_defconfig`, `sound/hw_audio_info.c`, Synaptics touchscreen and Wi-Fi Prima drivers, and headers.

## What was changed

- DTS `msm8610-hws8701.dts`: display, touch, Wi-Fi, audio (`qti,msm-pcm-dsp`, `qti,msm-pcm-low-latency`, `qcom,msm-compress-dsp`, `qcom,msm-dai-q6-incall-music-2-rx`), camera (`qcom,s5k4e1_liteon`, `qcom,s5k4e1_foxconn_dc0301a`, `qcom,ov5648_sunny_p5v18g`), node `qcom,mss@fc880000` (enabled/disabled for modem debugging).
- `sound/soc/codecs/msm8x10-wcd.c`: removed duplicate `ADC1/2/3 Volume` controls.
- `sound/hw_audio_info.c`: ported from the Huawei kernel, provides `/sys/bus/platform/drivers/hw_audio_info/hw_audio_info/product_identifier` = `y530-u00` for ACDB.
- `drivers/media/platform/msm/camera_v2/sensor/*`: added Huawei-compatible strings and updated power sequences for `mt9v113`; `hi542` is still absent.
- Wi-Fi: Huawei Prima 3.2.3.172 and Huawei WCNSS, `CONFIG_PRONTO_WLAN=m`, `MAX_CFG_INI_ITEMS=640`, module whitelist disabled.
- `arch/arm/configs/lineage_hws8701_defconfig`: `CONFIG_HUAWEI_AUDIO_INFO=y`, `CONFIG_PRONTO_WLAN=m`, `# CONFIG_SND_SOC_TPA6165A2 is not set`, etc.

## Kernel build

The kernel is built by the regular LineageOS build from `kernel/huawei/msm8610` during `mka bootimage`. For a manual build use `ARCH=arm` and `CROSS_COMPILE=arm-linux-androidkernel-` from the Lineage tree.
