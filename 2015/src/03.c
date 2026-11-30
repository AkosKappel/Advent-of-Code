#define DAY 3
#include "aoc.h"

#include <string.h>

typedef struct {
    int x, y;
} house;

static int compare(const void *a, const void *b) {
    const house *p = a, *q = b;
    return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y);
}

// Counts the houses that get a present when `santas` take turns following the
// moves. Every visit is listed, then sorting puts repeat visits side by side.
static long long houses(const char *input, int santas) {
    size_t moves = strlen(input);
    house *visits = malloc((moves + (size_t)santas) * sizeof *visits);
    house position[2] = {0}; // Santa and Robo-Santa at most.
    size_t count = 0;
    for (int s = 0; s < santas; s++) {
        visits[count++] = position[s];
    }
    for (size_t i = 0; i < moves; i++) {
        house *p = &position[i % (size_t)santas];
        switch (input[i]) {
        case '^':
            p->y++;
            break;
        case 'v':
            p->y--;
            break;
        case '>':
            p->x++;
            break;
        case '<':
            p->x--;
            break;
        default:
            continue;
        }
        visits[count++] = *p;
    }
    qsort(visits, count, sizeof *visits, compare);
    long long distinct = 0;
    for (size_t i = 0; i < count; i++) {
        distinct += i == 0 || compare(&visits[i], &visits[i - 1]) != 0;
    }
    free(visits);
    return distinct;
}

static long long part_one(const char *input) { return houses(input, 1); }

static long long part_two(const char *input) { return houses(input, 2); }

#ifdef TEST
static void test(void) {
    CHECK(part_one(">"), 2);
    CHECK(part_one("^>v<"), 4);
    CHECK(part_one("^v^v^v^v^v"), 2);
    CHECK(part_two("^v"), 3);
    CHECK(part_two("^>v<"), 3);
    CHECK(part_two("^v^v^v^v^v"), 11);

    char *input = read_file("inputs", DAY);
    CHECK(part_one(input), 2572);
    CHECK(part_two(input), 2631);
    free(input);
}
#endif

AOC_MAIN
