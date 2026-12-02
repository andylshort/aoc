#include "solution.hpp"
#include "test.hpp"

TEST(part1, single_repeated_waypoint) { EXPECT_EQ(day02::part1("obbvb"), 16); }
TEST(part1, already_in_order)         { EXPECT_EQ(day02::part1("roygbv"), 11); }
TEST(part1, reverse_order)            { EXPECT_EQ(day02::part1("vbgyor"), 30); }
TEST(part1, same_colour_repeated)     { EXPECT_EQ(day02::part1("vvvvvv"), 35); }

TEST(part2, rearrange_rybryb) {
    EXPECT_EQ(day02::rearrange_program("rybryb"), "rrbbyy");
}
TEST(part2, rearrange_vrvbvg) {
    EXPECT_EQ(day02::rearrange_program("vrvbvg"), "rvvvbg");
}

TEST(part2, rybryb) { EXPECT_EQ(day02::part2("rybryb"), 32); }
TEST(part2, vrvbvg) { EXPECT_EQ(day02::part2("vrvbvg"), 33); }
TEST(part2, groovyyoyo) { EXPECT_EQ(day02::part2("groovyyoyo"), 55); }
TEST(part2, roygbvroygbvroygbv) { EXPECT_EQ(day02::part2("roygbvroygbvroygbv"), 103); }
