#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR=$(dirname "$(realpath "$0")")
BASE_DIR="$SCRIPT_DIR/.."
DEFAULT_EXECUTABLE="$BASE_DIR/build/bin/rntuple_reader"
EXECUTABLE="$DEFAULT_EXECUTABLE"

PRELOAD_LIBS=""
DEBUG=false
VALGRIND=false
EXE_ARGS=()

show_help() {
    cat <<EOF
Usage: ./scripts/run.sh [OPTIONS] [-- <args>]

Options:
  -h, --help           Show this help message
  -d, --debug          Run under gdb
  -v, --valgrind       Run under valgrind (leak check + origins)
  -e, --exe <path>     Override executable path (default: $DEFAULT_EXECUTABLE)
  --preload <libs>     Comma-separated list of libraries to LD_PRELOAD

Arguments after '--' are forwarded to the executable.
Example: ./scripts/run.sh -- --input ../../../data/ml_output.root --entry 0
EOF
}

while [[ "$#" -gt 0 ]]; do
    case "$1" in
        -h|--help) show_help; exit 0 ;;
        -d|--debug) DEBUG=true; shift ;;
        -v|--valgrind) VALGRIND=true; shift ;;
        -e|--exe)
            if [[ -n "${2:-}" && "$2" != -* ]]; then
                EXECUTABLE="$2"
                shift 2
            else
                echo "[run.sh] Missing value for --exe" >&2
                exit 1
            fi
            ;;
        --preload)
            if [[ -n "${2:-}" && "$2" != -* ]]; then
                PRELOAD_LIBS="${2//,/':' }"
                shift 2
            else
                echo "[run.sh] --preload requires a comma-separated list" >&2
                exit 1
            fi
            ;;
        --) shift; EXE_ARGS+=("$@"); break ;;
        *) echo "[run.sh] Unknown option: $1" >&2; show_help; exit 1 ;;
    esac
done

if [[ ! -x "$EXECUTABLE" ]]; then
    echo "[run.sh] Executable not found: $EXECUTABLE"
    echo "Hint: run './scripts/build.sh' first."
    exit 1
fi

if [[ -n "$PRELOAD_LIBS" ]]; then
    export LD_PRELOAD="$PRELOAD_LIBS${LD_PRELOAD:+:$LD_PRELOAD}"
fi

if [ "$DEBUG" = true ]; then
    echo "[run.sh] Running with gdb: $EXECUTABLE ${EXE_ARGS[*]}"
    gdb --args "$EXECUTABLE" "${EXE_ARGS[@]}"
elif [ "$VALGRIND" = true ]; then
    echo "[run.sh] Running with valgrind: $EXECUTABLE ${EXE_ARGS[*]}"
    valgrind --leak-check=full --track-origins=yes "$EXECUTABLE" "${EXE_ARGS[@]}"
else
    echo "[run.sh] Running: $EXECUTABLE ${EXE_ARGS[*]}"
    "$EXECUTABLE" "${EXE_ARGS[@]}"
fi
