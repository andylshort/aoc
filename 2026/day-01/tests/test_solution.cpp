#include "solution.hpp"
#include "test.hpp"

namespace {

constexpr std::string_view example = R"(
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

} // namespace

TEST(part1, example) {
    EXPECT_EQ(day01::part1(example), 186276);
}

TEST(part2, example) {
    EXPECT_EQ(day01::part2(example), 193050);
}
