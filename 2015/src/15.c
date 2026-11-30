#define DAY 15
#include "aoc.h"

#include <string.h>

#define MAX_INGREDIENTS 8
#define PROPERTIES 5 // capacity, durability, flavor, texture, calories
#define CALORIES 4

typedef struct {
    long long property[MAX_INGREDIENTS][PROPERTIES];
    int count;
    long long calories; // the required calorie total, or -1 for any
} kitchen;

static long long score(const kitchen *k, const int amount[]) {
    long long total[PROPERTIES] = {0};
    for (int i = 0; i < k->count; i++) {
        for (int p = 0; p < PROPERTIES; p++) {
            total[p] += amount[i] * k->property[i][p];
        }
    }
    if (k->calories >= 0 && total[CALORIES] != k->calories) {
        return 0;
    }
    long long product = 1;
    for (int p = 0; p < CALORIES; p++) {
        product *= total[p] > 0 ? total[p] : 0;
    }
    return product;
}

// Tries every split of the teaspoons left over the ingredients from `i` on.
static long long best(const kitchen *k, int amount[], int i, int left) {
    if (i == k->count - 1) {
        amount[i] = left;
        return score(k, amount);
    }
    long long top = 0;
    for (int spoons = 0; spoons <= left; spoons++) {
        amount[i] = spoons;
        long long s = best(k, amount, i + 1, left - spoons);
        top = s > top ? s : top;
    }
    return top;
}

static long long cookie(const char *input, long long calories) {
    kitchen k = {.calories = calories};
    for (int read; k.count < MAX_INGREDIENTS; k.count++, input += read) {
        long long *p = k.property[k.count];
        if (sscanf(input,
                   " %*[^:]: capacity %lld, durability %lld, flavor %lld, texture %lld, "
                   "calories %lld%n",
                   &p[0], &p[1], &p[2], &p[3], &p[4], &read) != 5) {
            break;
        }
    }
    if (k.count == 0) {
        return UNSOLVED;
    }
    int amount[MAX_INGREDIENTS];
    return best(&k, amount, 0, 100);
}

static long long part_one(const char *input) { return cookie(input, -1); }

static long long part_two(const char *input) { return cookie(input, 500); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(part_one(example), 62842880);
    CHECK(part_two(example), 57600000);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 21367368);
    CHECK(part_two(input), 1766400);
}
#endif

AOC_MAIN
