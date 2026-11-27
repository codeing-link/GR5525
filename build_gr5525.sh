#!/usr/bin/env bash
# build_gr5525.sh — Build a GR5525 project using GCC Makefile
#
# Usage:
#   ./build_gr5525.sh <project_dir>
#
# Examples:
#   ./build_gr5525.sh projects/peripheral/gpio/app_gpio
#
# Build output:
#   <project_dir>/build/<project>.hex
#   <project_dir>/build/<project>.bin

set -e

# ── Config ────────────────────────────────────────────────────────────────────
SDK_DIR="$(cd "$(dirname "$0")" && pwd)"

# ── Colors ────────────────────────────────────────────────────────────────────
RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[0;33m'; NC='\033[0m'
info() { echo -e "${GREEN}>>>${NC} $*"; }
warn() { echo -e "${YELLOW}[WARN]${NC} $*" >&2; }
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
GCC_DIR="$PROJECT_DIR/GCC"
OUT_DIR="$GCC_DIR/out"

if [ ! -f "$GCC_DIR/Makefile" ]; then
    err "Makefile not found: $GCC_DIR/Makefile"
    err "This script only works with GCC Makefile projects"
    exit 1
fi

# ── Check GCC toolchain ───────────────────────────────────────────────────────
if ! command -v arm-none-eabi-gcc &>/dev/null; then
    err "arm-none-eabi-gcc not found in PATH"
    err "Please install ARM GCC toolchain"
    err "  brew install --cask gcc-arm-embedded"
    exit 1
fi

GCC_VERSION=$(arm-none-eabi-gcc --version | head -n1)
info "Using: $GCC_VERSION"

# ── Clean previous build ──────────────────────────────────────────────────────
if [ -d "$OUT_DIR" ]; then
    info "Cleaning previous build output..."
    rm -rf "$OUT_DIR"
fi

# ── Build ─────────────────────────────────────────────────────────────────────
info "Building $PROJECT_NAME for GR5525..."
cd "$GCC_DIR"
make -j$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)

# ── Result ────────────────────────────────────────────────────────────────────
echo ""
if [ -f "$OUT_DIR/$PROJECT_NAME.hex" ]; then
    HEX_SIZE=$(stat -f%z "$OUT_DIR/$PROJECT_NAME.hex" 2>/dev/null || stat -c%s "$OUT_DIR/$PROJECT_NAME.hex")
    BIN_SIZE=$(stat -f%z "$OUT_DIR/$PROJECT_NAME.bin" 2>/dev/null || stat -c%s "$OUT_DIR/$PROJECT_NAME.bin")
    info "Build succeeded."
    echo "    HEX : $OUT_DIR/$PROJECT_NAME.hex  (${HEX_SIZE} bytes)"
    echo "    BIN : $OUT_DIR/$PROJECT_NAME.bin  (${BIN_SIZE} bytes)"
    echo ""
    echo "    Flash with: ./flash_gr5525.sh $OUT_DIR/$PROJECT_NAME.hex"
else
    err "Build finished but firmware not found in: $OUT_DIR"
    exit 1
fi
