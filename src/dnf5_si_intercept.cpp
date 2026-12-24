#include <dlfcn.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <utility>

namespace {

// Returns false if DNF5_SI_UNITS=0 is set in the environment.
bool is_enabled() {
    const char* env = std::getenv("DNF5_SI_UNITS");
    if (env != nullptr) {
        return std::strcmp(env, "0") != 0;
    }
    return true;
}

// Format a byte count using decimal (SI, 1000-based) units.
std::string format_size_si(int64_t num) {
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
std::pair<float, const char*> to_size_si(int64_t num) {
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

} // namespace

// Intercept libdnf5::cli::utils::units::format_size_aligned().
// Keeping the exact namespace and signature makes the C++ compiler emit the
// same mangled symbol that libdnf5-cli expects.
namespace libdnf5::cli::utils::units {

std::string format_size_aligned(int64_t num) {
    if (!is_enabled()) {
        using Func = std::string(*)(int64_t);
        static Func original = nullptr;
        if (!original) {
            original = reinterpret_cast<Func>(
                dlsym(RTLD_NEXT,
                      "_ZN7libdnf53cli5utils5units19format_size_alignedB5cxx11El")
            );
        }
        if (original) {
            return original(num);
        }
        return std::to_string(num) + " B";
    }
    return format_size_si(num);
}

// Intercept libdnf5::cli::utils::units::to_size().
std::pair<float, const char*> to_size(int64_t num) {
    if (!is_enabled()) {
        using Func = std::pair<float, const char*>(*)(int64_t);
        static Func original = nullptr;
        if (!original) {
            original = reinterpret_cast<Func>(
                dlsym(RTLD_NEXT, "_ZN7libdnf53cli5utils5units7to_sizeEl")
            );
        }
        if (original) {
            return original(num);
        }
        return {static_cast<float>(num), "B"};
    }
    return to_size_si(num);
}

} // namespace libdnf5::cli::utils::units