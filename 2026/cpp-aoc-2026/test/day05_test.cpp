#include "test_support.hpp"

#include "day05.hpp"
#include "util.hpp"

namespace {
const std::string day05_test_input = "[9] [*9] [/2] [1->9] [oct] [bksp]";
}

TEST_CASE("Day 05 part 1 with test input") {
    CHECK(day05_part1(day05_test_input) == 4268);
}

TEST_CASE("Day 05 part 1 with real input") {
    CHECK(day05_part1(read_input_string("day05.txt")) == 18997);
}

TEST_CASE("Day 05 part 2 with test input") {
    CHECK(day05_part2(day05_test_input) == 35332647);
}

TEST_CASE("Day 05 part 2 with real input") {
    CHECK(day05_part2(read_input_string("day05.txt")) == 41593922);
}

TEST_CASE("Day 05 appending a number") {
    CHECK(apply_instruction(0, "[9]") == 9);
    CHECK(apply_instruction(1, "[9]") == 19);
}

TEST_CASE("Day 05 multiplication and division") {
    CHECK(apply_instruction(123, "[*11]") == 1353);
    CHECK(apply_instruction(118, "[/7]") == 16);
}

TEST_CASE("Day 05 replace instruction replaces all instances of that digit") {
    CHECK(apply_instruction(101, "[1->8]") == 808);
    CHECK(apply_instruction(0, "[0->8]") == 8);
}

TEST_CASE("Day 05 oct instruction replaces the display with its octal digits") {
    CHECK(apply_instruction(123, "[oct]") == 173);
    CHECK(apply_instruction(173, "[oct]") == 255);
}

TEST_CASE("Day 05 bksp instruction removes rightmost digit") {
    CHECK(apply_instruction(25, "[bksp]") == 2);
    CHECK(apply_instruction(2, "[bksp]") == 0);
}

TEST_CASE("Day 05 part 2 when the first round doesn't keep 0") {
    // {0} -> {9} -> {99} -> {999} -> {9999} -> {9999}: earlier numbers drop out of the state,
    // so this isn't the same as summing everything reachable from 0 (0+9+99+999+9999).
    CHECK(day05_part2("[9]") == 9999);
}
