#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OVERLAY_SRC="$ROOT_DIR/overlay-src"
MOD_DIR="$ROOT_DIR/module"
SRC_DIR="$ROOT_DIR/src"
OUT_ZIP="$ROOT_DIR/ksu_lunaris_dualband_hotspot.zip"
BUILD_TMP="$ROOT_DIR/build"

AAPT2="${AAPT2:-$(command -v aapt2 || true)}"
FRAMEWORK_RES="${FRAMEWORK_RES:-}"
CLANG="${CLANG:-$(command -v clang || true)}"

if [[ -n "$AAPT2" && -n "$FRAMEWORK_RES" && -f "$FRAMEWORK_RES" ]]; then
  echo "[1/5] Compiling RRO resources with $AAPT2..."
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

  echo "[2/5] Aligning & signing RRO APK (APK v2+v3)..."
  python3 "$ROOT_DIR/scripts/apk_v2_sign.py" \
    "$BUILD_TMP/WifiDualBandKebab.unsigned.apk" \
    "$MOD_DIR/system/product/overlay/WifiDualBandKebab.apk"
  rm -rf "$BUILD_TMP"
else
  echo "[1-2/5] Skipping RRO APK rebuild (set AAPT2 and FRAMEWORK_RES); using checked-in APK."
fi

if [[ -n "$CLANG" && -x "$CLANG" && "${BUILD_HSCTL:-0}" == "1" ]]; then
  echo "[3/5] Compiling static ARM64 hsctl binary with $CLANG..."
  mkdir -p "$MOD_DIR/bin"
  "$CLANG" --target=aarch64-linux-gnu -ffreestanding -nostdlib -static \
    -fuse-ld=lld -O2 -Wall -Wextra -Werror -s \
    -o "$MOD_DIR/bin/hsctl" "$SRC_DIR/hsctl.c"
else
  echo "[3/5] Using checked-in static ARM64 hsctl binary (set BUILD_HSCTL=1 CLANG=... to rebuild)."
fi

echo "[4/5] Checking scripts, permissions, and assets..."
chmod 0755 \
  "$MOD_DIR/META-INF/com/google/android/update-binary" \
  "$MOD_DIR/customize.sh" \
  "$MOD_DIR/service.sh" \
  "$MOD_DIR/action.sh" \
  "$MOD_DIR/uninstall.sh" \
  "$MOD_DIR/bin/hsctl"
chmod 0644 \
  "$MOD_DIR/module.prop" \
  "$MOD_DIR/sepolicy.rule" \
  "$MOD_DIR/META-INF/com/google/android/updater-script" \
  "$MOD_DIR/system/product/overlay/WifiDualBandKebab.apk" \
  "$MOD_DIR/webroot/index.html"

for s in \
  "$MOD_DIR/META-INF/com/google/android/update-binary" \
  "$MOD_DIR/customize.sh" \
  "$MOD_DIR/service.sh" \
  "$MOD_DIR/action.sh" \
  "$MOD_DIR/uninstall.sh"; do
  sh -n "$s"
done

echo "[5/5] Packaging $OUT_ZIP..."
rm -f "$OUT_ZIP"
(cd "$MOD_DIR" && zip -r -9 "$OUT_ZIP" .)
unzip -t "$OUT_ZIP"
sha256sum "$OUT_ZIP"
