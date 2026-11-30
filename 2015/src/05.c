#define DAY 5
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

typedef bool (*rule)(const char *s, size_t n);

// Counts the lines of `input` that pass `nice`.
static long long count_nice(const char *input, rule nice) {
    long long count = 0;
    while (*input) {
        size_t n = strcspn(input, "\n");
        count += n > 0 && nice(input, n);
        input += n + (input[n] == '\n');
    }
    return count;
}

static bool old_rules(const char *s, size_t n) {
    int vowels = 0;
    bool double_letter = false;
    for (size_t i = 0; i < n; i++) {
        vowels += strchr("aeiou", s[i]) != NULL;
        if (i + 1 < n) {
            char a = s[i], b = s[i + 1];
            double_letter |= a == b;
            if ((a == 'a' && b == 'b') || (a == 'c' && b == 'd') || (a == 'p' && b == 'q') ||
                (a == 'x' && b == 'y')) {
                return false;
            }
        }
    }
    return vowels >= 3 && double_letter;
}

// A pair of letters that appears twice without overlapping, and a letter that
// repeats with exactly one letter between.
static bool new_rules(const char *s, size_t n) {
    bool pair_twice = false, repeat_with_gap = false;
    for (size_t i = 0; i + 1 < n && !pair_twice; i++) {
        for (size_t j = i + 2; j + 1 < n; j++) {
            if (s[i] == s[j] && s[i + 1] == s[j + 1]) {
                pair_twice = true;
                break;
            }
        }
    }
    for (size_t i = 0; i + 2 < n; i++) {
        repeat_with_gap |= s[i] == s[i + 2];
    }
    return pair_twice && repeat_with_gap;
}

static long long part_one(const char *input) { return count_nice(input, old_rules); }

static long long part_two(const char *input) { return count_nice(input, new_rules); }

#ifdef TEST
static void test_examples(void) {
    CHECK(part_one("ugknbfddgicrmopn"), 1);
    CHECK(part_one("aaa"), 1);
    CHECK(part_one("jchzalrnumimnmhp"), 0);
    CHECK(part_one("haegwjzuvuyypxyu"), 0);
    CHECK(part_one("dvszwmarrgswjxmb"), 0);

    CHECK(part_two("qjhvhtzxzqqjkmpb"), 1);
    CHECK(part_two("xxyxx"), 1);
    CHECK(part_two("uurcxstgmygtbstg"), 0);
    CHECK(part_two("ieodomkazucvgmuy"), 0);
    CHECK(part_two("aaa"), 0);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 258);
    CHECK(part_two(input), 53);
}
#endif

AOC_MAIN
