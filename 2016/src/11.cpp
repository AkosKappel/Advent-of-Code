#include "aoc.hpp"

#include <algorithm>
#include <cstdint>
#include <map>
#include <sstream>
#include <unordered_set>
#include <vector>

constexpr int DAY = 11;

namespace {

constexpr int FLOORS = 4;

// The floors of one element's generator and microchip.
struct Pair {
    int generator, chip;
    auto operator<=>(const Pair &) const = default;
};

struct State {
    int elevator;
    std::vector<Pair> pairs;
};

std::vector<Pair> parse(std::string_view input) {
    std::map<std::string, Pair> elements;
    std::istringstream lines{std::string(input)};
    int floor = 0;
    for (std::string line; std::getline(lines, line); floor++) {
        // Items read `a cobalt generator` or `a cobalt-compatible microchip`.
        std::istringstream words(line);
        std::string previous;
        for (std::string word; words >> word; previous = word) {
            if (word.starts_with("generator")) {
                elements[previous].generator = floor;
            } else if (word.starts_with("microchip")) {
                elements[previous.substr(0, previous.find('-'))].chip = floor;
            }
        }
    }
    std::vector<Pair> pairs;
    for (const auto &[name, pair] : elements) {
        pairs.push_back(pair);
    }
    return pairs;
}

// Elements are interchangeable, so a state is keyed by its sorted pairs, with
// each floor packed into two bits.
uint64_t key(const State &state) {
    auto pairs = state.pairs;
    std::ranges::sort(pairs);
    uint64_t k = state.elevator;
    for (auto [generator, chip] : pairs) {
        k = k << 4 | generator << 2 | chip;
    }
    return k;
}

// A chip is fried when it shares a floor with another generator but not its own.
bool safe(const State &state) {
    for (const auto &pair : state.pairs) {
        if (pair.chip != pair.generator && std::ranges::any_of(state.pairs, [&](const Pair &p) {
                return p.generator == pair.chip;
            })) {
            return false;
        }
    }
    return true;
}

// Fewest elevator moves to bring everything to the top floor, by breadth-first search.
long long fewest_steps(std::vector<Pair> pairs) {
    State start{0, std::move(pairs)};
    std::vector<State> frontier{start};
    std::unordered_set<uint64_t> seen{key(start)};
    for (long long steps = 0; !frontier.empty(); steps++) {
        std::vector<State> next;
        for (const State &state : frontier) {
            if (state.elevator == FLOORS - 1 && std::ranges::all_of(state.pairs, [](const Pair &p) {
                    return p.generator == FLOORS - 1 && p.chip == FLOORS - 1;
                })) {
                return steps;
            }
            // Items on the elevator's floor, as pointers into a pair's two floors.
            std::vector<int Pair::*> kinds;
            std::vector<size_t> owners;
            for (size_t i = 0; i < state.pairs.size(); i++) {
                for (int Pair::*kind : {&Pair::generator, &Pair::chip}) {
                    if (state.pairs[i].*kind == state.elevator) {
                        kinds.push_back(kind);
                        owners.push_back(i);
                    }
                }
            }
            for (int direction : {1, -1}) {
                int floor = state.elevator + direction;
                if (floor < 0 || floor >= FLOORS) {
                    continue;
                }
                // Take one item (j == i) or two.
                for (size_t i = 0; i < kinds.size(); i++) {
                    for (size_t j = i; j < kinds.size(); j++) {
                        State moved = state;
                        moved.elevator = floor;
                        moved.pairs[owners[i]].*kinds[i] = floor;
                        moved.pairs[owners[j]].*kinds[j] = floor;
                        if (safe(moved) && seen.insert(key(moved)).second) {
                            next.push_back(std::move(moved));
                        }
                    }
                }
            }
        }
        frontier = std::move(next);
    }
    return -1;
}

std::optional<long long> part_one(std::string_view input) { return fewest_steps(parse(input)); }

// Two more elements, elerium and dilithium, start with both parts on the first floor.
std::optional<long long> part_two(std::string_view input) {
    auto pairs = parse(input);
    pairs.push_back({0, 0});
    pairs.push_back({0, 0});
    return fewest_steps(pairs);
}

#ifdef TEST
void test_examples() {
    CHECK(part_one("The first floor contains a hydrogen-compatible microchip and a "
                   "lithium-compatible microchip.\n"
                   "The second floor contains a hydrogen generator.\n"
                   "The third floor contains a lithium generator.\n"
                   "The fourth floor contains nothing relevant.\n"),
          11);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 33);
    CHECK(part_two(input), 57);
}
#endif

} // namespace

AOC_MAIN
