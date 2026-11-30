#include "aoc.hpp"

#include <algorithm>
#include <sstream>
#include <vector>

constexpr int DAY = 21;

namespace {

void rotate_right(std::string &s, size_t steps) {
    steps %= s.size();
    std::ranges::rotate(s, s.end() - steps);
}

void rotate_left(std::string &s, size_t steps) {
    steps %= s.size();
    std::ranges::rotate(s, s.begin() + steps);
}

// Each operation as its words.
using Operations = std::vector<std::vector<std::string>>;

Operations parse(std::string_view input) {
    Operations operations;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        std::istringstream words(line);
        std::vector<std::string> w;
        for (std::string word; words >> word;) {
            w.push_back(word);
        }
        if (w.size() >= 3) {
            operations.push_back(w);
        }
    }
    return operations;
}

// Applies each operation to the password in turn.
std::string scramble(const Operations &operations, std::string password) {
    for (const auto &w : operations) {
        if (w[0] == "swap" && w[1] == "position") {
            std::swap(password[std::stoi(w[2])], password[std::stoi(w[5])]);
        } else if (w[0] == "swap") {
            std::ranges::swap(password[password.find(w[2][0])], password[password.find(w[5][0])]);
        } else if (w[0] == "rotate" && w[1] == "left") {
            rotate_left(password, std::stoi(w[2]));
        } else if (w[0] == "rotate" && w[1] == "right") {
            rotate_right(password, std::stoi(w[2]));
        } else if (w[0] == "rotate") {
            // Rotate right once, then by the letter's index, then once more from index 4.
            size_t index = password.find(w[6][0]);
            rotate_right(password, 1 + index + (index >= 4));
        } else if (w[0] == "reverse") {
            std::reverse(password.begin() + std::stoi(w[2]),
                         password.begin() + std::stoi(w[4]) + 1);
        } else if (w[0] == "move") {
            char letter = password[std::stoi(w[2])];
            password.erase(std::stoi(w[2]), 1);
            password.insert(password.begin() + std::stoi(w[5]), letter);
        }
    }
    return password;
}

// Tries every arrangement of the scrambled letters: there are only 8! of them, and
// the letter-based rotation is not reversible for every password length.
std::string unscramble(const Operations &operations, std::string_view scrambled) {
    std::string candidate(scrambled);
    std::ranges::sort(candidate);
    do {
        if (scramble(operations, candidate) == scrambled) {
            return candidate;
        }
    } while (std::ranges::next_permutation(candidate).found);
    return "";
}

std::optional<std::string> part_one(std::string_view input) {
    return scramble(parse(input), "abcdefgh");
}

std::optional<std::string> part_two(std::string_view input) {
    return unscramble(parse(input), "fbgdceah");
}

#ifdef TEST
void test_examples() {
    const auto operations = parse(
        "swap position 4 with position 0\nswap letter d with letter b\nreverse positions 0 "
        "through 4\nrotate left 1 step\nmove position 1 to position 4\nmove position 3 to "
        "position 0\nrotate based on position of letter b\nrotate based on position of letter d\n");
    CHECK(scramble(operations, "abcde"), "decab");
    CHECK(unscramble(operations, "decab"), "abcde");
}

void test_input(std::string_view input) {
    CHECK(part_one(input), "baecdfgh");
    CHECK(part_two(input), "cegdahbf");
}
#endif

} // namespace

AOC_MAIN
