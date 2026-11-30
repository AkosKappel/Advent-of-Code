#include "aoc.hpp"

constexpr int DAY = 16;

namespace {

// Grows the data with the dragon curve until it fills the disk, then folds it into
// its checksum: each pair becomes 1 if its two digits match, until the length is odd.
std::string checksum(std::string_view initial, size_t disk) {
    std::string data(initial);
    while (data.size() < disk) {
        std::string b(data.rbegin(), data.rend());
        for (char &c : b) {
            c = c == '0' ? '1' : '0';
        }
        data += '0';
        data += b;
    }
    data.resize(disk);
    while (data.size() % 2 == 0) {
        for (size_t i = 0; i < data.size() / 2; i++) {
            data[i] = data[2 * i] == data[2 * i + 1] ? '1' : '0';
        }
        data.resize(data.size() / 2);
    }
    return data;
}

std::string_view initial_state(std::string_view input) { return input.substr(0, input.find('\n')); }

std::optional<std::string> part_one(std::string_view input) {
    return checksum(initial_state(input), 272);
}

std::optional<std::string> part_two(std::string_view input) {
    return checksum(initial_state(input), 35651584);
}

#ifdef TEST
void test_examples() {
    CHECK(checksum("110010110100", 12), "100");
    CHECK(checksum("10000", 20), "01100");
}

void test_input(std::string_view input) {
    CHECK(part_one(input), "11100110111101110");
    CHECK(part_two(input), "10001101010000101");
}
#endif

} // namespace

AOC_MAIN
