#include "size_format.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int failed = 0;

void expect_eq(const std::string& actual, const std::string& expected,
               const char* name) {
    if (actual != expected) {
        std::cerr << "FAIL: " << name << "\n"
                  << "  expected: \"" << expected << "\"\n"
                  << "  actual:   \"" << actual << "\"\n";
        ++failed;
    } else {
        std::cout << "PASS: " << name << "\n";
    }
}

void expect_pair(float actual_value, const char* actual_unit,
                 float expected_value, const char* expected_unit,
                 const char* name) {
    bool ok = std::fabs(actual_value - expected_value) < 0.01f
              && std::string(actual_unit) == expected_unit;
    if (!ok) {
        std::cerr << "FAIL: " << name << "\n"
                  << "  expected: (" << expected_value << ", \""
                  << expected_unit << "\")\n"
                  << "  actual:   (" << actual_value << ", \""
                  << actual_unit << "\")\n";
        ++failed;
    } else {
        std::cout << "PASS: " << name << "\n";
    }
}

} // namespace

int main() {
    using dnf5_si::format_size_si;
    using dnf5_si::to_size_si;

    // format_size_si
    expect_eq(format_size_si(0), "0 B", "format: zero");
    expect_eq(format_size_si(1), "1 B", "format: one byte");
    expect_eq(format_size_si(999), "999 B", "format: 999 bytes");
    expect_eq(format_size_si(1000), "1.0 kB", "format: 1000 bytes");
    expect_eq(format_size_si(1500), "1.5 kB", "format: 1500 bytes");
    expect_eq(format_size_si(999999), "1000.0 kB", "format: 999999 bytes");
    expect_eq(format_size_si(1000000), "1.0 MB", "format: 1 MB");
    expect_eq(format_size_si(1500000), "1.5 MB", "format: 1.5 MB");
    expect_eq(format_size_si(1000000000LL), "1.0 GB", "format: 1 GB");
    expect_eq(format_size_si(1000000000000LL), "1.0 TB", "format: 1 TB");
    expect_eq(format_size_si(1000000000000000LL), "1.0 PB", "format: 1 PB");
    expect_eq(format_size_si(-1), "-1 B", "format: -1 byte");
    expect_eq(format_size_si(-1500), "-1.5 kB", "format: -1500 bytes");

    // to_size_si
    {
        auto [v, u] = to_size_si(0);
        expect_pair(v, u, 0.0f, "B", "to_size: zero");
    }
    {
        auto [v, u] = to_size_si(1500);
        expect_pair(v, u, 1.5f, "kB", "to_size: 1500 bytes");
    }
    {
        auto [v, u] = to_size_si(1500000);
        expect_pair(v, u, 1.5f, "MB", "to_size: 1.5 MB");
    }
    {
        auto [v, u] = to_size_si(-1500);
        expect_pair(v, u, -1.5f, "kB", "to_size: -1500 bytes");
    }

    if (failed > 0) {
        std::cerr << "\n" << failed << " test(s) failed.\n";
        return 1;
    }
    std::cout << "\nAll tests passed.\n";
    return 0;
}