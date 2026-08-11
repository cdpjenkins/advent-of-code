
fn main() {
    let input = std::fs::read_to_string("../../advent-of-code-input/2025/day02.txt").unwrap();
    let trimmed = input.trim();

    println!("part 1: {}", sum_ids_with_digit_sequence_repeated_twice(&trimmed));
}

fn sum_ids_with_digit_sequence_repeated_twice(p0: &str) -> i64 {
    let ranges = p0.split(",");

    let stons =
        ranges
            .map(|range_string| { count_invalid_ids(range_string) })
            .collect::<Vec<_>>();
    
    stons.iter().sum()
}

fn count_invalid_ids(range_striong: &str) -> i64 {
    let (start_str, end_str) = range_striong.split_once("-").unwrap();

    let start = start_str.parse::<i64>().unwrap();
    let end = end_str.parse::<i64>().unwrap();

    let filtered = (start..=end)
        .filter(|x| { is_invalid(*x) })
        .collect::<Vec<_>>();

    let x1:i64 = filtered.iter().sum();

    x1
}

fn is_invalid(x: i64) -> bool {
    let x_as_string = x.to_string();

    let len = x_as_string.len();

    x_as_string[..len/2] == x_as_string[len/2..]
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn part_1_test_input() {
        let input = "11-22,95-115,998-1012,1188511880-1188511890,222220-222224,1698522-1698528,446443-446449,38593856-38593862,565653-565659,824824821-824824827,2121212118-2121212124";

        let result = sum_ids_with_digit_sequence_repeated_twice(&String::from(input));

        assert_eq!(1227775554, result);
    }


    #[test]
    fn part_1_real_input() {
        let untrimmed = std::fs::read_to_string("../../advent-of-code-input/2025/day02.txt")
            .unwrap();
        let input = untrimmed
            .trim();

        let result = sum_ids_with_digit_sequence_repeated_twice(input);

        assert_eq!(19219508902, result);
    }

    // #[test]
    // fn part_2_test_input() {
    // }

    // #[test]
    // fn part_2_real_input() {
    // }


}
