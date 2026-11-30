#define DAY 11
#include "aoc.h"

#include <stdbool.h>
#include <string.h>

#define LENGTH 8

static bool valid(const char *p) {
    bool straight = false;
    for (int i = 0; i < LENGTH; i++) {
        if (strchr("iol", p[i])) {
            return false;
        }
        straight |= i + 2 < LENGTH && p[i + 1] == p[i] + 1 && p[i + 2] == p[i] + 2;
    }
    // Two pairs of different letters; pairs of different letters never overlap.
    char first_pair = 0;
    bool two_pairs = false;
    for (int i = 0; i + 1 < LENGTH; i++) {
        if (p[i] == p[i + 1]) {
            if (first_pair && p[i] != first_pair) {
                two_pairs = true;
            }
            first_pair = first_pair ? first_pair : p[i];
        }
    }
    return straight && two_pairs;
}

// Writes the next valid password after `old` into `out`.
static const char *next_password(const char *old, char out[LENGTH + 1]) {
    memcpy(out, old, LENGTH);
    out[LENGTH] = '\0';
    do {
        int i = LENGTH - 1;
        while (i >= 0 && out[i] == 'z') {
            out[i--] = 'a';
        }
        if (i < 0) {
            return NULL;
        }
        out[i]++;
    } while (!valid(out));
    return out;
}

static const char *part_one(const char *input) {
    static char password[LENGTH + 1];
    return next_password(input, password);
}

static const char *part_two(const char *input) {
    static char password[LENGTH + 1];
    const char *expired = part_one(input);
    return expired ? next_password(expired, password) : NULL;
}

#ifdef TEST
static void test_examples(void) {
    CHECK(valid("hijklmmn"), 0);
    CHECK(valid("abbceffg"), 0);
    CHECK(valid("abbcegjk"), 0);
    CHECK(part_one("abcdefgh"), "abcdffaa");
    CHECK(part_one("ghijklmn"), "ghjaabcc");
}

static void test_input(const char *input) {
    CHECK(part_one(input), "cqjxxyzz");
    CHECK(part_two(input), "cqkaabcc");
}
#endif

AOC_MAIN
