#define DAY 10
#include "aoc.h"

#include <string.h>

// Applies look-and-say `rounds` times and returns the final length. Each round
// at most doubles the length, so each buffer is sized for the next round.
static long long look_and_say(const char *input, int rounds) {
    size_t length = strcspn(input, "\n");
    char *current = malloc(length + 1);
    memcpy(current, input, length);
    for (int round = 0; round < rounds; round++) {
        char *next = malloc(2 * length + 1);
        size_t out = 0;
        for (size_t i = 0; i < length;) {
            size_t run = 1;
            while (i + run < length && current[i + run] == current[i]) {
                run++;
            }
            // Runs never get longer than 3 in look-and-say, so the count is one digit.
            next[out++] = (char)('0' + run);
            next[out++] = current[i];
            i += run;
        }
        free(current);
        current = next;
        length = out;
    }
    free(current);
    return (long long)length;
}

static long long part_one(const char *input) { return look_and_say(input, 40); }

static long long part_two(const char *input) { return look_and_say(input, 50); }

#ifdef TEST
static void test_examples(void) {
    // 1 -> 11 -> 21 -> 1211 -> 111221 -> 312211
    CHECK(look_and_say("1", 1), 2);
    CHECK(look_and_say("1", 2), 2);
    CHECK(look_and_say("1", 3), 4);
    CHECK(look_and_say("1", 4), 6);
    CHECK(look_and_say("1", 5), 6);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 492982);
    CHECK(part_two(input), 6989950);
}
#endif

AOC_MAIN
