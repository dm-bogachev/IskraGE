#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(dirname "$SCRIPT_DIR")"
source "$SCRIPT_DIR/lib-build.sh"

CONFIG="${1:-Debug}"

# Working folder in the internal WSL FS (can be overridden by the environment variable)
WORK="${ISKRA_WSL_WORKDIR:-$HOME/.cache/iskrage/wsl}"
SRC="$WORK/src"
BUILD="$WORK/build"
OUT="$ROOT/build/wsl"

# What files we are bringing back. The list will need to be extended (assets, libraries, etc.)
ARTIFACTS=(
    "iskra"
)

# --- checks ---
if ! grep -qi microsoft /proc/version; then
    echo "WARNING: This doesn't look like WSL. For regular Linux, use build-linux64.sh." >&2
fi
command -v rsync >/dev/null 2>&1 || { echo "ERROR: Install rsync: sudo apt install rsync" >&2; exit 1; }

mkdir -p "$SRC/download" "$BUILD" "$OUT"

# 1. Cache archives of dependencies: Windows -> WSL (so we don't have to download them again)
echo "==> Cache archives: Windows -> WSL"
rsync -a --ignore-existing "$ROOT/download/" "$SRC/download/"

# 2. Source files: Windows -> WSL.
#    We don't copy build/ and .git; download/ and external/ live their own lives in WSL
#    (without --delete-excluded rsync wsl does not touch them).
echo "==> Copying source files to $SRC"
rsync -a --delete \
    --exclude='/build/' --exclude='/.git/' \
    --exclude='/download/' --exclude='/external/' \
    "$ROOT/" "$SRC/"

# 3. Build inside WSL
iskra_build "$SRC" "$BUILD" "$CONFIG"

# 4. Results: WSL -> Windows
echo "==> Copying results to $OUT"
for item in "${ARTIFACTS[@]}"; do
    rsync -a "$BUILD/$item" "$OUT/"
done

# 5. Downloaded archives: WSL -> Windows (in case they were only downloaded here)
rsync -a --ignore-existing "$SRC/download/" "$ROOT/download/"

echo "==> Done: $OUT"
echo "    Running from the WSL copy is recommended (faster, execution bits are preserved):"
echo "    $BUILD/iskra"