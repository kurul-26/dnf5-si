#include <dlfcn.h>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>

#include "size_format.hpp"

namespace {

// Returns false if DNF5_SI_UNITS=0 is set in the environment.
bool is_enabled() {
    const char* env = std::getenv("DNF5_SI_UNITS");
    if (env != nullptr) {
        return std::strcmp(env, "0") != 0;
    }
    return true;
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
    return dnf5_si::format_size_si(num);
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
    return dnf5_si::to_size_si(num);
}

} // namespace libdnf5::cli::utils::units