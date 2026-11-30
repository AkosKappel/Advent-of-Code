#define DAY 18
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

// Animates the square grid for `steps` steps and counts the lights on. With
// `corners_stuck`, the four corner lights are always on.
static long long animate(const char *input, int steps, bool corners_stuck) {
    int n = (int)strcspn(input, "\n");
    bool *grid = calloc((size_t)(n * n), sizeof *grid);
    bool *next = calloc((size_t)(n * n), sizeof *next);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            grid[r * n + c] = input[r * (n + 1) + c] == '#';
        }
    }
    for (int step = 0; step <= steps; step++) {
        if (corners_stuck) {
            grid[0] = grid[n - 1] = grid[(n - 1) * n] = grid[n * n - 1] = true;
        }
        if (step == steps) {
            break;
        }
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                int on = 0;
                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        int rr = r + dr, cc = c + dc;
                        on += (dr || dc) && rr >= 0 && rr < n && cc >= 0 && cc < n &&
                              grid[rr * n + cc];
                    }
                }
                next[r * n + c] = on == 3 || (on == 2 && grid[r * n + c]);
            }
        }
        bool *swap = grid;
        grid = next;
        next = swap;
    }
    long long count = 0;
    for (int i = 0; i < n * n; i++) {
        count += grid[i];
    }
    free(grid);
    free(next);
    return count;
}

static long long part_one(const char *input) { return animate(input, 100, false); }

static long long part_two(const char *input) { return animate(input, 100, true); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(animate(example, 1, false), 11);
    CHECK(animate(example, 4, false), 4);
    CHECK(animate(example, 5, true), 17);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 768);
    CHECK(part_two(input), 781);
}
#endif

AOC_MAIN
