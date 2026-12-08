#!/usr/bin/env bash
# Linux/macOS counterpart of run.bat.
#
# Usage: scripts/run.sh dayXX [Debug|Release] [input-file]
set -euo pipefail

day="${1:?usage: scripts/run.sh dayXX [Debug|Release] [input-file]}"
cfg="${2:-Debug}"
if (( $# > 1 )); then
	shift 2
else
	shift 1
fi

cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

exec "build/bin/$cfg/$day" "$@"
