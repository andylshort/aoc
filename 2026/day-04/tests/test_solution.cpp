#include "solution.hpp"
#include "test.hpp"

namespace {

constexpr std::string_view example = R"(
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
)";

} // namespace

TEST(min_instructions, full_repeat) {
    EXPECT_EQ(day04::calculate_min_instructions("rgbrgbrgbr"), 3);
}

TEST(min_instructions, leading_illegible) {
    EXPECT_EQ(day04::calculate_min_instructions("?rv"), 2);
}

TEST(min_instructions, sparse_five) {
    EXPECT_EQ(day04::calculate_min_instructions("o??v???y"), 5);
}

TEST(min_instructions, sparse_four) {
    EXPECT_EQ(day04::calculate_min_instructions("??bg?v??"), 4);
}

TEST(min_instructions, single_known) {
    EXPECT_EQ(day04::calculate_min_instructions("??b?????"), 1);
}

TEST(min_instructions, all_illegible) {
    EXPECT_EQ(day04::calculate_min_instructions("???"), 1);
}

TEST(part1, list) {
    EXPECT_EQ(day04::part1(example), 16);
}

TEST(part2, example) {
    EXPECT_EQ(day04::part2(example), 0);
}
