#include "solution.hpp"

#include <algorithm>
#include <string>
#include <string_view>

namespace day02 {

std::int64_t part1(std::string_view input) {
    while (!input.empty() && (input.back() == '\n' || input.back() == '\r')) {
        input.remove_suffix(1);
    }

    std::int64_t distance = 0;
    std::size_t program_pointer = 0;

    std::string waypoint_order = "roygbv";

    do {
        std::size_t step = 0;

        char current_instruction = input.at(program_pointer);

        if (current_instruction == waypoint_order[0]) {
            step = waypoint_order.size();
        } else {
            auto rotation = waypoint_order.find(current_instruction);
            step = rotation;
            std::rotate(
                waypoint_order.begin(),
                waypoint_order.begin() + static_cast<std::ptrdiff_t>(rotation),
                waypoint_order.end());
        }

        distance += step;

        program_pointer++;
    } while (program_pointer < input.size());

    return distance;
}

std::string rearrange_program(std::string program) {
    // We start at 'r', then need to work backwards from furthest to closest
    std::string waypoint_order = "rvbgyo";
    std::size_t pointer = 0;

    std::string rearranged = "";

    while (pointer < waypoint_order.size()) {
        char furthest_waypoint = waypoint_order[pointer];
        auto pos = program.find(furthest_waypoint);
        if (pos != std::string::npos) {
            program.erase(pos, 1);
            rearranged += furthest_waypoint;
        } else {
            pointer += 1;
        }
    }

    return rearranged;
}

std::int64_t part2(std::string_view input) {
    return part1(rearrange_program(std::string(input)));
}

} // namespace day02
