#define DAY 2
#include "aoc.h"

// Each part measures one present from its sides, sorted smallest first.
typedef long long (*measure)(long long a, long long b, long long c);

static void order(long long *x, long long *y) {
    if (*x > *y) {
        long long t = *x;
        *x = *y;
        *y = t;
    }
}

// Sums `measure` over every `LxWxH` line.
static long long total(const char *input, measure measure) {
    long long sum = 0, a, b, c;
    int read;
    while (sscanf(input, "%lldx%lldx%lld\n%n", &a, &b, &c, &read) == 3) {
        order(&a, &b);
        order(&b, &c);
        order(&a, &b);
        sum += measure(a, b, c);
        input += read;
    }
    return sum;
}

// The surface area plus the smallest side as slack.
static long long paper(long long a, long long b, long long c) {
    return 2 * (a * b + b * c + c * a) + a * b;
}

static long long part_one(const char *input) { return total(input, paper); }

// The smallest perimeter plus the volume for the bow.
static long long ribbon(long long a, long long b, long long c) { return 2 * (a + b) + a * b * c; }

static long long part_two(const char *input) { return total(input, ribbon); }

#ifdef TEST
static void test(void) {
    CHECK(part_one("2x3x4"), 58);
    CHECK(part_one("1x1x10"), 43);
    CHECK(part_two("2x3x4"), 34);
    CHECK(part_two("1x1x10"), 14);

    char *input = read_file("inputs", DAY);
    CHECK(part_one(input), 1598415);
    CHECK(part_two(input), 3812909);
    free(input);
}
#endif

AOC_MAIN
