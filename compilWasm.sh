#!/usr/bin/env bash
# Configure, build every wasm module, then run SkRoot, SkFormat, and
# SkSpreadSheet tests under Node.
# SK_COMPIL=DEBUG|RELEASE (default RELEASE). SK_MEMORY64=ON selects wasm64
# (build-wasm64, Node module skipped). emcc must be on PATH, or EMSDK set.
# Sibling ../skeepto receives the React modules unless SK_SKEEPTO_DIR=NONE.
set -euo pipefail
cd "$(dirname "$0")"

: "${SK_COMPIL:=RELEASE}"
: "${SK_MEMORY64:=OFF}"

BUILD_DIR="build-wasm"
case "$(printf '%s' "${SK_MEMORY64}" | tr '[:lower:]' '[:upper:]')" in
	ON|1|TRUE|YES) BUILD_DIR="build-wasm64" ;;
esac

CMAKE_ARGS=(
	-B "${BUILD_DIR}"
	-DSK_PLATFORM=wasm
	-DSK_COMPIL_MODE="${SK_COMPIL}"
	-DSK_MEMORY64="${SK_MEMORY64}"
)
if [ -n "${SK_SKEEPTO_DIR:-}" ]; then
	CMAKE_ARGS+=(-DSK_SKEEPTO_DIR="${SK_SKEEPTO_DIR}")
fi

echo "compilWasm: SK_COMPIL=${SK_COMPIL} SK_MEMORY64=${SK_MEMORY64} (${BUILD_DIR})"
cmake "${CMAKE_ARGS[@]}"
cmake --build "${BUILD_DIR}" --parallel
cmake --build "${BUILD_DIR}" --target run-tests
