#include "day03.hpp"

#include <algorithm>
#include <vector>

#include "grid.hpp"

namespace {

bool has_tree_at(const Grid<char>& grid, Vector2D point) {
    return grid.contains(point) && grid[point] == '#';
}

bool in_a_square_together(Vector2D this_tree, Vector2D other_tree, const Grid<char>& grid) {
    const auto displacement = other_tree - this_tree;
    const auto rotated_by_90_degrees = Vector2D{displacement.y, -displacement.x};

    return has_tree_at(grid, this_tree) &&
           has_tree_at(grid, other_tree) &&
           has_tree_at(grid, this_tree + displacement + rotated_by_90_degrees) &&
           has_tree_at(grid, this_tree + rotated_by_90_degrees);
}

} // namespace

// Count axis-aligned squares with a tree at every corner.
int day03_part1(std::string_view input) {
    const auto grid = parse_grid(input);

    int num_squares = 0;
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            const Vector2D tree{x, y};
            if (grid[tree] != '#') continue;

            for (int size = 1; size < std::min(grid.width - x, grid.height - y); ++size) {
                if (grid[tree + Vector2D{size, 0}] == '#' &&
                    grid[tree + Vector2D{size, size}] == '#' &&
                    grid[tree + Vector2D{0, size}] == '#') {
                    ++num_squares;
                }
            }
        }
    }
    return num_squares;
}

// Count squares at any orientation with a tree at every corner.
int day03_part2(std::string_view input) {
    const auto grid = parse_grid(input);

    std::vector<Vector2D> trees;
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            if (grid[{x, y}] == '#') trees.push_back({x, y});
        }
    }

    int num_squares = 0;
    for (const auto tree : trees) {
        for (const auto other_tree : trees) {
            if (other_tree != tree && in_a_square_together(tree, other_tree, grid)) {
                ++num_squares;
            }
        }
    }

    // Each square is found once from each of its four corners.
    return num_squares / 4;
}
