#include "aoc.hpp"

#include <algorithm>

constexpr int DAY = 18;

namespace {

// Counts the safe tiles in the first `rows` rows. A tile is a trap exactly when the
// tiles left and right of it in the row above differ; walls count as safe.
long long safe_tiles(std::string_view first_row, int rows) {
    std::string row(first_row);
    long long safe = 0;
    for (int r = 0; r < rows; r++) {
        safe += std::ranges::count(row, '.');
        std::string next(row.size(), '.');
        for (size_t i = 0; i < row.size(); i++) {
            bool left = i > 0 && row[i - 1] == '^';
            bool right = i + 1 < row.size() && row[i + 1] == '^';
            next[i] = left != right ? '^' : '.';
        }
        row = std::move(next);
    }
    return safe;
}

std::string_view first_row(std::string_view input) { return input.substr(0, input.find('\n')); }

std::optional<long long> part_one(std::string_view input) {
    return safe_tiles(first_row(input), 40);
}

std::optional<long long> part_two(std::string_view input) {
    return safe_tiles(first_row(input), 400000);
}

#ifdef TEST
void test_examples() {
    CHECK(safe_tiles("..^^.", 3), 6);
    CHECK(safe_tiles(".^^.^.^^^^", 10), 38);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 2013);
    CHECK(part_two(input), 20006289);
}
#endif

} // namespace

AOC_MAIN
