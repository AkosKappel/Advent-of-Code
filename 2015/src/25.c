#define DAY 25
#include "aoc.h"

#include <string.h>

// The code at (row, col). Codes fill the diagonals in order, so the position
// is a triangular number plus the column, and the code is the first code times
// 252533^(position - 1), mod 33554393, found by fast exponentiation.
static long long code_at(long long row, long long col) {
    long long diagonal = row + col - 1;
    long long steps = diagonal * (diagonal - 1) / 2 + col - 1;
    long long code = 20151125, base = 252533;
    const long long mod = 33554393;
    for (; steps > 0; steps /= 2) {
        if (steps % 2) {
            code = code * base % mod;
        }
        base = base * base % mod;
    }
    return code;
}

static long long part_one(const char *input) {
    long long row, col;
    const char *at = strstr(input, "row");
    if (!at || sscanf(at, "row %lld, column %lld", &row, &col) != 2) {
        return UNSOLVED;
    }
    return code_at(row, col);
}

#ifdef TEST
static void test_examples(void) {
    CHECK(code_at(1, 1), 20151125);
    CHECK(code_at(2, 1), 31916031);
    CHECK(code_at(1, 6), 33511524);
    CHECK(code_at(6, 6), 27995004);
    CHECK(code_at(5, 1), 77061);
}

static void test_input(const char *input) { CHECK(part_one(input), 2650453); }
#endif

AOC_MAIN_PART_ONE
