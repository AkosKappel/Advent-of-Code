#include "aoc.hpp"

#include <bit>
#include <map>
#include <string>
#include <utility>
#include <vector>

constexpr int DAY = 13;

namespace {

using Point = std::pair<int, int>;

bool is_open(int favorite, Point p) {
    auto [x, y] = p;
    unsigned n = x * x + 3 * x + 2 * x * y + y + y * y + favorite;
    return std::popcount(n) % 2 == 0;
}

// Breadth-first search from (1, 1), up to `max_steps` steps or until `target` is
// reached. Returns the steps to every location found.
std::map<Point, int> explore(int favorite, Point target, int max_steps) {
    std::map<Point, int> steps{{{1, 1}, 0}};
    std::vector<Point> frontier{{1, 1}};
    for (int step = 1; step <= max_steps && !steps.contains(target); step++) {
        std::vector<Point> next;
        for (auto [x, y] : frontier) {
            for (Point p : {Point{x + 1, y}, Point{x - 1, y}, Point{x, y + 1}, Point{x, y - 1}}) {
                if (p.first >= 0 && p.second >= 0 && is_open(favorite, p) &&
                    steps.emplace(p, step).second) {
                    next.push_back(p);
                }
            }
        }
        frontier = std::move(next);
    }
    return steps;
}

int favorite_number(std::string_view input) { return std::stoi(std::string(input)); }

std::optional<long long> part_one(std::string_view input) {
    Point target{31, 39};
    return explore(favorite_number(input), target, 1000).at(target);
}

std::optional<long long> part_two(std::string_view input) {
    return explore(favorite_number(input), {-1, -1}, 50).size();
}

#ifdef TEST
void test_examples() { CHECK(explore(10, {7, 4}, 1000).at({7, 4}), 11); }

void test_input(std::string_view input) {
    CHECK(part_one(input), 92);
    CHECK(part_two(input), 124);
}
#endif

} // namespace

AOC_MAIN
