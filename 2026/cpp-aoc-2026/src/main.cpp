#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <format>
#include <functional>
#include <map>
#include <print>
#include <string>
#include <string_view>

#include "day01.hpp"
#include "day02.hpp"
#include "day03.hpp"
#include "day04.hpp"
#include "day05.hpp"
#include "day06.hpp"
#include "day07.hpp"
#include "day08.hpp"
#include "util.hpp"

#ifdef __MINT__
#include "hatari.hpp"
#endif

// Solves one part of a day's puzzle: takes the input text, returns the answer.
using PartSolver = std::function<std::string(std::string_view)>;

struct DaySolution {
    PartSolver part1;
    PartSolver part2;
};

// Wraps a part's solution so that it gives its answer as a string, whatever its type.
template <auto solve>
std::string answer(std::string_view input) {
    return std::format("{}", solve(input));
}

// Register each day's solution here as it's written.
const std::map<int, DaySolution> days{
    {1, {answer<day01_part1>, answer<day01_part2>}},
    {2, {answer<day02_part1>, answer<day02_part2>}},
    {3, {answer<day03_part1>, answer<day03_part2>}},
    {4, {answer<day04_part1>, answer<day04_part2>}},
    {5, {answer<day05_part1>, answer<day05_part2>}},
    {6, {answer<day06_part1>, answer<day06_part2>}},
    {7, {answer<day07_part1>, answer<day07_part2>}},
    {8, {answer<day08_part1>, answer<day08_part2>}},
};

using Clock = std::chrono::steady_clock;
using Milliseconds = std::chrono::duration<double, std::milli>;

// Runs one part of a day, printing its answer and how long it took. (On the Atari the
// clock ticks every 5 ms, so times there are multiples of 5 ms.)
static Milliseconds run_part(int day, int part, const PartSolver& solve, std::string_view input) {
    const auto start = Clock::now();
    const auto result = solve(input);
    const Milliseconds elapsed = Clock::now() - start;
    std::println("Day {:02} part {}: {} ({:.3f} ms)", day, part, result, elapsed.count());
    return elapsed;
}

static Milliseconds run_day(int day_number, const DaySolution& solution) {
    const auto input = read_input_string(std::format("day{:02}.txt", day_number));
    // Separate statements, as the order the operands of + are evaluated in is unspecified.
    const auto part1 = run_part(day_number, 1, solution.part1, input);
    const auto part2 = run_part(day_number, 2, solution.part2, input);
    return part1 + part2;
}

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
        run_day(day, it->second);
        return 0;
    }

    if (days.empty()) {
        std::println("No solutions yet!");
    }
    Milliseconds total{};
    for (const auto& [day_number, solution] : days) {
        total += run_day(day_number, solution);
        std::println();
    }
    if (!days.empty()) {
        std::println("Total: {:.3f} ms", total.count());
    }
    return 0;
}

int main(int argc, char* argv[]) {
    const int status = run(argc, argv);
    before_exit(status);
    return status;
}
