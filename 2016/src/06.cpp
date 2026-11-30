#include "aoc.hpp"

#include <algorithm>
#include <array>
#include <climits>
#include <sstream>
#include <vector>

constexpr int DAY = 6;

namespace {

// Picks each column's most common letter, or its least common one.
std::string correct(std::string_view input, bool most_common) {
    std::vector<std::array<int, 26>> counts;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        counts.resize(std::max(counts.size(), line.size()));
        for (size_t i = 0; i < line.size(); i++) {
            counts[i][line[i] - 'a']++;
        }
    }
    std::string message;
    for (const auto &column : counts) {
        auto pick = most_common ? std::ranges::max_element(column)
                                : std::ranges::min_element(column, [](int a, int b) {
                                      // Letters that never appear do not count.
                                      return (a ? a : INT_MAX) < (b ? b : INT_MAX);
                                  });
        message += static_cast<char>('a' + (pick - column.begin()));
    }
    return message;
}

std::optional<std::string> part_one(std::string_view input) { return correct(input, true); }

std::optional<std::string> part_two(std::string_view input) { return correct(input, false); }

#ifdef TEST
void test_examples() {
    const std::string_view signal = "eedadn\ndrvtee\neandsr\nraavrd\natevrs\ntsrnev\nsdttsa\n"
                                    "rasrtv\nnssdts\nntnada\nsvetve\ntesnvt\nvntsnd\nvrdear\n"
                                    "dvrsen\nenarar\n";
    CHECK(part_one(signal), "easter");
    CHECK(part_two(signal), "advent");
}

void test_input(std::string_view input) {
    CHECK(part_one(input), "kjxfwkdh");
    CHECK(part_two(input), "xrwcsnps");
}
#endif

} // namespace

AOC_MAIN
