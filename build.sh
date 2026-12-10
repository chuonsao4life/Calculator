#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="build"
GENERATOR_ARGS=()

if command -v ninja >/dev/null 2>&1; then
  GENERATOR_ARGS=(-G Ninja)
fi

echo "==> Configuring CMake project..."
cmake -S . -B "${BUILD_DIR}" "${GENERATOR_ARGS[@]}" \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_TESTING=ON

echo "==> Building target..."
cmake --build "${BUILD_DIR}" --parallel

echo "==> Build complete:"
ls -lh "${BUILD_DIR}/calculator" "${BUILD_DIR}/test_calculator" 2>/dev/null || ls -lh "${BUILD_DIR}/calculator"
