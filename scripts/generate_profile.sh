#!/bin/bash
# Regenerate the iPad12,1 / 24A446 Terminus profile using c22dev/OffsetFinder2.
# Usage:
#   ./scripts/generate_profile.sh [IPSW_URL | path/to/kernelcache]
#
# Dependencies: python3 + capstone, blacktop/ipsw.
# If no argument is given, the iPadOS 27.0.1 (24A446) IPSW URL below is used.

set -euo pipefail
HERE="$(cd "$(dirname "$0")/.." && pwd)"
INPUT="${1:-https://updates.cdn-apple.com/2026FallFCS/699adf95-3b18-4724-bc55-926f30fa5c65/iPad_10.2_2021_27.0.1_24A446_Restore.ipsw}"
OFFSETFINDER2="${OFFSETFINDER2:-$HERE/../OffsetFinder2}"
PY="${PYTHON:-python3}"

command -v ipsw >/dev/null 2>&1 || {
    echo "error: blacktop/ipsw is required (brew install blacktop/tap/ipsw)" >&2
    exit 1
}
"$PY" -c 'import capstone' 2>/dev/null || {
    echo "error: capstone is required (pip3 install capstone)" >&2
    exit 1
}

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

if [[ "$INPUT" == http* ]]; then
    ipsw extract --kernel --remote --device iPad12,1 -o "$TMP" "$INPUT" >/dev/null
    KC="$(find "$TMP" -type f -name 'kernelcache.release.*' | head -n 1)"
    [ -n "$KC" ] || { echo "error: no kernelcache in IPSW" >&2; exit 1; }
else
    [ -f "$INPUT" ] || { echo "error: no such file: $INPUT" >&2; exit 1; }
    KC="$INPUT"
fi

ipsw kernel dec "$KC" -o "$TMP/dec" >/dev/null
RAW="$(find "$TMP/dec" -type f | head -n 1)"
[ -n "$RAW" ] || { echo "error: decompression failed" >&2; exit 1; }

"$PY" "$OFFSETFINDER2/terminus_profile.py" \
    --kernelcache "$RAW" \
    --machine iPad12,1 \
    --build 24A446 \
    --templates "$OFFSETFINDER2/terminus/resources" \
    --evidence "$HERE/device_profiles/ipad12,1-24a446.json" \
    --exact-bind-vector-offset 0x160 \
    --capabilities 0xbff \
    > "$HERE/offsets/iPad12,1 27.0.1 24A446.h"

cat "$HERE/offsets/iPad12,1 27.0.1 24A446.h"
echo
echo "Generated offsets/iPad12,1 27.0.1 24A446.h"
echo "The *DataBase fields here are the raw chained-fixup derivation (__TEXT - 0x8000)."
echo "target_profile.m uses +0x8000 by default (hardware-validated on iPad12,1/24A446);"
echo "define IPAD9_FIXUP_BASE_KERNELCACHE_EXACT=1 to build with these raw values."
