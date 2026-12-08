#include "test_support.hpp"

#include "day06.hpp"
#include "util.hpp"

namespace {

const std::string day06_test_input = trim_indent(R"(
    7-8
    6-9,8
    1-4,6
    5-7,6,2
    9-2,4
    3-1
    8-3
)");

} // namespace

TEST_CASE("Day 06 part 1 with test input") {
    CHECK(day06_part1(day06_test_input) == 6);
}

TEST_CASE("Day 06 part 1 with real input") {
    CHECK(day06_part1(read_input_string("day06.txt")) == 1196);
}

TEST_CASE("Day 06 part 2 with real input") {
    CHECK(day06_part2(read_input_string("day06.txt")) == "46,40");
}
