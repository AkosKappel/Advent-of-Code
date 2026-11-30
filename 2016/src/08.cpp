#include "aoc.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <map>
#include <sstream>
#include <vector>

constexpr int DAY = 8;

namespace {

using Screen = std::vector<std::string>;

// Runs `rect AxB`, `rotate row y=A by B` and `rotate column x=A by B` on a blank screen.
Screen run(std::string_view input, int width, int height) {
    Screen screen(height, std::string(width, '.'));
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        int a = 0, b = 0;
        if (std::sscanf(line.c_str(), "rect %dx%d", &a, &b) == 2) {
            for (int y = 0; y < b; y++) {
                std::fill_n(screen[y].begin(), a, '#');
            }
        } else if (std::sscanf(line.c_str(), "rotate row y=%d by %d", &a, &b) == 2) {
            std::ranges::rotate(screen[a], screen[a].end() - b % width);
        } else if (std::sscanf(line.c_str(), "rotate column x=%d by %d", &a, &b) == 2) {
            std::string column;
            for (const auto &row : screen) {
                column += row[a];
            }
            std::ranges::rotate(column, column.end() - b % height);
            for (int y = 0; y < height; y++) {
                screen[y][a] = column[y];
            }
        }
    }
    return screen;
}

// The letters of the puzzle font, each five columns wide (with its spacing) and six rows high.
const std::map<std::string, char> &font() {
    static const std::map<std::string, char> letters = [] {
        const std::array<std::pair<char, std::string_view>, 18> glyphs = {{
            {'A', ".##..#..#.#..#.####.#..#.#..#."},
            {'B', "###..#..#.###..#..#.#..#.###.."},
            {'C', ".##..#..#.#....#....#..#..##.."},
            {'E', "####.#....###..#....#....####."},
            {'F', "####.#....###..#....#....#...."},
            {'G', ".##..#..#.#....#.##.#..#..###."},
            {'H', "#..#.#..#.####.#..#.#..#.#..#."},
            {'I', ".###...#....#....#....#...###."},
            {'J', "..##....#....#....#.#..#..##.."},
            {'K', "#..#.#.#..##...#.#..#.#..#..#."},
            {'L', "#....#....#....#....#....####."},
            {'O', ".##..#..#.#..#.#..#.#..#..##.."},
            {'P', "###..#..#.#..#.###..#....#...."},
            {'R', "###..#..#.#..#.###..#.#..#..#."},
            {'S', ".###.#....#.....##.....#.###.."},
            {'U', "#..#.#..#.#..#.#..#.#..#..##.."},
            {'Y', "#...##...#.#.#...#....#....#.."},
            {'Z', "####....#...#...#...#....####."},
        }};
        std::map<std::string, char> result;
        for (auto [letter, glyph] : glyphs) {
            result[std::string(glyph)] = letter;
        }
        return result;
    }();
    return letters;
}

// Reads the screen five columns at a time. An unknown glyph becomes '?'.
std::string read(const Screen &screen) {
    std::string text;
    for (size_t x = 0; x + 5 <= screen[0].size(); x += 5) {
        std::string glyph;
        for (const auto &row : screen) {
            glyph += row.substr(x, 5);
        }
        auto letter = font().find(glyph);
        text += letter == font().end() ? '?' : letter->second;
    }
    return text;
}

std::optional<long long> part_one(std::string_view input) {
    long long lit = 0;
    for (const auto &row : run(input, 50, 6)) {
        lit += std::ranges::count(row, '#');
    }
    return lit;
}

std::optional<std::string> part_two(std::string_view input) { return read(run(input, 50, 6)); }

#ifdef TEST
void test_examples() {
    auto screen = run("rect 3x2\nrotate column x=1 by 1\nrotate row y=0 by 4\n"
                      "rotate column x=1 by 1\n",
                      7, 3);
    CHECK(screen == Screen({".#..#.#", "#.#....", ".#....."}), true);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 115);
    CHECK(part_two(input), "EFEYKFRFIJ");
}
#endif

} // namespace

AOC_MAIN
