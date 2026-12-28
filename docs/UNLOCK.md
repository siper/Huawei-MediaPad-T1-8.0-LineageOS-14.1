# Huawei MediaPad T1 8.0 (S8-701u) — bootloader unlock

A verified guide for the **Huawei MediaPad T1 8.0 3G** (`S8-701u`, board `hws8701`, Qualcomm MSM8212 / msm8610), original Android 4.3 (EMUI 1.6), build `S8-701uV100R001C170B010`.

Verified result: `Bootloader Lock State: UNLOCKED`, `fastboot flash` is allowed, the system boots.

## Warning

- The patch works only on this model/platform. Do not flash it on other devices (`S8-701w`, other MSM8x10 boards) without verification.
- Flashing a stock full firmware or stock `SBL1`/`ABOOT` removes the unlock. After that, flash `combo4` via EDL again.
- Unlocking and flashing void the warranty and can brick the device. Proceed at your own risk.

## Repository files

| File | Purpose |
|---|---|
| `unlock/SBL1_patched.IMG` | stock `SBL1` C170B008 with RSA signature verification bypass |
| `unlock/ABOOT_patched2.IMG` | stock `ABOOT` C170B008: `oem unlock` key check bypass and forced `UNLOCKED` |
| `unlock/combo4/aboot.mbn`, `unlock/combo4/sbl1.mbn` | the same patched images in EDL format |
| `unlock/combo4/rpm.mbn`, `unlock/combo4/sdi.mbn`, `unlock/combo4/tz.mbn` | stock images for flashing together |
| `unlock/combo4/rawprogram0.xml` | partition layout for EDL |
| `unlock/loader/Huawei_MSM8212.mbn` | firehose loader for MSM8212 |
| `unlock/testpoint.jpg` | TestPoint pads on the board |

The tools `emmcdl.exe` and `fh_loader.exe` are not included in the repository — obtain them separately (Qualcomm/EDL utilities).

## Entering EDL (9008)

1. If Android boots: `adb reboot edl`.
2. If Android does not boot (or to force it):
   - remove the back cover;
   - short the TestPoint pads shown in `unlock/testpoint.jpg`;
   - connect USB to the PC, hold the short for 2–3 seconds, release;
   - `Qualcomm HS-USB QDLoader 9008` should appear in Device Manager.

## Flashing combo4 via EDL

The commands are for Windows with `emmcdl.exe` / `fh_loader.exe` (replace `COM8` with your port):

```powershell
cd unlock\combo4

emmcdl.exe -p COM8 -f ..\loader\Huawei_MSM8212.mbn -x rawprogram0.xml

fh_loader.exe --port=\\.\COM8 --reset --noprompt --zlpawarehost=1
```

If `emmcdl` asks for the loader in a separate parameter, use:

```powershell
emmcdl.exe -p COM8 -f ..\loader\Huawei_MSM8212.mbn -x rawprogram0.xml
```

## Verification

After reset the tablet boots into Android (~30–45 s). Then:

```bash
adb reboot bootloader
fastboot oem get-bootinfo     # expected: Bootloader Lock State: UNLOCKED
```

> Use an **old fastboot** (platform-tools ~r21). Modern fastboot 37.x hangs on `flash` on this device because it tries to read `super`.

If `get-bootinfo` still reports `LOCKED`, repeat flashing `combo4` via EDL.

## What exactly was changed

### SBL1 (`SBL1.IMG`, Thumb-2)

Stock SBL1 verifies the RSA signature of loaded images (`rsa_cipher.c`, `rsa_public_block error`, check function `0x35364`). Three verification calls are forced to unconditional success:

| Offset | Before | After | Target |
|---|---|---|---|
| `0x3798` | `08 b1` (`cbz r0, #0x379e`) | `16 e0` (`b #0x37c8`) | success branch `r4=1` |
| `0x899c` | `30 b1` (`cbz r0, #0x89ac`) | `1c e0` (`b #0x89d8`) | success branch `r4=1` |
| `0x35820` | `08 b1` (`cbz r0, #0x35826`) | `15 e0` (`b #0x3584e`) | success branch `r4=1` |

After this SBL1 loads an unsigned patched `aboot`. `rpm`, `tz`, `sdi` stay stock.

### ABOOT (`ABOOT.IMG`, ARM)

1. The `oem unlock` handler — key check at `0x180d8`, call at `0x182ec`, result at `0x182f0`:
   - `0x182f0: subs r4, r0, #0` -> `movs r4, #0` (bytes `00 40 50 e2` -> `00 40 b0 e3`).
   - Any `fastboot oem unlock <key>` goes to the success branch.
2. Lock state is read from SMEM (id `0x87`) at `0x17c48`; byte `[struct+0]`: `0=LOCKED`, `1=UNLOCKED`, `2=RELOCKED`. At `0x17d28` the write is replaced with a forced value:
   - `0x17d28: ldr r0, [pc, #0x38]` -> `mov r3, #1` (`01 30 a0 e3`)
   - `0x17d2c: ldrb r1, [r4, #4]` -> `strb r3, [r4]` (`00 30 c4 e5`)
   - `0x17d30: ldrb r2, [r4, #5]` -> `mov r0, #0` (`00 00 a0 e3`)
   - `0x17d34: bl #0x1caa4` -> `nop` (`00 00 a0 e1`)

After these patches `get-bootinfo` reports `UNLOCKED` and fastboot allows `flash`.

## Notes

- Stock `ABOOT` contains a signature in its tail (`HUAWEI! (` + hash). Without the `SBL1` patch the modified `ABOOT` is rejected (black screen).
- Stock `ABOOT` also contains `Secureboot error: boot.img verify failed ...` checks and `sb_get_lock_smem_info`; the secure boot chain was in `SBL1` + `ABOOT`.
- After unlocking, `boot`, `system`, `recovery` can be flashed via fastboot; see [FLASH.md](FLASH.md).
