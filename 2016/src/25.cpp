#include "aoc.hpp"
#include "assembunny.hpp"

constexpr int DAY = 25;

namespace {

namespace asmb = aoc::assembunny;

// The program's output repeats, so a long enough run of 0, 1, 0, 1, ... stands for
// the endless clock signal.
constexpr size_t SIGNAL_LENGTH = 100;

bool is_clock_signal(const std::vector<long long> &output) {
    for (size_t i = 0; i < output.size(); i++) {
        if (output[i] != static_cast<long long>(i % 2)) {
            return false;
        }
    }
    return output.size() == SIGNAL_LENGTH;
}

// The lowest positive value for register a that makes the program send a clock signal.
std::optional<long long> part_one(std::string_view input) {
    auto program = asmb::parse(input);
    for (long long a = 1;; a++) {
        if (is_clock_signal(asmb::run(program, {a, 0, 0, 0}, SIGNAL_LENGTH).output)) {
            return a;
        }
    }
}

#ifdef TEST
void test_examples() {
    CHECK(is_clock_signal(
              asmb::run(asmb::parse("out 0\nout 1\njnz 1 -2\n"), {}, SIGNAL_LENGTH).output),
          true);
}

void test_input(std::string_view input) { CHECK(part_one(input), 180); }
#endif

} // namespace

AOC_MAIN_PART_ONE
