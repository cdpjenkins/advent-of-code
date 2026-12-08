#include "test_support.hpp"

#include "day02.hpp"
#include "util.hpp"

TEST_CASE("Day 02 part 1 with test input") {
    CHECK(day02_part1("obbvb") == 16);
}

TEST_CASE("Day 02 part 1 with real input") {
    CHECK(day02_part1(read_input_string("day02.txt")) == 3880);
}

TEST_CASE("Day 02 part 2 with test input") {
    CHECK(day02_part2("rvvvbg") == 33);
    CHECK(day02_part2("groovyyoyo") == 55);
    CHECK(day02_part2("roygbvroygbvroygbv") == 103);
}

TEST_CASE("Day 02 part 2 with real input") {
    CHECK(day02_part2(read_input_string("day02.txt")) == 6391);
}
