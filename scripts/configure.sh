#!/usr/bin/env bash
# Linux/macOS counterpart of configure.bat.
set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

exec cmake -S . -B build -G "Ninja Multi-Config" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON "$@"
