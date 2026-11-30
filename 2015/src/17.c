#define DAY 17
#include "aoc.h"

#include <stdbit.h>
#include <stdbool.h>

#define MAX_CONTAINERS 24

// Counts the sets of containers that hold exactly `liters`. With `fewest`,
// counts only the sets that use the fewest containers. There are only 2^20
// sets of 20 containers, so every set is checked as a bit mask.
static long long combinations(const char *input, long long liters, bool fewest) {
    long long size[MAX_CONTAINERS];
    int count = 0, read;
    while (count < MAX_CONTAINERS && sscanf(input, " %lld%n", &size[count], &read) == 1) {
        count++;
        input += read;
    }
    long long ways[MAX_CONTAINERS + 1] = {0}; // by number of containers used
    for (unsigned long mask = 0; mask < 1UL << count; mask++) {
        long long total = 0;
        for (int i = 0; i < count; i++) {
            total += mask >> i & 1 ? size[i] : 0;
        }
        if (total == liters) {
            ways[stdc_count_ones(mask)]++;
        }
    }
    long long sum = 0;
    for (int used = 0; used <= count; used++) {
        if (fewest && ways[used] > 0) {
            return ways[used];
        }
        sum += ways[used];
    }
    return sum;
}

static long long part_one(const char *input) { return combinations(input, 150, false); }

static long long part_two(const char *input) { return combinations(input, 150, true); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(combinations(example, 25, false), 4);
    CHECK(combinations(example, 25, true), 3);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 1304);
    CHECK(part_two(input), 18);
}
#endif

AOC_MAIN
