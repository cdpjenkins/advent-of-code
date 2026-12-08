#include "util.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::ifstream open_input_file(std::string_view filename) {
    const auto path = std::string{AOC_INPUT_DIR} + "/" + std::string{filename};
    std::ifstream stream{path};
    if (!stream) {
        throw std::runtime_error("Failed to open input file " + path);
    }
    return stream;
}

} // namespace

std::vector<std::string> read_input_lines(std::string_view filename) {
    auto stream = open_input_file(filename);
    std::vector<std::string> lines;
    for (std::string line; std::getline(stream, line);) {
        lines.push_back(std::move(line));
    }
    return lines;
}

std::string read_input_string(std::string_view filename) {
    auto stream = open_input_file(filename);
    std::ostringstream contents;
    contents << stream.rdbuf();
    auto str = contents.str();
    while (!str.empty() && std::isspace(static_cast<unsigned char>(str.back()))) {
        str.pop_back();
    }
    return str;
}

std::vector<std::string> split(std::string_view str, std::string_view delimiter) {
    std::vector<std::string> result;
    std::size_t start = 0;
    for (std::size_t pos; (pos = str.find(delimiter, start)) != std::string_view::npos;) {
        result.emplace_back(str.substr(start, pos - start));
        start = pos + delimiter.size();
    }
    result.emplace_back(str.substr(start));
    return result;
}

std::vector<std::string_view> lines(std::string_view str) {
    std::vector<std::string_view> result;
    while (!str.empty()) {
        const auto newline = str.find('\n');
        auto line = str.substr(0, newline);
        if (line.ends_with('\r')) line.remove_suffix(1);
        result.push_back(line);
        if (newline == std::string_view::npos) break;
        str.remove_prefix(newline + 1);
    }
    return result;
}

std::string trim_indent(std::string_view str) {
    const auto all_lines = lines(str);
    const auto is_blank = [](std::string_view line) {
        return line.find_first_not_of(" \t") == std::string_view::npos;
    };

    std::size_t indent = std::string_view::npos;
    for (const auto line : all_lines) {
        if (!is_blank(line)) indent = std::min(indent, line.find_first_not_of(" \t"));
    }

    const auto first = std::ranges::find_if_not(all_lines, is_blank);
    const auto last = std::ranges::find_if_not(all_lines.rbegin(), all_lines.rend(), is_blank).base();

    std::string result;
    for (auto it = first; it < last; ++it) {
        if (it != first) result += '\n';
        if (!is_blank(*it)) result += it->substr(indent);
    }
    return result;
}
