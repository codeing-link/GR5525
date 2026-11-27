#!/usr/bin/env bash
# build_and_flash.sh — Build a GR551x project (compile only, no flashing).
#
# Usage:
#   ./build_and_flash.sh <project_dir>
#
# Examples:
#   ./build_and_flash.sh projects/peripheral/gpio/app_gpio
#
# Environment:
#   ARMBUILDERX_INIT=1   Force re-run `armbuilderx init` (default: skip once installed)
#
# Build output:
#   <project_dir>/GCC/out/<project>/GR551x/Debug/<project>.hex
#   <project_dir>/GCC/out/<project>/GR551x/Debug/<project>.bin
#
# To flash, run flash_gr5515.sh separately (see USAGE.md).

set -e

# ── Config ────────────────────────────────────────────────────────────────────
SDK_DIR="$(cd "$(dirname "$0")" && pwd)"
VENV_DIR="$SDK_DIR/.venv"
PACK_FILE="$SDK_DIR/Goodix.GR5xxx_DFP.1.0.0.pack"
PACK_INDEX="$HOME/.armbuilderx/packs/pack.idx"

export ARMBUILDERX_CMSIS_TOOLBOX_BIN="/Users/ianqin/workspace/lierda/ArmBuilderX/cmsis-toolbox-darwin-arm64/bin"

# ── Colors ────────────────────────────────────────────────────────────────────
RED='\033[0;31m'; GREEN='\033[0;32m'; NC='\033[0m'
info() { echo -e "${GREEN}>>>${NC} $*"; }
err()  { echo -e "${RED}[ERROR]${NC} $*" >&2; }

# ── Args ──────────────────────────────────────────────────────────────────────
if [ $# -lt 1 ]; then
    err "Usage: $0 <project_dir>"
    err "  e.g. $0 projects/peripheral/gpio/app_gpio"
    exit 1
fi

if [[ "$1" = /* ]]; then
    PROJECT_DIR="$1"
else
    PROJECT_DIR="$SDK_DIR/$1"
fi

if [ ! -d "$PROJECT_DIR" ]; then
    err "Project directory not found: $PROJECT_DIR"
    exit 1
fi

PROJECT_NAME="$(basename "$PROJECT_DIR")"
OUT_DIR="$PROJECT_DIR/GCC/out/$PROJECT_NAME/GR551x/Debug"

# ── Step 1: Virtual environment ───────────────────────────────────────────────
if [ ! -f "$VENV_DIR/bin/activate" ]; then
    info "Creating Python virtual environment at $VENV_DIR ..."
    python3 -m venv "$VENV_DIR"
fi

# shellcheck source=/dev/null
source "$VENV_DIR/bin/activate"

if ! command -v armbuilderx &>/dev/null; then
    info "Installing armbuilderx into venv ..."
    pip install --quiet armbuilderx
fi

# ── Step 2: armbuilderx init (one-time) ───────────────────────────────────────
if [ "${ARMBUILDERX_INIT:-0}" = "1" ] || [ ! -f "$PACK_INDEX" ]; then
    if [ ! -f "$PACK_FILE" ]; then
        err "Pack file not found: $PACK_FILE"
        exit 1
    fi
    info "Initializing armbuilderx pack (one-time setup) ..."
    armbuilderx init --pack "$PACK_FILE"
else
    info "Pack already initialized, skipping init."
fi

# ── Step 3: Generate build system ─────────────────────────────────────────────
info "Generating build system for: $PROJECT_NAME"
armbuilderx generate "$PROJECT_DIR"

# ── Step 4: Build ─────────────────────────────────────────────────────────────
info "Building $PROJECT_NAME ..."
armbuilderx build "$PROJECT_DIR" --clean

# ── Result ────────────────────────────────────────────────────────────────────
echo ""
if [ -f "$OUT_DIR/$PROJECT_NAME.hex" ]; then
    HEX_SIZE=$(stat -f%z "$OUT_DIR/$PROJECT_NAME.hex" 2>/dev/null || stat -c%s "$OUT_DIR/$PROJECT_NAME.hex")
    BIN_SIZE=$(stat -f%z "$OUT_DIR/$PROJECT_NAME.bin" 2>/dev/null || stat -c%s "$OUT_DIR/$PROJECT_NAME.bin")
    info "Build succeeded."
    echo "    HEX : $OUT_DIR/$PROJECT_NAME.hex  (${HEX_SIZE} bytes)"
    echo "    BIN : $OUT_DIR/$PROJECT_NAME.bin  (${BIN_SIZE} bytes)"
    echo ""
    echo "    Flash with: ./flash_gr5515.sh $OUT_DIR/$PROJECT_NAME.hex"
else
    err "Build finished but firmware not found under: $OUT_DIR"
    exit 1
fi
