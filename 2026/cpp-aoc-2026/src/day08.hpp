#pragma once

#include <string>
#include <string_view>

std::string day08_part1(std::string_view input);
std::string day08_part2(std::string_view input);

// Step n of growing the sequence: appends the n characters starting at (1-based) position
// n, reversed.
std::string extend_sequence(int n, std::string_view sequence);
