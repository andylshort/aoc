#include "solution.hpp"

#include <string_view>
#include <vector>

namespace day03 {

namespace {

struct Coord { int r; int c; };

} // namespace

std::int64_t part1(std::string_view input) {
    // input is a 1d stream of characters, so makes more sense to
    // implement strided access rather than cram it into a weird
    // data structure.
    const int width = static_cast<int>(input.find('\n'));
    const int stride = width + 1; // Line the line terminating '\n'
    const int height = static_cast<int>(input.size()) / stride;

    std::int64_t num_squares = 0;

    auto char_at = [&](int r, int c) { return input[static_cast<std::size_t>(r * stride + c)]; };

    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            char sq = char_at(r, c);
            if (sq != '#') continue;

            for (int k = 1; r + k < height && c + k < width; ++k) {
                if (char_at(r, c + k) == '#' &&
                    char_at(r + k, c) == '#' &&
                    char_at(r + k, c + k) == '#') {
                    num_squares += 1;
                }
            }
        }
    }

    return num_squares;
}

std::int64_t part2(std::string_view input) {
    const int width = static_cast<int>(input.find('\n'));
    const int stride = width + 1; // Line the line terminating '\n'
    const int height = static_cast<int>(input.size()) / stride;

    std::int64_t num_squares = 0;

    auto char_at = [&](int r, int c) { return input[static_cast<std::size_t>(r * stride + c)]; };

    std::vector<std::pair<int, int>> hashes;

    // Populate the vector first to find all #'s
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            if (char_at(r, c) == '#') {
                hashes.push_back({r, c});
            }
        }
    }

    // Look through edges and identify remaining vertices
    for (std::size_t i = 0; i < hashes.size(); ++i) {
        for (std::size_t j = i + 1; j < hashes.size(); ++j) {
            auto [r1, c1] = hashes[i];
            auto [r2, c2] = hashes[j];

            int dr = r2 - r1;
            int dc = c2 - c1;

            // If c3 would be off the left edge, we don't bother
            if (dr > c1) break;
            if (dc <= 0) continue;

            int r3 = r1 + dc, c3 = c1 - dr, r4 = r2 + dc, c4 = c2 - dr;

            if (r3 >= height || c3 < 0 ||
                r4 >= height || c4 < 0) {
                continue;
            }

            if (char_at(r3, c3) == '#' &&
                char_at(r4, c4) == '#') {
                num_squares += 1;
            }
        }
    }

    return num_squares;
}

} // namespace day03
