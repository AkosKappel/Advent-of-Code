#include "aoc.hpp"

constexpr int DAY = DAY_NUMBER;

namespace {

std::optional<long long> part_one([[maybe_unused]] std::string_view input) { return std::nullopt; }

std::optional<long long> part_two([[maybe_unused]] std::string_view input) { return std::nullopt; }

#ifdef TEST
void test_examples() {
    // Checks against the puzzle's examples go here.
}

void test_input(std::string_view input) {
    CHECK(part_one(input), std::nullopt);
    CHECK(part_two(input), std::nullopt);
}
#endif

} // namespace

AOC_MAIN
