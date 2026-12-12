#!/system/bin/sh
# KernelSU Action script: ensures watcher + anti-drop + split SSIDs are active,
# prints live 2.4 GHz & 5 GHz status, and keeps summary visible briefly.

MODDIR="${0%/*}"
HSCTL="$MODDIR/bin/hsctl"

echo "=== OnePlus 8T Pocket Router (v3.2) ==="
echo "Mounted static RRO: $([ -f /product/overlay/WifiDualBandKebab.apk ] && echo YES || echo NO)"

if [ -x "$HSCTL" ]; then
  "$HSCTL" apply </dev/null >/dev/null 2>&1 || true
  "$HSCTL" daemon --bg </dev/null >/dev/null 2>&1 || true
  "$HSCTL" notify </dev/null >/dev/null 2>&1 || true
else
  sh "$MODDIR/service.sh"
fi

FEATURES="$(cmd wifi get-softap-supported-features </dev/null 2>&1)"
echo ""
echo "--- SoftAP Features ---"
echo "$FEATURES"

if [ -x "$HSCTL" ]; then
  echo ""
  echo "--- Live Hotspot Status ---"
  JSON="$("$HSCTL" status </dev/null 2>&1)"
  echo "$JSON"
  echo ""
  for iface in wlan2 wlan3; do
    if [ -S "/data/vendor/wifi/hostapd/ctrl/$iface" ]; then
      echo "[$iface]"
      "$HSCTL" cmd "/data/vendor/wifi/hostapd/ctrl/$iface" STATUS </dev/null 2>&1 \
        | grep -E "^(state|freq|channel|ssid\[0\]|num_sta\[0\]|he_oper_chwidth)=" || true
    fi
  done
fi

echo ""
echo "Tip: Manage from any connected device at http://192.168.1.1 , http://192.168.43.1 , or http://router.lan (or KernelSU WebUI)."
sleep 4
