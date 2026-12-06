#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(dirname "$SCRIPT_DIR")"
source "$SCRIPT_DIR/lib-build.sh"

CONFIG="${1:-Debug}"
iskra_build "$ROOT" "$ROOT/build/linux64" "$CONFIG"
echo "==> Done: $ROOT/build/linux64/iskra"
