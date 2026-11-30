#define DAY 20
#include "aoc.h"

// Finds the lowest house that gets at least `target` presents, when every elf
// leaves `per_elf` times its number at each house it visits, stopping after
// `visits` houses (0 for never). House h gets at least per_elf * h presents
// from elf h alone, so the answer is at most target / per_elf, and a sieve over
// that many houses finds it.
static long long lowest_house(long long target, long long per_elf, long long visits) {
    long long houses = target / per_elf + 1;
    long long *presents = calloc((size_t)houses + 1, sizeof *presents);
    for (long long elf = 1; elf <= houses; elf++) {
        long long last = visits ? elf * visits : houses;
        for (long long house = elf; house <= last && house <= houses; house += elf) {
            presents[house] += per_elf * elf;
        }
    }
    long long found = UNSOLVED;
    for (long long house = 1; house <= houses; house++) {
        if (presents[house] >= target) {
            found = house;
            break;
        }
    }
    free(presents);
    return found;
}

static long long part_one(const char *input) { return lowest_house(atoll(input), 10, 0); }

static long long part_two(const char *input) { return lowest_house(atoll(input), 11, 50); }

#ifdef TEST
static void test_examples(void) {
    // From the first nine houses: 10, 30, 40, 70, 60, 120, 80, 150, 130.
    CHECK(lowest_house(10, 10, 0), 1);
    CHECK(lowest_house(70, 10, 0), 4);
    CHECK(lowest_house(120, 10, 0), 6);
    CHECK(lowest_house(130, 10, 0), 8);
    // With a 2-house limit, house 4 gets only elves 2 and 4: 2 * 11 + 4 * 11 = 66.
    CHECK(lowest_house(66, 11, 2), 4);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 776160);
    CHECK(part_two(input), 786240);
}
#endif

AOC_MAIN
