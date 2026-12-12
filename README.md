# OnePlus 8T Pocket Router & Dual-Band Hotspot (`kebab`) — KernelSU Module + Source

Enables true **Dual-Band Concurrent Bridged Wi-Fi Hotspot (`2.4 GHz + 5 GHz`)** on **OnePlus 8T (`kebab`)** running **Lunaris AOSP (Android 16 / SDK 36)** via KernelSU — plus a **zero-bloat LAN Router Portal** (`http://192.168.1.1` / `http://192.168.43.1` / `http://router.lan`), **Android status-bar URL notifications**, and **auto-detected zero-load Tapo C210 RTSP CCTV controls**.

> [!NOTE]
> Latest release: **`v3.0`** — turns your OnePlus 8T hotspot into a manageable mini-router accessible from any connected Wi-Fi device (`192.168.1.1`, `192.168.43.1`, `router.lan`, or Android gateway IP), fixes the Dual Split vs Same SSID UX confusion, adds optional LAN Admin PIN protection, posts active portal URLs & camera IP in Android notifications, and auto-detects Tapo C210 / 2.4 GHz RTSP cameras (`:554`) with browser-local (`localStorage`) credential storage and 0% phone video load.

---

## Features (`v3.0`)

### 1. Dual-Band Bridged SoftAP & Anti-Drop
- **Concurrent Dual-Band Bridged SoftAP (`ap_br_wlan2`)**: Runs `wlan2` (2.4 GHz) and `wlan3` (5 GHz, up to 80 MHz Wi-Fi 6 / `802.11ax`) bridged simultaneously so both 2.4 GHz smart home / CCTV cameras and 5 GHz phones/laptops share internet cleanly.
- **Fixes 5 GHz Auto-Shutdown (Anti-Drop)**:
  - Overrides `config_wifiFrameworkSoftApShutDownIdleInstanceInBridgedModeTimeoutMillisecond` (`300000` -> `2147483647` ms) and `config_wifiFrameworkSoftApDisableBridgedModeShutdownIdleInstanceWhenCharging=true`.
  - Sets `config_wifiSoftapAutoAppendLowerBandsToBandConfigurationEnabled=false` so `5 GHz Only` stays strictly 5 GHz.
- **Separate 2.4 GHz & 5 GHz SSIDs (`split` mode)**:
  - Uses [`src/hsctl.c`](src/hsctl.c) (`inotify` + `hostapd` UNIX control sockets) to apply independent SSIDs + synced WPA2/WPA3 credentials per band (`Dual-Band` with `Separate SSIDs` toggle, `Dual-Band Unified`, `5 GHz Only`, or `2.4 GHz Only`).
  - **Tip for IoT / Tapo Cameras**: Leave `2.4 GHz SSID` blank to keep your Android Hotspot base name on 2.4 GHz so cameras stay connected without re-pairing, while running a custom name like `-5G` or `5` on 5 GHz.

### 2. LAN Router Web Portal (`192.168.1.1` / `192.168.43.1` / `router.lan`)
- **Zero-dependency embedded HTTP + DNS responder inside `hsctl`** (~98 KB static ARM64 binary, `ppoll` event loop = 0% idle CPU when inactive).
- **Works even when Android randomizes `ap_br_wlan2` (`10.x.x.x`)**:
  - Redirects `-i ap_br_wlan2` only via `iptables -t nat KDB_PORTAL` so connected Wi-Fi devices can manage the hotspot at:
    - **`http://192.168.43.1`**
    - **`http://192.168.1.1`** *(enabled automatically whenever upstream doesn't route `192.168.1.0/24`)*
    - **`http://router.lan`** / **`http://hotspot.lan`** *(kernel `xt_string` selective UDP `:53` redirect to `hsctl` mini-DNS `8053`; all other DNS queries go directly to `dnsmasq` untouched)*
    - **`http://<gateway_ip>`** *(e.g. `http://10.x.x.x`)*
- **Strict LAN Isolation**: Portal sockets verify incoming connections belong only to `127.0.0.1` or `ap_br_wlan2`'s current subnet — never exposed on mobile data (`rmnet`) or upstream Wi-Fi (`wlan0`), and never hijacks OS captive-portal probes (`/generate_204`).
- **Optional Admin PIN Lock**: Set a Portal PIN in WebUI / Router Portal (`/data/adb/dualband_hotspot.conf`, mode `0600`) to require cookie-authenticated login (`HttpOnly` session + brute-force cooldown) before viewing clients or modifying Wi-Fi settings over LAN.
- **Native Android Notification**: Automatically posts a multi-line notification (`UID 2000` `com.android.shell`) when hotspot starts showing active Portal URLs, band SSIDs, and detected Tapo C210 IP.

### 3. Tapo C210 CCTV Auto-Discovery & Zero-Load Streaming
- **Automatic IP Discovery**: Cross-references live 2.4 GHz `wlan2` & 5 GHz `wlan3` stations from `hostapd` (`STA-FIRST` / `STA-NEXT`) with `/proc/net/arp` & `dumpsys tethering`, identifies TP-Link/Tapo MAC OUIs, and runs a fast (~180 ms max) concurrent non-blocking TCP `:554` RTSP check so the camera's IP is detected automatically on every random Android hotspot subnet.
- **One-Time Privacy-Safe Credentials**: Save your Tapo Camera Account Username & Password **only in your browser's `localStorage`** (with URL encoding for special characters — never hardcoded, stored in repo configs, or uploaded).
- **True 0% Phone CPU Video Streaming**: Generates direct-to-camera links (`/stream1` 2K `2304x1296` & `/stream2` SD) with 1-tap **`Open in VLC` (`vlc://`)**, **`Copy RTSP URL`**, and **`Download .m3u Playlist`** (switches 2K Main & SD Sub in VLC/IINA/PotPlayer) — all video traffic streams directly across the L2 bridge without touching user-space phone CPU.

---

## Repository Structure

```text
oneplus8t-dualband-hotspot-wifi/
├── README.md
├── LICENSE
├── ksu_lunaris_dualband_hotspot.zip               # Prebuilt flashable KernelSU zip (v3.0)
├── overlay-src/
│   ├── AndroidManifest.xml                        # RRO targeting com.android.wifi.resources (SDK 36)
│   └── res/values/config.xml                      # Dual-band, anti-drop, non-DFS channels & no-append flags
├── src/
│   └── hsctl.c                                    # Static ARM64 router daemon (hostapd + HTTP + DNS + RTSP probe)
├── scripts/
│   ├── apk_v2_sign.py                             # 4KB ZIP aligner + pure-Python APK v2/v3 signer
│   └── build.sh                                   # Rebuilds hsctl binary & KernelSU module zip
└── module/
    ├── META-INF/com/google/android/{update-binary,updater-script}
    ├── bin/hsctl                                  # Prebuilt static aarch64 binary
    ├── system/product/overlay/WifiDualBandKebab.apk
    ├── webroot/index.html                         # Unified KernelSU WebUI + LAN Router Portal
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
   - Your phone will post a **Dual-Band Hotspot Router** notification listing active portal URLs + detected Tapo camera IP.
   - Manage from **any connected device** at `http://192.168.43.1`, `http://192.168.1.1` *(on mobile data)*, `http://router.lan`, or from **KernelSU Manager -> WebUI**.
   - In the **Tapo C210 CCTV** card, enter your Tapo Camera Account ID & Password once to save in that browser (`localStorage`), then use **Open in VLC**, **Copy RTSP URL**, or **Download .m3u Playlist**.

### CLI Reference (`hsctl`)

```sh
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl status [--scan]
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl apply [--restart]
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl set-hex <split|dual|5g|2g> <1|0> "<hex_2g>" "<hex_5g>" [--restart]
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl portal-set <portal_en:1|0> <notify_en:1|0> <keep|set|clear> "<pin_hex>"
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl notify
/data/adb/modules/lunaris_dualband_hotspot/bin/hsctl daemon --bg [--replace]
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
