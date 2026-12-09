#include "solution.hpp"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <print>
#include <sstream>
#include <string>

namespace {

std::string read_file(const char* path) {
    std::ifstream in{path, std::ios::binary};
    if (!in) {
        std::println(stderr, "error: cannot open '{}'", path);
        std::exit(EXIT_FAILURE);
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return std::move(ss).str();
}

template <typename F>
void run(const char* label, F&& solve, std::string_view input) {
    const auto start = std::chrono::steady_clock::now();
    const auto answer = solve(input);
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::println("{}: {:<20} ({})", label, answer,
                 std::chrono::duration_cast<std::chrono::microseconds>(elapsed));
}

} // namespace

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "input.txt";
    const std::string input = read_file(path);

    run("Part 1", day06::part1, input);
    run("Part 2", [](std::string_view in) {
        return day06::part2(in, {{{47, 30}, {29, 59}, {56, 35}}}, 2026);
    }, input);
}
