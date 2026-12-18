#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmpdir="$(mktemp -d)"
trap 'rm -rf "$tmpdir"' EXIT

# Keep the plugin identity and host-facing parameter IDs stable on updates.
grep -Eq '^project\(PDelay VERSION 1\.1\.0\)' CMakeLists.txt
grep -Eq '^[[:space:]]*COMPANY_NAME "PDelay"' CMakeLists.txt
grep -Eq '^[[:space:]]*PLUGIN_MANUFACTURER_CODE Pdel' CMakeLists.txt
grep -Eq '^[[:space:]]*PLUGIN_CODE Pdly' CMakeLists.txt
grep -Eq '^[[:space:]]*PRODUCT_NAME "P-Delay"' CMakeLists.txt
grep -Eq 'JUCE_VST3_CAN_REPLACE_VST2=0' CMakeLists.txt

while IFS='=' read -r name id; do
  grep -Eq "const char\\* ${name}[[:space:]]*=[[:space:]]*\"${id}\";" Source/PluginProcessor.h || {
    echo "Missing or changed parameter ID: ${name}=${id}" >&2
    exit 1
  }
done < tests/parameter-ids.txt

cut -d= -f1 tests/parameter-ids.txt > "$tmpdir/expected"
grep -oE 'pid \(pd::ids::[[:alnum:]_]+\)' Source/PluginProcessor.cpp \
  | sed -E 's/.*::([[:alnum:]_]+)\)/\1/' > "$tmpdir/actual"
# New parameters may be appended, but the existing prefix must not change.
head -n "$(wc -l < "$tmpdir/expected" | tr -d ' ')" "$tmpdir/actual" > "$tmpdir/prefix"
diff -u "$tmpdir/expected" "$tmpdir/prefix"
echo "P-Delay 1.1 identity and parameter compatibility checks passed."
