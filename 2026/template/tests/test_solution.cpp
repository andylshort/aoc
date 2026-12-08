#include "solution.hpp"
#include "test.hpp"

namespace {

constexpr std::string_view example = R"(
)";

} // namespace

TEST(part1, example) {
    EXPECT_EQ(dayNN::part1(example), 0);
}

TEST(part2, example) {
    EXPECT_EQ(dayNN::part2(example), 0);
}
