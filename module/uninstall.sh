#!/system/bin/sh
# Cleanup runtime overrides, portal NAT rules, daemon, and config if module is removed.

MODDIR="${0%/*}"
[ -x "$MODDIR/bin/hsctl" ] && "$MODDIR/bin/hsctl" portal-teardown </dev/null >/dev/null 2>&1 || true
killall hsctl 2>/dev/null || true

cmd wifi force-softap-band disabled </dev/null >/dev/null 2>&1 || true

for b in \
  config_wifiBridgedSoftApSupported \
  config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported \
  config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset \
  config_wifiStaWithBridgedSoftApConcurrencySupported \
  config_wifiSoftapAcsIncludeDfs \
  config_wifiFrameworkSoftApDisableBridgedModeShutdownIdleInstanceWhenCharging \
  config_wifiSoftapAutoAppendLowerBandsToBandConfigurationEnabled; do
  cmd wifi force-overlay-config-value bool "$b" disabled false </dev/null >/dev/null 2>&1 || true
done

cmd wifi force-overlay-config-value integer config_wifiFrameworkSoftApShutDownIdleInstanceInBridgedModeTimeoutMillisecond disabled 300000 </dev/null >/dev/null 2>&1 || true

for s in \
  config_wifiSoftap2gChannelList \
  config_wifiSoftap5gChannelList; do
  cmd wifi force-overlay-config-value string "$s" disabled "" </dev/null >/dev/null 2>&1 || true
done

for ov in $(cmd overlay list com.android.wifi.resources </dev/null 2>&1 | sed -n 's/^\[[ x-]\] //p; s/^--- //p' | grep 'kebab_'); do
  cmd overlay disable "$ov" </dev/null >/dev/null 2>&1 || true
done

cmd wifi reload-resources </dev/null >/dev/null 2>&1 || true
rm -rf /mnt/.kdb_wifi_ov /dev/.kdb_wifi_svc.lock /data/adb/dualband_hotspot.pid /data/adb/dualband_hotspot.conf 2>/dev/null
