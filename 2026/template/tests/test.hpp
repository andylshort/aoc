#pragma once

// Minimal dependency-free test harness.
//
//   TEST(suite, name) { EXPECT_EQ(actual, expected); }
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

// Tests register themselves from global constructors (see TEST below), and the
// registry lives until exit: both are deliberate, so silence clang about them.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wexit-time-destructors"
inline std::vector<Case>& registry() {
    static std::vector<Case> cases;
    return cases;
}
#pragma clang diagnostic pop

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

#define TEST(suite, name)                                                       \
    static void test_fn_##suite##_##name();                                     \
    _Pragma("clang diagnostic push")                                            \
    _Pragma("clang diagnostic ignored \"-Wglobal-constructors\"")               \
    static const ::test::Registrar test_reg_##suite##_##name{                   \
        #suite "." #name, test_fn_##suite##_##name};                            \
    _Pragma("clang diagnostic pop")                                             \
    static void test_fn_##suite##_##name()

#define EXPECT_EQ(actual, expected) \
    ::test::expect_eq((actual), (expected), #actual ", " #expected)
