#include "day01.hpp"

#include <algorithm>
#include <functional>
#include <ranges>
#include <unordered_map>
#include <utility>
#include <vector>

#include "util.hpp"

namespace {

using IdCount = std::pair<std::uint64_t, std::size_t>;

std::vector<IdCount> id_frequencies(std::string_view input) {
    std::unordered_map<std::uint64_t, std::size_t> counts;
    for (const auto line : lines(input)) {
        ++counts[parse_int<std::uint64_t>(line)];
    }
    return {counts.begin(), counts.end()};
}

std::uint64_t product_of_first_three_ids(const std::vector<IdCount>& frequencies) {
    std::uint64_t product = 1;
    for (const auto& [id, count] : frequencies | std::views::take(3)) {
        product *= id;
    }
    return product;
}

} // namespace

std::uint64_t day01_part1(std::string_view input) {
    auto frequencies = id_frequencies(input);
    std::ranges::sort(frequencies, std::greater{}, &IdCount::second);
    return product_of_first_three_ids(frequencies);
}

std::uint64_t day01_part2(std::string_view input) {
    auto frequencies = id_frequencies(input);
    std::ranges::sort(frequencies, std::less{}, &IdCount::second);
    return product_of_first_three_ids(frequencies);
}
