// The assembunny computer shared by days 12, 23 and 25.
#pragma once

#include <array>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::assembunny {

enum class Op { cpy, inc, dec, jnz, tgl, out };

// An operand is a register a to d, or a number.
struct Operand {
    bool is_register = false;
    long long value = 0; // the register's index, or the number
};

struct Instruction {
    Op op;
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
    constexpr std::array<std::string_view, 6> NAMES = {"cpy", "inc", "dec", "jnz", "tgl", "out"};
    Program program;
    std::istringstream lines{std::string(input)};
    for (std::string line; std::getline(lines, line);) {
        std::istringstream words(line);
        std::string name, x, y;
        if (!(words >> name >> x)) {
            continue;
        }
        Instruction instruction{};
        for (size_t i = 0; i < NAMES.size(); i++) {
            if (NAMES[i] == name) {
                instruction.op = static_cast<Op>(i);
            }
        }
        instruction.x = parse_operand(x);
        if (words >> y) {
            instruction.y = parse_operand(y);
        }
        program.push_back(instruction);
    }
    return program;
}

struct Result {
    Registers registers;
    std::vector<long long> output;
};

// Runs the program until it steps outside it, or until it has output `max_output`
// values when that is not zero.
inline Result run(Program program, Registers registers, size_t max_output = 0) {
    Result result;
    auto value = [&](const Operand &o) { return o.is_register ? registers[o.value] : o.value; };
    const auto size = static_cast<long long>(program.size());
    // Whether `cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5` starts at `pc`: a
    // loop that adds b * d to a, done at once instead of in b * d steps.
    auto is_multiply = [&](long long pc) {
        constexpr std::array OPS = {Op::cpy, Op::inc, Op::dec, Op::jnz, Op::dec, Op::jnz};
        if (pc + 6 > size) {
            return false;
        }
        for (size_t i = 0; i < OPS.size(); i++) {
            if (program[pc + i].op != OPS[i]) {
                return false;
            }
        }
        const auto &[copy, add, count, inner, count_outer, outer] =
            std::tie(program[pc], program[pc + 1], program[pc + 2], program[pc + 3],
                     program[pc + 4], program[pc + 5]);
        auto is_jump_back = [](const Operand &o, long long by) {
            return !o.is_register && o.value == -by;
        };
        return copy.y.is_register && count.x.value == copy.y.value &&
               inner.x.value == copy.y.value && is_jump_back(inner.y, 2) &&
               outer.x.value == count_outer.x.value && is_jump_back(outer.y, 5) &&
               add.x.value != copy.y.value && add.x.value != count_outer.x.value;
    };
    for (long long pc = 0; pc >= 0 && pc < size; pc++) {
        const auto &[op, x, y] = program[pc];
        if (is_multiply(pc)) {
            const long long d = program[pc + 4].x.value;
            registers[program[pc + 1].x.value] += value(x) * registers[d];
            registers[y.value] = 0;
            registers[d] = 0;
            pc += 5;
            continue;
        }
        switch (op) {
        case Op::cpy:
            if (y.is_register) {
                registers[y.value] = value(x);
            }
            break;
        case Op::inc:
            registers[x.value]++;
            break;
        case Op::dec:
            registers[x.value]--;
            break;
        case Op::jnz:
            if (value(x) != 0) {
                pc += value(y) - 1;
            }
            break;
        case Op::tgl:
            if (long long target = pc + value(x); target >= 0 && target < size) {
                Op &toggled = program[target].op;
                switch (toggled) {
                case Op::inc:
                    toggled = Op::dec;
                    break;
                case Op::dec:
                case Op::tgl:
                case Op::out:
                    toggled = Op::inc;
                    break;
                case Op::jnz:
                    toggled = Op::cpy;
                    break;
                case Op::cpy:
                    toggled = Op::jnz;
                    break;
                }
            }
            break;
        case Op::out:
            result.output.push_back(value(x));
            if (result.output.size() == max_output) {
                result.registers = registers;
                return result;
            }
            break;
        }
    }
    result.registers = registers;
    return result;
}

} // namespace aoc::assembunny
