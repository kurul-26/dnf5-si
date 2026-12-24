#!/bin/bash
set -e

sudo rm -f /usr/local/bin/dnf5
sudo rm -f /usr/lib64/dnf5-si/libdnf5-si.so
sudo rm -f /etc/dnf5-si/config
sudo rmdir --ignore-fail-on-non-empty /usr/lib64/dnf5-si /etc/dnf5-si 2>/dev/null || true

echo "✅ dnf5-si uninstalled."