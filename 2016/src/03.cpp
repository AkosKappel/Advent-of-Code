#include "aoc.hpp"

#include <algorithm>
#include <array>
#include <sstream>
#include <vector>

constexpr int DAY = 3;

namespace {

using Triangle = std::array<int, 3>;

std::vector<int> numbers(std::string_view input) {
    std::istringstream stream{std::string(input)};
    std::vector<int> result;
    for (int n; stream >> n;) {
        result.push_back(n);
    }
    return result;
}

bool possible(Triangle sides) {
    std::ranges::sort(sides);
    return sides[0] + sides[1] > sides[2];
}

std::optional<long long> part_one(std::string_view input) {
    auto n = numbers(input);
    long long count = 0;
    for (size_t i = 0; i + 2 < n.size(); i += 3) {
        count += possible({n[i], n[i + 1], n[i + 2]});
    }
    return count;
}

// Triangles run down the columns, three rows at a time.
std::optional<long long> part_two(std::string_view input) {
    auto n = numbers(input);
    long long count = 0;
    for (size_t i = 0; i + 8 < n.size(); i += 9) {
        for (size_t col = 0; col < 3; col++) {
            count += possible({n[i + col], n[i + 3 + col], n[i + 6 + col]});
        }
    }
    return count;
}

#ifdef TEST
void test_examples() {
    CHECK(part_one("5 10 25\n"), 0);
    CHECK(part_one("3 4 5\n"), 1);
    CHECK(part_two("101 301 501\n102 302 502\n103 303 503\n"
                   "201 401 601\n202 402 602\n203 403 603\n"),
          6);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 982);
    CHECK(part_two(input), 1826);
}
#endif

} // namespace

AOC_MAIN
