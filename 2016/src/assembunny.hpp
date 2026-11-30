// The assembunny computer shared by days 12, 23 and 25.
#pragma once

#include <array>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::assembunny {

// An operand is a register a to d, or a number.
struct Operand {
    bool is_register = false;
    long long value = 0; // the register's index, or the number
};

struct Instruction {
    std::string op;
    Operand x, y;
};

using Program = std::vector<Instruction>;
using Registers = std::array<long long, 4>;

inline Operand parse_operand(const std::string &token) {
    if (token.size() == 1 && token[0] >= 'a' && token[0] <= 'd') {
        return {true, token[0] - 'a'};
    }
    return {false, std::stoll(token)};
}

inline Program parse(std::string_view input) {
    Program program;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        std::istringstream words(line);
        std::string op, x, y;
        if (!(words >> op >> x)) {
            continue;
        }
        Instruction instruction{op, parse_operand(x), {}};
        if (words >> y) {
            instruction.y = parse_operand(y);
        }
        program.push_back(instruction);
    }
    return program;
}

// Runs the program until it steps outside it and returns the registers.
inline Registers run(const Program &program, Registers registers) {
    auto value = [&](const Operand &o) { return o.is_register ? registers[o.value] : o.value; };
    for (long long pc = 0; pc >= 0 && pc < static_cast<long long>(program.size()); pc++) {
        const auto &[op, x, y] = program[pc];
        if (op == "cpy" && y.is_register) {
            registers[y.value] = value(x);
        } else if (op == "inc") {
            registers[x.value]++;
        } else if (op == "dec") {
            registers[x.value]--;
        } else if (op == "jnz" && value(x) != 0) {
            pc += value(y) - 1;
        }
    }
    return registers;
}

} // namespace aoc::assembunny
