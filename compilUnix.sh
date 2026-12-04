#!/usr/bin/env bash
# Configure, build every module, then run SkRoot, SkFormat, and SkSpreadSheet tests.
# Artifacts: unix/lib and unix/bin.
set -euo pipefail
cd "$(dirname "$0")"

cmake -B build-unix -DSK_PLATFORM=unix
cmake --build build-unix --parallel
cmake --build build-unix --target run-tests
