#include "aoc.hpp"

#include <fstream>
#include <sstream>

namespace aoc {

std::string read_file(std::string_view folder, int day) {
    const std::string path = std::format("data/{}/{:02}.txt", folder, day);
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << std::format("could not open {} (run from the 2016 folder)\n", path);
        std::exit(1);
    }
    std::ostringstream text;
    text << file.rdbuf();
    return text.str();
}

} // namespace aoc
