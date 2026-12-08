#include "test_support.hpp"

#include "day03.hpp"
#include "util.hpp"

TEST_CASE("Day 03 part 1 with one big square") {
    CHECK(day03_part1(trim_indent(R"(
        #...#
        .....
        .....
        .....
        #...#
    )")) == 1);
}

TEST_CASE("Day 03 part 1 with completely filled grid contains 30 squares") {
    CHECK(day03_part1(trim_indent(R"(
        #####
        #####
        #####
        #####
        #####
    )")) == 30);
}

TEST_CASE("Day 03 part 1 with real input") {
    CHECK(day03_part1(read_input_string("day03.txt")) == 300);
}

TEST_CASE("Day 03 part 2 with one big square") {
    CHECK(day03_part2(trim_indent(R"(
        #...#
        .....
        .....
        .....
        #...#
    )")) == 1);
}

TEST_CASE("Day 03 part 2 with diagonal squares") {
    CHECK(day03_part2(trim_indent(R"(
        .....
        ..#..
        .#.#.
        ..#..
        .....
    )")) == 1);

    CHECK(day03_part2(trim_indent(R"(
        .#...
        ....#
        .....
        #....
        ...#.
    )")) == 1);
}

TEST_CASE("Day 03 part 2 with completely filled grid contains 196 squares") {
    CHECK(day03_part2(trim_indent(R"(
        #######
        #######
        #######
        #######
        #######
        #######
        #######
    )")) == 196);
}

TEST_CASE("Day 03 part 2 with a few squares") {
    CHECK(day03_part2(trim_indent(R"(
        #.###
        .##.#
        ##.##
        .#.#.
        .##.#
    )")) == 5);
}

TEST_CASE("Day 03 part 2 with real input") {
    CHECK(day03_part2(read_input_string("day03.txt")) == 1219);
}
