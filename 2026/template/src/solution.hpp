#pragma once

#include <cstdint>
#include <string_view>

namespace dayNN {

// Each part takes the raw puzzle text so tests can feed in the example
// input directly, without touching the filesystem.
std::int64_t part1(std::string_view input);
std::int64_t part2(std::string_view input);

} // namespace dayNN
