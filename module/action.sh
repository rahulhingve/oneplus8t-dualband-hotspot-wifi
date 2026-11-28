#!/system/bin/sh
# KernelSU Action button script: checks status, applies fallback if missing, prints result.

MODDIR="${0%/*}"

echo "=== OnePlus 8T Dual-Band Hotspot Status (v1.3) ==="
echo "Mounted static APK: $([ -f /product/overlay/WifiDualBandKebab.apk ] && echo YES || echo NO)"

FEATURES="$(cmd wifi get-softap-supported-features </dev/null 2>&1)"
if ! echo "$FEATURES" | grep -q "wifi_softap_bridged_ap_supported"; then
  echo ""
  echo "Dual-band feature not active yet — running setup..."
  if [ -x "$MODDIR/service.sh" ]; then
    sh "$MODDIR/service.sh"
  fi
  FEATURES="$(cmd wifi get-softap-supported-features </dev/null 2>&1)"
fi

echo ""
echo "--- Overlay Manager ---"
cmd overlay list com.android.wifi.resources </dev/null 2>&1 | grep -E "dualband|kebab_" || echo "(no custom overlay active)"

echo ""
echo "--- SoftAP Supported Features ---"
echo "$FEATURES"

echo ""
if echo "$FEATURES" | grep -q "wifi_softap_bridged_ap_supported"; then
  echo "RESULT: DUAL-BAND (2.4 + 5 GHz) READY!"
else
  echo "RESULT: NOT ACTIVE YET — check log below."
fi

echo ""
echo "--- Recent Module Log ---"
tail -n 12 "$MODDIR/status.log" 2>/dev/null || echo "(no log)"

# Keep output visible briefly if manager auto-closes on exit
sleep 4
