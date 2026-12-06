#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(dirname "$SCRIPT_DIR")"
EXE="$ROOT/build/linux64/iskra"

if [[ ! -x "$EXE" ]]; then
    echo "ERROR: Executable not found: $EXE" >&2
    echo "Build it first with: scripts/build-linux64.sh" >&2
    exit 1
fi

exec "$EXE" "$@"
