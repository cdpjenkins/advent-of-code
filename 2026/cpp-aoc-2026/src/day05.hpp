#pragma once

#include <string_view>

int day05_part1(std::string_view input);
int day05_part2(std::string_view input);

// Apply one calculator instruction, e.g. "[9]", "[*11]", "[/7]", "[1->8]", "[oct]", "[bksp]".
int apply_instruction(int x, std::string_view instruction_with_brackets);
