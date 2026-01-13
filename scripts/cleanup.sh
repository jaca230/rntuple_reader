#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR=$(dirname "$(realpath "$0")")
BASE_DIR=$(realpath "$SCRIPT_DIR/..")

echo "[cleanup.sh] Removing build outputs in $BASE_DIR"

DIRS_TO_REMOVE=(
    "$BASE_DIR/build"
    "$BASE_DIR/bin"
    "$BASE_DIR/lib"
)

for dir in "${DIRS_TO_REMOVE[@]}"; do
    if [[ -d "$dir" ]]; then
        echo "[cleanup.sh] Removing $(realpath "$dir")"
        rm -rf "$dir"
    else
        echo "[cleanup.sh] Skipping $dir (not found)"
    fi
done

echo "[cleanup.sh] Done."
