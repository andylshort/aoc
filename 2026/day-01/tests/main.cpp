#include "test.hpp"

#include <cstdlib>
#include <print>

int main() {
    std::size_t failed_cases = 0;
    for (const auto& [name, fn] : test::registry()) {
        const int before = test::failures();
        fn();
        const bool ok = test::failures() == before;
        failed_cases += !ok;
        std::println("[{}] {}", ok ? " OK " : "FAIL", name);
    }
    const auto total = test::registry().size();
    std::println("\n{}/{} tests passed", total - failed_cases, total);
    return failed_cases == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
