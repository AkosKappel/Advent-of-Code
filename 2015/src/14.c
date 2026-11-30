#define DAY 14
#include "aoc.h"

#include <stdbool.h>

#define MAX_REINDEER 16

typedef struct {
    long long speed, fly, rest;
} reindeer;

// Reads lines like `Comet can fly 14 km/s for 10 seconds, but then must rest
// for 127 seconds.` and returns how many there were.
static int parse(const char *input, reindeer herd[MAX_REINDEER]) {
    int count = 0, read;
    reindeer r;
    while (count < MAX_REINDEER &&
           sscanf(input,
                  "%*s can fly %lld km/s for %lld seconds, but then must rest for %lld "
                  "seconds.%n",
                  &r.speed, &r.fly, &r.rest, &read) == 3) {
        herd[count++] = r;
        input += read;
    }
    return count;
}

// Distance after `t` seconds: full fly-and-rest cycles, then the flying part
// of the last, unfinished cycle.
static long long distance(reindeer r, long long t) {
    long long cycle = r.fly + r.rest, rest_of_cycle = t % cycle;
    long long flying = t / cycle * r.fly + (rest_of_cycle < r.fly ? rest_of_cycle : r.fly);
    return flying * r.speed;
}

// The winner's distance, or with `by_points` the winner's points, where every
// reindeer in the lead at the end of a second gets a point.
static long long race(const char *input, long long seconds, bool by_points) {
    reindeer herd[MAX_REINDEER];
    int count = parse(input, herd);
    long long points[MAX_REINDEER] = {0}, best = 0;
    for (long long t = by_points ? 1 : seconds; t <= seconds; t++) {
        long long lead = 0;
        for (int i = 0; i < count; i++) {
            long long d = distance(herd[i], t);
            lead = d > lead ? d : lead;
        }
        best = lead;
        for (int i = 0; i < count; i++) {
            points[i] += distance(herd[i], t) == lead;
        }
    }
    if (by_points) {
        best = 0;
        for (int i = 0; i < count; i++) {
            best = points[i] > best ? points[i] : best;
        }
    }
    return count ? best : UNSOLVED;
}

static long long part_one(const char *input) { return race(input, 2503, false); }

static long long part_two(const char *input) { return race(input, 2503, true); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(race(example, 1, false), 16);
    CHECK(race(example, 11, false), 176);
    CHECK(race(example, 1000, false), 1120);
    CHECK(race(example, 1000, true), 689);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 2660);
    CHECK(part_two(input), 1256);
}
#endif

AOC_MAIN
