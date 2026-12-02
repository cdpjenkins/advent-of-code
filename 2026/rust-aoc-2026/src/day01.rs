use std::cmp::Reverse;
use std::collections::HashMap;
use itertools::Itertools;

pub fn day_01_part1(input: &str) -> u64 {
    let frequencies = id_frequencies(input);

    let frequencies_in_reverse_order = frequencies.into_iter()
        .sorted_by_key(|&(_, count)| Reverse(count));

    let three_highest = frequencies_in_reverse_order
        .take(3)
        .map(|(i, _)| i)
        .collect_vec();

    three_highest.iter().product()
}

pub fn day_01_part2(input: &str) -> u64 {
    let frequencies = id_frequencies(input);

    let frequencies_in_order =
        frequencies
            .into_iter()
            .sorted_by_key(|&(_, count)| count);

    let three_with_lowest_frquency =
        frequencies_in_order
            .take(3)
            .map(|(i, _)| i)
            .collect_vec();

    three_with_lowest_frquency.iter().product()
}

fn id_frequencies(input: &str) -> HashMap<u64, usize> {
    let ids: Vec<u64> = input
        .lines()
        .map(|it| it.parse::<u64>().unwrap())
        .collect();
    let frequencies = ids.into_iter().counts();
    frequencies
}

fn trim_indent(s: &str) -> String {
    let lines: Vec<&str> = s.lines().collect();
    let indent = lines.iter()
        .filter(|l| !l.trim().is_empty())
        .map(|l| l.len() - l.trim_start().len())
        .min()
        .unwrap_or(0);
    lines.iter()
        .map(|l| if l.len() >= indent { &l[indent..] } else { l.trim_start() })
        .collect::<Vec<_>>()
        .join("\n")
        .trim_matches('\n')
        .to_string()
}

trait TrimIndent {
    fn trim_indent(&self) -> String;
}

impl TrimIndent for str {
    fn trim_indent(&self) -> String {
        trim_indent(self)
    }
}

#[cfg(test)]
mod tests {
    use super::{TrimIndent, day_01_part1, day_01_part2};

    #[test]
    fn day_01_part1_with_test_input() {
        assert_eq!(186276, day_01_part1(&test_input()));
    }

    #[test]
    fn part1_with_real_input() {
        let input = real_input();

        assert_eq!(122120325, day_01_part1(&input));
    }

    #[test]
    fn part2_with_test_input() {
        assert_eq!(193050, day_01_part2(&test_input()));
    }

    #[test]
    fn part2_with_real_input() {
        let input = real_input();

        assert_eq!(134809948, day_01_part2(&input));
    }

    fn real_input() -> String {
        std::fs::read_to_string("../../advent-of-code-input/2026/day01.txt").unwrap()
    }

    fn test_input() -> String {
        "
            57
            57
            55
            57
            76
            78
            57
            45
            43
            78
            43
            76
            43
            78
            57
            45
            57
            76
            43
            43
            76
        ".trim_indent()
    }
}
