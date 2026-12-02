#include <format>
#include <iostream>
#include <string>
#include <unordered_map>

#include <common/read.h>
#include <common/types.h>

static constexpr usz cycle_size = 6;
std::vector<c8> g_modulo_to_char { 'r', 'o', 'y', 'g', 'b', 'v' };
std::unordered_map<c8, usz> g_char_to_modulo = {
    { 'r', 0 }, { 'o', 1 }, { 'y', 2 }, { 'g', 3 }, { 'b', 4 }, { 'v', 5 },
};

usz calculate_movement(const std::string& program) {
    usz steps = 0;
    for (auto c : program) {
        usz steps_modulo = steps % cycle_size;
        usz instruction_modulo = g_char_to_modulo[c];
        if (instruction_modulo > steps_modulo) {
            steps += instruction_modulo - steps_modulo;
        } else {
            steps += (cycle_size - steps_modulo) + instruction_modulo;
        }
    }

    return steps;
}

int main() {
    // read all programs
    auto lines = aoc::read_all_input_lines();
    for (usz index = 0; index < lines.size(); index++)
        std::cout << std::format("line {}: {}\n", index, calculate_movement(lines[index]));
}
