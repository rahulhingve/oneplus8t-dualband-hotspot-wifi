#!/system/bin/sh
# Cleanup runtime fallback overrides if module is removed.

for b in \
  config_wifiBridgedSoftApSupported \
  config_wifiSoftapAutoUpgradeToBridgedConfigWhenSupported \
  config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset \
  config_wifiStaWithBridgedSoftApConcurrencySupported \
  config_wifiSoftapAcsIncludeDfs; do
  cmd wifi force-overlay-config-value bool "$b" disabled false </dev/null >/dev/null 2>&1 || true
done

for s in \
  config_wifiSoftap2gChannelList \
  config_wifiSoftap5gChannelList; do
  cmd wifi force-overlay-config-value string "$s" disabled "" </dev/null >/dev/null 2>&1 || true
done

for ov in $(cmd overlay list com.android.wifi.resources </dev/null 2>&1 | sed -n 's/^\[[ x-]\] //p; s/^--- //p' | grep 'kebab_'); do
  cmd overlay disable "$ov" </dev/null >/dev/null 2>&1 || true
done

cmd wifi reload-resources </dev/null >/dev/null 2>&1 || true
rm -rf /mnt/.kdb_wifi_ov /dev/.kdb_wifi_svc.lock 2>/dev/null
