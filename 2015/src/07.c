#define DAY 7
#include "aoc.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Wire names have one or two letters, so each maps to an index below this.
#define WIRES (27 * 27)

typedef struct {
    bool is_wire;
    int value; // a wire index or a number
} operand;

typedef struct {
    char op[16]; // "" for a plain copy, else AND, OR, LSHIFT, RSHIFT or NOT
    operand left, right;
    bool known;
    uint16_t signal;
} gate;

static int wire_index(const char *name) {
    int first = name[0] - 'a' + 1;
    int second = islower((unsigned char)name[1]) ? name[1] - 'a' + 1 : 0;
    return first * 27 + second;
}

static operand parse_operand(const char *token) {
    if (isdigit((unsigned char)token[0])) {
        return (operand){false, atoi(token)};
    }
    return (operand){true, wire_index(token)};
}

// Reads lines like `x AND y -> d`, `NOT x -> h` or `123 -> x`.
static gate *parse(const char *input) {
    gate *gates = calloc(WIRES, sizeof *gates);
    char line[64];
    while (*input) {
        size_t n = strcspn(input, "\n");
        snprintf(line, sizeof line, "%.*s", (int)n, input);
        input += n + (input[n] == '\n');
        char a[16], b[16], c[16], target[16];
        gate g = {0};
        if (sscanf(line, "%15s %15s %15s -> %15s", a, b, c, target) == 4) {
            snprintf(g.op, sizeof g.op, "%s", b);
            g.left = parse_operand(a);
            g.right = parse_operand(c);
        } else if (sscanf(line, "NOT %15s -> %15s", a, target) == 2) {
            snprintf(g.op, sizeof g.op, "NOT");
            g.left = parse_operand(a);
        } else if (sscanf(line, "%15s -> %15s", a, target) == 2) {
            g.left = parse_operand(a);
        } else {
            continue;
        }
        gates[wire_index(target)] = g;
    }
    return gates;
}

static uint16_t signal(gate *gates, operand x);

// Each wire's signal is computed once and remembered, since wires feed many gates.
static uint16_t wire_signal(gate *gates, int wire) {
    gate *g = &gates[wire];
    if (!g->known) {
        uint16_t left = signal(gates, g->left);
        if (strcmp(g->op, "") == 0) {
            g->signal = left;
        } else if (strcmp(g->op, "NOT") == 0) {
            g->signal = (uint16_t)~left;
        } else {
            uint16_t right = signal(gates, g->right);
            g->signal = strcmp(g->op, "AND") == 0      ? left & right
                        : strcmp(g->op, "OR") == 0     ? left | right
                        : strcmp(g->op, "LSHIFT") == 0 ? (uint16_t)(left << right)
                                                       : (uint16_t)(left >> right);
        }
        g->known = true;
    }
    return g->signal;
}

static uint16_t signal(gate *gates, operand x) {
    return x.is_wire ? wire_signal(gates, x.value) : (uint16_t)x.value;
}

// The signal on `wire`. With `b` not negative, wire b gets that signal instead.
static long long run(const char *input, const char *wire, long long b) {
    gate *gates = parse(input);
    if (b >= 0) {
        gates[wire_index("b")] = (gate){.known = true, .signal = (uint16_t)b};
    }
    long long result = wire_signal(gates, wire_index(wire));
    free(gates);
    return result;
}

static long long part_one(const char *input) { return run(input, "a", -1); }

static long long part_two(const char *input) { return run(input, "a", part_one(input)); }

#ifdef TEST
static void test_examples(void) {
    const char *circuit = "123 -> x\n456 -> y\nx AND y -> d\nx OR y -> e\nx LSHIFT 2 -> f\n"
                          "y RSHIFT 2 -> g\nNOT x -> h\nNOT y -> i\n";
    CHECK(run(circuit, "d", -1), 72);
    CHECK(run(circuit, "e", -1), 507);
    CHECK(run(circuit, "f", -1), 492);
    CHECK(run(circuit, "g", -1), 114);
    CHECK(run(circuit, "h", -1), 65412);
    CHECK(run(circuit, "i", -1), 65079);
    CHECK(run(circuit, "x", -1), 123);
    CHECK(run(circuit, "y", -1), 456);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 956);
    CHECK(part_two(input), 40149);
}
#endif

AOC_MAIN
