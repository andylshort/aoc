#include "solution.hpp"

#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <string_view>
#include <ranges>

namespace day01 {

std::int64_t part1(std::string_view input) {
    std::map<std::string, int> frequency;
    for (auto line_range : input | std::views::split('\n')) {
        std::string id { std::string_view(line_range) };
        if (id.empty()) continue;

        ++frequency[id];
    }

    std::size_t k = 3;

    std::vector<std::pair<std::string, int>> items(frequency.begin(), frequency.end());

    std::partial_sort(items.begin(), items.begin() + (int)k, items.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second; 
        });

    int product = 1;
    for (std::size_t i = 0; i < k && i < items.size(); ++i) {
        product *= stoi(items[i].first);
    }

    return product;
}

std::int64_t part2(std::string_view input) {
    std::map<std::string, int> frequency;
    for (auto line_range : input | std::views::split('\n')) {
        std::string id { std::string_view(line_range) };
        if (id.empty()) continue;

        ++frequency[id];
    }

    std::size_t k = 3;

    std::vector<std::pair<std::string, int>> items(frequency.begin(), frequency.end());

    std::partial_sort(items.begin(), items.begin() + (int)k, items.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second; 
        });

    int product = 1;
    for (std::size_t i = 0; i < k && i < items.size(); ++i) {
        product *= stoi(items[i].first);
    }

    return product;
}

} // namespace day01
