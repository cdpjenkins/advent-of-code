#include "day04.hpp"

#include <string>
#include <vector>

#include "util.hpp"

namespace {

// A known (not '?') character, and how far it is from the previous known one (or from the
// start, for the first).
struct Known {
    std::size_t gap;
    char c;
};

// Could the sequence be a pattern of this length repeated? Only the known characters are
// visited, keeping track of where each one falls in the pattern by adding the gaps and
// wrapping round, rather than with i % length: there's no 32-bit divide instruction on a
// 68000, so % is a slow library call there.
bool fits_length(std::size_t length, const std::vector<Known>& known, std::vector<char>& pattern) {
    pattern.assign(length, '?');  // reuses the buffer's memory from earlier tries

    std::size_t position = 0;  // in the pattern
    for (const auto& [gap, c] : known) {
        position += gap;
        if (position >= length) {
            position -= length;
            if (position >= length) position %= length;  // only for gaps longer than the pattern
        }

        char& expected = pattern[position];
        if (expected != '?' && expected != c) return false;
        expected = c;
    }
    return true;
}

} // namespace

int minimum_length_for(std::string_view sequence) {
    if (sequence.empty()) throw std::invalid_argument("Empty sequence");

    std::vector<Known> known;
    std::size_t previous = 0;
    for (std::size_t i = 0; i < sequence.size(); ++i) {
        if (sequence[i] != '?') {
            known.push_back({i - previous, sequence[i]});
            previous = i;
        }
    }

    std::vector<char> pattern;
    pattern.reserve(sequence.size());
    for (std::size_t length = 1; length < sequence.size(); ++length) {
        if (fits_length(length, known, pattern)) return static_cast<int>(length);
    }
    return static_cast<int>(sequence.size());  // a pattern as long as the sequence always fits
}

int day04_part1(std::string_view input) {
    int total = 0;
    for (const auto line : lines(input)) {
        total += minimum_length_for(line);
    }
    return total;
}

int day04_part2(std::string_view input) {
    std::string joined;
    for (const auto line : lines(input)) {
        joined += line;
    }
    return minimum_length_for(joined);
}
