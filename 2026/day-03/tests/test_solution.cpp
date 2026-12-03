#include "solution.hpp"
#include "test.hpp"

// One square each.

TEST(part1, one_square_corners) {
    EXPECT_EQ(day03::part1(R"(#...#
.....
.....
.....
#...#
)"), 1);
}

TEST(part1, one_square_offset) {
    EXPECT_EQ(day03::part1(R"(.#..#
.....
.....
.#..#
.....
)"), 1);
}

TEST(part1, one_square_adjacent) {
    EXPECT_EQ(day03::part1(R"(.....
.....
.##..
.##..
.....
)"), 1);
}

TEST(part1, one_square_dense) {
    EXPECT_EQ(day03::part1(R"(#.###
.##.#
##.##
.#.#.
.##.#
)"), 1);
}

// Two squares each.

TEST(part1, two_squares_nested) {
    EXPECT_EQ(day03::part1(R"(#..#
.##.
.##.
#..#
)"), 2);
}

TEST(part1, two_squares_sharing_corner) {
    EXPECT_EQ(day03::part1(R"(#...#
.....
..#.#
.....
#.#.#
)"), 2);
}

TEST(part1, two_squares_7x7) {
    EXPECT_EQ(day03::part1(R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#
)"), 2);
}

TEST(part1, two_squares_small) {
    EXPECT_EQ(day03::part1(R"(.##..
.##.#
.....
#.##.
..##.
)"), 2);
}

// Larger counts.

TEST(part1, five_squares_four_small_one_large) {
    EXPECT_EQ(day03::part1(R"(#.#.#
.....
#.#.#
.....
#.#.#
)"), 5);
}

TEST(part1, thirty_squares_full_grid) {
    EXPECT_EQ(day03::part1(R"(#####
#####
#####
#####
#####
)"), 30);
}

// Part 2: one square each.

TEST(part2, one_square_corners) {
    EXPECT_EQ(day03::part2(R"(#...#
.....
.....
.....
#...#
)"), 1);
}

TEST(part2, one_square_tilted) {
    EXPECT_EQ(day03::part2(R"(.#...
....#
.....
#....
...#.
)"), 1);
}

TEST(part2, one_square_diamond) {
    EXPECT_EQ(day03::part2(R"(..#..
.....
#...#
.....
..#..
)"), 1);
}

TEST(part2, one_square_tilted_7x7) {
    EXPECT_EQ(day03::part2(R"(....#..
.......
#......
.......
......#
.......
..#....
)"), 1);
}

// Part 2: six squares each (four small, one medium, one large).

TEST(part2, six_squares_upright) {
    EXPECT_EQ(day03::part2(R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#
)"), 6);
}

TEST(part2, six_squares_tilted) {
    EXPECT_EQ(day03::part2(R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..
)"), 6);
}

// Part 2: larger counts.

TEST(part2, five_squares_dense) {
    EXPECT_EQ(day03::part2(R"(#.###
.##.#
##.##
.#.#.
.##.#
)"), 5);
}

TEST(part2, full_grid_196_squares) {
    EXPECT_EQ(day03::part2(R"(#######
#######
#######
#######
#######
#######
#######
)"), 196);
}
