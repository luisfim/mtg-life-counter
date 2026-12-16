#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
g++ -std=c++17 -Wall -Wextra tests/test_core.cpp -o "$out/core"
"$out/core"
for profile in 0 1; do
 g++ -std=c++17 -Itests/stubs -DMTG_BOARD="$profile" tests/test_app.cpp -o "$out/app"
 "$out/app"
done
