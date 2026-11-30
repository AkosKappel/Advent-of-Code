#include "aoc.hpp"
#include "md5.hpp"

#include <vector>

constexpr int DAY = 14;

namespace {

// The hash of salt plus index, hashed again `stretch` more times.
std::string hash(std::string_view salt, int index, int stretch) {
    std::string h = aoc::md5_hex(std::string(salt) + std::to_string(index));
    // Rehash in place: a new string per round would allocate millions of times.
    for (int i = 0; i < stretch; i++) {
        aoc::to_hex(aoc::md5(h), h.data());
    }
    return h;
}

// The first character that appears `n` times in a row, or 0 if none does.
char run_of(std::string_view h, int n) {
    for (size_t i = 0; i + n <= h.size(); i++) {
        if (h.find_first_not_of(h[i], i) >= i + n) {
            return h[i];
        }
    }
    return 0;
}

// The index of the `nth` key: its hash has a triple, and one of the next thousand
// hashes has five of that character in a row.
long long nth_key(std::string_view salt, int nth, int stretch) {
    std::vector<std::string> hashes;
    auto hash_at = [&](int index) -> const std::string & {
        while (static_cast<int>(hashes.size()) <= index) {
            hashes.push_back(hash(salt, static_cast<int>(hashes.size()), stretch));
        }
        return hashes[index];
    };
    for (int index = 0, found = 0;; index++) {
        char c = run_of(hash_at(index), 3);
        if (c == 0) {
            continue;
        }
        const std::string five(5, c);
        for (int next = index + 1; next <= index + 1000; next++) {
            if (hash_at(next).find(five) != std::string::npos) {
                if (++found == nth) {
                    return index;
                }
                break;
            }
        }
    }
}

std::string_view salt(std::string_view input) { return input.substr(0, input.find('\n')); }

std::optional<long long> part_one(std::string_view input) { return nth_key(salt(input), 64, 0); }

std::optional<long long> part_two(std::string_view input) { return nth_key(salt(input), 64, 2016); }

#ifdef TEST
void test_examples() {
    CHECK(nth_key("abc", 1, 0), 39);
    CHECK(nth_key("abc", 2, 0), 92);
    CHECK(nth_key("abc", 64, 0), 22728);
    CHECK(hash("abc", 0, 2016), "a107ff634856bb300138cac6568c0f24");
    // The whole stretched example takes millions of hashes, slow with the sanitizers.
    CHECK(nth_key("abc", 1, 2016), 10);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 23890);
    CHECK(part_two(input), 22696);
}
#endif

} // namespace

AOC_MAIN
