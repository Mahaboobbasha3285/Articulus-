#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TEST_DIR="$ROOT/QA_Tests"
BUILD_DIR="$(mktemp -d)"
trap 'rm -rf "$BUILD_DIR"' EXIT

run_problem() {
    local name="$1"
    local project_dir="$2"
    local define="$3"
    local work="$BUILD_DIR/$name"
    mkdir -p "$work"

    cp "$ROOT/$project_dir/Canvas.cpp" "$work/Canvas.cpp"
    cp "$ROOT/$project_dir/Canvas.h" "$work/Canvas.h"
    cp "$ROOT/$project_dir/MyCanvas.cpp" "$work/MyCanvas.cpp"
    cp "$ROOT/$project_dir/MyCanvas.h" "$work/MyCanvas.h"
    cp "$TEST_DIR/glut_stub.h" "$work/glut.h"

    echo "Building $name tests..."
    local flags=(-std=c++11 -Wall -Wextra -pedantic)
    if [[ "${SANITIZE:-0}" == "1" ]]; then
        flags+=(-fsanitize=address,undefined -fno-omit-frame-pointer)
    fi
    g++ "${flags[@]}" -I"$work" -D"$define" \
        "$TEST_DIR/qa_test.cpp" "$work/MyCanvas.cpp" "$work/Canvas.cpp" \
        -o "$work/tests"
    "$work/tests"
}

run_problem "Problem1" "Problem1_CircleRasterization/CircleRasterization" "TEST_PROBLEM1"
run_problem "Problem2" "Problem2_BestFitCircle/BestFitCircle" "TEST_PROBLEM2"
echo "All QA checks passed."
