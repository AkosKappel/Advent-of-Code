#define DAY 12
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

// Sums the numbers in the JSON value at *p and moves *p past it. With
// `skip_red`, an object with a "red" value counts as 0. `is_red` reports
// whether the value was the string "red".
static long long sum_value(const char **p, bool skip_red, bool *is_red) {
    *is_red = false;
    if (**p == '[' || **p == '{') {
        char close = **p == '[' ? ']' : '}';
        bool object = close == '}', has_red = false;
        long long sum = 0;
        (*p)++;
        while (**p && **p != close) {
            if (**p == ',' || **p == ':') {
                (*p)++;
                continue;
            }
            bool red;
            sum += sum_value(p, skip_red, &red);
            // In an object, keys are strings too, but no key is "red".
            has_red |= object && red;
        }
        (*p) += **p == close;
        return skip_red && has_red ? 0 : sum;
    }
    if (**p == '"') {
        const char *end = strchr(*p + 1, '"');
        if (!end) {
            *p += strlen(*p);
            return 0;
        }
        *is_red = end - *p == 4 && strncmp(*p, "\"red", 4) == 0;
        *p = end + 1;
        return 0;
    }
    char *end;
    long long number = strtoll(*p, &end, 10);
    // Skip a character that is not part of any value, such as whitespace.
    *p = end == *p ? *p + 1 : end;
    return number;
}

static long long sum(const char *input, bool skip_red) {
    long long total = 0;
    while (*input) {
        bool red;
        total += sum_value(&input, skip_red, &red);
    }
    return total;
}

static long long part_one(const char *input) { return sum(input, false); }

static long long part_two(const char *input) { return sum(input, true); }

#ifdef TEST
static void test_examples(void) {
    CHECK(part_one("[1,2,3]"), 6);
    CHECK(part_one("{\"a\":2,\"b\":4}"), 6);
    CHECK(part_one("[[[3]]]"), 3);
    CHECK(part_one("{\"a\":{\"b\":4},\"c\":-1}"), 3);
    CHECK(part_one("{\"a\":[-1,1]}"), 0);
    CHECK(part_one("[-1,{\"a\":1}]"), 0);
    CHECK(part_one("[]"), 0);
    CHECK(part_one("{}"), 0);

    CHECK(part_two("[1,2,3]"), 6);
    CHECK(part_two("[1,{\"c\":\"red\",\"b\":2},3]"), 4);
    CHECK(part_two("{\"d\":\"red\",\"e\":[1,2,3,4],\"f\":5}"), 0);
    CHECK(part_two("[1,\"red\",5]"), 6);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 111754);
    CHECK(part_two(input), 65402);
}
#endif

AOC_MAIN
