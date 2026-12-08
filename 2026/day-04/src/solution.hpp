#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace day04 {

// Each part takes the raw puzzle text so tests can feed in the example
// input directly, without touching the filesystem.
std::int64_t part1(std::string_view input);
std::int64_t part2(std::string_view input);

// Fewest instructions whose repetition matches barcode, with '?' matching any colour.
std::int64_t calculate_min_instructions(std::string barcode);

} // namespace day04
