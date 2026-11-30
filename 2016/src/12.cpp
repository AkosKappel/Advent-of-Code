#include "aoc.hpp"
#include "assembunny.hpp"

constexpr int DAY = 12;

namespace {

namespace asmb = aoc::assembunny;

std::optional<long long> part_one(std::string_view input) {
    return asmb::run(asmb::parse(input), {0, 0, 0, 0}).registers[0];
}

// Register c starts at 1.
std::optional<long long> part_two(std::string_view input) {
    return asmb::run(asmb::parse(input), {0, 0, 1, 0}).registers[0];
}

#ifdef TEST
void test_examples() { CHECK(part_one("cpy 41 a\ninc a\ninc a\ndec a\njnz a 2\ndec a\n"), 42); }

void test_input(std::string_view input) {
    CHECK(part_one(input), 318083);
    CHECK(part_two(input), 9227737);
}
#endif

} // namespace

AOC_MAIN
