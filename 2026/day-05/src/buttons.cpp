#include "buttons.hpp"

#include <algorithm>
#include <charconv>
#include <format>
#include <print>
#include <type_traits>
#include <stdexcept>
#include <string>

namespace day05 {

namespace {

bool is_digits(std::string_view s) {
    return !s.empty() && std::ranges::all_of(s, [](char c) { return c >= '0' && c <= '9'; });
}

std::int64_t to_int(std::string_view s, std::string_view token) {
    std::int64_t value = 0;
    const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || end != s.data() + s.size()) {
        throw std::runtime_error("bad number in button [" + std::string(token) + "]");
    }
    return value;
}

} // namespace

std::vector<std::string_view> lex(std::string_view input) {
    std::vector<std::string_view> tokens;
    std::size_t pos = 0;
    while ((pos = input.find('[', pos)) != std::string_view::npos) {
        const auto close = input.find(']', pos + 1);
        if (close == std::string_view::npos) {
            throw std::runtime_error("unclosed '[' at offset " + std::to_string(pos));
        }
        tokens.push_back(input.substr(pos + 1, close - pos - 1));
        pos = close + 1;
    }
    return tokens;
}

Button parse_button(std::string_view token) {
    if (token == "oct") return Octal{};
    if (token == "bksp") return Backspace{};

    if (token.starts_with('*')) return Multiply{to_int(token.substr(1), token)};
    if (token.starts_with('/')) return Divide{to_int(token.substr(1), token)};

    if (const auto arrow = token.find("->"); arrow != std::string_view::npos) {
        const auto from = token.substr(0, arrow);
        const auto to = token.substr(arrow + 2);
        if (from.size() == 1 && to.size() == 1 && is_digits(from) && is_digits(to)) {
            return Replace{from[0], to[0]};
        }
    } else if (is_digits(token)) {
        return Append{to_int(token, token)};
    }

    throw std::runtime_error("unknown button [" + std::string(token) + "]");
}

std::vector<Button> parse(std::string_view input) {
    std::vector<Button> buttons;
    for (const auto token : lex(input)) {
        buttons.push_back(parse_button(token));
    }
    return buttons;
}

std::string to_text(const Button& button) {
    return std::visit([](const auto& b) -> std::string {
        using T = std::decay_t<decltype(b)>;
        if constexpr (std::is_same_v<T, Append>)    return std::format("[{}]", b.value);
        if constexpr (std::is_same_v<T, Multiply>)  return std::format("[*{}]", b.value);
        if constexpr (std::is_same_v<T, Divide>)    return std::format("[/{}]", b.value);
        if constexpr (std::is_same_v<T, Replace>)   return std::format("[{}->{}]", b.from, b.to);
        if constexpr (std::is_same_v<T, Octal>)     return "[oct]";
        if constexpr (std::is_same_v<T, Backspace>) return "[bksp]";
    }, button);
}

std::string to_text(const std::vector<Button>& buttons) {
    std::string out;
    for (const auto& button : buttons) {
        if (!out.empty()) out += ' ';
        out += to_text(button);
    }
    return out;
}

void print_buttons(const std::vector<Button>& buttons) {
    std::println("{}", to_text(buttons));
}

} // namespace day05
