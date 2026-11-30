#include "aoc.hpp"

#include <deque>
#include <numeric>

constexpr int DAY = 19;

namespace {

// Each elf in turn takes the presents of the elf to its left.
long long steal_from_left(int elves) {
    std::deque<int> circle(elves);
    std::iota(circle.begin(), circle.end(), 1);
    while (circle.size() > 1) {
        circle.push_back(circle.front());
        circle.pop_front();
        circle.pop_front();
    }
    return circle.front();
}

// Each elf in turn takes the presents of the elf across the circle, the nearer-left
// one when two are across. The circle is split into halves so the elf across is
// always at the front of the second half, or at the back of the first.
long long steal_from_across(int elves) {
    std::deque<int> left(elves / 2), right(elves - elves / 2);
    std::iota(left.begin(), left.end(), 1);
    std::iota(right.begin(), right.end(), elves / 2 + 1);
    while (!left.empty() && !right.empty()) {
        if (left.size() > right.size()) {
            left.pop_back();
        } else {
            right.pop_front();
        }
        // The next elf takes a turn: rotate the circle by one.
        right.push_back(left.front());
        left.pop_front();
        left.push_back(right.front());
        right.pop_front();
    }
    return left.empty() ? right.front() : left.front();
}

int elves(std::string_view input) { return std::stoi(std::string(input)); }

std::optional<long long> part_one(std::string_view input) { return steal_from_left(elves(input)); }

std::optional<long long> part_two(std::string_view input) {
    return steal_from_across(elves(input));
}

#ifdef TEST
void test_examples() {
    CHECK(steal_from_left(5), 3);
    CHECK(steal_from_across(5), 2);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 1834471);
    CHECK(part_two(input), 1420064);
}
#endif

} // namespace

AOC_MAIN
