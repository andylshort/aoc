#pragma once

// Minimal dependency-free test harness.
//
//   TEST(name) { EXPECT_EQ(actual, expected); }
//
// Tests self-register at static-init time; tests/main.cpp runs them all.

#include <functional>
#include <print>
#include <source_location>
#include <string_view>
#include <vector>

namespace test {

struct Case {
    std::string_view name;
    std::function<void()> fn;
};

inline std::vector<Case>& registry() {
    static std::vector<Case> cases;
    return cases;
}

inline int& failures() {
    static int count = 0;
    return count;
}

struct Registrar {
    Registrar(std::string_view name, std::function<void()> fn) {
        registry().push_back({name, std::move(fn)});
    }
};

template <typename A, typename E>
void expect_eq(const A& actual, const E& expected, std::string_view expr,
               std::source_location loc = std::source_location::current()) {
    if (!(actual == expected)) {
        ++failures();
        std::println(stderr, "  {}:{}: EXPECT_EQ({}) failed\n    actual:   {}\n    expected: {}",
                     loc.file_name(), loc.line(), expr, actual, expected);
    }
}

} // namespace test

#define TEST_CONCAT_(a, b) a##b
#define TEST_CONCAT(a, b) TEST_CONCAT_(a, b)

#define TEST(name)                                                              \
    static void TEST_CONCAT(test_fn_, name)();                                  \
    static const ::test::Registrar TEST_CONCAT(test_reg_, name){                \
        #name, TEST_CONCAT(test_fn_, name)};                                    \
    static void TEST_CONCAT(test_fn_, name)()

#define EXPECT_EQ(actual, expected) \
    ::test::expect_eq((actual), (expected), #actual ", " #expected)
