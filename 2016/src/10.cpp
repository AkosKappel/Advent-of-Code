#include "aoc.hpp"

#include <algorithm>
#include <map>
#include <sstream>
#include <utility>
#include <vector>

constexpr int DAY = 10;

namespace {

// Where a bot hands a chip: ("bot", 3) or ("output", 0).
using Target = std::pair<std::string, int>;

struct Factory {
    std::map<int, std::vector<int>> bots;
    std::map<int, std::pair<Target, Target>> rules; // low and high targets per bot
    std::map<int, int> outputs;
    int comparer = -1; // the bot that compared the two chips asked about
};

// Hands out the chips until no bot holds two, noting which bot compares `a` and `b`.
Factory run(std::string_view input, int a, int b) {
    Factory f;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        std::istringstream words(line);
        std::string w, low_kind, high_kind;
        int n, low, high;
        if (line.starts_with("value")) {
            int bot;
            words >> w >> n >> w >> w >> w >> bot;
            f.bots[bot].push_back(n);
        } else if (line.starts_with("bot")) {
            words >> w >> n >> w >> w >> w >> low_kind >> low >> w >> w >> w >> high_kind >> high;
            f.rules[n] = {{low_kind, low}, {high_kind, high}};
        }
    }
    for (bool moved = true; moved;) {
        moved = false;
        for (auto &[bot, chips] : f.bots) {
            if (chips.size() < 2) {
                continue;
            }
            auto [low, high] = std::minmax(chips[0], chips[1]);
            if (low == std::min(a, b) && high == std::max(a, b)) {
                f.comparer = bot;
            }
            chips.clear();
            const auto &[low_target, high_target] = f.rules.at(bot);
            for (auto [target, chip] : {std::pair{low_target, low}, std::pair{high_target, high}}) {
                if (target.first == "bot") {
                    f.bots[target.second].push_back(chip);
                } else {
                    f.outputs[target.second] = chip;
                }
            }
            moved = true;
        }
    }
    return f;
}

std::optional<long long> part_one(std::string_view input) { return run(input, 61, 17).comparer; }

std::optional<long long> part_two(std::string_view input) {
    auto outputs = run(input, 61, 17).outputs;
    return 1LL * outputs[0] * outputs[1] * outputs[2];
}

#ifdef TEST
void test_examples() {
    auto f = run("value 5 goes to bot 2\nbot 2 gives low to bot 1 and high to bot 0\n"
                 "value 3 goes to bot 1\nbot 1 gives low to output 1 and high to bot 0\n"
                 "bot 0 gives low to output 2 and high to output 0\nvalue 2 goes to bot 2\n",
                 5, 2);
    CHECK(f.comparer, 2);
    CHECK(f.outputs[0], 5);
    CHECK(f.outputs[1], 2);
    CHECK(f.outputs[2], 3);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 98);
    CHECK(part_two(input), 4042);
}
#endif

} // namespace

AOC_MAIN
