#define DAY 8
#include "aoc.h"

#include <string.h>

// Code characters minus in-memory characters: the two quotes, one for each
// `\\` or `\"`, and three for each `\xNN`.
static long long decode_savings(const char *line, size_t n) {
    long long saved = 2;
    for (size_t i = 1; i + 1 < n; i++) {
        if (line[i] == '\\') {
            int skip = line[i + 1] == 'x' ? 3 : 1;
            saved += skip;
            i += (size_t)skip;
        }
    }
    return saved;
}

typedef long long (*measure)(const char *line, size_t n);

static long long sum_lines(const char *input, measure measure) {
    long long total = 0;
    while (*input) {
        size_t n = strcspn(input, "\n");
        if (n > 0) {
            total += measure(input, n);
        }
        input += n + (input[n] == '\n');
    }
    return total;
}

static long long part_one(const char *input) { return sum_lines(input, decode_savings); }

// Encoded characters minus code characters: two new quotes, plus one escape
// for each quote or backslash already there.
static long long encode_cost(const char *line, size_t n) {
    long long extra = 2;
    for (size_t i = 0; i < n; i++) {
        extra += line[i] == '"' || line[i] == '\\';
    }
    return extra;
}

static long long part_two(const char *input) { return sum_lines(input, encode_cost); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(part_one(example), 12);
    CHECK(part_two(example), 19);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 1371);
    CHECK(part_two(input), 2117);
}
#endif

AOC_MAIN
