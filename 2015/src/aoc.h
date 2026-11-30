// Shared runner and test helpers. A day file defines DAY, includes this header,
// defines part_one and part_two (and test_examples() and test_input() for test
// builds), and ends with
// AOC_MAIN, or AOC_MAIN_PART_ONE on day 25.
#ifndef AOC_H
#define AOC_H

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// Returned by a part that is not solved yet.
#define UNSOLVED LLONG_MIN

// Reads data/<folder>/<day>.txt, relative to the year folder. The caller frees
// the result. Exits with a message if the file cannot be read.
char *read_file(const char *folder, int day);

void aoc_print_number(int part, long long answer, double ms);
void aoc_print_text(int part, const char *answer, double ms);
double aoc_now_ms(void);

void aoc_check_number(const char *file, int line, const char *expr, long long actual,
                      long long expected);
void aoc_check_text(const char *file, int line, const char *expr, const char *actual,
                    const char *expected);

// Prints a part's answer and how long it took. Answers are numbers or strings.
#define AOC_RUN(part, call)                                                                        \
    do {                                                                                           \
        double start_ = aoc_now_ms();                                                              \
        auto answer_ = (call);                                                                     \
        _Generic((answer_),                                                                        \
            char *: aoc_print_text,                                                                \
            const char *: aoc_print_text,                                                          \
            default: aoc_print_number)(part, answer_, aoc_now_ms() - start_);                      \
    } while (0)

// Fails the test run with both values if `actual` differs from `expected`.
#define CHECK(actual, expected)                                                                    \
    _Generic((actual),                                                                             \
        char *: aoc_check_text,                                                                    \
        const char *: aoc_check_text,                                                              \
        default: aoc_check_number)(__FILE__, __LINE__, #actual, actual, expected)

#ifdef TEST
// Test builds run the day's test_examples() and, unless built with EXAMPLES_ONLY,
// its test_input() on the puzzle input.
#ifdef EXAMPLES_ONLY
#define AOC_TEST_INPUT() ((void)test_input)
#else
#define AOC_TEST_INPUT()                                                                           \
    do {                                                                                           \
        char *input = read_file("inputs", DAY);                                                    \
        test_input(input);                                                                         \
        free(input);                                                                               \
    } while (0)
#endif
#define AOC_MAIN                                                                                   \
    int main(void) {                                                                               \
        test_examples();                                                                           \
        AOC_TEST_INPUT();                                                                          \
        printf("Day %02d: tests passed\n", DAY);                                                   \
        return 0;                                                                                  \
    }
#define AOC_MAIN_PART_ONE AOC_MAIN
#else
#define AOC_MAIN                                                                                   \
    int main(void) {                                                                               \
        char *input = read_file("inputs", DAY);                                                    \
        AOC_RUN(1, part_one(input));                                                               \
        AOC_RUN(2, part_two(input));                                                               \
        free(input);                                                                               \
        return 0;                                                                                  \
    }
#define AOC_MAIN_PART_ONE                                                                          \
    int main(void) {                                                                               \
        char *input = read_file("inputs", DAY);                                                    \
        AOC_RUN(1, part_one(input));                                                               \
        free(input);                                                                               \
        return 0;                                                                                  \
    }
#endif

#endif
