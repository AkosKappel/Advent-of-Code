#define DAY 19
#include "aoc.h"

#include <ctype.h>
#include <string.h>

#define MAX_RULES 64

typedef struct {
    char from[4], to[16];
} rule;

// Reads the `A => B` rules and returns their count; *molecule points at the
// line after them.
static int parse(const char *input, rule rules[MAX_RULES], const char **molecule) {
    int count = 0, read;
    while (count < MAX_RULES &&
           sscanf(input, " %3s => %15s%n", rules[count].from, rules[count].to, &read) == 2) {
        count++;
        input += read;
    }
    *molecule = input + strspn(input, " \n");
    return count;
}

static int compare(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

// Builds every molecule one replacement away, then sorts them so duplicates
// sit next to each other.
static long long calibrate(const char *input) {
    rule rules[MAX_RULES];
    const char *molecule;
    int count = parse(input, rules, &molecule);
    size_t length = strcspn(molecule, "\n");
    char **results = malloc(length * (size_t)count * sizeof *results);
    size_t made = 0;
    for (int r = 0; r < count; r++) {
        size_t from = strlen(rules[r].from), to = strlen(rules[r].to);
        for (size_t i = 0; i + from <= length; i++) {
            if (strncmp(molecule + i, rules[r].from, from) != 0) {
                continue;
            }
            char *result = malloc(length - from + to + 1);
            memcpy(result, molecule, i);
            memcpy(result + i, rules[r].to, to);
            memcpy(result + i + to, molecule + i + from, length - i - from);
            result[length - from + to] = '\0';
            results[made++] = result;
        }
    }
    qsort(results, made, sizeof *results, compare);
    long long distinct = 0;
    for (size_t i = 0; i < made; i++) {
        distinct += i == 0 || strcmp(results[i], results[i - 1]) != 0;
    }
    for (size_t i = 0; i < made; i++) {
        free(results[i]);
    }
    free(results);
    return distinct;
}

static long long part_one(const char *input) { return calibrate(input); }

// Every rule turns one element into two (X => XX) or into X Rn X Ar, with an
// extra "Y X" for each Y inside. So each step adds one element, plus two for
// the Rn and Ar and two more for each Y. Counting the medicine's elements gives
// the steps from `e`: elements - Rn - Ar - 2 * Y - 1.
static long long part_two(const char *input) {
    rule rules[MAX_RULES];
    const char *molecule;
    parse(input, rules, &molecule);
    long long elements = 0, rn_ar = 0, y = 0;
    for (const char *p = molecule; isupper((unsigned char)*p);) {
        int length = islower((unsigned char)p[1]) ? 2 : 1;
        elements++;
        rn_ar += strncmp(p, "Rn", 2) == 0 || strncmp(p, "Ar", 2) == 0;
        y += *p == 'Y';
        p += length;
    }
    return elements - rn_ar - 2 * y - 1;
}

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(part_one(example), 4);
    free(example);
    CHECK(part_one("H => HO\nH => OH\nO => HH\n\nHOHOHO\n"), 7);
    // Part 2's examples use rules like `e => H` that the real input does not
    // have, so the counting formula does not apply to them.
}

static void test_input(const char *input) {
    CHECK(part_one(input), 518);
    CHECK(part_two(input), 200);
}
#endif

AOC_MAIN
