#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace day05 {

// One struct per kind of calculator button.

// [A]: append the digits of A (replaces the display if it shows 0).
struct Append {
    std::int64_t value;
    auto operator<=>(const Append&) const = default;
};

// [*A]: multiply the display by A.
struct Multiply {
    std::int64_t value;
    auto operator<=>(const Multiply&) const = default;
};

// [/A]: divide the display by A, rounding down.
struct Divide {
    std::int64_t value;
    auto operator<=>(const Divide&) const = default;
};

// [A->B]: replace every instance of digit A in the display with digit B.
// Stored as digit characters ('1', not 1), ready to compare against the
// characters of the display's string form.
struct Replace {
    char from;
    char to;
    auto operator<=>(const Replace&) const = default;
};

// [oct]: replace the display with the digits of its octal representation.
struct Octal {
    auto operator<=>(const Octal&) const = default;
};

// [bksp]: remove the rightmost digit (a single digit becomes 0).
struct Backspace {
    auto operator<=>(const Backspace&) const = default;
};

using Button = std::variant<Append, Multiply, Divide, Replace, Octal, Backspace>;

// Lexing: split the input into the text between each '[' and ']'.
// Anything outside the brackets (spaces, newlines) is ignored.
//   "[9] [*9]\n" -> {"9", "*9"}
// Throws std::runtime_error on an unclosed '['.
std::vector<std::string_view> lex(std::string_view input);

// Parsing: turn the text of one button (without its brackets) into a Button.
//   "*9" -> Multiply{9}, "1->9" -> Replace{'1', '9'}, "oct" -> Octal{}
// Throws std::runtime_error if the text isn't a known button.
Button parse_button(std::string_view token);

// lex + parse_button for every token, in input order.
std::vector<Button> parse(std::string_view input);

// The inverse of parse: format buttons back into puzzle syntax.
//   Multiply{9} -> "[*9]"
//   {Append{9}, Octal{}} -> "[9] [oct]"
std::string to_text(const Button& button);
std::string to_text(const std::vector<Button>& buttons);

// Print buttons on one line to stdout, e.g. "[9] [*9] [oct]".
void print_buttons(const std::vector<Button>& buttons);

} // namespace day05
