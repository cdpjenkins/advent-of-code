use std::cmp::min;
use crate::utils::grid::Grid;
use crate::utils::vector2d::Vector2D;

pub fn part1(input: &str) -> i32 {
    let grid = Grid::parse(input);

    let mut num_squares = 0;

    for (yu, line) in grid.elements.iter().enumerate() {
        for (xu, chr) in line.iter().enumerate() {
            let x = xu as i32;
            let y = yu as i32;
            let tree = Vector2D { x, y };
            if *chr == b'#' {
                for size in 1..min(grid.width - x, grid.height - y) {
                    let top_right = tree + Vector2D { x: size, y: 0 };
                    let bottom_right = tree + Vector2D { x: size, y: size };
                    let bottom_left = tree + Vector2D { x: 0, y: size };

                    if grid[&top_right] == b'#' &&
                        grid[&bottom_right] == b'#' &&
                        grid[&bottom_left] == b'#' {
                        num_squares += 1;
                    }
                }
            }
        }
    }

    num_squares
}

pub fn part2(input: &str) -> i32 {
    let grid = Grid::parse(input);

    let trees: Vec<_> =
        (0..grid.height)
            .flat_map(move |y| (0..grid.width)
                .map(move |x| Vector2D { x, y}))
        .filter(|&point| grid[&point] == b'#').collect();

    let mut num_squares = 0;
    for tree in &trees {
        for other_tree in &trees {
            if other_tree != tree {
                if in_a_square_together(tree, other_tree, &grid) {
                    num_squares += 1;
                }
            }
        }
    }

    num_squares / 4
}

fn in_a_square_together(this_tree: &Vector2D, other_tree: &Vector2D, grid: &Grid<u8>) -> bool {
    let displacement = *other_tree - *this_tree;
    let displacement_rotated_by_90_degrees = Vector2D { x: displacement.y, y: -displacement.x };

    let corner1 = *this_tree;
    let corner2 = *other_tree;
    let corner3 = *this_tree + displacement + displacement_rotated_by_90_degrees;
    let corner4 = *this_tree + displacement_rotated_by_90_degrees;

    grid[&corner1] == b'#' &&
        grid.has_tree_at(&corner2) &&
        grid.has_tree_at(&corner3) &&
        grid.has_tree_at(&corner4)
}

impl Grid<u8> {
    #[inline]
    #[must_use]
    pub fn has_tree_at(&self, point: &Vector2D) -> bool {
        0 <= point.x && point.x < self.width && 0 <= point.y && point.y < self.height &&
            self.elements[point.y as usize][point.x as usize] == b'#'
    }
}

#[cfg(test)]
mod tests {
    use crate::utils::string_utils::TrimIndent;
    use super::*;

    #[test]
    fn test_part1_one_big_square() {
        let result = part1(&"
            #...#
            .....
            .....
            .....
            #...#
        ".trim_indent());
        assert_eq!(1, result)
    }

    #[test]
    fn test_part2_with_simple_test_input() {
        let result = part2(&"
            #...#
            .....
            .....
            .....
            #...#
        ".trim_indent());
        assert_eq!(1, result)
    }

    #[test]
    fn test_part2_with_diagonal_test_input() {
        let result = part2(&"
            .....
            ..#..
            .#.#.
            ..#..
            .....
        ".trim_indent());
        assert_eq!(1, result)
    }

    #[test]
    fn test_part2_with_moar_diagonal_test_input() {
        let result = part2(&"
            .#...
            ....#
            .....
            #....
            ...#.
        ".trim_indent());
        assert_eq!(1, result)
    }

    #[test]
    fn completely_filled_grid_contains_30_squares() {
        let result = part1(&"
            #####
            #####
            #####
            #####
            #####
        ".trim_indent());
        assert_eq!(30, result)
    }

    #[test]
    fn part2_completely_filled_grid_contains_196_squares() {
        let result = part2(&"
            #######
            #######
            #######
            #######
            #######
            #######
            #######
        ".trim_indent());
        assert_eq!(196, result)
    }



    #[test]
    fn part2_with_a_few_squaress() {
        let result = part2(&"
            #.###
            .##.#
            ##.##
            .#.#.
            .##.#
        ".trim_indent());
        assert_eq!(5, result)
    }


    #[test]
    fn part1_with_real_input() {
        let input = std::fs::read_to_string("../../advent-of-code-input/2026/day03.txt").unwrap().trim().to_string();

        assert_eq!(300, crate::day03::part1(&input));
    }

    #[test]
    fn part2_with_real_input() {
        let input = std::fs::read_to_string("../../advent-of-code-input/2026/day03.txt").unwrap().trim().to_string();

        assert_eq!(1219, crate::day03::part2(&input));
    }
}
