#define DAY DAY_NUMBER
#include "aoc.h"

static long long part_one(const char *input) {
    (void)input;
    return UNSOLVED;
}

static long long part_two(const char *input) {
    (void)input;
    return UNSOLVED;
}

#ifdef TEST
static void test(void) {
    char *input = read_file("inputs", DAY);
    CHECK(part_one(input), UNSOLVED);
    CHECK(part_two(input), UNSOLVED);
    free(input);
}
#endif

AOC_MAIN
