#include "day03.hpp"

#include <algorithm>
#include <vector>

#include "grid.hpp"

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
//
// Label a square's corners A, B, C, D going round it so that, with the edge AB = (dx, dy),
// the next edge BC is AB rotated by 90 degrees: (dy, -dx). Every square can be labelled
// that way starting from any of its four corners, giving four different vectors AB, and
// exactly one of them points right and not up: dx > 0, dy >= 0. So counting just the pairs
// of trees A, B with AB in that direction, and with trees at C and D, finds each square once.
//
// With AB in that direction, C = A + (dx + dy, dy - dx) and D = A + (dy, -dx) lie up and
// to the right, so the square only fits on the grid when B is at most y(A) columns to the
// right of A, and C's x stays within the grid. Only the trees in that window are examined.
int day03_part2(std::string_view input) {
    const auto grid = parse_grid(input);

    // The x coordinates of the trees in each row, in increasing order.
    std::vector<std::vector<int>> tree_xs_by_row(grid.height);
    for (int y = 0; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            if (grid[{x, y}] == '#') tree_xs_by_row[y].push_back(x);
        }
    }

    int num_squares = 0;
    for (int ay = 0; ay < grid.height; ++ay) {
        for (const int ax : tree_xs_by_row[ay]) {
            for (int dy = 0; ay + dy < grid.height; ++dy) {
                // D's y (ay - dx) must be >= 0 and C's x (ax + dx + dy) < width.
                const int max_dx = std::min(ay, grid.width - 1 - ax - dy);
                if (max_dx < 1) break;  // only shrinks as dy grows

                // Trees B in row ay + dy with 1 <= dx <= max_dx.
                const auto& row = tree_xs_by_row[ay + dy];
                for (auto it = std::ranges::upper_bound(row, ax); it != row.end() && *it - ax <= max_dx; ++it) {
                    const int dx = *it - ax;
                    // A, B and both of these are always on the grid, given the limits above.
                    const Vector2D c{ax + dx + dy, ay + dy - dx};
                    const Vector2D d{ax + dy, ay - dx};
                    if (grid[c] == '#' && grid[d] == '#') ++num_squares;
                }
            }
        }
    }
    return num_squares;
}
