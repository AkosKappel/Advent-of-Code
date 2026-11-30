#include "aoc.hpp"

#include <array>
#include <sstream>

constexpr int DAY = 2;

namespace {

// A keypad drawn as text, padded with spaces where there is no button.
using Keypad = std::array<std::string_view, 7>;

constexpr Keypad SQUARE = {"     ", " 123 ", " 456 ", " 789 ", "     "};
constexpr Keypad DIAMOND = {"       ", "   1   ", "  234  ", " 56789 ",
                            "  ABC  ", "   D   ", "       "};

// Follows each line of moves from the 5 button, ignoring moves off the keypad,
// and returns the buttons each line ends on.
std::string code(std::string_view input, const Keypad &keypad) {
    int row = 0, col = 0;
    for (int r = 0; r < static_cast<int>(keypad.size()); r++) {
        if (auto c = keypad[r].find('5'); c != std::string_view::npos) {
            row = r;
            col = static_cast<int>(c);
        }
    }
    std::string result;
    std::istringstream lines{std::string(input)};
    std::string line;
    while (std::getline(lines, line)) {
        if (line.empty()) {
            continue;
        }
        for (char move : line) {
            int r = row + (move == 'D') - (move == 'U');
            int c = col + (move == 'R') - (move == 'L');
            if (keypad[r][c] != ' ') {
                row = r;
                col = c;
            }
        }
        result += keypad[row][col];
    }
    return result;
}

std::optional<std::string> part_one(std::string_view input) { return code(input, SQUARE); }

std::optional<std::string> part_two(std::string_view input) { return code(input, DIAMOND); }

#ifdef TEST
void test_examples() {
    const std::string_view moves = "ULL\nRRDDD\nLURDL\nUUUUD\n";
    CHECK(part_one(moves), "1985");
    CHECK(part_two(moves), "5DB3");
}

void test_input(std::string_view input) {
    CHECK(part_one(input), "78293");
    CHECK(part_two(input), "AC8C8");
}
#endif

} // namespace

AOC_MAIN
