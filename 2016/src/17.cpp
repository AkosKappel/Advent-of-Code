#include "aoc.hpp"
#include "md5.hpp"

#include <vector>

constexpr int DAY = 17;

namespace {

struct Route {
    std::string shortest;
    size_t longest = 0;
};

// Explores every path through the 4x4 vault, breadth first. A door is open when its
// digit of the hash of passcode plus path so far is b to f; the vault is at (3, 3).
Route explore(std::string_view passcode) {
    struct Step {
        int x, y;
        std::string path;
    };
    constexpr std::string_view DIRECTIONS = "UDLR";
    constexpr int DX[] = {0, 0, -1, 1}, DY[] = {-1, 1, 0, 0};
    Route route;
    std::vector<Step> frontier{{0, 0, ""}};
    while (!frontier.empty()) {
        std::vector<Step> next;
        for (const auto &[x, y, path] : frontier) {
            if (x == 3 && y == 3) {
                if (route.shortest.empty()) {
                    route.shortest = path;
                }
                route.longest = path.size();
                continue;
            }
            std::string hash = aoc::md5_hex(std::string(passcode) + path);
            for (int d = 0; d < 4; d++) {
                int nx = x + DX[d], ny = y + DY[d];
                if (hash[d] >= 'b' && nx >= 0 && nx < 4 && ny >= 0 && ny < 4) {
                    next.push_back({nx, ny, path + DIRECTIONS[d]});
                }
            }
        }
        frontier = std::move(next);
    }
    return route;
}

std::string_view passcode(std::string_view input) { return input.substr(0, input.find('\n')); }

std::optional<std::string> part_one(std::string_view input) {
    return explore(passcode(input)).shortest;
}

std::optional<long long> part_two(std::string_view input) {
    return explore(passcode(input)).longest;
}

#ifdef TEST
void test_examples() {
    CHECK(part_one("ihgpwlah"), "DDRRRD");
    CHECK(part_one("kglvqrro"), "DDUDRLRRUDRD");
    CHECK(part_one("ulqzkmiv"), "DRURDRUDDLLDLUURRDULRLDUUDDDRR");
    CHECK(part_two("ihgpwlah"), 370);
    CHECK(part_two("kglvqrro"), 492);
    CHECK(part_two("ulqzkmiv"), 830);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), "RDULRDDRRD");
    CHECK(part_two(input), 752);
}
#endif

} // namespace

AOC_MAIN
