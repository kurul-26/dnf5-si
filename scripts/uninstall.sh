#!/bin/bash
set -e

# By default, preserve the system configuration in /etc/dnf5-si/config.
# Use --purge to also remove configuration files.
PURGE=0
if [ "$1" = "--purge" ]; then
    PURGE=1
fi

sudo rm -f /usr/local/bin/dnf5
sudo rm -f /usr/local/bin/dnf
sudo rm -f /usr/lib64/dnf5-si/libdnf5-si.so

if [ "$PURGE" = "1" ]; then
    sudo rm -f /etc/dnf5-si/config
    echo "Configuration removed."
else
    if [ -f /etc/dnf5-si/config ]; then
        echo "Configuration preserved: /etc/dnf5-si/config"
        echo "Use --purge to remove it as well."
    fi
fi

sudo rmdir --ignore-fail-on-non-empty /usr/lib64/dnf5-si /etc/dnf5-si 2>/dev/null || true

echo "✅ dnf5-si uninstalled."