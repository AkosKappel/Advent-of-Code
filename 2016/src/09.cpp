#include "aoc.hpp"

#include <charconv>

constexpr int DAY = 9;

namespace {

int read_number(std::string_view text, size_t &i) {
    int n = 0;
    auto [end, error] = std::from_chars(text.data() + i, text.data() + text.size(), n);
    i = end - text.data();
    return n;
}

// The decompressed length. With `recursive`, markers inside repeated data expand too.
long long decompressed_length(std::string_view text, bool recursive) {
    long long length = 0;
    for (size_t i = 0; i < text.size();) {
        if (text[i] == '(') {
            i++;
            int count = read_number(text, i);
            i++; // the 'x'
            int times = read_number(text, i);
            i++; // the ')'
            auto data = text.substr(i, count);
            length += times * (recursive ? decompressed_length(data, true) : data.size());
            i += count;
        } else {
            length += text[i] > ' ';
            i++;
        }
    }
    return length;
}

std::optional<long long> part_one(std::string_view input) {
    return decompressed_length(input, false);
}

std::optional<long long> part_two(std::string_view input) {
    return decompressed_length(input, true);
}

#ifdef TEST
void test_examples() {
    CHECK(part_one("ADVENT"), 6);
    CHECK(part_one("A(1x5)BC"), 7);
    CHECK(part_one("(3x3)XYZ"), 9);
    CHECK(part_one("A(2x2)BCD(2x2)EFG"), 11);
    CHECK(part_one("(6x1)(1x3)A"), 6);
    CHECK(part_one("X(8x2)(3x3)ABCY"), 18);
    CHECK(part_two("(3x3)XYZ"), 9);
    CHECK(part_two("X(8x2)(3x3)ABCY"), 20);
    CHECK(part_two("(27x12)(20x12)(13x14)(7x10)(1x12)A"), 241920);
    CHECK(part_two("(25x3)(3x3)ABC(2x3)XY(5x2)PQRSTX(18x9)(3x2)TWO(5x7)SEVEN"), 445);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 150914);
    CHECK(part_two(input), 11052855125);
}
#endif

} // namespace

AOC_MAIN
