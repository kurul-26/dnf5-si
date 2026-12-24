#!/bin/bash
LIB_PATH="/usr/lib64/dnf5-si/libdnf5-si.so"
REAL_DNF5="/usr/bin/dnf5"
SYS_CONFIG="/etc/dnf5-si/config"
USER_CONFIG="${HOME}/.config/dnf5-si/config"

enabled="yes"

if [ -r "$SYS_CONFIG" ]; then . "$SYS_CONFIG"; fi
if [ -r "$USER_CONFIG" ]; then . "$USER_CONFIG"; fi

if [ -n "${DNF5_SI_UNITS:-}" ]; then
    if [ "$DNF5_SI_UNITS" = "0" ]; then enabled="no"; else enabled="yes"; fi
fi

if [ "$enabled" = "yes" ] && [ -r "$LIB_PATH" ]; then
    LD_PRELOAD="$LIB_PATH${LD_PRELOAD:+:$LD_PRELOAD}" exec "$REAL_DNF5" "$@"
else
    exec "$REAL_DNF5" "$@"
fi