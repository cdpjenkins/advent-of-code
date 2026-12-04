pub trait TrimIndent {
    fn trim_indent(&self) -> String;
}

impl TrimIndent for str {
    fn trim_indent(&self) -> String {
        trim_indent(self)
    }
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
