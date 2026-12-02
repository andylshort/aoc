#include "solution.hpp"

#include <array>
#include <string>
#include <string_view>

namespace day02 {

namespace {

// Waypoints in clockwise order, starting from 'r'.
constexpr std::string_view ring = "roygbv";
constexpr std::size_t ring_size = ring.size();

} // namespace

std::int64_t part1(std::string_view input) {
    std::int64_t distance = 0;
    std::size_t pos = 0; // start at 'r'

    for (char c : input) {
        const auto target = ring.find(c);
        if (target == std::string_view::npos) {
            continue; // skip newlines and anything else unexpected
        }
        // Clockwise steps in 1..ring_size; landing on the current waypoint is a full loop.
        const auto step = (target + ring_size - pos - 1) % ring_size + 1;
        distance += static_cast<std::int64_t>(step);
        pos = target;
    }

    return distance;
}

std::string rearrange_program(std::string_view program) {
    std::array<std::size_t, ring_size> counts{};
    for (char c : program) {
        const auto idx = ring.find(c);
        if (idx != std::string_view::npos) {
            ++counts[idx];
        }
    }

    // We start at 'r', then work backwards (counter-clockwise) from the
    // furthest waypoint to the closest.
    std::string rearranged;
    rearranged.reserve(program.size());
    for (std::size_t i = 0; i < ring_size; ++i) {
        const auto idx = (ring_size - i) % ring_size;
        rearranged.append(counts[idx], ring[idx]);
    }

    return rearranged;
}

std::int64_t part2(std::string_view input) {
    return part1(rearrange_program(input));
}

} // namespace day02
