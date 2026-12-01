#include "solution.hpp"

#include <array>
#include <string>
#include <algorithm>
#include <string_view>
#include <ranges>
#include <set>
#include <charconv>

namespace day01 {

std::int64_t part1(std::string_view input) {
    std::array<int, 1000> frequency{};
    for (auto line_range : input | std::views::split('\n')) {
        std::string line { std::string_view(line_range) };
        if (line.empty()) continue;

        std::size_t id = 0;
        std::from_chars(line.data(), line.data() + line.size(), id);
        ++frequency[id];
    }

    std::size_t k = 3;

    std::set<std::size_t> top3;
    for (std::size_t i = 0; i < frequency.size(); i++) {
        if (frequency[i] == 0) continue;
        if (top3.size() < k) {
            top3.insert(i);
            continue;
        }
        auto weakest = std::ranges::min_element(top3, {}, [&](auto id) { return frequency[id]; });
        if (frequency[*weakest] < frequency[i]) {
            top3.erase(weakest);
            top3.insert(i);
        }
    }

    std::int64_t product = 1;
    for (auto i : top3) {
        product *= static_cast<std::int64_t>(i);
    }

    return product;
}

std::int64_t part2(std::string_view input) {
    std::array<int, 1000> frequency{};
    for (auto line_range : input | std::views::split('\n')) {
        std::string line { std::string_view(line_range) };
        if (line.empty()) continue;

        std::size_t id = 0;
        std::from_chars(line.data(), line.data() + line.size(), id);
        ++frequency[id];
    }

    std::size_t k = 3;

    std::set<std::size_t> bottom3;
    for (std::size_t i = 0; i < frequency.size(); i++) {
        if (frequency[i] == 0) continue;
        if (bottom3.size() < k) {
            bottom3.insert(i);
            continue;
        }
        auto strongest = std::ranges::max_element(bottom3, {}, [&](auto id) { return frequency[id]; });
        if (frequency[*strongest] > frequency[i]) {
            bottom3.erase(strongest);
            bottom3.insert(i);
        }
    }

    std::int64_t product = 1;
    for (auto i : bottom3) {
        product *= static_cast<std::int64_t>(i);
    }

    return product;
}

} // namespace day01
