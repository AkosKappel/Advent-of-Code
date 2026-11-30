#include "aoc.hpp"

#include <algorithm>
#include <cstdio>
#include <sstream>
#include <utility>
#include <vector>

constexpr int DAY = 20;

namespace {

using Range = std::pair<long long, long long>;

constexpr long long MAX_IP = 4294967295;

// The IPs no blocked range covers, as ranges, between 0 and `max_ip`.
std::vector<Range> allowed(std::string_view input, long long max_ip) {
    std::vector<Range> blocked;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        long long low, high;
        if (std::sscanf(line.c_str(), "%lld-%lld", &low, &high) == 2) {
            blocked.push_back({low, high});
        }
    }
    std::ranges::sort(blocked);
    std::vector<Range> result;
    long long next = 0; // the lowest IP not yet known to be blocked
    for (auto [low, high] : blocked) {
        if (low > next) {
            result.push_back({next, low - 1});
        }
        next = std::max(next, high + 1);
    }
    if (next <= max_ip) {
        result.push_back({next, max_ip});
    }
    return result;
}

std::optional<long long> part_one(std::string_view input) {
    return allowed(input, MAX_IP).front().first;
}

std::optional<long long> part_two(std::string_view input) {
    long long count = 0;
    for (auto [low, high] : allowed(input, MAX_IP)) {
        count += high - low + 1;
    }
    return count;
}

#ifdef TEST
void test_examples() {
    auto ranges = allowed("5-8\n0-2\n4-7\n", 9);
    CHECK(ranges.size(), 2u);
    CHECK(ranges[0].first, 3);
    CHECK(ranges[1].first, 9);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 14975795);
    CHECK(part_two(input), 101);
}
#endif

} // namespace

AOC_MAIN
