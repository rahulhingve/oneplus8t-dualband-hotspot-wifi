#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OVERLAY_SRC="$ROOT_DIR/overlay-src"
MOD_DIR="$ROOT_DIR/module"
OUT_ZIP="$ROOT_DIR/ksu_lunaris_dualband_hotspot.zip"
BUILD_TMP="$ROOT_DIR/build"

AAPT2="${AAPT2:-$(command -v aapt2 || true)}"
FRAMEWORK_RES="${FRAMEWORK_RES:-}"

if [[ -n "$AAPT2" && -n "$FRAMEWORK_RES" && -f "$FRAMEWORK_RES" ]]; then
  echo "[1/4] Compiling RRO resources with $AAPT2..."
  rm -rf "$BUILD_TMP"
  mkdir -p "$BUILD_TMP/compiled"
  "$AAPT2" compile --dir "$OVERLAY_SRC/res" -o "$BUILD_TMP/compiled"
  "$AAPT2" link \
    -o "$BUILD_TMP/WifiDualBandKebab.unsigned.apk" \
    -I "$FRAMEWORK_RES" \
    --manifest "$OVERLAY_SRC/AndroidManifest.xml" \
    --min-sdk-version 36 \
    --target-sdk-version 36 \
    --version-code 36 \
    --version-name 16 \
    --auto-add-overlay \
    -0 .arsc \
    -R "$BUILD_TMP/compiled/"*.flat

  echo "[2/4] Aligning & signing RRO APK (APK v2+v3)..."
  python3 "$ROOT_DIR/scripts/apk_v2_sign.py" \
    "$BUILD_TMP/WifiDualBandKebab.unsigned.apk" \
    "$MOD_DIR/system/product/overlay/WifiDualBandKebab.apk"
  rm -rf "$BUILD_TMP"
else
  echo "[1-2/4] Skipping RRO APK rebuild (set AAPT2 and FRAMEWORK_RES to recompile APK); using checked-in APK."
fi

echo "[3/4] Checking shell scripts and permissions..."
chmod 0755 \
  "$MOD_DIR/META-INF/com/google/android/update-binary" \
  "$MOD_DIR/customize.sh" \
  "$MOD_DIR/service.sh" \
  "$MOD_DIR/action.sh" \
  "$MOD_DIR/uninstall.sh"
chmod 0644 \
  "$MOD_DIR/module.prop" \
  "$MOD_DIR/sepolicy.rule" \
  "$MOD_DIR/META-INF/com/google/android/updater-script" \
  "$MOD_DIR/system/product/overlay/WifiDualBandKebab.apk"

for s in \
  "$MOD_DIR/META-INF/com/google/android/update-binary" \
  "$MOD_DIR/customize.sh" \
  "$MOD_DIR/service.sh" \
  "$MOD_DIR/action.sh" \
  "$MOD_DIR/uninstall.sh"; do
  sh -n "$s"
done

echo "[4/4] Packaging $OUT_ZIP..."
rm -f "$OUT_ZIP"
(cd "$MOD_DIR" && zip -r -9 "$OUT_ZIP" .)
unzip -t "$OUT_ZIP"
sha256sum "$OUT_ZIP"
