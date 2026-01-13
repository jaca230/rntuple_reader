#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR=$(dirname "$(realpath "$0")")
BASE_DIR=$(realpath "$SCRIPT_DIR/..")
BUILD_DIR="${BASE_DIR}/build"
CLEANUP_SCRIPT="${SCRIPT_DIR}/cleanup.sh"

OVERWRITE=false
JOBS_ARG="-j"
BUILD_TYPE="Release"
GENERATOR=""

show_help() {
    cat <<EOF
Usage: ./scripts/build.sh [OPTIONS]

Options:
  -o, --overwrite           Remove existing build directory before building
  -j, --jobs <n>            Number of parallel build jobs (default: all cores)
  -t, --type <type>         CMake build type (Release, Debug, RelWithDebInfo, MinSizeRel). Default: Release
  -g, --generator <name>    CMake generator (e.g., Ninja, "Unix Makefiles")
  -h, --help                Show this help message
EOF
}

while [[ "$#" -gt 0 ]]; do
    case "$1" in
        -j[0-9]*) JOBS_ARG="$1"; shift ;;
        -o|--overwrite) OVERWRITE=true; shift ;;
        -j|--jobs)
            if [[ -n "${2:-}" && "$2" != -* ]]; then
                JOBS_ARG="-j$2"
                shift 2
            else
                JOBS_ARG="-j"
                shift
            fi
            ;;
        -t|--type)
            if [[ -n "${2:-}" && "$2" != -* ]]; then
                BUILD_TYPE="$2"
                shift 2
            else
                echo "[build.sh] Missing value for --type" >&2
                exit 1
            fi
            ;;
        -g|--generator)
            if [[ -n "${2:-}" && "$2" != -* ]]; then
                GENERATOR="$2"
                shift 2
            else
                echo "[build.sh] Missing value for --generator" >&2
                exit 1
            fi
            ;;
        -h|--help) show_help; exit 0 ;;
        *) echo "[build.sh] Unknown option: $1" >&2; show_help; exit 1 ;;
    esac
done

if [ "$OVERWRITE" = true ]; then
    echo "[build.sh] Cleaning previous build artifacts"
    "$CLEANUP_SCRIPT"
fi

mkdir -p "$BUILD_DIR"

cmake_args=(-S "$BASE_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE")
if [[ -n "$GENERATOR" ]]; then
    cmake_args+=(-G "$GENERATOR")
fi

echo "[build.sh] Configuring with: ${cmake_args[*]}"
cmake "${cmake_args[@]}"

echo "[build.sh] Building with parallelism '$JOBS_ARG'"
cmake --build "$BUILD_DIR" -- $JOBS_ARG

echo "[build.sh] Build complete. Binaries at: $BUILD_DIR/bin/"
