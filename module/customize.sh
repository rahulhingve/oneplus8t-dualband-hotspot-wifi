#!/system/bin/sh
# KernelSU customize.sh installer hook

SKIPUNZIP=0

DEVICE="$(getprop ro.product.device)"
ui_print "- Target device detected: ${DEVICE:-unknown}"
if [ "$DEVICE" != "kebab" ] && [ "$DEVICE" != "OnePlus8T" ]; then
  ui_print "! Warning: Intended for OnePlus 8T (kebab); proceeding anyway."
fi

SDK="$(getprop ro.build.version.sdk)"
ui_print "- Android SDK: ${SDK:-unknown} ($(getprop ro.build.version.release))"

set_perm_recursive "$MODPATH/system" 0 0 0755 0644 u:object_r:system_file:s0
set_perm_recursive "$MODPATH/webroot" 0 0 0755 0644
set_perm "$MODPATH/bin/hsctl" 0 0 0755
set_perm "$MODPATH/service.sh" 0 0 0755
set_perm "$MODPATH/action.sh" 0 0 0755
set_perm "$MODPATH/uninstall.sh" 0 0 0755
[ -f "$MODPATH/sepolicy.rule" ] && set_perm "$MODPATH/sepolicy.rule" 0 0 0644

if [ ! -f /data/adb/dualband_hotspot.conf ]; then
  cat > /data/adb/dualband_hotspot.conf << 'EOF'
mode=split
ssid_2g=
ssid_5g=
keep_5g=1
portal_en=1
notify_en=1
auto_hotspot=1
portal_pin=
EOF
  chmod 0600 /data/adb/dualband_hotspot.conf
  ui_print "- Created default config (/data/adb/dualband_hotspot.conf): mode=split, auto_hotspot=1, portal_en=1"
else
  chmod 0600 /data/adb/dualband_hotspot.conf
  ui_print "- Preserved existing /data/adb/dualband_hotspot.conf"
fi

ui_print "- Added SELinux rules (bridge ioctl 0x89a0-0x89a3 + hostapd ctrl sendto)"
if [ -d /data/adb/metamodule ]; then
  ui_print "- KernelSU metamodule detected; /product/overlay/WifiDualBandKebab.apk will mount at boot."
else
  ui_print "- No KSU metamodule detected; service.sh root fallback will apply configs at boot."
fi

ui_print "- Installed OnePlus 8T Pocket Router (v3.2)"
ui_print "- Includes: auto-hotspot on boot, off-mode-charge autoboot toggle, LAN Portal, Tapo C210 VLC/mpv!"
ui_print "- Reboot to activate updated binaries + auto-hotspot boot service."
