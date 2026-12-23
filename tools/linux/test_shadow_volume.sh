#!/usr/bin/env bash
# Reduced shadow volumes against one closed prism per triangle: no game needed.
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p artifacts/shadow-volume-check
"${CXX:-g++}" -std=c++20 -O1 -Wall -Wextra -Werror tests/native/shadow_volume.cpp -o artifacts/shadow-volume-check/check
timeout --kill-after=3s 30s artifacts/shadow-volume-check/check
