#define DAY 6
#include "aoc.h"

#include <string.h>

enum action { ON, OFF, TOGGLE };

// How each part changes one light for an action.
typedef int (*update)(int light, enum action action);

// Follows every instruction on a 1000x1000 grid and sums the lights' values.
static long long run(const char *input, update update) {
    int *grid = calloc(1000 * 1000, sizeof *grid);
    while (*input) {
        enum action action = strncmp(input, "turn on", 7) == 0    ? ON
                             : strncmp(input, "turn off", 8) == 0 ? OFF
                                                                  : TOGGLE;
        int x0, y0, x1, y1;
        const char *coordinates = strpbrk(input, "0123456789");
        if (!coordinates || sscanf(coordinates, "%d,%d through %d,%d", &x0, &y0, &x1, &y1) != 4) {
            break;
        }
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= y1; y++) {
                grid[x * 1000 + y] = update(grid[x * 1000 + y], action);
            }
        }
        input += strcspn(input, "\n");
        input += *input == '\n';
    }
    long long sum = 0;
    for (int i = 0; i < 1000 * 1000; i++) {
        sum += grid[i];
    }
    free(grid);
    return sum;
}

static int switch_light(int light, enum action action) {
    return action == ON ? 1 : action == OFF ? 0 : !light;
}

static long long part_one(const char *input) { return run(input, switch_light); }

static int adjust_brightness(int light, enum action action) {
    return action == ON ? light + 1 : action == OFF ? (light > 0 ? light - 1 : 0) : light + 2;
}

static long long part_two(const char *input) { return run(input, adjust_brightness); }

#ifdef TEST
static void test_examples(void) {
    CHECK(part_one("turn on 0,0 through 999,999"), 1000000);
    CHECK(part_one("toggle 0,0 through 999,0"), 1000);
    CHECK(part_one("turn on 0,0 through 999,999\n"
                   "toggle 0,0 through 999,0\n"
                   "turn off 499,499 through 500,500\n"),
          1000000 - 1000 - 4);

    CHECK(part_two("turn on 0,0 through 0,0"), 1);
    CHECK(part_two("toggle 0,0 through 999,999"), 2000000);
    CHECK(part_two("turn off 0,0 through 0,0"), 0);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 400410);
    CHECK(part_two(input), 15343601);
}
#endif

AOC_MAIN
