#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_DIR/build"
LIB_SRC="$BUILD_DIR/libdnf5-si.so"
LIB_DST="/usr/lib64/dnf5-si/libdnf5-si.so"
WRAPPER_SRC="$SCRIPT_DIR/dnf5-wrapper.sh"
WRAPPER_DST="/usr/local/bin/dnf5"
CONFIG_SRC="$PROJECT_DIR/config/dnf5-si.conf"
CONFIG_DST="/etc/dnf5-si/config"

if [ ! -f "$LIB_SRC" ]; then
    echo "Error: $LIB_SRC not found. Build it first:"
    echo "  cd $BUILD_DIR && cmake .. && make"
    exit 1
fi

echo "Installing library: $LIB_DST"
sudo install -Dm755 "$LIB_SRC" "$LIB_DST"

echo "Installing wrapper: $WRAPPER_DST"
sudo install -Dm755 "$WRAPPER_SRC" "$WRAPPER_DST"
echo "Installing wrapper: /usr/local/bin/dnf"
sudo install -Dm755 "$WRAPPER_SRC" /usr/local/bin/dnf

if [ -f "$CONFIG_DST" ]; then
    echo "Config already exists, keeping it: $CONFIG_DST"
else
    echo "Installing config: $CONFIG_DST"
    sudo install -Dm644 "$CONFIG_SRC" "$CONFIG_DST"
fi

echo ""
echo "✅ Installation complete."
echo "Test with:  dnf5 download --destdir=/tmp bash"
echo "Disable with: DNF5_SI_UNITS=0 dnf5 ... or set enabled=no in $CONFIG_DST"