#include "aoc.hpp"

#include <cstdlib>
#include <set>
#include <sstream>
#include <utility>

constexpr int DAY = 1;

namespace {

// Walks the instructions from the origin facing north. With `stop_at_revisit`,
// stops at the first block visited twice. Returns the distance from the origin.
long long walk(std::string_view input, bool stop_at_revisit) {
    int x = 0, y = 0, dx = 0, dy = 1;
    std::set<std::pair<int, int>> visited{{0, 0}};
    std::istringstream steps{std::string(input)};
    std::string step;
    while (steps >> step) {
        if (step[0] == 'R') {
            std::tie(dx, dy) = std::pair{dy, -dx};
        } else {
            std::tie(dx, dy) = std::pair{-dy, dx};
        }
        int blocks = std::atoi(step.c_str() + 1);
        for (int i = 0; i < blocks; i++) {
            x += dx;
            y += dy;
            if (stop_at_revisit && !visited.insert({x, y}).second) {
                return std::abs(x) + std::abs(y);
            }
        }
    }
    return std::abs(x) + std::abs(y);
}

std::optional<long long> part_one(std::string_view input) { return walk(input, false); }

std::optional<long long> part_two(std::string_view input) { return walk(input, true); }

#ifdef TEST
void test_examples() {
    CHECK(part_one("R2, L3"), 5);
    CHECK(part_one("R2, R2, R2"), 2);
    CHECK(part_one("R5, L5, R5, R3"), 12);
    CHECK(part_two("R8, R4, R4, R8"), 4);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 307);
    CHECK(part_two(input), 165);
}
#endif

} // namespace

AOC_MAIN
