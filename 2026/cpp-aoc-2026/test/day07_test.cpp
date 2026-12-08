#include "test_support.hpp"

#include "day07.hpp"
#include "util.hpp"

namespace {

const std::string day07_test_input = trim_indent(R"(
    A is at 10606,13707
    B is +17,-161 from A
    C is -91,+60 from D
    E is at 10379,13888
    G is +0,-0 from H
    SHOVEL is between F and C
    F is at 9960,13817
    D is between E and B
)");

} // namespace

TEST_CASE("Day 07 part 1 with test input") {
    CHECK(day07_part1(day07_test_input) == "10185,13797");
}

TEST_CASE("Day 07 part 1 with real input") {
    CHECK(day07_part1(read_input_string("day07.txt")) == "10364,15127");
}

TEST_CASE("Day 07 part 2 with test input") {
    CHECK(day07_part2(day07_test_input) == "undetermined");
}

TEST_CASE("Day 07 part 2 with real input") {
    CHECK(day07_part2(read_input_string("day07.txt")) == "17387,11625");
}
