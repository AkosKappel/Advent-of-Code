#include "aoc.h"

#include <string.h>
#include <time.h>

char *read_file(const char *folder, int day) {
    char path[64];
    snprintf(path, sizeof path, "data/%s/%02d.txt", folder, day);
    FILE *file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "could not open %s (run from the 2015 folder)\n", path);
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *text = malloc((size_t)size + 1);
    if (!text || fread(text, 1, (size_t)size, file) != (size_t)size) {
        fprintf(stderr, "could not read %s\n", path);
        exit(1);
    }
    text[size] = '\0';
    fclose(file);
    return text;
}

double aoc_now_ms(void) {
    struct timespec now;
    timespec_get(&now, TIME_MONOTONIC);
    return (double)now.tv_sec * 1e3 + (double)now.tv_nsec / 1e6;
}

void aoc_print_number(int part, long long answer, double ms) {
    if (answer == UNSOLVED) {
        printf("Part %d: unsolved\n", part);
    } else {
        printf("Part %d: %lld (%.3f ms)\n", part, answer, ms);
    }
}

void aoc_print_text(int part, const char *answer, double ms) {
    if (!answer) {
        printf("Part %d: unsolved\n", part);
    } else {
        printf("Part %d: %s (%.3f ms)\n", part, answer, ms);
    }
}

void aoc_check_number(const char *file, int line, const char *expr, long long actual,
                      long long expected) {
    if (actual != expected) {
        fprintf(stderr, "%s:%d: %s was %lld, expected %lld\n", file, line, expr, actual, expected);
        exit(1);
    }
}

void aoc_check_text(const char *file, int line, const char *expr, const char *actual,
                    const char *expected) {
    if (!actual || strcmp(actual, expected) != 0) {
        fprintf(stderr, "%s:%d: %s was \"%s\", expected \"%s\"\n", file, line, expr,
                actual ? actual : "(null)", expected);
        exit(1);
    }
}
