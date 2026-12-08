#include "day04.hpp"

#include <string>
#include <vector>

#include "util.hpp"

namespace {

// Could the sequence be a pattern of this length repeated?
bool try_sequence_of_length(std::size_t length, std::string_view sequence) {
    std::vector<char> pattern(length, '?');
    for (std::size_t i = 0; i < sequence.size(); ++i) {
        const char c = sequence[i];
        if (c == '?') continue;

        char& expected = pattern[i % length];
        if (expected != '?' && expected != c) return false;
        expected = c;
    }
    return true;
}

} // namespace

int minimum_length_for(std::string_view sequence) {
    for (std::size_t length = 1; length <= sequence.size(); ++length) {
        if (try_sequence_of_length(length, sequence)) return static_cast<int>(length);
    }
    throw std::invalid_argument("Empty sequence");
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
