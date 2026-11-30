#include "aoc.hpp"
#include "md5.hpp"

constexpr int DAY = 5;

namespace {

constexpr std::string_view HEX = "0123456789abcdef";

std::string_view door_id(std::string_view input) {
    return input.substr(0, input.find_first_of(" \n"));
}

// Finds the next index from `index` whose hash of door ID plus index starts with
// five zero hex digits, and returns that hash's sixth and seventh hex digits.
std::pair<int, int> next_digits(std::string_view door, long long &index) {
    std::string text(door);
    for (;; index++) {
        text.resize(door.size());
        text += std::to_string(index);
        auto digest = aoc::md5(text);
        if (digest[0] == 0 && digest[1] == 0 && digest[2] < 16) {
            index++;
            return {digest[2] & 15, digest[3] >> 4};
        }
    }
}

std::optional<std::string> part_one(std::string_view input) {
    std::string password;
    long long index = 0;
    while (password.size() < 8) {
        password += HEX[next_digits(door_id(input), index).first];
    }
    return password;
}

// The sixth digit picks the position and the seventh fills it, first come first served.
std::optional<std::string> part_two(std::string_view input) {
    std::string password(8, '_');
    long long index = 0;
    for (int filled = 0; filled < 8;) {
        auto [position, digit] = next_digits(door_id(input), index);
        if (position < 8 && password[position] == '_') {
            password[position] = HEX[digit];
            filled++;
        }
    }
    return password;
}

#ifdef TEST
void test_examples() {
    CHECK(aoc::md5_hex(""), "d41d8cd98f00b204e9800998ecf8427e");
    CHECK(aoc::md5_hex(std::string(100, 'a')), "36a92cc94a9e0fa21f625f8bfb007adf");
    // The interesting hashes the puzzle walks through. Finding the whole example
    // passwords takes millions of hashes, which is slow with the sanitizers.
    long long index = 3231920;
    auto [position, digit] = next_digits("abc", index);
    CHECK(position, 1);
    CHECK(digit, 5);
    CHECK(index, 3231930);
    index = 5017300;
    CHECK(next_digits("abc", index).first, 8);
    CHECK(next_digits("abc", index).first, 15);
    CHECK(index, 5278569);
    index = 5357520;
    std::tie(position, digit) = next_digits("abc", index);
    CHECK(position, 4);
    CHECK(digit, 14);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), "c6697b55");
    CHECK(part_two(input), "8c35d1ab");
}
#endif

} // namespace

AOC_MAIN
