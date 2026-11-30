#include "aoc.hpp"

#include <algorithm>
#include <cstdio>
#include <sstream>
#include <vector>

constexpr int DAY = 22;

namespace {

struct Node {
    int x, y, size, used;
};

// Reads lines like `/dev/grid/node-x0-y0     92T   68T    24T   73%`.
std::vector<Node> parse(std::string_view input) {
    std::vector<Node> nodes;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        Node n;
        if (std::sscanf(line.c_str(), "/dev/grid/node-x%d-y%d %dT %dT", &n.x, &n.y, &n.size,
                        &n.used) == 4) {
            nodes.push_back(n);
        }
    }
    return nodes;
}

std::optional<long long> part_one(std::string_view input) {
    auto nodes = parse(input);
    long long pairs = 0;
    for (const Node &a : nodes) {
        for (const Node &b : nodes) {
            pairs += &a != &b && a.used > 0 && a.used <= b.size - b.used;
        }
    }
    return pairs;
}

// Fewest moves to bring the data of the top-right node to the top-left one. Data
// only ever moves into the single empty node, so a state is where the empty node
// and the goal data are; nodes too full to fit in the empty one act as walls.
std::optional<long long> part_two(std::string_view input) {
    auto nodes = parse(input);
    int width = 0, height = 0;
    for (const Node &n : nodes) {
        width = std::max(width, n.x + 1);
        height = std::max(height, n.y + 1);
    }
    const int cells = width * height;
    std::vector<bool> wall(cells);
    auto empty_node = std::ranges::find(nodes, 0, &Node::used);
    const int empty = empty_node->y * width + empty_node->x;
    for (const Node &n : nodes) {
        wall[n.y * width + n.x] = n.used > empty_node->size;
    }
    std::vector<bool> seen(static_cast<size_t>(cells) * cells);
    std::vector<std::pair<int, int>> frontier{{empty, width - 1}}; // (empty, goal)
    seen[empty * cells + width - 1] = true;
    for (long long steps = 0; !frontier.empty(); steps++) {
        std::vector<std::pair<int, int>> next;
        for (auto [e, goal] : frontier) {
            if (goal == 0) {
                return steps;
            }
            int x = e % width, y = e / width;
            for (auto [dx, dy] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                int nx = x + dx, ny = y + dy;
                if (nx < 0 || ny < 0 || nx >= width || ny >= height || wall[ny * width + nx]) {
                    continue;
                }
                // The neighbour's data moves into the empty node.
                int n = ny * width + nx;
                int moved_goal = n == goal ? e : goal;
                if (!seen[static_cast<size_t>(n) * cells + moved_goal]) {
                    seen[static_cast<size_t>(n) * cells + moved_goal] = true;
                    next.push_back({n, moved_goal});
                }
            }
        }
        frontier = std::move(next);
    }
    return std::nullopt;
}

#ifdef TEST
void test_examples() {
    CHECK(part_two("/dev/grid/node-x0-y0   10T    8T     2T   80%\n"
                   "/dev/grid/node-x0-y1   11T    6T     5T   54%\n"
                   "/dev/grid/node-x0-y2   32T   28T     4T   87%\n"
                   "/dev/grid/node-x1-y0    9T    7T     2T   77%\n"
                   "/dev/grid/node-x1-y1    8T    0T     8T    0%\n"
                   "/dev/grid/node-x1-y2   11T    7T     4T   63%\n"
                   "/dev/grid/node-x2-y0   10T    6T     4T   60%\n"
                   "/dev/grid/node-x2-y1    9T    8T     1T   88%\n"
                   "/dev/grid/node-x2-y2    9T    6T     3T   66%\n"),
          7);
}

void test_input(std::string_view input) {
    CHECK(part_one(input), 952);
    CHECK(part_two(input), 181);
}
#endif

} // namespace

AOC_MAIN
