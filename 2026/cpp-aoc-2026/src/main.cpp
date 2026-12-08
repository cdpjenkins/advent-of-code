#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <print>
#include <string>

#include "day01.hpp"
#include "day02.hpp"
#include "day03.hpp"
#include "day04.hpp"
#include "day05.hpp"
#include "day06.hpp"
#include "day07.hpp"
#include "util.hpp"

#ifdef __MINT__
#include "hatari.hpp"
#endif

// Register each day's solution here as it's written.
const std::map<int, std::function<void()>> days{
    {1, [] {
        const auto input = read_input_string("day01.txt");
        std::println("Day 01 part 1: {}", day01_part1(input));
        std::println("Day 01 part 2: {}", day01_part2(input));
    }},
    {2, [] {
        const auto input = read_input_string("day02.txt");
        std::println("Day 02 part 1: {}", day02_part1(input));
        std::println("Day 02 part 2: {}", day02_part2(input));
    }},
    {3, [] {
        const auto input = read_input_string("day03.txt");
        std::println("Day 03 part 1: {}", day03_part1(input));
        std::println("Day 03 part 2: {}", day03_part2(input));
    }},
    {4, [] {
        const auto input = read_input_string("day04.txt");
        std::println("Day 04 part 1: {}", day04_part1(input));
        std::println("Day 04 part 2: {}", day04_part2(input));
    }},
    {5, [] {
        const auto input = read_input_string("day05.txt");
        std::println("Day 05 part 1: {}", day05_part1(input));
        std::println("Day 05 part 2: {}", day05_part2(input));
    }},
    {6, [] {
        const auto input = read_input_string("day06.txt");
        std::println("Day 06 part 1: {}", day06_part1(input));
        std::println("Day 06 part 2: {}", day06_part2(input));
    }},
    {7, [] {
        const auto input = read_input_string("day07.txt");
        std::println("Day 07 part 1: {}", day07_part1(input));
        std::println("Day 07 part 2: {}", day07_part2(input));
    }},
};

static void before_exit([[maybe_unused]] int status) {
#ifdef __MINT__
    // When run headlessly under Hatari (make run / make test), quit the emulator.
    hatari_exit(status);
#endif
#ifdef WAIT_FOR_KEYPRESS_BEFORE_QUIT
    // On the Atari the console window closes on exit, so give a chance to read the output.
    std::println("Press RETURN to exit");
    std::getchar();
#endif
}

static int run(int argc, char* argv[]) {
    if (argc > 1) {
        const int day = std::atoi(argv[1]);
        const auto it = days.find(day);
        if (it == days.end()) {
            std::println(stderr, "No solution registered for day {}", argv[1]);
            return 1;
        }
        it->second();
        return 0;
    }

    if (days.empty()) {
        std::println("No solutions yet!");
    }
    for (const auto& [day, run_day] : days) {
        run_day();
        std::println();
    }
    return 0;
}

int main(int argc, char* argv[]) {
    const int status = run(argc, argv);
    before_exit(status);
    return status;
}
