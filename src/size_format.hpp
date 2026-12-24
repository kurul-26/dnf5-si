#pragma once

#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>

namespace dnf5_si {

// Format a byte count using decimal (SI, 1000-based) units.
inline std::string format_size_si(int64_t num) {
    if (num < 0) return "-" + format_size_si(-num);
    if (num == 0) return "0 B";

    const char* units[] = {"B", "kB", "MB", "GB", "TB", "PB"};
    int unit_index = 0;
    double size = static_cast<double>(num);

    while (size >= 1000.0 && unit_index < 5) {
        size /= 1000.0;
        ++unit_index;
    }

    char buffer[64];
    if (unit_index == 0) {
        std::snprintf(buffer, sizeof(buffer), "%.0f %s", size, units[unit_index]);
    } else {
        std::snprintf(buffer, sizeof(buffer), "%.1f %s", size, units[unit_index]);
    }
    return std::string(buffer);
}

// Split a byte count into (value, unit) using decimal (SI, 1000-based) units.
inline std::pair<float, const char*> to_size_si(int64_t num) {
    if (num < 0) {
        auto res = to_size_si(-num);
        res.first = -res.first;
        return res;
    }
    if (num == 0) return {0.0f, "B"};

    const char* units[] = {"B", "kB", "MB", "GB", "TB", "PB"};
    int unit_index = 0;
    double size = static_cast<double>(num);

    while (size >= 1000.0 && unit_index < 5) {
        size /= 1000.0;
        ++unit_index;
    }
    return {static_cast<float>(size), units[unit_index]};
}

} // namespace dnf5_si