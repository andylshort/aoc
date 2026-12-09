#include "solution.hpp"
#include "test.hpp"

namespace {

constexpr std::string_view example = R"(
7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
)";

} // namespace

TEST(part1, get_graph_centre) {
    EXPECT_EQ(day06::part1(example), 6);
}

TEST(part2, orient_example) {
    const day06::Anchors anchors{{{11, 20}, {10, 22}, {12, 20}}};
    const day06::Coord expected{12, 22};
    EXPECT_EQ(day06::part2(example, anchors, 7), expected);
}
