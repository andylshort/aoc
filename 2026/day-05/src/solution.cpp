#include "solution.hpp"

#include <algorithm>
#include <numeric>
#include <queue>
#include <set>
#include <string_view>
#include <tuple>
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

    std::set<std::int64_t> seen_numbers{0};
    std::queue<std::tuple<std::vector<Button>, int>> button_chains;

    for (const auto& first_button : first_buttons) {
        if (const auto* a = std::get_if<Append>(&first_button)) {
            button_chains.push(
                std::make_tuple(
                    std::vector<Button>{ first_button },
                    a->value
                )
            );
            seen_numbers.insert(a->value);
        }
        if (const auto* r = std::get_if<Replace>(&first_button)) {
            int num = r->from == '0' ? r->to - '0' : 0;
            seen_numbers.insert(num);
            button_chains.push(
                std::make_tuple(
                    std::vector<Button>{ first_button },
                    num
                )
            );
        }
    }

    while (!button_chains.empty() && seen_numbers.size() <= 9999) {
        auto [chain, num] = std::move(button_chains.front());
        button_chains.pop();

        for (const auto& button : buttons) {
            std::int64_t new_num = num;
            bool ignore = false;
            std::visit(overloaded{
                [&new_num, &ignore](const Append& a) {
                    std::string s = std::to_string(new_num);
                    if (s.size() < 4) {
                        new_num = new_num * 10 + a.value;
                    } else {
                        ignore = true;
                    }
                },
                [&new_num, &ignore](const Multiply& m) {
                    auto candidate = new_num * m.value;
                    std::string s = std::to_string(candidate);
                    if (s.size() <= 4) {
                        new_num *= m.value;
                    } else {
                        ignore = true;
                    }
                },
                [&new_num](const Divide& d) {
                    new_num /= d.value;
                },
                [&new_num](const Replace& r) {
                    std::string s = std::to_string(new_num);
                    std::replace(s.begin(), s.end(),
                        static_cast<char>(0 + r.from),
                        static_cast<char>(0 + r.to)
                    );
                    new_num = stoi(s);
                },
                [&new_num, &ignore](const Octal&) {
                    auto candidate = toOctalInt(new_num);
                    std::string s = std::to_string(candidate);
                    if (s.size() <= 4) {
                        new_num = candidate;
                    } else {
                        ignore = true;
                    }
                },
                [&new_num](const Backspace&) {
                    new_num /= 10;
                },
            }, button);

            if (ignore) continue;
            if (seen_numbers.contains(new_num)) continue;

            seen_numbers.insert(new_num);

            auto new_chain = chain;
            new_chain.push_back(button);
            button_chains.push(std::make_tuple(new_chain, new_num));
        }
    }

    return std::accumulate(seen_numbers.begin(), seen_numbers.end(), std::int64_t{0});
}

} // namespace day05
