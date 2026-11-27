#!/usr/bin/env bash
# flash_gr5515.sh — macOS J-Link flash & verify script for GR5515 (GOODIX)
# Usage:
#   ./flash_gr5515.sh [path/to/app.hex]
#   ./flash_gr5515.sh path/to/app.bin [0x01002000]
# Env overrides:
#   JLINK_SPEED=2000   SWD clock in kHz (default: 1000)
#   GR5515_FLM=...     Override FLM path

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

FW="${1:-$SCRIPT_DIR/projects/peripheral/gpio/app_gpio/GCC/out/app_gpio/GR551x/Debug/app_gpio.hex}"
BIN_ADDR="${2:-0x01002000}"
SPEED="${JLINK_SPEED:-1000}"
FLM_SRC="${GR5515_FLM:-$SCRIPT_DIR/build/gcc/GR5xxx_16MB_Flash_Jflash.FLM}"

# ── Locate JLinkExe ──────────────────────────────────────────────────────────
if command -v JLinkExe >/dev/null 2>&1; then
    JLINK_BIN="$(command -v JLinkExe)"
elif [ -x "/Applications/SEGGER/JLink/JLinkExe" ]; then
    JLINK_BIN="/Applications/SEGGER/JLink/JLinkExe"
else
    echo "ERROR: JLinkExe not found in PATH or /Applications/SEGGER/JLink/" >&2
    exit 1
fi

# ── Validate inputs ──────────────────────────────────────────────────────────
if [ ! -f "$FW" ]; then
    echo "ERROR: Firmware not found: $FW" >&2
    exit 1
fi
if [ ! -f "$FLM_SRC" ]; then
    echo "ERROR: Flash loader not found: $FLM_SRC" >&2
    exit 1
fi

# ── Prepare temp workspace ───────────────────────────────────────────────────
TMP_DIR="$(mktemp -d /tmp/gr5515_flash.XXXXXX)"
trap 'rm -rf "$TMP_DIR"' EXIT
JLINK_CMD="$TMP_DIR/flash.jlink"
VERIFY_BIN="$TMP_DIR/verify.bin"
TMP_XML="$TMP_DIR/JLinkDevices.xml"

# ── Install / refresh custom J-Link device definition ────────────────────────
DEVICE_NAME="GR5515_Jflash"
FLM_NAME="$(basename "$FLM_SRC")"
JLINK_DEVICES_DIR="$HOME/Library/Application Support/SEGGER/JLinkDevices/GR5515"
JLINK_FLM_DST="$JLINK_DEVICES_DIR/$FLM_NAME"
JLINK_XML="$JLINK_DEVICES_DIR/JLinkDevices.xml"

mkdir -p "$JLINK_DEVICES_DIR"
if ! cmp -s "$FLM_SRC" "$JLINK_FLM_DST" 2>/dev/null; then
    cp -f "$FLM_SRC" "$JLINK_FLM_DST"
fi

cat > "$TMP_XML" <<XML
<Database>
  <Device>
    <ChipInfo Vendor="GOODIX"
              Name="${DEVICE_NAME}"
              Core="JLINK_CORE_CORTEX_M4"
              WorkRAMAddr="0x30000000"
              WorkRAMSize="0x00008000" />
    <FlashBankInfo Name="QSPI Flash"
                   BaseAddr="0x01000000"
                   MaxSize="0x01000000"
                   Loader="${FLM_NAME}"
                   LoaderType="FLASH_ALGO_TYPE_OPEN"
                   AlwaysPresent="1" />
  </Device>
</Database>
XML

if ! cmp -s "$TMP_XML" "$JLINK_XML" 2>/dev/null; then
    cp -f "$TMP_XML" "$JLINK_XML"
fi

# ── Parse firmware range & export flat binary for verifybin ──────────────────
EXT="${FW##*.}"
RANGE_INFO="$(python3 - "$FW" "$EXT" "$BIN_ADDR" "$VERIFY_BIN" <<'PY'
import os, sys

fw_path, ext, bin_addr_str, verify_bin_path = sys.argv[1], sys.argv[2].lower(), sys.argv[3], sys.argv[4]
SECTOR = 0x1000

if ext == "hex":
    upper = 0
    mem = {}
    with open(fw_path, "r", encoding="ascii") as f:
        for line in f:
            line = line.strip()
            if not line.startswith(":"):
                continue
            cnt = int(line[1:3], 16)
            addr = int(line[3:7], 16)
            rtype = int(line[7:9], 16)
            if rtype == 0 and cnt > 0:
                data = bytes.fromhex(line[9:9 + cnt * 2])
                base = upper + addr
                for i, b in enumerate(data):
                    mem[base + i] = b
            elif rtype == 2:
                upper = int(line[9:13], 16) << 4
            elif rtype == 4:
                upper = int(line[9:13], 16) << 16
    if not mem:
        sys.exit("ERROR: Empty or invalid Intel HEX file")
    min_a = min(mem)
    max_a = max(mem) + 1
    with open(verify_bin_path, "wb") as out:
        out.write(bytes(mem.get(a, 0xFF) for a in range(min_a, max_a)))
elif ext == "bin":
    min_a = int(bin_addr_str, 0)
    size = os.path.getsize(fw_path)
    if size == 0:
        sys.exit("ERROR: Empty binary file")
    max_a = min_a + size
else:
    sys.exit(f"ERROR: Unsupported firmware format: .{ext} (use .hex or .bin)")

erase_start = min_a & ~(SECTOR - 1)
erase_end = ((max_a + SECTOR - 1) & ~(SECTOR - 1)) - 1
print(f"0x{erase_start:08X} 0x{erase_end:08X} 0x{min_a:08X} {max_a - min_a}")
PY
)"
read -r ERASE_START ERASE_END LOAD_START FW_SIZE <<< "$RANGE_INFO"

case "$EXT" in
    hex|HEX)
        LOAD_CMD="loadfile \"${FW}\""
        VERIFY_CMD="verifybin \"${VERIFY_BIN}\", ${LOAD_START}"
        ;;
    bin|BIN)
        LOAD_CMD="loadbin \"${FW}\", ${LOAD_START}"
        VERIFY_CMD="verifybin \"${FW}\", ${LOAD_START}"
        ;;
    *)
        echo "ERROR: Unsupported firmware format: .${EXT}" >&2
        exit 1
        ;;
esac

# ── Generate J-Link Commander script ─────────────────────────────────────────
printf '%s\n' \
    "r" \
    "h" \
    "erase ${ERASE_START}, ${ERASE_END}" \
    "exec SetVerifyDownload=0" \
    "${LOAD_CMD}" \
    "r" \
    "g" \
    "sleep 150" \
    "h" \
    "${VERIFY_CMD}" \
    "r" \
    "g" \
    "q" > "$JLINK_CMD"

# ── Execute Flash & Verify ───────────────────────────────────────────────────
echo ">>> Flashing GR5515"
echo "    Firmware : $FW (${FW_SIZE} bytes @ ${LOAD_START})"
echo "    Erase    : ${ERASE_START} .. ${ERASE_END} (4KB aligned)"
echo "    Loader   : ${FLM_NAME}"
echo "    Device   : ${DEVICE_NAME} via SWD @ ${SPEED}kHz"
echo ""

"$JLINK_BIN" \
    -Device "$DEVICE_NAME" \
    -If SWD \
    -Speed "$SPEED" \
    -AutoConnect 1 \
    -NoGui 1 \
    -ExitOnError 1 \
    -CommandFile "$JLINK_CMD"

echo ""
echo ">>> Flash & Verify OK."
