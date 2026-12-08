#include "test_support.hpp"

#include "day01.hpp"
#include "util.hpp"

namespace {

const std::string day01_test_input = trim_indent(R"(
    57
    57
    55
    57
    76
    78
    57
    45
    43
    78
    43
    76
    43
    78
    57
    45
    57
    76
    43
    43
    76
)");

} // namespace

TEST_CASE("Day 01 part 1 with test input") {
    CHECK(day01_part1(day01_test_input) == 186276);
}

TEST_CASE("Day 01 part 1 with real input") {
    CHECK(day01_part1(read_input_string("day01.txt")) == 122120325);
}

TEST_CASE("Day 01 part 2 with test input") {
    CHECK(day01_part2(day01_test_input) == 193050);
}

TEST_CASE("Day 01 part 2 with real input") {
    CHECK(day01_part2(read_input_string("day01.txt")) == 134809948);
}
