#!/usr/bin/env bash
# Linux/macOS counterpart of build.bat.
#
# Usage: scripts/build.sh [Debug|Release] [extra cmake args...]
set -euo pipefail

cfg="${1:-Debug}"
if (( $# > 0 )); then
	shift
fi

cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

if [[ ! -f build/CMakeCache.txt ]]; then
	echo "No configured build tree - run scripts/configure.sh first." >&2
	exit 1
fi

exec cmake --build build --config "$cfg" --parallel "$@"
