#!/system/bin/sh
# Runs as root after boot starts. Verifies static RRO took effect,
# and applies SELinux-safe root cmd overlay + cmd wifi force-overlay fallback if needed.
# IMPORTANT: Never redirect cmd stdout/stderr directly to a /data/adb file FD,
# because system_server rejects Binder FD transfers to adb_data_file/system_file.

MODDIR="${0%/*}"
LOGFILE="$MODDIR/status.log"
LOCKDIR="/dev/.kdb_wifi_svc.lock"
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
  echo "$EXISTING_OV" | grep -q "kebab_softap_2g" || fabricate_one kebab_softap_2g "string/config_wifiSoftap2gChannelList" 0x03 string "1-11"
  echo "$EXISTING_OV" | grep -q "kebab_softap_5g" || fabricate_one kebab_softap_5g "string/config_wifiSoftap5gChannelList" 0x03 string "36,40,44,48,149,153,157,161,165"

  for ov in $(cmd overlay list com.android.wifi.resources </dev/null 2>&1 | sed -n 's/^\[[ x-]\] //p; s/^--- //p' | grep 'kebab_'); do
    run_cmd cmd overlay enable "$ov" || true
  done

  run_cmd cmd wifi force-overlay-config-value bool config_wifiBridgedSoftApSupported enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiStaWithBridgedSoftApConcurrencySupported enabled true || true
  run_cmd cmd wifi force-overlay-config-value bool config_wifiSoftapAcsIncludeDfs enabled false || true
  run_cmd cmd wifi force-overlay-config-value string config_wifiSoftap2gChannelList enabled "1-11" || true
  run_cmd cmd wifi force-overlay-config-value string config_wifiSoftap5gChannelList enabled "36,40,44,48,149,153,157,161,165" || true
  run_cmd cmd wifi reload-resources || true
}

refresh_softap_capability() {
  WIFI_STATUS="$(cmd wifi status </dev/null 2>&1)"
  if echo "$WIFI_STATUS" | grep -q "Wifi is enabled"; then
    log "Cycling Wi-Fi once to refresh SoftApCapability..."
    run_cmd cmd wifi set-wifi-enabled disabled
    sleep 2
    run_cmd cmd wifi set-wifi-enabled enabled
    k=0
    while [ "$k" -lt 8 ]; do
      has_bridged_feature && break
      sleep 1
      k=$((k + 1))
    done
  else
    log "Briefly enabling Wi-Fi to refresh SoftApCapability..."
    run_cmd cmd wifi set-wifi-enabled enabled
    k=0
    while [ "$k" -lt 8 ]; do
      has_bridged_feature && break
      sleep 1
      k=$((k + 1))
    done
    run_cmd cmd wifi set-wifi-enabled disabled
    sleep 1
  fi
}

: > "$LOGFILE"
log "Starting dual-band SoftAP setup (v1.3)..."

if ! wait_boot_and_wifi; then
  log "Timed out waiting for boot/wifi service"
  exit 0
fi

sleep 2

OV_LIST="$(cmd overlay list com.android.wifi.resources </dev/null 2>&1)"
if echo "$OV_LIST" | grep -q "\[x\] $OV_PKG"; then
  log "Static RRO $OV_PKG is ENABLED."
  if has_bridged_feature; then
    log "Verified wifi_softap_bridged_ap_supported already active from static RRO."
    exit 0
  fi
  run_cmd cmd wifi reload-resources || true
  sleep 1
  if has_bridged_feature; then
    log "Verified wifi_softap_bridged_ap_supported after reload-resources."
    exit 0
  fi
fi

apply_runtime_fallback
sleep 1

if ! has_bridged_feature; then
  refresh_softap_capability
fi

FEATURES="$(cmd wifi get-softap-supported-features </dev/null 2>&1 | tr '\n' ',')"
log "Final SoftAP features: $FEATURES"
