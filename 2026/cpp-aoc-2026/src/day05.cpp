#include "day05.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <climits>
#include <cstdint>
#include <numeric>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "util.hpp"

// The calculator works on the decimal digits shown on its display, which the Kotlin solution
// modelled with strings. Here it's done arithmetically on 32-bit values instead (64-bit
// multiplication and division are slow library calls on a 68000), copying the string
// version's behaviour exactly, including for negative numbers and overflow.

namespace {

bool is_digit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }

enum class Op { Append, Multiply, Divide, Replace, Oct, Backspace, Unknown };

struct Instruction {
    Op op = Op::Unknown;
    int operand = 0;           // Append: the digits as a number; Multiply/Divide: the operand
    std::uint32_t scale = 1;   // Append: 10 to the power of the number of digits appended
    std::uint32_t from = 0;    // Replace: the digit to replace...
    std::uint32_t to = 0;      // ...and what to replace it with
};

Instruction parse_instruction(std::string_view instruction_with_brackets) {
    if (instruction_with_brackets.size() < 2) {
        throw std::invalid_argument("Invalid instruction: " + std::string{instruction_with_brackets});
    }
    const auto instruction = instruction_with_brackets.substr(1, instruction_with_brackets.size() - 2);

    if (!instruction.empty() && std::ranges::all_of(instruction, is_digit)) {
        // Appending more than 9 digits would overflow anything but a display showing 0.
        if (instruction.size() > 9) {
            throw std::invalid_argument("Too many digits to append: " + std::string{instruction});
        }
        std::uint32_t scale = 1;
        for (std::size_t i = 0; i < instruction.size(); ++i) scale *= 10;
        return {.op = Op::Append, .operand = parse_int<int>(instruction), .scale = scale};
    }
    if (instruction.starts_with('*')) {
        return {.op = Op::Multiply, .operand = parse_int<int>(instruction.substr(1))};
    }
    if (instruction.starts_with('/')) {
        const int divisor = parse_int<int>(instruction.substr(1));
        if (divisor == 0) throw std::invalid_argument("Division by zero");
        return {.op = Op::Divide, .operand = divisor};
    }
    if (instruction.size() == 4 && is_digit(instruction[0]) && instruction.substr(1, 2) == "->" &&
        is_digit(instruction[3])) {
        return {.op = Op::Replace,
                .from = static_cast<std::uint32_t>(instruction[0] - '0'),
                .to = static_cast<std::uint32_t>(instruction[3] - '0')};
    }
    if (instruction == "oct") return {.op = Op::Oct};
    if (instruction == "bksp") return {.op = Op::Backspace};
    return {};
}

std::vector<Instruction> parse_instructions(std::string_view input) {
    std::vector<Instruction> instructions;
    for (const auto& instruction : split(input, " ")) {
        instructions.push_back(parse_instruction(instruction));
    }
    return instructions;
}

[[noreturn]] void overflow() { throw std::out_of_range("Display overflow"); }

// The number shown without its minus sign. (Fits even for INT_MIN.)
std::uint32_t magnitude(int x) {
    return x < 0 ? 0u - static_cast<std::uint32_t>(x) : static_cast<std::uint32_t>(x);
}

// Puts the minus sign back, checking the result fits in an int.
int with_sign(std::uint32_t magnitude, bool negative) {
    if (negative) {
        if (magnitude > std::uint32_t{INT_MAX} + 1) overflow();
        return static_cast<int>(0u - magnitude);  // wraps to the negative value
    }
    if (magnitude > INT_MAX) overflow();
    return static_cast<int>(magnitude);
}

// Rewrites each digit of n in the given base, then reads the digits back as decimal.
template <typename RewriteDigit>
std::uint32_t rewrite_digits(std::uint32_t n, std::uint32_t base, RewriteDigit rewrite) {
    std::array<std::uint32_t, 32> digits{};  // least significant first
    std::size_t count = 0;
    do {
        digits[count++] = rewrite(n % base);
        n /= base;
    } while (n > 0);

    std::uint32_t result = 0;
    while (count > 0) {
        if (__builtin_mul_overflow(result, 10u, &result) ||
            __builtin_add_overflow(result, digits[--count], &result)) {
            overflow();
        }
    }
    return result;
}

int apply(int x, const Instruction& instruction) {
    const bool negative = x < 0;

    switch (instruction.op) {
        case Op::Append: {
            // e.g. 12 [34] -> 1234, -12 [34] -> -1234
            std::uint32_t result;
            if (__builtin_mul_overflow(magnitude(x), instruction.scale, &result) ||
                __builtin_add_overflow(result, static_cast<std::uint32_t>(instruction.operand), &result)) {
                overflow();
            }
            return with_sign(result, negative);
        }
        case Op::Multiply: {
            // Wraps on overflow, like Kotlin's Int.
            int result;
            __builtin_mul_overflow(x, instruction.operand, &result);
            return result;
        }
        case Op::Divide:
            return x / instruction.operand;
        case Op::Replace: {
            const auto from = instruction.from;
            const auto to = instruction.to;
            return with_sign(rewrite_digits(magnitude(x), 10, [=](std::uint32_t d) { return d == from ? to : d; }),
                             negative);
        }
        case Op::Oct:
            // The octal digits, read as decimal: 8 -> 10
            return with_sign(rewrite_digits(magnitude(x), 8, [](std::uint32_t d) { return d; }), negative);
        case Op::Backspace:
            // Removing the last digit leaves just "-" for -9 to -1, which isn't a number.
            if (-9 <= x && x <= -1) throw std::invalid_argument("Display shows just \"-\"");
            return x / 10;
        case Op::Unknown:
            return -1;
    }
    return -1;
}

int apply_limiting_to_four_digits(int x, const Instruction& instruction) {
    // At most four characters on the display, including any minus sign.
    const int result = apply(x, instruction);
    return -999 <= result && result <= 9999 ? result : x;
}

using State = std::set<int>;

template <typename Apply>
State next_state(const State& state, const std::vector<Instruction>& instructions, Apply apply) {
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
    return apply(x, parse_instruction(instruction_with_brackets));
}

int day05_part1(std::string_view input) {
    const auto instructions = parse_instructions(input);

    State state{0};
    for (int i = 0; i < 3; ++i) {
        state = next_state(state, instructions, apply);
    }
    return sum(state);
}

namespace {

// Apply every instruction to the whole state, round after round, until it stops changing.
int part2_by_rounds(const std::vector<Instruction>& instructions) {
    State state{0};
    while (true) {
        auto next = next_state(state, instructions, apply_limiting_to_four_digits);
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
int part2_by_search(const std::vector<Instruction>& instructions) {
    FourDigitSet reached;
    reached.insert(0);
    std::vector<int> to_expand{0};
    while (!to_expand.empty()) {
        const int x = to_expand.back();
        to_expand.pop_back();
        for (const auto& instruction : instructions) {
            const int result = apply_limiting_to_four_digits(x, instruction);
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
    const auto instructions = parse_instructions(input);

    const auto first_round = next_state(State{0}, instructions, apply_limiting_to_four_digits);
    return first_round.contains(0) ? part2_by_search(instructions) : part2_by_rounds(instructions);
}
