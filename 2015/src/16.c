#define DAY 16
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

typedef struct {
    const char *name;
    long long count;
} compound;

// What the MFCSAM read from the gift.
static const compound READING[] = {
    {"children", 3}, {"cats", 7},     {"samoyeds", 2}, {"pomeranians", 3}, {"akitas", 0},
    {"vizslas", 0},  {"goldfish", 5}, {"trees", 3},    {"cars", 2},        {"perfumes", 1},
};

// Whether a remembered compound fits the reading. With `ranges`, cats and trees
// read as a lower bound and pomeranians and goldfish as an upper bound.
static bool fits(const char *name, long long count, bool ranges) {
    for (size_t i = 0; i < sizeof READING / sizeof READING[0]; i++) {
        if (strcmp(READING[i].name, name) != 0) {
            continue;
        }
        long long reading = READING[i].count;
        if (ranges && (strcmp(name, "cats") == 0 || strcmp(name, "trees") == 0)) {
            return count > reading;
        }
        if (ranges && (strcmp(name, "pomeranians") == 0 || strcmp(name, "goldfish") == 0)) {
            return count < reading;
        }
        return count == reading;
    }
    return false;
}

// Finds the Sue in lines like `Sue 1: children: 1, cars: 8, vizslas: 7` whose
// remembered compounds all fit.
static long long find_sue(const char *input, bool ranges) {
    while (*input) {
        size_t n = strcspn(input, "\n");
        long long sue;
        int read;
        if (sscanf(input, "Sue %lld:%n", &sue, &read) == 1) {
            const char *p = input + read;
            bool match = true;
            char name[16];
            long long count;
            int used;
            while (match && p < input + n &&
                   sscanf(p, " %15[a-z]: %lld%n", name, &count, &used) == 2) {
                match = fits(name, count, ranges);
                p += used;
                p += *p == ',';
            }
            if (match) {
                return sue;
            }
        }
        input += n + (input[n] == '\n');
    }
    return UNSOLVED;
}

static long long part_one(const char *input) { return find_sue(input, false); }

static long long part_two(const char *input) { return find_sue(input, true); }

#ifdef TEST
static void test_examples(void) {
    // The puzzle gives no examples, so these are made-up aunts.
    CHECK(part_one("Sue 1: cats: 3\nSue 2: cats: 7, cars: 2\n"), 2);
    CHECK(part_one("Sue 1: cats: 3\n"), UNSOLVED);
    CHECK(part_two("Sue 1: cats: 7\nSue 2: cats: 8, goldfish: 4\n"), 2);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 213);
    CHECK(part_two(input), 323);
}
#endif

AOC_MAIN
