#include "day08.hpp"

#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>

#include "util.hpp"

namespace {

struct Puzzle {
    std::string seed;
    int password_start;   // 1-based position
    int password_length;
};

std::string_view after_prefix(std::string_view line, std::string_view prefix) {
    if (!line.starts_with(prefix)) {
        throw std::invalid_argument("Expected \"" + std::string{prefix} + "...\", got \"" + std::string{line} + "\"");
    }
    return line.substr(prefix.size());
}

Puzzle parse(std::string_view input) {
    const auto input_lines = lines(input);
    if (input_lines.size() != 3) throw std::invalid_argument("Expected three lines of input");

    const auto seed = after_prefix(input_lines[0], "Seed: ");
    // With a single-letter seed, step 2 would need position 3 before it exists.
    if (seed.size() < 2 || seed.find_first_not_of("abcdefghijklmnopqrstuvwxyz") != std::string_view::npos) {
        throw std::invalid_argument("Invalid seed: " + std::string{seed});
    }
    return {std::string{seed},
            parse_int<int>(after_prefix(input_lines[1], "Password start: ")),
            parse_int<int>(after_prefix(input_lines[2], "Password length: "))};
}

// floor(sqrt(x)), exactly: a floating-point estimate, corrected.
std::int64_t isqrt(std::int64_t x) {
    auto r = static_cast<std::int64_t>(std::sqrt(static_cast<double>(x)));
    while (r * r > x) --r;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r;
}

// Number of characters appended by the first n steps.
std::int64_t triangle(std::int64_t n) { return n * (n + 1) / 2; }

// The character at (1-based) position i of the fully grown sequence.
//
// Step n appends n characters, so after n steps the length is seed + n(n+1)/2. A position
// beyond the seed was appended by the first step n whose total reaches it, as the k-th
// character of that step's chunk. The chunk is positions n to 2n - 1 reversed, so its k-th
// character is the one at position 2n - k: an earlier position, so repeat from there.
char char_at(std::string_view seed, std::int64_t i) {
    const auto seed_length = static_cast<std::int64_t>(seed.size());
    while (i > seed_length) {
        const std::int64_t appended = i - seed_length;
        // Smallest n with n(n+1)/2 >= appended: n = ceil((sqrt(8 * appended + 1) - 1) / 2).
        std::int64_t n = (isqrt(8 * appended + 1) - 1) / 2;
        if (triangle(n) < appended) ++n;
        const std::int64_t k = appended - triangle(n - 1);
        i = 2 * n - k;
    }
    return seed[i - 1];
}

} // namespace

std::string extend_sequence(int n, std::string_view sequence) {
    if (n < 1 || sequence.size() < static_cast<std::size_t>(2 * n - 1)) {
        throw std::out_of_range("Sequence too short for step " + std::to_string(n));
    }
    const auto chunk = sequence.substr(n - 1, n);
    return std::string{sequence} + std::string{chunk.rbegin(), chunk.rend()};
}

// Grow the sequence until the password is in it.
std::string day08_part1(std::string_view input) {
    const auto puzzle = parse(input);
    const auto end = static_cast<std::size_t>(puzzle.password_start + puzzle.password_length - 1);

    std::string sequence = puzzle.seed;
    for (int n = 1; sequence.size() < end; ++n) {
        sequence = extend_sequence(n, sequence);
    }
    return sequence.substr(puzzle.password_start - 1, puzzle.password_length);
}

// The password is 100 trillion characters further in: far too far to grow the sequence, so
// work out each character's origin instead.
std::string day08_part2(std::string_view input) {
    const auto puzzle = parse(input);
    const std::int64_t start = 100'000'000'000'000 + puzzle.password_start;

    std::string password;
    for (std::int64_t i = start; i < start + puzzle.password_length; ++i) {
        password += char_at(puzzle.seed, i);
    }
    return password;
}
