use std::collections::HashMap;

pub fn part1(input: &str) -> i32 {
    let mut pos: i32 = 0;
    for c in input.chars() {
        println!("-->{c}<--");
        pos += step(&mut pos, colours(c));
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

fn step(pos: &i32, x: i32) -> i32 {
    let ston = (x - pos).rem_euclid(6);

    if ston == 0 {
        6
    } else {
        ston
    }
}

#[cfg(test)]
mod tests {
    use crate::day02::part1;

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
}