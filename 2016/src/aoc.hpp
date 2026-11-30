// Shared runner and test helpers. A day file includes this header, sets DAY,
// defines part_one and part_two (and test_examples() and test_input() for test
// builds) and ends with AOC_MAIN, or AOC_MAIN_PART_ONE on day 25. A part
// returns an optional number or string; std::nullopt means not solved yet.
#pragma once

#include <chrono>
#include <cstdlib>
#include <format>
#include <iostream>
#include <optional>
#include <source_location>
#include <string>
#include <string_view>

namespace aoc {

// Reads data/<folder>/<day>.txt, relative to the year folder. Exits with a
// message if the file cannot be read.
std::string read_file(std::string_view folder, int day);

inline std::string to_text(std::nullopt_t) { return "unsolved"; }

template <class T> std::string to_text(const T &value) {
    if constexpr (std::is_convertible_v<const T &, std::string_view>) {
        return std::format("\"{}\"", std::string_view(value));
    } else {
        return std::format("{}", value);
    }
}

template <class T> std::string to_text(const std::optional<T> &value) {
    return value ? to_text(*value) : "unsolved";
}

// Runs one part and prints its answer and how long it took.
template <class Solve> void run(int part, Solve solve) {
    auto start = std::chrono::steady_clock::now();
    auto answer = solve();
    std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - start;
    if (answer) {
        std::cout << std::format("Part {}: {} ({:.3f} ms)\n", part, *answer, ms.count());
    } else {
        std::cout << std::format("Part {}: unsolved\n", part);
    }
}

// Fails the test run with both values if `actual` differs from `expected`.
template <class Actual, class Expected>
void check(const Actual &actual, const Expected &expected, std::string_view expression,
           std::source_location where = std::source_location::current()) {
    if (!(actual == expected)) {
        std::cerr << std::format("{}:{}: {} was {}, expected {}\n", where.file_name(), where.line(),
                                 expression, to_text(actual), to_text(expected));
        std::exit(1);
    }
}

} // namespace aoc

#define CHECK(actual, expected) ::aoc::check((actual), (expected), #actual)

#ifdef TEST
// Test builds run the day's test_examples() and, unless built with EXAMPLES_ONLY,
// its test_input() on the puzzle input.
#ifdef EXAMPLES_ONLY
#define AOC_TEST_INPUT() ((void)test_input)
#else
#define AOC_TEST_INPUT() test_input(::aoc::read_file("inputs", DAY))
#endif
#define AOC_MAIN                                                                                   \
    int main() {                                                                                   \
        test_examples();                                                                           \
        AOC_TEST_INPUT();                                                                          \
        std::cout << std::format("Day {:02}: tests passed\n", DAY);                                \
    }
#define AOC_MAIN_PART_ONE AOC_MAIN
#else
#define AOC_MAIN                                                                                   \
    int main() {                                                                                   \
        const std::string input = ::aoc::read_file("inputs", DAY);                                 \
        ::aoc::run(1, [&] { return part_one(input); });                                            \
        ::aoc::run(2, [&] { return part_two(input); });                                            \
    }
#define AOC_MAIN_PART_ONE                                                                          \
    int main() {                                                                                   \
        const std::string input = ::aoc::read_file("inputs", DAY);                                 \
        ::aoc::run(1, [&] { return part_one(input); });                                            \
    }
#endif
