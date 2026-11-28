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
set_perm "$MODPATH/service.sh" 0 0 0755
set_perm "$MODPATH/action.sh" 0 0 0755
set_perm "$MODPATH/uninstall.sh" 0 0 0755
[ -f "$MODPATH/sepolicy.rule" ] && set_perm "$MODPATH/sepolicy.rule" 0 0 0644

ui_print "- Added SELinux bridge ioctl rule (sepolicy.rule: 0x89a0-0x89a3)"
if [ -d /data/adb/metamodule ]; then
  ui_print "- KernelSU metamodule detected; /product/overlay/WifiDualBandKebab.apk will mount at boot."
else
  ui_print "- No KSU metamodule detected; service.sh root fallback will apply configs at boot."
fi

ui_print "- Installed Dual-Band Bridged Hotspot module (v1.3)"
ui_print "- Reboot to activate SELinux bridge rule + Dual-Band (2.4 + 5 GHz) Hotspot!"
