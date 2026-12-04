use std::cmp::min;
use std::collections::HashSet;
use std::ops;


pub fn part1(input: &str) -> i32 {
    let lines = input.lines();

    let trees = lines.enumerate().flat_map(|(y, line)| {
        line.chars()
            .enumerate()
            .filter(|(_, c)| *c == '#')
            .map(move |(x, chr)| { Vector2D { x: x as i32, y: y as i32 } })
    }).collect::<HashSet<Vector2D>>();

    let width = trees.iter().map(|tree| tree.x).max().unwrap() as i32 + 1;
    let height = trees.iter().map(|tree| tree.y).max().unwrap() as i32 + 1;

    let mut num_sqaures = 0;

    for tree in trees.iter() {
        for size in 1..min(width - tree.x + 1, height - tree.y + 1) {
            let top_right = *tree + Vector2D { x: size as i32, y: 0 };
            let bottom_right = *tree + Vector2D { x: size as i32, y: size as i32 };
            let bottom_left = *tree + Vector2D { x: 0, y: size as i32 };

            if (trees.contains(&top_right) && trees.contains(&bottom_right) && trees.contains(&bottom_left)) {
                num_sqaures += 1;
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
