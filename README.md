# OnePlus 8T Dual-Band Hotspot (`kebab`) — KernelSU Module + Source

Enables true **Dual-Band Concurrent Bridged Wi-Fi Hotspot (`2.4 GHz + 5 GHz`)** on **OnePlus 8T (`kebab`)** running **Lunaris AOSP (Android 16 / SDK 36)** via KernelSU — now with **5 GHz anti-drop protection**, **independent 2.4 GHz & 5 GHz SSIDs**, **per-band mode switching**, and a native **KernelSU WebUI**.

> [!NOTE]
> Latest release: **`v2.0`** — fixes 5 GHz automatic 5-minute idle shutdown, adds separate 2.4 GHz / 5 GHz SSIDs (`<Hotspot>-5G` or custom names), adds 4-mode band control (`Dual Split` / `Dual Same` / `5 GHz Only` / `2.4 GHz Only`), and ships an offline KernelSU WebUI dashboard.

---

## Features (`v2.0`)

- **Concurrent Dual-Band Bridged SoftAP (`ap_br_wlan2`)**: Runs `wlan2` (2.4 GHz) and `wlan3` (5 GHz, up to 80 MHz Wi-Fi 6 / `802.11ax`) bridged simultaneously so both 2.4 GHz and 5 GHz devices share internet seamlessly.
- **Fixes 5 GHz Auto-Shutdown (Anti-Drop)**:
  - Overrides `config_wifiFrameworkSoftApShutDownIdleInstanceInBridgedModeTimeoutMillisecond` from `300000` (5 min) to `2147483647` (~24.85 days) and sets `config_wifiFrameworkSoftApDisableBridgedModeShutdownIdleInstanceWhenCharging=true` (setting timeout to `0` in AOSP `SoftApManager` schedules immediate `0ms` shutdown; `2147483647` safely prevents idle teardown).
  - Sets `config_wifiSoftapAutoAppendLowerBandsToBandConfigurationEnabled=false` so selecting `5 GHz Only` stays strict 5 GHz (`hw_mode=a`) instead of silently falling back to 2.4 GHz.
  - Fixes `cmd wifi reload-resources` ordering in `service.sh` so runtime `force-overlay-config-value` overrides are never wiped after boot.
- **Separate 2.4 GHz & 5 GHz SSIDs (`split` mode)**:
  - AOSP `IHostapd` + `SoftApConfiguration` only supports a single hotspot SSID. To overcome that limitation cleanly without patching ROM APKs, [`src/hsctl.c`](src/hsctl.c) compiles into a tiny (~32 KB) static ARM64 binary using an `inotify` watcher (`hsctl daemon`) on `/data/vendor/wifi/hostapd/ctrl` (0% idle CPU) to update per-BSS SSID + WPA2/WPA3 PMK (`SET ssid`, `SET wpa_passphrase` / `SET sae_password`, `RELOAD_WPA_PSK`, `RELOAD_BSS`) on the live `hostapd` sockets while keeping both radios bridged under `ap_br_wlan2`.
  - Actual band detection reads `freq=` from `hostapd` `STATUS` (`>= 4900 MHz` = 5 GHz, `2400..2500 MHz` = 2.4 GHz) rather than hardcoding interface names.
  - Both SSIDs share your Android Hotspot password and WPA2/WPA3 security automatically (nothing sensitive is stored in module configs).
- **4 Band Modes (No Reboot Needed)**:
  - **Dual · Split SSID** (`split`, default): 2.4 GHz (`<Hotspot Name>` or custom) + 5 GHz (`<Hotspot Name>-5G` or custom) concurrently.
  - **Dual · Same SSID** (`dual`): 2.4 GHz + 5 GHz concurrently with your unified Android Hotspot name.
  - **5 GHz Only** (`5g`): Forces dedicated single-band 5 GHz SoftAP (`cmd wifi force-softap-band enabled 5`).
  - **2.4 GHz Only** (`2g`): Forces dedicated single-band 2.4 GHz SoftAP (`cmd wifi force-softap-band enabled 2`).
- **Offline KernelSU WebUI (`module/webroot/index.html`)**:
  - Open **WebUI** on the module card in KernelSU Manager to inspect live channel, frequency, bandwidth (20/40/80 MHz), active SSID, and connected clients per radio, switch band modes, customize 2.4 GHz / 5 GHz SSIDs (UTF-8 <= 32 bytes), and toggle 5 GHz Anti-Drop.
- **SELinux `Enforcing` Clean**:
  - Scoped `allowxperm` bridge ioctl rules (`0x89a0–0x89a3`) for `android.hardware.wifi-service` plus `allow hal_wifi_hostapd_default ksu unix_dgram_socket sendto` for `hsctl` control socket replies. Zero permissive hacks.

---

## Why 5 GHz Dropped in `v1.3` (Root Cause)

Live `dumpsys wifi`, `cmd wifi get-overlay-config-values`, and AOSP `service-wifi.jar` inspection on Lunaris AOSP 3.12 showed why `wlan3` (5 GHz) would turn off while `wlan2` (2.4 GHz) stayed on:

1. `SoftApManager` runs `CMD_SHUTDOWN_BRIDGED_MODE_INSTANCE_TIMEOUT` after `config_wifiFrameworkSoftApShutDownIdleInstanceInBridgedModeTimeoutMillisecond` (`300000 ms` = **5 minutes**) on the highest-frequency bridged interface (`wlan3`) whenever 0 clients are associated on 5 GHz. Once torn down via `removeIfaceInstanceFromBridgedApIface`, 5 GHz stays `DISABLED` until Hotspot is restarted.
2. Calling `cmd wifi reload-resources` **after** `cmd wifi force-overlay-config-value` cleared runtime overrides in `WifiResourceCache`.
3. `config_wifiSoftapAutoAppendLowerBandsToBandConfigurationEnabled=true` caused Android to append `BAND_2GHZ` whenever `BAND_5GHZ` was chosen.

---

## Repository Structure

```text
oneplus8t-dualband-hotspot-wifi/
├── README.md
├── LICENSE
├── ksu_lunaris_dualband_hotspot.zip               # Prebuilt flashable KernelSU zip (v2.0)
├── overlay-src/
│   ├── AndroidManifest.xml                        # RRO targeting com.android.wifi.resources (SDK 36)
│   └── res/values/config.xml                      # Dual-band, anti-drop, non-DFS channels & no-append flags
├── src/
│   └── hsctl.c                                    # Static ARM64 freestanding hostapd ctrl + inotify watcher
├── scripts/
│   ├── apk_v2_sign.py                             # 4KB ZIP aligner + pure-Python APK v2/v3 signer
│   └── build.sh                                   # Rebuilds RRO APK, hsctl binary, and KernelSU module zip
└── module/
    ├── META-INF/com/google/android/{update-binary,updater-script}
    ├── bin/hsctl                                  # Prebuilt static aarch64 binary
    ├── system/product/overlay/WifiDualBandKebab.apk
    ├── webroot/index.html                         # Offline KernelSU WebUI dashboard
    ├── module.prop
    ├── sepolicy.rule
    ├── customize.sh
    ├── service.sh
    ├── action.sh
    └── uninstall.sh
```

---

## Installation & Usage

1. Download [`ksu_lunaris_dualband_hotspot.zip`](ksu_lunaris_dualband_hotspot.zip) (or from **Releases**).
2. Flash in **KernelSU Manager -> Modules -> Install from storage**.
3. **Reboot** once so `sepolicy.rule` and boot services initialize cleanly.
4. Turn on **Hotspot** as usual:
   - By default (`mode=split`, `keep_5g=1`), 2.4 GHz broadcasts your Android Hotspot name and 5 GHz broadcasts `<Hotspot Name>-5G`.
5. To customize names or switch between **Split SSID / Unified SSID / 5 GHz Only / 2.4 GHz Only**, tap **Open / WebUI** on the module card in KernelSU Manager (or edit `/data/adb/dualband_hotspot.conf` and run `action.sh`).

### CLI Reference (`hsctl`)

```sh
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl status
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl apply [--restart]
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl set-hex <split|dual|5g|2g> <1|0> "<hex_2g>" "<hex_5g>" [--restart]
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl cmd /data/vendor/wifi/hostapd/ctrl/wlan3 STATUS
```

---

## Building from Source

```bash
AAPT2=/path/to/aapt2 \
FRAMEWORK_RES=/path/to/framework-res.apk \
BUILD_HSCTL=1 CLANG=/path/to/clang \
./scripts/build.sh
```

Without `AAPT2`/`FRAMEWORK_RES`/`CLANG`, `./scripts/build.sh` validates scripts and repackages `ksu_lunaris_dualband_hotspot.zip` using the checked-in `WifiDualBandKebab.apk` and `bin/hsctl`.
