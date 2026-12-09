#pragma once

#include <array>
#include <cstdint>
#include <string_view>
#include <utility>

namespace day06 {

// Each part takes the raw puzzle text so tests can feed in the example
// input directly, without touching the filesystem.
std::int64_t part1(std::string_view input);
// x, y
using Coord = std::pair<std::int64_t, std::int64_t>;

// Where lights 1, 2 and 3 must end up, in that order.
using Anchors = std::array<Coord, 3>;

// Coordinates of light `target_id` once the grid is oriented so that
// lights 1, 2 and 3 sit at `anchors`.
Coord part2(std::string_view input, const Anchors& anchors, std::int64_t target_id);

} // namespace day06
