#include "day02.hpp"

#include <array>
#include <stdexcept>
#include <string>

namespace {

constexpr int num_colours = 6;

int colour(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: throw std::invalid_argument(std::string{"Unknown colour: "} + c);
    }
}

// Distance moved clockwise from pos to colour x; a full turn if already there.
int step(int pos, int x) {
    const int distance = ((x - pos) % num_colours + num_colours) % num_colours;
    return distance == 0 ? num_colours : distance;
}

} // namespace

int day02_part1(std::string_view input) {
    int pos = 0;
    for (const char c : input) {
        pos += step(pos, colour(c));
    }
    return pos;
}

int day02_part2(std::string_view input) {
    std::array<int, num_colours> remaining{};
    for (const char c : input) {
        ++remaining[colour(c)];
    }

    int pos = 0;
    for (std::size_t left = input.size(); left > 0; --left) {
        // Greedily take whichever remaining colour moves us furthest.
        int best = -1;
        for (int x = 0; x < num_colours; ++x) {
            if (remaining[x] > 0 && (best == -1 || step(pos, x) > step(pos, best))) {
                best = x;
            }
        }
        pos += step(pos, best);
        --remaining[best];
    }
    return pos;
}
