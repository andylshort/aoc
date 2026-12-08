#include "solution.hpp"

#include <algorithm>
#include <numeric>
#include <set>
#include <string_view>
#include <variant>
#include <vector>

#include "buttons.hpp"

#include <iostream>

namespace day05 {

std::int64_t toOctalInt(std::int64_t n) {
    std::int64_t octal = 0;
    std::int64_t place = 1;

    while (n != 0) {
        octal += (n % 8) * place;
        n /= 8;
        place *= 10;
    }

    return octal;
}

// Used for populating the visitor pattern
template <typename... Fs>
struct overloaded : Fs... { using Fs::operator()...; };


std::int64_t part1(std::string_view input) {
    std::vector<Button> buttons = parse(input);

    std::vector<Button> first_buttons;
    for (const auto& button : buttons) {
        if (std::holds_alternative<Append>(button)) {
            first_buttons.push_back(button);
        }
        if (std::holds_alternative<Replace>(button)) {
            first_buttons.push_back(button);
        }
    }

    // All combos of _up to_ 3 buttons
    std::set<std::vector<Button>> combos;
    for (const auto& append_button : first_buttons) {
        combos.insert({append_button});
        for (const auto& button1 : buttons) {
            combos.insert({append_button, button1});
            for (const auto& button2 : buttons) {
                combos.insert({append_button, button1, button2});
            }
        }
    }

    std::set<std::int64_t> numbers;
    for (const auto& combo : combos) {
        std::int64_t possible_num = 0;
        for (const auto& button : combo) {
            std::visit(overloaded{
                [&possible_num](const Append& a) { possible_num = possible_num * 10 + a.value; },
                [&possible_num](const Multiply& m) { possible_num *= m.value; },
                [&possible_num](const Divide& d) { possible_num /= d.value; },
                [&possible_num](const Replace& r) {
                    std::string s = std::to_string(possible_num);
                    std::replace(s.begin(), s.end(),
                        static_cast<char>(0 + r.from),
                        static_cast<char>(0 + r.to)
                    );
                    possible_num = stoi(s);
                },
                [&possible_num](const Octal&) { possible_num = toOctalInt(possible_num); },
                [&possible_num](const Backspace&) { possible_num /= 10; },
            }, button);
        }
        numbers.insert(possible_num);
    }

    return std::accumulate(numbers.begin(), numbers.end(), std::int64_t{0});
}

std::int64_t part2(std::string_view input) {
    std::vector<Button> buttons = parse(input);

    std::vector<Button> first_buttons;
    for (const auto& button : buttons) {
        if (std::holds_alternative<Append>(button)) {
            first_buttons.push_back(button);
        }
        if (std::holds_alternative<Replace>(button)) {
            first_buttons.push_back(button);
        }
    }

    // All combos of _up to_ 3 buttons
    std::set<std::vector<Button>> combos;
    for (const auto& append_button : first_buttons) {
        combos.insert({append_button});
        for (const auto& button1 : buttons) {
            combos.insert({append_button, button1});
            for (const auto& button2 : buttons) {
                combos.insert({append_button, button1, button2});
            }
        }
    }

    std::set<std::int64_t> numbers;
    for (const auto& combo : combos) {
        std::int64_t possible_num = 0;
        for (const auto& button : combo) {
            std::visit(overloaded{
                [&possible_num](const Append& a) { possible_num = possible_num * 10 + a.value; },
                [&possible_num](const Multiply& m) { possible_num *= m.value; },
                [&possible_num](const Divide& d) { possible_num /= d.value; },
                [&possible_num](const Replace& r) {
                    std::string s = std::to_string(possible_num);
                    std::replace(s.begin(), s.end(),
                        static_cast<char>(0 + r.from),
                        static_cast<char>(0 + r.to)
                    );
                    possible_num = stoi(s);
                },
                [&possible_num](const Octal&) { possible_num = toOctalInt(possible_num); },
                [&possible_num](const Backspace&) { possible_num /= 10; },
            }, button);
        }
        numbers.insert(possible_num);

//        std::cout << possible_num << ": " << day05::to_text(combo) << std::endl;
    }

    return std::accumulate(numbers.begin(), numbers.end(), std::int64_t{0});
}

} // namespace day05
