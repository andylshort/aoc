#include "buttons.hpp"
#include "solution.hpp"
#include "test.hpp"

#include <stdexcept>
#include <vector>

namespace {

constexpr std::string_view example = R"(
[9] [*9] [/2] [1->9] [oct] [bksp]
)";

// The harness can't print a std::variant, so EXPECT_EQ on the bool instead.
bool throws(std::string_view token) {
    try {
        day05::parse_button(token);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

} // namespace

TEST(lex, brackets_only) {
    const auto tokens = day05::lex(" [9]  [*9]\n[1->9] ");
    EXPECT_EQ((tokens == std::vector<std::string_view>{"9", "*9", "1->9"}), true);
}

TEST(parse, every_button_kind) {
    using namespace day05;
    const std::vector<Button> expected{
        Append{9}, Multiply{9}, Divide{2}, Replace{'1', '9'}, Octal{}, Backspace{},
    };
    EXPECT_EQ(parse(example) == expected, true);
}

TEST(parse, multi_digit) {
    using namespace day05;
    EXPECT_EQ(parse_button("33") == Button{Append{33}}, true);
    EXPECT_EQ(parse_button("*11") == Button{Multiply{11}}, true);
    EXPECT_EQ((parse_button("0->8") == Button{Replace{'0', '8'}}), true);
}

TEST(parse, rejects_unknown) {
    EXPECT_EQ(throws("hex"), true);
    EXPECT_EQ(throws("*"), true);
    EXPECT_EQ(throws("1->"), true);
    EXPECT_EQ(throws("12a"), true);
    EXPECT_EQ(throws("12->3"), true);
}

TEST(to_text, round_trip) {
    EXPECT_EQ(day05::to_text(day05::parse(example)), "[9] [*9] [/2] [1->9] [oct] [bksp]");
}

TEST(part1, example) {
    EXPECT_EQ(day05::part1(example), 4268);
}

TEST(part2, example) {
    EXPECT_EQ(day05::part2(example), 35332647);
}
