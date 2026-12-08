#include "test_support.hpp"

#include "util.hpp"

TEST_CASE("split on a single-character delimiter") {
    CHECK(split("a,b,c", ",") == std::vector<std::string>{"a", "b", "c"});
}

TEST_CASE("split on a multi-character delimiter") {
    CHECK(split("1 -> 2 -> 3", " -> ") == std::vector<std::string>{"1", "2", "3"});
}

TEST_CASE("split with no delimiter present returns the whole string") {
    CHECK(split("abc", ",") == std::vector<std::string>{"abc"});
}

TEST_CASE("reading a missing input file throws") {
    CHECK_THROWS_AS(read_input_lines("no-such-file.txt"), std::runtime_error);
}

TEST_CASE("split keeps empty fields") {
    CHECK(split(",a,,b,", ",") == std::vector<std::string>{"", "a", "", "b", ""});
}

TEST_CASE("can read real input from the shared input directory") {
    CHECK_FALSE(read_input_lines("day01.txt").empty());
    CHECK_FALSE(read_input_string("day01.txt").empty());
}

TEST_CASE("lines splits on newlines without a trailing empty line") {
    CHECK(lines("a\nb\r\n\nc\n") == std::vector<std::string_view>{"a", "b", "", "c"});
    CHECK(lines("").empty());
}

TEST_CASE("trim_indent removes common indentation and surrounding blank lines") {
    CHECK(trim_indent("\n    ab\n      cd\n\n    ef\n  ") == "ab\n  cd\n\nef");
}

TEST_CASE("parse_int rejects trailing junk") {
    CHECK(parse_int<int>("-42") == -42);
    CHECK(parse_int<int>("+42") == 42);
    CHECK_THROWS_AS(parse_int<int>("+-42"), std::invalid_argument);
    CHECK_THROWS_AS(parse_int<int>("99999999999"), std::invalid_argument);
    CHECK_THROWS_AS(parse_int<int>("42x"), std::invalid_argument);
    CHECK_THROWS_AS(parse_int<int>(""), std::invalid_argument);
}
