#define DAY 24
#include "aoc.h"

#include <stdbool.h>
#include <stdint.h>

#define MAX_PACKAGES 32

typedef struct {
    long long weight[MAX_PACKAGES];
    int count;
    long long target; // the weight of each group
} sleigh;

// Whether some unused packages from index `from` on weigh exactly `left`, and
// the packages after that still split into `groups - 1` more groups.
static bool split(const sleigh *s, uint32_t used, int from, long long left, int groups) {
    if (left == 0) {
        return groups == 1 || split(s, used, 0, s->target, groups - 1);
    }
    for (int i = from; i < s->count; i++) {
        if (!(used >> i & 1) && s->weight[i] <= left &&
            split(s, used | 1u << i, i + 1, left - s->weight[i], groups)) {
            return true;
        }
    }
    return false;
}

// Tries every first group of `size` packages weighing the target, keeping the
// smallest product whose leftover packages still split into the other groups.
static void first_group(const sleigh *s, uint32_t used, int from, int size, long long left,
                        long long product, int groups, long long *best) {
    if (size == 0) {
        if (left == 0 && product < *best && split(s, used, 0, s->target, groups - 1)) {
            *best = product;
        }
        return;
    }
    for (int i = from; i < s->count; i++) {
        if (s->weight[i] <= left) {
            first_group(s, used | 1u << i, i + 1, size - 1, left - s->weight[i],
                        product * s->weight[i], groups, best);
        }
    }
}

// The smallest quantum entanglement among the first groups with the fewest packages.
static long long balance(const char *input, int groups) {
    sleigh s = {0};
    long long total = 0;
    int read;
    while (s.count < MAX_PACKAGES && sscanf(input, " %lld%n", &s.weight[s.count], &read) == 1) {
        total += s.weight[s.count++];
        input += read;
    }
    if (s.count == 0 || total % groups != 0) {
        return UNSOLVED;
    }
    s.target = total / groups;
    for (int size = 1; size <= s.count; size++) {
        long long best = LLONG_MAX;
        first_group(&s, 0, 0, size, s.target, 1, groups, &best);
        if (best != LLONG_MAX) {
            return best;
        }
    }
    return UNSOLVED;
}

static long long part_one(const char *input) { return balance(input, 3); }

static long long part_two(const char *input) { return balance(input, 4); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(part_one(example), 99);
    CHECK(part_two(example), 44);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 10439961859);
    CHECK(part_two(input), 72050269);
}
#endif

AOC_MAIN
