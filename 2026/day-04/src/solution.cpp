#include "solution.hpp"

#include <ranges>
#include <set>
#include <string>
#include <string_view>

// #include <iostream>
// #include <format>

namespace day04 {

std::int64_t calculate_min_instructions(std::string barcode) {
    std::set<char> known_chars = barcode
        | std::views::filter([](char c) { return c != '?'; })
        | std::ranges::to<std::set>();


    std::size_t k = 1;
    for (; k < barcode.size(); ++k) {
        if (k < known_chars.size()) continue;

        bool all_singular = true;

        std::size_t j = 0;
        for (; j <= k - 1; ++j) {
            std::set<char> chars;
            for (std::size_t i = j; i < barcode.size(); i += k) {
                if (barcode[i] == '?') continue;
                chars.insert(barcode[i]);
            }
            all_singular &= chars.size() <= 1;
        }
        if (all_singular) break;
    }
    return static_cast<int>(k);
}

// Generate the shortest sequence of instructions to produce the desired pattern
// e.g. rgbrgbrgbr -> rgb
// It prints circularly until the desired sequence is emitted (it can stop part way).
// can have broken/illegal character '?' in.
std::int64_t part1(std::string_view input) {
    std::int64_t sum = 0;
    for (auto line_range : input | std::views::split('\n')) {
        std::string line { std::string_view(line_range) };
        if (line.empty()) continue;

        sum += calculate_min_instructions(line);
    }
    return sum;
}

std::int64_t part2(std::string_view input) {
    std::string one_line { input };
    std::erase(one_line, '\n');
    return calculate_min_instructions(one_line);
}

} // namespace day04
