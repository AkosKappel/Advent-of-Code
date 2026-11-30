#include "aoc.hpp"

#include <algorithm>
#include <array>
#include <numeric>
#include <sstream>
#include <vector>

constexpr int DAY = 4;

namespace {

struct Room {
    std::string name; // the encrypted name with its dashes
    int sector;
    std::string checksum;
};

// Reads lines like `aaaaa-bbb-z-y-x-123[abxyz]`.
std::vector<Room> parse(std::string_view input) {
    std::vector<Room> rooms;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        auto dash = line.rfind('-');
        auto bracket = line.find('[');
        if (dash == std::string::npos || bracket == std::string::npos) {
            continue;
        }
        rooms.push_back(
            {line.substr(0, dash), std::stoi(line.substr(dash + 1)), line.substr(bracket + 1, 5)});
    }
    return rooms;
}

// A room is real if its checksum is its five most common letters, ties broken alphabetically.
bool is_real(const Room &room) {
    std::array<int, 26> counts{};
    for (char c : room.name) {
        if (c != '-') {
            counts[c - 'a']++;
        }
    }
    std::array<char, 26> letters;
    std::iota(letters.begin(), letters.end(), 'a');
    std::ranges::stable_sort(letters,
                             [&](char a, char b) { return counts[a - 'a'] > counts[b - 'a']; });
    return room.checksum == std::string_view(letters.data(), 5);
}

std::string decrypt(const Room &room) {
    std::string result = room.name;
    for (char &c : result) {
        c = c == '-' ? ' ' : static_cast<char>('a' + (c - 'a' + room.sector) % 26);
    }
    return result;
}

std::optional<long long> part_one(std::string_view input) {
    long long sum = 0;
    for (const Room &room : parse(input)) {
        if (is_real(room)) {
            sum += room.sector;
        }
    }
    return sum;
}

std::optional<long long> part_two(std::string_view input) {
    for (const Room &room : parse(input)) {
        if (is_real(room) && decrypt(room) == "northpole object storage") {
            return room.sector;
        }
    }
    return std::nullopt;
}

#ifdef TEST
void test_examples() {
    CHECK(part_one("aaaaa-bbb-z-y-x-123[abxyz]\na-b-c-d-e-f-g-h-987[abcde]\n"
                   "not-a-real-room-404[oarel]\ntotally-real-room-200[decoy]\n"),
          1514);
    CHECK(decrypt({"qzmt-zixmtkozy-ivhz", 343, ""}), "very encrypted name");
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 158835);
    CHECK(part_two(input), 993);
}
#endif

} // namespace

AOC_MAIN
