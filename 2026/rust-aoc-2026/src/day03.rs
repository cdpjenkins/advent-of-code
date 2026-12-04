use std::cmp::min;
use std::ops;
use crate::utils::grid::Grid;

pub fn part1(input: &str) -> i32 {
    let grid = Grid::parse(input);

    let width: i32 = grid.elements[0].len() as i32;
    let height = grid.elements.len() as i32;

    let mut num_sqaures = 0;

    for (yu, line) in grid.elements.iter().enumerate() {
        for (xu, chr) in line.iter().enumerate() {
            let x = xu as i32;
            let y = yu as i32;
            let tree = Vector2D { x, y };
            if (*chr == b'#') {
                for size in 1..min(width - x, height - y) {
                    let top_right = tree + Vector2D { x: size, y: 0 };
                    let bottom_right = tree + Vector2D { x: size, y: size };
                    let bottom_left = tree + Vector2D { x: 0, y: size };

                    if grid[top_right] == b'#' &&
                        grid[bottom_right] == b'#' &&
                        grid[bottom_left] == b'#' {
                        num_sqaures += 1;
                    }
                }
            }
        }
    }

    num_sqaures
}

#[derive(Clone, Copy, Debug, Eq, PartialEq, Hash)]
pub struct Vector2D {
    pub x: i32,
    pub y: i32,
}

impl ops::Add for Vector2D {
    type Output = Vector2D;

    fn add(self, other: Vector2D) -> Vector2D { Vector2D { x: self.x + other.x, y: self.y + other.y } }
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
    fn part1_with_real_input() {
        let input = std::fs::read_to_string("../../advent-of-code-input/2026/day03.txt").unwrap().trim().to_string();

        assert_eq!(300, crate::day03::part1(&input));
    }
}
