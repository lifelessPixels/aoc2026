#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

BUILD_DIR="build"

configure() {
    cmake -S . -B "$BUILD_DIR" -G Ninja
}

case "${1:-}" in
build)
    configure
    cmake --build "$BUILD_DIR" --parallel
    ;;

run)
    day="${2:-}"

    if [[ ! "$day" =~ ^([1-9]|1[0-9]|2[0-4])$ ]]; then
        echo "invalid day. Expected a number between 1 and 24."
        exit 1
    fi

    target="day${day}"
    executable="$BUILD_DIR/$target/$target"

    shift 2

    if [[ "${1:-}" == "-b" || "${1:-}" == "--build" ]]; then
        configure
        cmake --build "$BUILD_DIR" --target "$target" --parallel
        shift
    fi

    if [[ ! -x "$executable" ]]; then
        echo "executable not found - use run $day --build first (or maybe the day is not yet implemented?)."
        exit 1
    fi

    exec "./$executable" "$@"
    ;;

clean)
    rm -rf "$BUILD_DIR"
    ;;

*)
    echo "usage: $0 {build|run <day> [-b|--build]|clean}"
    exit 1
    ;;
esac
