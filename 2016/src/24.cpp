#include "aoc.hpp"

#include <algorithm>
#include <climits>
#include <numeric>
#include <sstream>
#include <vector>

constexpr int DAY = 24;

namespace {

using Grid = std::vector<std::string>;

Grid parse(std::string_view input) {
    Grid grid;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        if (!line.empty()) {
            grid.push_back(line);
        }
    }
    return grid;
}

// Steps from the location marked `from` to every open cell, by breadth-first search.
std::vector<std::vector<int>> distances_from(const Grid &grid, char from) {
    const int height = static_cast<int>(grid.size()), width = static_cast<int>(grid[0].size());
    std::vector<std::vector<int>> distance(height, std::vector<int>(width, -1));
    std::vector<std::pair<int, int>> frontier;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (grid[y][x] == from) {
                frontier.push_back({x, y});
                distance[y][x] = 0;
            }
        }
    }
    for (int steps = 1; !frontier.empty(); steps++) {
        std::vector<std::pair<int, int>> next;
        for (auto [x, y] : frontier) {
            for (auto [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                int nx = x + dx, ny = y + dy;
                if (grid[ny][nx] != '#' && distance[ny][nx] < 0) {
                    distance[ny][nx] = steps;
                    next.push_back({nx, ny});
                }
            }
        }
        frontier = std::move(next);
    }
    return distance;
}

// The fewest steps from location 0 through every numbered location, and back to 0
// if `return_home`. There are few locations, so every visiting order is tried.
long long shortest_route(std::string_view input, bool return_home) {
    Grid grid = parse(input);
    int locations = 0;
    for (const auto &row : grid) {
        for (char c : row) {
            if (c >= '0' && c <= '9') {
                locations = std::max(locations, c - '0' + 1);
            }
        }
    }
    // Steps between each pair of numbered locations.
    std::vector<std::vector<int>> steps(locations, std::vector<int>(locations));
    for (int a = 0; a < locations; a++) {
        auto distance = distances_from(grid, static_cast<char>('0' + a));
        for (size_t y = 0; y < grid.size(); y++) {
            for (size_t x = 0; x < grid[y].size(); x++) {
                if (grid[y][x] >= '0' && grid[y][x] <= '9') {
                    steps[a][grid[y][x] - '0'] = distance[y][x];
                }
            }
        }
    }
    std::vector<int> order(locations - 1);
    std::iota(order.begin(), order.end(), 1);
    long long best = LLONG_MAX;
    do {
        long long total = 0;
        int at = 0;
        for (int next : order) {
            total += steps[at][next];
            at = next;
        }
        if (return_home) {
            total += steps[at][0];
        }
        best = std::min(best, total);
    } while (std::ranges::next_permutation(order).found);
    return best;
}

std::optional<long long> part_one(std::string_view input) { return shortest_route(input, false); }

std::optional<long long> part_two(std::string_view input) { return shortest_route(input, true); }

#ifdef TEST
void test_examples() {
    CHECK(part_one("###########\n#0.1.....2#\n#.#######.#\n#4.......3#\n###########\n"), 14);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 490);
    CHECK(part_two(input), 744);
}
#endif

} // namespace

AOC_MAIN
