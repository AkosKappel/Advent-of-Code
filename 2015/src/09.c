#define DAY 9
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

#define MAX_PLACES 10

typedef struct {
    char names[MAX_PLACES][32];
    int count;
    long long distance[MAX_PLACES][MAX_PLACES];
} map;

static int place(map *m, const char *name) {
    for (int i = 0; i < m->count; i++) {
        if (strcmp(m->names[i], name) == 0) {
            return i;
        }
    }
    if (m->count == MAX_PLACES) {
        return -1;
    }
    snprintf(m->names[m->count], sizeof m->names[0], "%s", name);
    return m->count++;
}

// Reads lines like `London to Dublin = 464`.
static bool parse(const char *input, map *m) {
    *m = (map){0};
    char from[32], to[32];
    long long distance;
    int read;
    while (sscanf(input, " %31s to %31s = %lld%n", from, to, &distance, &read) == 3) {
        int a = place(m, from), b = place(m, to);
        if (a < 0 || b < 0) {
            return false;
        }
        m->distance[a][b] = m->distance[b][a] = distance;
        input += read;
    }
    return m->count > 0;
}

// Tries every order of the unvisited places and keeps the shortest and longest
// route lengths.
static void search(const map *m, bool visited[], int at, int left, long long length,
                   long long *shortest, long long *longest) {
    if (left == 0) {
        *shortest = length < *shortest ? length : *shortest;
        *longest = length > *longest ? length : *longest;
        return;
    }
    for (int next = 0; next < m->count; next++) {
        if (!visited[next]) {
            visited[next] = true;
            search(m, visited, next, left - 1, length + m->distance[at][next], shortest, longest);
            visited[next] = false;
        }
    }
}

static long long route(const char *input, bool want_longest) {
    map m;
    if (!parse(input, &m)) {
        return UNSOLVED;
    }
    long long shortest = LLONG_MAX, longest = 0;
    bool visited[MAX_PLACES] = {false};
    for (int start = 0; start < m.count; start++) {
        visited[start] = true;
        search(&m, visited, start, m.count - 1, 0, &shortest, &longest);
        visited[start] = false;
    }
    return want_longest ? longest : shortest;
}

static long long part_one(const char *input) { return route(input, false); }

static long long part_two(const char *input) { return route(input, true); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(part_one(example), 605);
    CHECK(part_two(example), 982);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 117);
    CHECK(part_two(input), 909);
}
#endif

AOC_MAIN
