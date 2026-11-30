#include "aoc.hpp"

#include <algorithm>
#include <sstream>
#include <vector>

constexpr int DAY = 7;

namespace {

// An address split into the parts outside square brackets and the hypernet
// sequences inside them.
struct Address {
    std::vector<std::string> supernets, hypernets;
};

Address split(const std::string &line) {
    Address address;
    std::string part;
    for (char c : line) {
        if (c == '[' || c == ']') {
            (c == '[' ? address.supernets : address.hypernets).push_back(part);
            part.clear();
        } else {
            part += c;
        }
    }
    address.supernets.push_back(part);
    return address;
}

bool has_abba(const std::string &s) {
    for (size_t i = 0; i + 3 < s.size(); i++) {
        if (s[i] != s[i + 1] && s[i] == s[i + 3] && s[i + 1] == s[i + 2]) {
            return true;
        }
    }
    return false;
}

bool supports_tls(const Address &a) {
    auto any_abba = [](const auto &parts) { return std::ranges::any_of(parts, has_abba); };
    return any_abba(a.supernets) && !any_abba(a.hypernets);
}

// True if some supernet has an ABA whose BAB appears in some hypernet.
bool supports_ssl(const Address &a) {
    for (const auto &s : a.supernets) {
        for (size_t i = 0; i + 2 < s.size(); i++) {
            if (s[i] != s[i + 1] && s[i] == s[i + 2]) {
                const std::string bab{s[i + 1], s[i], s[i + 1]};
                for (const auto &h : a.hypernets) {
                    if (h.find(bab) != std::string::npos) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

long long count(std::string_view input, bool (*supports)(const Address &)) {
    long long result = 0;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        result += !line.empty() && supports(split(line));
    }
    return result;
}

std::optional<long long> part_one(std::string_view input) { return count(input, supports_tls); }

std::optional<long long> part_two(std::string_view input) { return count(input, supports_ssl); }

#ifdef TEST
void test_examples() {
    CHECK(part_one("abba[mnop]qrst\nabcd[bddb]xyyx\naaaa[qwer]tyui\nioxxoj[asdfgh]zxcvbn\n"), 2);
    CHECK(part_two("aba[bab]xyz\nxyx[xyx]xyx\naaa[kek]eke\nzazbz[bzb]cdb\n"), 3);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 118);
    CHECK(part_two(input), 260);
}
#endif

} // namespace

AOC_MAIN
