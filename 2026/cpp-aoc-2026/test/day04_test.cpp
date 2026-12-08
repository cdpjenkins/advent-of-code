#include "test_support.hpp"

#include "day04.hpp"
#include "util.hpp"

TEST_CASE("Day 04 part 1 with test input") {
    CHECK(day04_part1(trim_indent(R"(
        rgbrgbrgbr
        ?rv
        o??v???y
        ??bg?v??
        ??b?????
        ???
    )")) == 16);
}

TEST_CASE("Day 04 part 1 with real input") {
    CHECK(day04_part1(read_input_string("day04.txt")) == 8122);
}

TEST_CASE("Day 04 part 2 with test input") {
    CHECK(day04_part2(trim_indent(R"(
        rro??
        ?g
        ?g???
        ??r?????
        ??g?
        ??
        yy?v?o
        ???v
        b?g??
        ?y??v?or
        ????r?o
        ??
        ?????
        ?r??v?r
    )")) == 16);
}

TEST_CASE("Day 04 part 2 with real input") {
    CHECK(day04_part2(read_input_string("day04.txt")) == 1902);
}

TEST_CASE("Day 04 computes minimum length for simple sequence") {
    CHECK(minimum_length_for("rgbrgbrgbr") == 3);
    CHECK(minimum_length_for("?rv") == 2);
    CHECK(minimum_length_for("o??v???y") == 5);
    CHECK(minimum_length_for("??bg?v??") == 4);
    CHECK(minimum_length_for("??b?????") == 1);
    CHECK(minimum_length_for("???") == 1);
}
