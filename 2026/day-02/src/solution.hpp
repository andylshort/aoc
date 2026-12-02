#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace day02 {

// Each part takes the raw puzzle text so tests can feed in the example
// input directly, without touching the filesystem.
std::int64_t part1(std::string_view input);
std::int64_t part2(std::string_view input);

std::string rearrange_program(std::string_view program);

} // namespace day02
