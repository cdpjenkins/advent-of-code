fn main() {
    let read_result = std::fs::read_to_string("../../advent-of-code-input/2025/day01.txt");

    let input = read_result.unwrap();

    let num_lines = count_lines(input);

    println!("There are {} lines in the input", num_lines);
}

fn count_lines(input: String) -> usize {
    let lines_vec: Vec<&str> = input.lines().collect();

    lines_vec.iter().for_each(|l| println!("{}", l));

    lines_vec.len()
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
    use crate::{count_lines, trim_indent, TrimIndent};

    #[test]
    fn returns_input_length() {
        assert_eq!(2, count_lines("one\ntwo".into()));
    }

    #[test]
    fn returns_correct_number_of_lines_of_a_slightly_longer_string() {
        let input = "
            one
            two
            three
        ".trim_indent();

        assert_eq!(3, count_lines(input));
    }
}
