#include "aoc.hpp"
#include "assembunny.hpp"

constexpr int DAY = 23;

namespace {

namespace asmb = aoc::assembunny;

// The eggs go in register a; the value to send to the safe ends up there.
long long crack(std::string_view input, long long eggs) {
    return asmb::run(asmb::parse(input), {eggs, 0, 0, 0}).registers[0];
}

std::optional<long long> part_one(std::string_view input) { return crack(input, 7); }

std::optional<long long> part_two(std::string_view input) { return crack(input, 12); }

#ifdef TEST
void test_examples() {
    CHECK(crack("cpy 2 a\ntgl a\ntgl a\ntgl a\ncpy 1 a\ndec a\ndec a\n", 0), 3);
    // The multiply loop gives the same result as stepping through it.
    CHECK(crack("cpy 3 b\ncpy 4 d\ncpy b c\ninc a\ndec c\njnz c -2\ndec d\njnz d -5\n", 2), 14);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 12624);
    CHECK(part_two(input), 479009184);
}
#endif

} // namespace

AOC_MAIN
