#!/usr/bin/env bash
# Configure the Xcode superbuild, build Debug and Release, then run the
# SkRoot, SkFormat, and SkSpreadSheet tests (Debug binaries).
# Artifacts: xcode/lib and xcode/bin.
set -euo pipefail
cd "$(dirname "$0")"

cmake -G Xcode -B build-xcode -DSK_PLATFORM=xcode
cmake --build build-xcode --parallel
cmake --build build-xcode --target run-tests
