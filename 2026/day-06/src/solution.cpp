#include "solution.hpp"

#include <algorithm>
#include <map>
#include <print>
#include <queue>
#include <ranges>
#include <set>
#include <stdexcept>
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

Coord transform_coord(Coord c, int operation) {
    switch (operation) {
        case 0: return Coord{c.first, c.second};
        case 1: return Coord{-c.second, c.first};
        case 2: return Coord{-c.first, -c.second};
        case 3: return Coord{c.second, -c.first};
        case 4: return Coord{-c.first, c.second};
        case 5: return Coord{-c.second, -c.first};
        case 6: return Coord{c.first, -c.second};
        case 7: return Coord{c.second, c.first};
        default:
            throw std::runtime_error("Unsupported operation: " + std::to_string(operation));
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

Coord part2(std::string_view input, const Anchors& anchors, std::int64_t target_id) {
    (void)anchors;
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

    std::map<std::int64_t, Coord> mapping;
    std::set<Coord> taken_coords;

    std::queue<std::int64_t> to_visit;

    // Choose node with two neighbours, remember the index
    std::int64_t corner = 0;
    for (const auto& [node, neighbours] : graph) {
        if (neighbours.size() == 2) {
            mapping[node] = std::make_pair(0, 0);
            mapping[neighbours[0]] = std::make_pair(0, 1);
            mapping[neighbours[1]] = std::make_pair(1, 0);

            taken_coords.insert(mapping[node]);
            taken_coords.insert(mapping[neighbours[0]]);
            taken_coords.insert(mapping[neighbours[1]]);

            for (const auto& next_neighbour : graph[neighbours[0]]) {
                to_visit.push(next_neighbour);
            }
            for (const auto& next_neighbour : graph[neighbours[1]]) {
                to_visit.push(next_neighbour);
            }

            corner = node;
            break;
        }
    }

    // Walk both edges out from the corner, so every row and column has a
    // placed light to start from.
    for (const auto start : graph.at(corner)) {
        const Coord step{mapping.at(start).first - mapping.at(corner).first,
                         mapping.at(start).second - mapping.at(corner).second};
        auto cur = start;
        while (graph.at(cur).size() != 2) { // stop at the far corner
            // The next light along is cur's unplaced neighbour on the edge.
            const auto& options = graph.at(cur);
            const auto it = std::ranges::find_if(options, [&](std::int64_t n) {
                return !mapping.contains(n) && graph.at(n).size() <= 3;
            });
            if (it == options.end()) {
                throw std::runtime_error("edge walk found no next light");
            }
            const auto next = *it;
            const Coord pos{mapping.at(cur).first + step.first,
                            mapping.at(cur).second + step.second};
            mapping[next] = pos;
            taken_coords.insert(pos);
            for (const auto n : graph.at(next)) {
                to_visit.push(n);
            }
            cur = next;
        }
    }

    // Assign a default mapping
    while (!to_visit.empty()) {
        const auto current_node = to_visit.front();
        to_visit.pop();

        if (mapping.contains(current_node)) {
            continue;
        }

        const auto& neighbours = graph[current_node];
        std::vector<std::int64_t> placed_neighbours;
        for (const auto& neighbour : neighbours) {
            if (mapping.contains(neighbour)) {
                placed_neighbours.push_back(neighbour);
            }
        }

        // Check if we can place this node
        if (placed_neighbours.size() >= 2) {
            // Place
            auto pn1 = mapping[placed_neighbours[0]];
            auto pn2 = mapping[placed_neighbours[1]];

            std::set<Coord> coords_next_to_pn1;
            coords_next_to_pn1.insert(std::make_pair(pn1.first, pn1.second + 1));
            coords_next_to_pn1.insert(std::make_pair(pn1.first, pn1.second - 1));
            coords_next_to_pn1.insert(std::make_pair(pn1.first + 1, pn1.second));
            coords_next_to_pn1.insert(std::make_pair(pn1.first - 1, pn1.second));
            std::set<Coord> coords_next_to_pn2;
            coords_next_to_pn2.insert(std::make_pair(pn2.first, pn2.second + 1));
            coords_next_to_pn2.insert(std::make_pair(pn2.first, pn2.second - 1));
            coords_next_to_pn2.insert(std::make_pair(pn2.first + 1, pn2.second));
            coords_next_to_pn2.insert(std::make_pair(pn2.first - 1, pn2.second));

            std::set<Coord> candidate_coords;
            std::set_intersection(
                coords_next_to_pn1.begin(), coords_next_to_pn1.end(),
                coords_next_to_pn2.begin(), coords_next_to_pn2.end(),
                std::inserter(candidate_coords, candidate_coords.end()));

            std::set<Coord> valid;
            std::set_difference(
                candidate_coords.begin(), candidate_coords.end(),
                taken_coords.begin(), taken_coords.end(),
                std::inserter(valid, valid.end()));

            if (valid.size() == 0) {
                throw std::runtime_error("No valid coordinates to place node at");
            }

            mapping[current_node] = *valid.begin();
            taken_coords.insert(mapping[current_node]);

            // Add its neighbours to the queue
            for (const auto& neighbour : neighbours) {
                if (!mapping.contains(neighbour)) {
                    to_visit.push(neighbour);
                }
            }
        }
    }

    // Transform the mapping according to the anchors
    std::int64_t shift_x = 0;
    std::int64_t shift_y = 0;
    int op = 0;
    for (; op <= 7; op += 1) {
        Coord id1 = mapping.at(1);
        Coord transformed = transform_coord(id1, op);

        shift_x = anchors[0].first - transformed.first;
        shift_y = anchors[0].second - transformed.second;

        // Check second anchor
        Coord id2 = mapping.at(2);
        Coord transformed2 = transform_coord(id2, op);

        if (transformed2.first + shift_x != anchors[1].first ||
            transformed2.second + shift_y != anchors[1].second) {
            continue;
        }
        // Check third anchor
        Coord id3 = mapping.at(3);
        Coord transformed3 = transform_coord(id3, op);

        if (transformed3.first + shift_x != anchors[2].first ||
            transformed3.second + shift_y != anchors[2].second) {
            continue;
        }

        break;
    }

    // Get the target node coordinate
    Coord trg = mapping.at(target_id);
    Coord new_trg = transform_coord(trg, op);
    new_trg.first += shift_x;
    new_trg.second += shift_y;
    return new_trg;
}

} // namespace day06
