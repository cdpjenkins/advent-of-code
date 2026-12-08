#include "test_support.hpp"

#include "day08.hpp"
#include "util.hpp"

namespace {

const std::string day08_test_input = trim_indent(R"(
    Seed: abcde
    Password start: 60
    Password length: 8
)");

} // namespace

TEST_CASE("Day 08 extends the seed according to the rules") {
    std::vector<std::string> sequences{"abcde"};
    for (int n = 1; n < 12; ++n) {
        sequences.push_back(extend_sequence(n, sequences.back()));
    }
    CHECK(sequences == std::vector<std::string>{
        "abcde",
        "abcdea",
        "abcdeacb",
        "abcdeacbedc",
        "abcdeacbedccaed",
        "abcdeacbedccaedebcae",
        "abcdeacbedccaedebcaecdebca",
        "abcdeacbedccaedebcaecdebcaaccdebc",
        "abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb",
        "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde",
        "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd",
        "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc",
    });
}

TEST_CASE("Day 08 part 1 with test input") {
    CHECK(day08_part1(day08_test_input) == "dceacbed");
}

TEST_CASE("Day 08 part 1 with real input") {
    CHECK(day08_part1(read_input_string("day08.txt")) == "gsqcjhtqgsjhtnct");
}

TEST_CASE("Day 08 part 2 with test input") {
    CHECK(day08_part2(day08_test_input) == "edebcaac");
}

TEST_CASE("Day 08 part 2 with real input") {
    CHECK(day08_part2(read_input_string("day08.txt")) == "jcqtnsjhtncgsjhq");
}

TEST_CASE("Day 08 rejects a seed too short to grow") {
    CHECK_THROWS_AS(day08_part2("Seed: x\nPassword start: 1\nPassword length: 1"), std::invalid_argument);
    CHECK_THROWS_AS(extend_sequence(2, "x"), std::out_of_range);
}
