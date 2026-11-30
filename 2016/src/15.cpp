#include "aoc.hpp"

#include <cstdio>
#include <numeric>
#include <sstream>
#include <vector>

constexpr int DAY = 15;

namespace {

struct Disc {
    long long positions, start;
};

// Reads lines like `Disc #1 has 5 positions; at time=0, it is at position 4.`
std::vector<Disc> parse(std::string_view input) {
    std::vector<Disc> discs;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        int number, positions, start;
        if (std::sscanf(line.c_str(), "Disc #%d has %d positions; at time=0, it is at position %d.",
                        &number, &positions, &start) == 3) {
            discs.push_back({positions, start});
        }
    }
    return discs;
}

// The first time to press the button so the capsule falls through every slot.
// Disc i (from 1) is reached at time t + i. Once the discs so far line up, stepping
// by the least common multiple of their sizes keeps them lined up while the next one turns.
long long first_time(const std::vector<Disc> &discs) {
    long long time = 0, step = 1;
    for (size_t i = 0; i < discs.size(); i++) {
        const auto &[positions, start] = discs[i];
        while ((start + time + static_cast<long long>(i) + 1) % positions != 0) {
            time += step;
        }
        step = std::lcm(step, positions);
    }
    return time;
}

std::optional<long long> part_one(std::string_view input) { return first_time(parse(input)); }

// A new disc with 11 positions, starting at position 0, sits below the others.
std::optional<long long> part_two(std::string_view input) {
    auto discs = parse(input);
    discs.push_back({11, 0});
    return first_time(discs);
}

#ifdef TEST
void test_examples() {
    CHECK(part_one("Disc #1 has 5 positions; at time=0, it is at position 4.\n"
                   "Disc #2 has 2 positions; at time=0, it is at position 1.\n"),
          5);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 16824);
    CHECK(part_two(input), 3543984);
}
#endif

} // namespace

AOC_MAIN
