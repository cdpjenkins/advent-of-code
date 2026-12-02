use std::collections::HashMap;
use itertools::Itertools;

pub fn part1(input: &str) -> i32 {
    let mut pos: i32 = 0;
    for c in input.chars().map(colours) {
        pos += step(pos, c);
    }

    pos
}

fn part2(input: &str) -> i32 {
    let mut instructions = input.chars().map(colours).counts();

    let mut pos = 0;
    while (!instructions.is_empty()) {
        let x_to_choose = instructions.keys().copied().max_by_key(|&x| step(pos, x)).unwrap();

        pos += step(pos, x_to_choose);
        *instructions.get_mut(&x_to_choose).unwrap() -= 1;
        if instructions[&x_to_choose] == 0 {
            instructions.remove(&x_to_choose);
        }
    }
    pos
}

fn colours(c: char) -> i32 {
    match c {
        'r' => 0,
        'o' => 1,
        'y' => 2,
        'g' => 3,
        'b' => 4,
        'v' => 5,
        _ => panic!("Unknown colour: {c}"),
    }
}

fn step(pos: i32, x: i32) -> i32 {
    let ston = (x - pos).rem_euclid(6);

    if ston == 0 {
        6
    } else {
        ston
    }
}

#[cfg(test)]
mod tests {
    use crate::day02::{part1, part2};

    #[test]
    fn part1_with_test_input() {
        let input = "obbvb";

        assert_eq!(16, part1(input));
    }

    #[test]
    fn part1_with_real_input() {
        let input = std::fs::read_to_string("../../advent-of-code-input/2026/day02.txt").unwrap().trim().to_string();

        assert_eq!(3880, part1(&input));
    }

    #[test]
    fn part2_with_test_input() {
        assert_eq!(33, part2("rvvvbg"))
    }

    #[test]
    fn part2_with_moar_test_input() {
        assert_eq!(55, part2("groovyyoyo"))
    }

    #[test]
    fn part2_with_even_moar_test_input() {
        assert_eq!(103, part2("roygbvroygbvroygbv"))
    }

    #[test]
    fn part2_with_real_input() {
        let input = std::fs::read_to_string("../../advent-of-code-input/2026/day02.txt").unwrap().trim().to_string();

        assert_eq!(6391, part2(&input));
    }
}