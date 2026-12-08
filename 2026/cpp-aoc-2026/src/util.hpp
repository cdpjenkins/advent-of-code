#pragma once

#include <charconv>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

// Read an input file (e.g. "day01.txt") from the shared input directory as a list of lines.
std::vector<std::string> read_input_lines(std::string_view filename);

// Read an input file as a single string, with trailing whitespace removed.
std::string read_input_string(std::string_view filename);

// Split a string on a delimiter. Empty fields are kept.
std::vector<std::string> split(std::string_view str, std::string_view delimiter);

// Split a string into lines, like Rust's str::lines(): splits on '\n', strips a trailing
// '\r' from each line, and doesn't yield an empty final line for a trailing newline.
std::vector<std::string_view> lines(std::string_view str);

// Remove the common leading indentation from every line, and any leading/trailing blank
// lines, like Kotlin's trimIndent(). Handy for writing example inputs inline in tests.
std::string trim_indent(std::string_view str);

// Parse an integer (optionally with a leading '+' or '-'), throwing std::invalid_argument
// unless the whole string is a valid number that fits in T.
template <typename T>
T parse_int(std::string_view str) {
    const std::string_view digits = str.starts_with('+') && str.size() > 1 ? str.substr(1) : str;
    T value{};
    const auto* end = digits.data() + digits.size();
    const auto [ptr, ec] = std::from_chars(digits.data(), end, value);
    if (ec != std::errc{} || ptr != end || digits.starts_with('-') != str.starts_with('-')) {
        throw std::invalid_argument("Not a valid integer: \"" + std::string{str} + "\"");
    }
    return value;
}
