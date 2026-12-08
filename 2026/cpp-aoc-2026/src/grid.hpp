#pragma once

#include <string_view>
#include <vector>

#include "util.hpp"
#include "vector2d.hpp"

template <typename T>
struct Grid {
    int width = 0;
    int height = 0;
    std::vector<std::vector<T>> elements;

    const T& operator[](Vector2D pos) const { return elements[pos.y][pos.x]; }
    T& operator[](Vector2D pos) { return elements[pos.y][pos.x]; }

    bool contains(Vector2D pos) const {
        return 0 <= pos.x && pos.x < width && 0 <= pos.y && pos.y < height;
    }
};

// Parse a rectangular block of text into a grid of characters, one row per line.
inline Grid<char> parse_grid(std::string_view input) {
    Grid<char> grid;
    for (const auto line : lines(input)) {
        grid.elements.emplace_back(line.begin(), line.end());
    }
    grid.height = static_cast<int>(grid.elements.size());
    grid.width = grid.height > 0 ? static_cast<int>(grid.elements[0].size()) : 0;
    return grid;
}
