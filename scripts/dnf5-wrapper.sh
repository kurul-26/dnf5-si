#!/bin/bash
LIB_PATH="/usr/lib64/dnf5-si/libdnf5-si.so"
REAL_DNF5="/usr/bin/dnf5"
SYS_CONFIG="/etc/dnf5-si/config"
USER_CONFIG="${HOME}/.config/dnf5-si/config"

enabled="yes"

# Safely parse a config file. Only the "enabled" key is recognized,
# and only "yes" or "no" values are accepted. Other lines are ignored.
# This avoids executing arbitrary shell code from the config file.
parse_config() {
    local file="$1"
    [ -r "$file" ] || return 0

    local line key value
    while IFS= read -r line || [ -n "$line" ]; do
        # Trim leading/trailing whitespace
        line="${line#"${line%%[![:space:]]*}"}"
        line="${line%"${line##*[![:space:]]}"}"

        # Skip empty lines and comments
        case "$line" in
            ""|\#*) continue ;;
        esac

        # Split on the first '='
        key="${line%%=*}"
        value="${line#*=}"

        # Trim key and value
        key="${key//[[:space:]]/}"
        value="${value//[[:space:]]/}"

        if [ "$key" = "enabled" ]; then
            case "$value" in
                yes|no) enabled="$value" ;;
                *) ;;  # ignore invalid values
            esac
        fi
    done < "$file"
}

parse_config "$SYS_CONFIG"
parse_config "$USER_CONFIG"

if [ -n "${DNF5_SI_UNITS:-}" ]; then
    if [ "$DNF5_SI_UNITS" = "0" ]; then enabled="no"; else enabled="yes"; fi
fi

if [ "$enabled" = "yes" ] && [ -r "$LIB_PATH" ]; then
    LD_PRELOAD="$LIB_PATH${LD_PRELOAD:+:$LD_PRELOAD}" exec "$REAL_DNF5" "$@"
else
    exec "$REAL_DNF5" "$@"
fi