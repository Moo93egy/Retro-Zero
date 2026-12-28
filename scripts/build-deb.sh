#!/bin/sh
# Cross-builds the arm64 .deb for the Cardputer Zero into dist/.
# Usage: scripts/build-deb.sh [sysroot-dir]
set -eu
cd "$(dirname "$0")/.."
HERE=$PWD
SYSROOT="${1:-$HOME/sysroot-retro-zero-tv}"
[ -e "$SYSROOT/usr/lib/aarch64-linux-gnu/libpulse.so" ] || scripts/make-sysroot.sh "$SYSROOT"
VERSION=$(cat packaging/version.txt)

rm -rf build/deb
mkdir -p build
LIB=$SYSROOT/usr/lib/aarch64-linux-gnu
make -j"$(nproc)" CXX=aarch64-linux-gnu-g++ CC=aarch64-linux-gnu-gcc BUILD_DIR="$HERE/build/arm64" \
  RETRO_ZERO_TV_VERSION="$VERSION" \
  CXXFLAGS="-std=c++20 -O2 -mcpu=cortex-a53 -isystem $SYSROOT/usr/include" CFLAGS="-O2 -w -mcpu=cortex-a53" \
  LDFLAGS="-L$LIB -Wl,--allow-shlib-undefined" > "$HERE/build/make.log" 2>&1 || { grep -n 'error' "$HERE/build/make.log"; tail -n 20 "$HERE/build/make.log"; exit 1; }
cd "$HERE"
BIN=build/arm64/cp0-libretro-fb0
readelf -h "$BIN" | grep -q 'AArch64' || { echo "error: not an aarch64 binary" >&2; exit 1; }

D=build/deb
A=$D/usr/share/APPLaunch
DOC=$D/usr/share/doc/retro-zero-tv
mkdir -p "$D/DEBIAN" "$A/bin" "$A/applications" "$A/share/images" "$DOC/licenses" dist
aarch64-linux-gnu-strip -o "$A/bin/retro-zero-tv" "$BIN"
cp packaging/retro-zero-tv.desktop "$A/applications/"
cp packaging/retro-zero-tv.png "$A/share/images/"
cp packaging/copyright "$DOC/copyright"
cp packaging/LICENSE-changes "$DOC/licenses/our-changes-MIT.txt"
cp "vendor/lvgl/LICENCE.txt" "$DOC/licenses/LVGL.txt"
cp "vendor/lvgl/COPYRIGHTS.md" "$DOC/licenses/LVGL-COPYRIGHTS.md"
sed "s/@VERSION@/$VERSION/; s/@SIZE@/$(du -sk "$D/usr" | cut -f1)/" packaging/control > "$D/DEBIAN/control"
find "$D" -type d -exec chmod 755 {} + ; find "$D" -type f -exec chmod 644 {} +
chmod 755 "$A/bin/retro-zero-tv"
rm -f dist/*.deb
dpkg-deb --root-owner-group -Zxz --build "$D" dist >/dev/null
ls -l dist/*.deb
