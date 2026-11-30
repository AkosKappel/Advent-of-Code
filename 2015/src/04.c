#define DAY 4
#include "aoc.h"
#include "md5.h"

#include <string.h>

// Finds the lowest number whose MD5 together with the key starts with `zeros`
// zero hex digits.
static long long mine(const char *input, int zeros) {
    char text[64];
    size_t key = strcspn(input, "\n");
    if (key > 32) {
        return UNSOLVED;
    }
    memcpy(text, input, key);
    for (long long n = 1;; n++) {
        int length = (int)key + snprintf(text + key, sizeof text - key, "%lld", n);
        uint8_t digest[16];
        md5(text, (size_t)length, digest);
        int i = 0;
        // Each byte holds two hex digits, high one first.
        while (i < zeros && (digest[i / 2] >> (i % 2 ? 0 : 4) & 0xf) == 0) {
            i++;
        }
        if (i == zeros) {
            return n;
        }
    }
}

static long long part_one(const char *input) { return mine(input, 5); }

static long long part_two(const char *input) { return mine(input, 6); }

#ifdef TEST
static void hex(const char *text, char out[33]) {
    uint8_t digest[16];
    md5(text, strlen(text), digest);
    for (int i = 0; i < 16; i++) {
        snprintf(out + 2 * i, 3, "%02x", digest[i]);
    }
}

static void test_examples(void) {
    // Known MD5 values, including inputs that need one and two padding blocks.
    char out[33];
    hex("", out);
    CHECK(out, "d41d8cd98f00b204e9800998ecf8427e");
    hex("abc", out);
    CHECK(out, "900150983cd24fb0d6963f7d28e17f72");
    hex("12345678901234567890123456789012345678901234567890123456789012345678901234567890", out);
    CHECK(out, "57edf4a22be3c955ac49da2e2107b67a");

    CHECK(part_one("abcdef"), 609043);
    CHECK(part_one("pqrstuv"), 1048970);
}

static void test_input(const char *input) {
    CHECK(part_one(input), 346386);
    CHECK(part_two(input), 9958218);
}
#endif

AOC_MAIN
