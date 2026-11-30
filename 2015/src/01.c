#define DAY 1
#include "aoc.h"

static long long part_one(const char *input) {
    long long floor = 0;
    for (const char *c = input; *c; c++) {
        floor += (*c == '(') - (*c == ')');
    }
    return floor;
}

static long long part_two(const char *input) {
    long long floor = 0;
    for (const char *c = input; *c; c++) {
        floor += (*c == '(') - (*c == ')');
        if (floor < 0) {
            return c - input + 1;
        }
    }
    return UNSOLVED;
}

#ifdef TEST
static void test_examples(void) {
    CHECK(part_one("(())"), 0);
    CHECK(part_one("()()"), 0);
    CHECK(part_one("((("), 3);
    CHECK(part_one("(()(()("), 3);
    CHECK(part_one("))((((("), 3);
    CHECK(part_one("())"), -1);
    CHECK(part_one("))("), -1);
    CHECK(part_one(")))"), -3);
    CHECK(part_one(")())())"), -3);

    CHECK(part_two(")"), 1);
    CHECK(part_two("()())"), 5);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 232);
    CHECK(part_two(input), 1783);
}
#endif

AOC_MAIN
