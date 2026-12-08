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

namespace {

// Apply every instruction to the whole state, round after round, until it stops changing.
int part2_by_rounds(const std::vector<std::string>& instructions) {
    State state{0};
    while (true) {
        auto next = next_state(state, instructions, apply_instruction_limiting_to_four_digits);
        if (next == state) return sum(state);
        state = std::move(next);
    }
}

// A set of the numbers part 2 can produce: those at most four characters long, i.e. -999 to
// 9999. A flag per number makes insertion a single array access, with no allocation.
class FourDigitSet {
public:
    // Adds x, returning false if it was already present.
    bool insert(int x) {
        auto& present = present_.at(x - min);
        if (present) return false;
        present = true;
        sum_ += x;
        return true;
    }

    int sum() const { return sum_; }

private:
    static constexpr int min = -999;
    static constexpr int max = 9999;

    // On the heap, as the Atari's stack is small.
    std::vector<char> present_ = std::vector<char>(max - min + 1);
    int sum_ = 0;
};

// Everything reachable from 0, expanding each number only once.
int part2_by_search(const std::vector<std::string>& instructions) {
    FourDigitSet reached;
    reached.insert(0);
    std::vector<int> to_expand{0};
    while (!to_expand.empty()) {
        const int x = to_expand.back();
        to_expand.pop_back();
        for (const auto& instruction : instructions) {
            const int result = apply_instruction_limiting_to_four_digits(x, instruction);
            if (reached.insert(result)) to_expand.push_back(result);
        }
    }
    return reached.sum();
}

} // namespace

// Each round's state is the union of every instruction applied to every number in the
// previous state, so a bigger state always leads to a bigger next state. Hence, if the first
// round keeps 0 (e.g. "[bksp]" maps 0 to 0), every round contains the one before, and the
// state it settles on is simply every number reachable from 0. Searching for those expands
// each number once, rather than re-applying every instruction to every number each round.
// Otherwise numbers can drop out of the state, so fall back to doing it round by round.
int day05_part2(std::string_view input) {
    const auto instructions = split(input, " ");

    const auto first_round = next_state(State{0}, instructions, apply_instruction_limiting_to_four_digits);
    return first_round.contains(0) ? part2_by_search(instructions) : part2_by_rounds(instructions);
}
