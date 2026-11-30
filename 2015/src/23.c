#define DAY 23
#include "aoc.h"

#include <string.h>

#define MAX_PROGRAM 64

typedef struct {
    char op[4];
    int reg;     // 0 for a, 1 for b
    long offset; // for the jumps
} instruction;

// Runs the program with register a starting at `a` and returns register `out`.
static long long run(const char *input, unsigned long long a, char out) {
    instruction program[MAX_PROGRAM];
    int count = 0;
    while (*input && count < MAX_PROGRAM) {
        instruction *in = &program[count];
        char reg = 'a';
        if (sscanf(input, "jmp %ld", &in->offset) == 1) {
            strcpy(in->op, "jmp");
        } else if (sscanf(input, "%3s %c, %ld", in->op, &reg, &in->offset) < 2) {
            break;
        }
        in->reg = reg == 'b';
        count++;
        input += strcspn(input, "\n");
        input += *input == '\n';
    }
    unsigned long long r[2] = {a, 0};
    for (long pc = 0; pc >= 0 && pc < count;) {
        const instruction *in = &program[pc];
        unsigned long long *x = &r[in->reg];
        long next = pc + 1;
        if (strcmp(in->op, "hlf") == 0) {
            *x /= 2;
        } else if (strcmp(in->op, "tpl") == 0) {
            *x *= 3;
        } else if (strcmp(in->op, "inc") == 0) {
            (*x)++;
        } else if (strcmp(in->op, "jmp") == 0 || (strcmp(in->op, "jie") == 0 && *x % 2 == 0) ||
                   (strcmp(in->op, "jio") == 0 && *x == 1)) {
            next = pc + in->offset;
        }
        pc = next;
    }
    return (long long)r[out == 'b'];
}

static long long part_one(const char *input) { return run(input, 0, 'b'); }

static long long part_two(const char *input) { return run(input, 1, 'b'); }

#ifdef TEST
static void test_examples(void) {
    char *example = read_file("examples", DAY);
    CHECK(run(example, 0, 'a'), 2);
    free(example);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 255);
    CHECK(part_two(input), 334);
}
#endif

AOC_MAIN
