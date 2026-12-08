#include "day05.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <format>
#include <numeric>
#include <set>
#include <string>
#include <vector>

#include "util.hpp"

namespace {

bool is_digit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }

bool is_replace(std::string_view instruction) {
    return instruction.size() == 4 && is_digit(instruction[0]) &&
           instruction.substr(1, 2) == "->" && is_digit(instruction[3]);
}

int apply_instruction_limiting_to_four_digits(int x, std::string_view instruction) {
    const int result = apply_instruction(x, instruction);
    return std::to_string(result).size() <= 4 ? result : x;
}

using State = std::set<int>;

template <typename Apply>
State next_state(const State& state, const std::vector<std::string>& instructions, Apply apply) {
    State next;
    for (const int x : state) {
        for (const auto& instruction : instructions) {
            next.insert(apply(x, instruction));
        }
    }
    return next;
}

int sum(const State& state) { return std::accumulate(state.begin(), state.end(), 0); }

} // namespace

int apply_instruction(int x, std::string_view instruction_with_brackets) {
    const auto instruction = instruction_with_brackets.substr(1, instruction_with_brackets.size() - 2);
    const auto digits = std::to_string(x);

    if (!instruction.empty() && std::ranges::all_of(instruction, is_digit)) {
        return parse_int<int>(digits + std::string{instruction});
    }
    if (instruction.starts_with('*')) {
        // Wraps on overflow, like Kotlin's Int.
        return static_cast<std::int32_t>(std::int64_t{x} * parse_int<int>(instruction.substr(1)));
    }
    if (instruction.starts_with('/')) {
        return x / parse_int<int>(instruction.substr(1));
    }
    if (is_replace(instruction)) {
        auto replaced = digits;
        std::ranges::replace(replaced, instruction[0], instruction[3]);
        return parse_int<int>(replaced);
    }
    if (instruction == "oct") {
        return parse_int<int>(std::format("{:o}", x));
    }
    if (instruction == "bksp") {
        return digits.size() <= 1 ? 0 : parse_int<int>(std::string_view{digits}.substr(0, digits.size() - 1));
    }
    return -1;
}

int day05_part1(std::string_view input) {
    const auto instructions = split(input, " ");

    State state{0};
    for (int i = 0; i < 3; ++i) {
        state = next_state(state, instructions, apply_instruction);
    }
    return sum(state);
}

int day05_part2(std::string_view input) {
    const auto instructions = split(input, " ");

    State state{0};
    while (true) {
        auto next = next_state(state, instructions, apply_instruction_limiting_to_four_digits);
        if (next == state) return sum(state);
        state = std::move(next);
    }
}
