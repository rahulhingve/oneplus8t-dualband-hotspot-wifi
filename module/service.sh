#!/system/bin/sh
# Runs as root after boot starts.
# 1. Verifies static RRO took effect (or applies root cmd overlay fallback cleanly).
# 2. NEVER calls `cmd wifi reload-resources` AFTER `cmd wifi force-overlay-config-value`
#    (reload-resources wipes force-overlay runtime overrides in WifiResourceCache).
# 3. Applies saved per-band mode & 5 GHz anti-drop settings, then launches hsctl daemon.

MODDIR="${0%/*}"
LOGFILE="$MODDIR/status.log"
LOCKDIR="/dev/.kdb_wifi_svc.lock"
HSCTL="$MODDIR/bin/hsctl"
CFG_FILE="/data/adb/dualband_hotspot.conf"
OV_PKG="com.android.wifi.resources.overlay.kebab.dualband"

if ! mkdir "$LOCKDIR" 2>/dev/null; then
  exit 0
fi
trap 'rmdir "$LOCKDIR" 2>/dev/null' EXIT

log() {
  echo "[service] $(date '+%F %T') $*" >> "$LOGFILE"
}

run_cmd() {
  OUT="$("$@" </dev/null 2>&1)"
  RC=$?
  [ -n "$OUT" ] && log "$1: $(echo "$OUT" | tr '\n' ' ')"
  return $RC
}

wait_boot_and_wifi() {
  i=0
  while [ "$i" -lt 90 ]; do
    if [ "$(getprop sys.boot_completed)" = "1" ] && cmd wifi status </dev/null >/dev/null 2>&1; then
      return 0
    fi
    sleep 2
    i=$((i + 1))
  done
  return 1
}

has_bridged_feature() {
  cmd wifi get-softap-supported-features </dev/null 2>&1 | grep -q "wifi_softap_bridged_ap_supported"
}

fabricate_one() {
  name="$1"
  res="$2"
  tid="$3"
  tname="$4"
  val="$5"
  OUT="$(cmd overlay fabricate --target-name WifiCustomization --target com.android.wifi.resources --name "$name" "com.android.wifi.resources:$res" "$tid" "$val" </dev/null 2>&1)"
  if [ $? -ne 0 ]; then
    OUT="$(cmd overlay fabricate --target-name WifiCustomization --target com.android.wifi.resources --name "$name" "com.android.wifi.resources:$res" "$tname" "$val" </dev/null 2>&1)"
  fi
  [ -n "$OUT" ] && log "fabricate($name): $OUT"
}

apply_runtime_fallback() {
  log "Applying root runtime overlay + wifi resource fallback..."

  EXISTING_OV="$(cmd overlay list com.android.wifi.resources </dev/null 2>&1)"
  echo "$EXISTING_OV" | grep -q "kebab_bridged_ap" || fabricate_one kebab_bridged_ap "bool/config_wifiBridgedSoftApSupported" 0x12 boolean 1
  echo "$EXISTING_OV" | grep -q "kebab_bridged_auto" || fabricate_one kebab_bridged_auto "bool/config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported" 0x12 boolean 1
  echo "$EXISTING_OV" | grep -q "kebab_bridged_subset" || fabricate_one kebab_bridged_subset "bool/config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset" 0x12 boolean 1
  echo "$EXISTING_OV" | grep -q "kebab_bridged_sta" || fabricate_one kebab_bridged_sta "bool/config_wifiStaWithBridgedSoftApConcurrencySupported" 0x12 boolean 1
  echo "$EXISTING_OV" | grep -q "kebab_softap_nodfs" || fabricate_one kebab_softap_nodfs "bool/config_wifiSoftapAcsIncludeDfs" 0x12 boolean 0
  echo "$EXISTING_OV" | grep -q "kebab_bridged_chg" || fabricate_one kebab_bridged_chg "bool/config_wifiFrameworkSoftApDisableBridgedModeShutdownIdleInstanceWhenCharging" 0x12 boolean 1
  echo "$EXISTING_OV" | grep -q "kebab_bridged_noappend" || fabricate_one kebab_bridged_noappend "bool/config_wifiSoftapAutoAppendLowerBandsToBandConfigurationEnabled" 0x12 boolean 0
  echo "$EXISTING_OV" | grep -q "kebab_bridged_idle" || fabricate_one kebab_bridged_idle "integer/config_wifiFrameworkSoftApShutDownIdleInstanceInBridgedModeTimeoutMillisecond" 0x10 integer 2147483647
  echo "$EXISTING_OV" | grep -q "kebab_softap_2g" || fabricate_one kebab_softap_2g "string/config_wifiSoftap2gChannelList" 0x03 string "1-11"
  echo "$EXISTING_OV" | grep -q "kebab_softap_5g" || fabricate_one kebab_softap_5g "string/config_wifiSoftap5gChannelList" 0x03 string "36,40,44,48,149,153,157,161,165"

  for ov in $(cmd overlay list com.android.wifi.resources </dev/null 2>&1 | sed -n 's/^\[[ x-]\] //p; s/^--- //p' | grep 'kebab_'); do
    run_cmd cmd overlay enable "$ov" || true
  done

  # Flush cache BEFORE force-overlay-config-value (reload-resources resets forced overrides).
  run_cmd cmd wifi reload-resources || true

  run_cmd cmd wifi force-overlay-config-value bool config_wifiBridgedSoftApSupported enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiStaWithBridgedSoftApConcurrencySupported enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiSoftapAcsIncludeDfs enabled false || true
  run_cmd cmd wifi force-overlay-config-value string config_wifiSoftap2gChannelList enabled "1-11" || true
  run_cmd cmd wifi force-overlay-config-value string config_wifiSoftap5gChannelList enabled "36,40,44,48,149,153,157,161,165" || true
}

refresh_softap_capability() {
  WIFI_STATE="$(cmd wifi status </dev/null 2>&1 | head -n 5)"
  if echo "$WIFI_STATE" | grep -qi "Wifi is enabled"; then
    log "Refreshing SoftApCapability cleanly via temporary Wi-Fi toggle..."
    run_cmd cmd wifi set-wifi-enabled disabled
    sleep 2
    run_cmd cmd wifi set-wifi-enabled enabled
    sleep 2
  elif ! cmd wifi get-softap-supported-features </dev/null 2>&1 | grep -q "wifi_softap_bridged_ap_supported"; then
    log "Triggering quick Wi-Fi HAL init to populate bridged SoftApCapability..."
    run_cmd cmd wifi set-wifi-enabled enabled
    sleep 3
    run_cmd cmd wifi set-wifi-enabled disabled
    sleep 1
  fi
}

: > "$LOGFILE"
log "Starting dual-band SoftAP + Router Portal setup (v3.2)..."

if [ ! -f "$CFG_FILE" ]; then
  cat > "$CFG_FILE" << 'EOF'
mode=split
ssid_2g=
ssid_5g=
keep_5g=1
portal_en=1
notify_en=1
auto_hotspot=1
portal_pin=
EOF
  chmod 0600 "$CFG_FILE"
fi

if ! wait_boot_and_wifi; then
  log "Timed out waiting for boot/wifi service"
  exit 0
fi

sleep 2

OV_LIST="$(cmd overlay list com.android.wifi.resources </dev/null 2>&1)"
if echo "$OV_LIST" | grep -q "\[x\] $OV_PKG"; then
  log "Static RRO $OV_PKG is ENABLED."
  if ! has_bridged_feature; then
    run_cmd cmd wifi reload-resources || true
    sleep 1
  fi
else
  apply_runtime_fallback
  sleep 1
  if ! has_bridged_feature; then
    refresh_softap_capability
  fi
fi

if [ -x "$HSCTL" ]; then
  "$HSCTL" apply </dev/null >/dev/null 2>&1 || true
  log "Applied hsctl config: $("$HSCTL" status </dev/null 2>&1)"
  "$HSCTL" daemon --bg --replace </dev/null >/dev/null 2>&1 || true
  log "Started hsctl router daemon (pid=$(cat /data/adb/dualband_hotspot.pid 2>/dev/null))."

  AUTO_HS="$(sed -n 's/^auto_hotspot=//p' "$CFG_FILE" 2>/dev/null | head -n 1)"
  if [ "${AUTO_HS:-1}" = "1" ]; then
    log "auto_hotspot=1: waiting for tethering service before starting SoftAP..."
    j=0
    while [ "$j" -lt 20 ]; do
      if service check tethering </dev/null 2>&1 | grep -q "found"; then
        break
      fi
      sleep 2
      j=$((j + 1))
    done
    k=0
    while [ "$k" -lt 4 ]; do
      if "$HSCTL" start-hotspot </dev/null >/dev/null 2>&1; then
        log "Auto-started Dual-Band Hotspot cleanly (attempt $((k + 1)))."
        break
      fi
      sleep 3
      k=$((k + 1))
    done
  fi
fi

FEATURES="$(cmd wifi get-softap-supported-features </dev/null 2>&1 | tr '\n' ',')"
log "Final SoftAP features: $FEATURES"
