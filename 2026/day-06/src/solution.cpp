#include "solution.hpp"

#include <algorithm>
#include <map>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace day06 {

namespace {

// Debug helpers: print to stderr so the answer on stdout stays clean.
[[maybe_unused]] void print_graph(const std::map<std::int64_t, std::vector<std::int64_t>>& graph) {
    std::println(stderr, "graph ({} nodes):", graph.size());
    for (const auto& [node, neighbours] : graph) {
        std::println(stderr, "  {} -> {}", node, neighbours);
    }
}

[[maybe_unused]] void print_eccentricities(const std::map<std::int64_t, std::int64_t>& eccentricities) {
    std::println(stderr, "eccentricities:");
    for (const auto& [node, ecc] : eccentricities) {
        std::println(stderr, "  {}: {}", node, ecc);
    }
}

} // namespace

std::int64_t part1(std::string_view input) {
    // Links are bi-directional
    std::map<std::int64_t, std::vector<std::int64_t>> graph;

    for (auto line_range : input | std::views::split('\n')) {
        std::string line { std::string_view(line_range) };
        if (line.empty()) continue;

        const auto dash = line.find('-');
        const auto source = std::stoll(line.substr(0, dash));
        for (auto target_range : std::string_view(line).substr(dash + 1) | std::views::split(',')) {
            const auto target = std::stoll(std::string(std::string_view(target_range)));
            graph[source].push_back(target);
            graph[target].push_back(source);
        }
    }

    // print_graph(graph);

    std::map<std::int64_t, std::int64_t> eccentricities;
    for (const auto& [k, v] : graph) {
        eccentricities[k] = 0;
        for (const auto& neighbour : v) {
            eccentricities[neighbour] = 0;
        }
    }

    for (auto& [node, ecc] : eccentricities) {
        // Get the distance to every node from this node i
        std::map<std::int64_t, std::int64_t> node_distances;

        // BFS to every node, keeping running shortest paths
        std::queue<std::int64_t> to_visit;
        to_visit.push(node);
        node_distances[node] = 0;
        while (!to_visit.empty()) {
            auto node_visit = to_visit.front();
            to_visit.pop();

            const auto& neighbours = graph[node_visit];

            for (const auto& neighbour : neighbours) {
                if (!node_distances.contains(neighbour)) {
                    node_distances[neighbour] = node_distances[node_visit] + 1;
                    to_visit.push(neighbour);
                }
            }
        }

        // Eccentricity is the maximum shortest path
        ecc = std::max_element(
            node_distances.begin(), node_distances.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            })->second;
    }

    // print_eccentricities(eccentricities);

    // Pick node with minimal ecentricity
    auto min_it = 
        std::min_element(eccentricities.begin(), eccentricities.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second;
        });
    return min_it->first;
}

std::int64_t part2(std::string_view input) {
    (void)input;
    return -1;
}

} // namespace day06
