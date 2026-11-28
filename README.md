# OnePlus 8T Dual-Band Bridged Hotspot (Lunaris AOSP / KernelSU)

[![Android](https://img.shields.io/badge/Android-16%20(SDK%2036)-3DDC84?logo=android&logoColor=white)](https://android.com)
[![Device](https://img.shields.io/badge/Device-OnePlus%208T%20(kebab)-EB0028?logo=oneplus&logoColor=white)](https://oneplus.com)
[![KernelSU](https://img.shields.io/badge/Root-KernelSU%20%2F%20Magisk-critical)](https://github.com/tiann/KernelSU)
[![SELinux](https://img.shields.io/badge/SELinux-Enforcing-brightgreen)](#selinux-bridge-ioctl-fix-sepolicyrule)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Systemless **KernelSU / Magisk module** (with full RRO source and reproducible pure-Python build/signing tooling) that enables **concurrent 2.4 GHz + 5 GHz Dual-Band Bridged SoftAP (`ap_br_wlan2`)** on **OnePlus 8T (`kebab`)** running **Lunaris AOSP (Android 16)** — without needing to rebuild or reflash the ROM.

---

> [!NOTE]
> ### Tested Environment
> - **Device:** OnePlus 8T (`kebab` / `OnePlus8T`, SM8250 / QCA6390 `qcacld-3.0`)
> - **ROM:** Lunaris AOSP 3.12 (`Android 16`, SDK `36`, `BP4A.251205.006`)
> - **Kernel:** `4.19.325` with built-in KernelSU
> - **Wi-Fi HAL:** `android.hardware.wifi-service` AIDL + `hostapd` AIDL (`IfaceConcurrencyType.AP_BRIDGED` exposed, `CONFIG_BRIDGE=y`)

---

## Root Cause Analysis (Why Dual-Band Was Blocked)

Although the OnePlus 8T hardware (`QCA6390` `qcacld-3.0` DBS) and AIDL Wi-Fi HAL already expose `{maxIfaces=2 STA, maxIfaces=1 AP_BRIDGED}`, Dual-Band Bridged SoftAP failed on Lunaris AOSP 16 due to **four stacked issues**:

1. **Vendor Wi-Fi Resource Overlays Disabled Bridged AP:**
   `/vendor/overlay/{WifiResCommon,WifiResTarget,OPlusWifiResCommon}.apk` (priorities `8`–`10`) leave `config_wifiBridgedSoftApSupported=false`, override `config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported=false`, set `config_wifiSoftapAcsIncludeDfs=true`, and clear `config_wifiSoftap2gChannelList` / `config_wifiSoftap5gChannelList`.
2. **SELinux Blocked Wi-Fi HAL from Creating `ap_br_wlan2` (`Permission denied`):**
   Enabling bridged mode caused hotspot startup to turn itself off after ~1–2 seconds with:
   ```text
   android.hardware.wifi-service: Could not add bridge ap_br_wlan2 (Permission denied)
   avc: denied { ioctl } ... ioctlcmd=0x89a0 scontext=u:r:hal_wifi_default:s0 tcontext=u:r:hal_wifi_default:s0 tclass=udp_socket
   ```
   `hal_wifi_default` already has `CAP_NET_ADMIN`, and the kernel already has `CONFIG_BRIDGE=y`, but the SELinux extended-permission allowlist lacked Linux bridge socket ioctls `0x89a0`–`0x89a3` (`SIOCBRADDBR`, `SIOCBRDELBR`, `SIOCBRADDIF`, `SIOCBRDELIF`).
3. **KernelSU `sepolicy.c` Existing-Node Quirk:**
   `allowxperm hal_wifi_default hal_wifi_default udp_socket ioctl ...` is silently skipped in KernelSU `sepolicy.c` (`if (datum->u.xperms == NULL)`) whenever a `driver=0x89` xperm node already exists for `(hal_wifi_default, hal_wifi_default)`. Scoping the rule via the `hal_wifi_server` attribute (`allowxperm hal_wifi_server hal_wifi_default udp_socket ioctl 0x89a0-0x89a3` and vice versa) inserts the rule cleanly while keeping SELinux **strictly `Enforcing`**.
4. **Legacy `<Band>1</Band>` Config & Android 16 Settings UI Trap + Metamodule-less KernelSU:**
   - Android 16 `WifiHotspotRepository.updateSpeedType()` shows `"2.4 and 5 GHz"` as already checked even when `/data/misc/apexdata/com.android.wifi/WifiConfigStoreSoftAp.xml` still holds `<Band>1</Band>` (2.4 GHz), hiding the `2.4 GHz`/`5 GHz` selectors and ignoring taps as `"no changed"`. Setting `config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset=true` upgrades single-band `{1}` tethered configs to `[1, 3]` (`2.4 + 5 GHz` bridged) at startup (`ApConfigUtil.upgradeTo2g5gBridgedIfAvailableBandsAreSubset`).
   - Modern KernelSU without a `metamodule` (`meta-overlayfs`) does not mount `system/product/overlay/*.apk`; additionally, redirecting `cmd` stdout/stderr directly to a `/data/adb/.../status.log` file descriptor triggers `avc: denied { append }` in `system_server` (`Failed transaction 2147483646`). `service.sh` passes `</dev/null` cleanly and refreshes `WifiService` capabilities automatically.

---

## Architecture & Overrides

```text
Hotspot Start
  ├── SELinux (sepolicy.rule) ──► Allows hal_wifi_server <-> hal_wifi_default ioctls 0x89a0-0x89a3 (Enforcing)
  ├── Static RRO (with metamodule) ──► /product/overlay/WifiDualBandKebab.apk (priority 99, SDK 36)
  └── KernelSU Fallback (service.sh, no metamodule needed)
        ├── cmd overlay fabricate + enable (com.android.wifi.resources / WifiCustomization)
        ├── cmd wifi force-overlay-config-value + reload-resources
        └── One-shot Wi-Fi cycle at boot if SoftApCapability lacked wifi_softap_bridged_ap_supported
              └── Result: ap_br_wlan2 bridge = wlan2 (2.4 GHz Ch 1-11) + wlan3 (5 GHz non-DFS, 80 MHz Wi-Fi 6)
```

### Resource Overrides (`com.android.wifi.resources` / `WifiCustomization`)

| Resource Key | Type | Value | Purpose |
| :--- | :--- | :--- | :--- |
| `config_wifiBridgedSoftApSupported` | `bool` | `true` | Enables dual-band bridged SoftAP |
| `config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported` | `bool` | `true` | Upgrades dual-band mask configs to bridged AP |
| `config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset` | `bool` | `true` | Auto-upgrades legacy `2.4 GHz` tethered configs to `2.4 + 5 GHz` bridged |
| `config_wifiStaWithBridgedSoftApConcurrencySupported` | `bool` | `true` | Enables Wi-Fi STA + Bridged AP concurrency |
| `config_wifiSoftapAcsIncludeDfs` | `bool` | `false` | Avoids DFS CAC delays/failures on 5 GHz SoftAP |
| `config_wifiSoftap2gChannelList` | `string` | `"1-11"` | Restores 2.4 GHz SoftAP ACS channels |
| `config_wifiSoftap5gChannelList` | `string` | `"36,40,44,48,149,153,157,161,165"` | Non-DFS UNII-1 + UNII-3 5 GHz SoftAP channels |

---

## Repository Structure

```text
.
├── README.md
├── LICENSE
├── ksu_lunaris_dualband_hotspot.zip         # Prebuilt flashable KernelSU / Magisk module (v1.3)
├── module/                                  # KernelSU module files (zip root contents)
│   ├── META-INF/com/google/android/
│   │   ├── update-binary
│   │   └── updater-script
│   ├── action.sh                            # KernelSU Action button status/repair check
│   ├── customize.sh                         # Installer permissions & device check
│   ├── module.prop
│   ├── sepolicy.rule                        # Tight hal_wifi_server <-> hal_wifi_default 0x89a0-0x89a3 rule
│   ├── service.sh                           # SELinux-safe root boot setup + capability refresh
│   ├── system/product/overlay/
│   │   └── WifiDualBandKebab.apk            # Static RRO (4KB-aligned resources.arsc, v2+v3 signed)
│   └── uninstall.sh                         # Cleanly resets fabricated/forced configs
├── overlay-src/                             # RRO source XMLs
│   ├── AndroidManifest.xml
│   └── res/values/config.xml
└── scripts/                                 # Reproducible build & signing scripts
    ├── apk_v2_sign.py                       # Pure-Python 4KB zip-align + APK Signature Scheme v2/v3 signer
    └── build.sh                             # Rebuilds RRO APK + packages ksu_lunaris_dualband_hotspot.zip
```

---

## Installation

### Option 1: Flash Prebuilt Module (Recommended)
1. Download [`ksu_lunaris_dualband_hotspot.zip`](ksu_lunaris_dualband_hotspot.zip) (or from **Releases**).
2. Open **KernelSU** (or Magisk/APatch) -> **Modules** -> **Install** -> select `ksu_lunaris_dualband_hotspot.zip`.
3. **Reboot** the device so `sepolicy.rule` and boot services load cleanly.
4. *(Optional)* Tap the **Action (▶)** button on the module card in KernelSU Manager to confirm `RESULT: DUAL-BAND (2.4 + 5 GHz) READY!`.

### Option 2: Verify via ADB (`su`)
```sh
adb shell su -c "cmd wifi get-softap-supported-features"
# Should include:
#   wifi_softap_bridged_ap_supported
#   wifi_softap_bridged_ap_with_sta_supported
```
When dual-band bridged AP is active, `ip -br link show` shows `ap_br_wlan2`, `wlan2` (2.4 GHz), and `wlan3` (5 GHz, 80 MHz).

---

## Building from Source

Requires: `python3`, `python3-cryptography`, `zip`, `aapt2`, and the target ROM's `framework-res.apk` (pulled via `adb pull /system/framework/framework-res.apk`).

```sh
AAPT2=/path/to/aapt2 FRAMEWORK_RES=/path/to/framework-res.apk ./scripts/build.sh
```

`scripts/build.sh` compiles `overlay-src/`, page-aligns `resources.arsc` (`4096` bytes) and signs `WifiDualBandKebab.apk` with **APK Signature Scheme v2 (`0x7109871a`) + v3 (`0xf05368c0`)** using `scripts/apk_v2_sign.py` (no Java/JDK/apksigner required), syntax-checks all shell scripts, and outputs `ksu_lunaris_dualband_hotspot.zip`.

---

## Uninstallation

Remove the module from **KernelSU Manager** and reboot. `uninstall.sh` disables fabricated `kebab_*` overlays, resets forced `cmd wifi force-overlay-config-value` overrides, and calls `cmd wifi reload-resources`.
