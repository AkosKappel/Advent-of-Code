#define DAY 13
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct {
    char names[MAX_GUESTS][16];
    int count;
    // Happiness from seating two guests together, counted for both of them.
    long long pair[MAX_GUESTS][MAX_GUESTS];
} table;

static int guest(table *t, const char *name) {
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->names[i], name) == 0) {
            return i;
        }
    }
    if (t->count == MAX_GUESTS) {
        return -1;
    }
    snprintf(t->names[t->count], sizeof t->names[0], "%s", name);
    return t->count++;
}

// Reads lines like `Alice would gain 54 happiness units by sitting next to Bob.`
static bool parse(const char *input, table *t) {
    *t = (table){0};
    char a[16], change[8], b[16];
    long long units;
    int read;
    while (sscanf(input, " %15s would %7s %lld happiness units by sitting next to %15[^.].%n", a,
                  change, &units, b, &read) == 4) {
        int x = guest(t, a), y = guest(t, b);
        if (x < 0 || y < 0) {
            return false;
        }
        long long happiness = strcmp(change, "lose") == 0 ? -units : units;
        t->pair[x][y] += happiness;
        t->pair[y][x] += happiness;
        input += read;
    }
    return t->count > 0;
}

// Seats the remaining guests in every order after `last` and returns the best
// total, closing the circle back to guest 0.
static long long best(const table *t, bool seated[], int last, int left) {
    if (left == 0) {
        return t->pair[last][0];
    }
    long long top = LLONG_MIN;
    for (int next = 1; next < t->count; next++) {
        if (!seated[next]) {
            seated[next] = true;
            long long total = t->pair[last][next] + best(t, seated, next, left - 1);
            seated[next] = false;
            top = total > top ? total : top;
        }
    }
    return top;
}

// The table is a circle, so guest 0 can sit anywhere; only the others' order matters.
// With `add_me`, one more guest who is neutral towards everyone joins.
static long long arrange(const char *input, bool add_me) {
    table t;
    if (!parse(input, &t) || (add_me && guest(&t, "me") < 0)) {
        return UNSOLVED;
    }
    bool seated[MAX_GUESTS] = {true};
    return best(&t, seated, 0, t.count - 1);
}

static long long part_one(const char *input) { return arrange(input, false); }

static long long part_two(const char *input) { return arrange(input, true); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(part_one(example), 330);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 733);
    CHECK(part_two(input), 725);
}
#endif

AOC_MAIN
