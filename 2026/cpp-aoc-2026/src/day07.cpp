#include "day07.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <format>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <variant>
#include <vector>

#include "util.hpp"
#include "vector2d.hpp"

namespace {

// ---- Parsing ----

// "A is at 3,5"
struct Location {
    std::string id;
    Vector2D location;
};

// "B is +2,-1 from A"
struct Displacement {
    std::string id;
    std::string relative_to;
    Vector2D displacement;
};

// "C is between A and B"
struct HalfwayBetween {
    std::string id;
    std::string first;
    std::string second;
};

using Instruction = std::variant<Location, Displacement, HalfwayBetween>;

const std::string& id_of(const Instruction& instruction) {
    return std::visit([](const auto& i) -> const std::string& { return i.id; }, instruction);
}

// Splits a line on single spaces into at most max_words words, without allocating (as
// split() would). Returns the number of words, or max_words + 1 if there are more.
template <std::size_t max_words>
std::size_t split_words(std::string_view line, std::array<std::string_view, max_words>& words) {
    std::size_t count = 0;
    while (true) {
        const auto space = line.find(' ');
        if (count == max_words) return max_words + 1;
        words[count++] = line.substr(0, space);
        if (space == std::string_view::npos) return count;
        line.remove_prefix(space + 1);
    }
}

Vector2D parse_vector(std::string_view str) {
    const auto comma = str.find(',');
    if (comma == std::string_view::npos || str.find(',', comma + 1) != std::string_view::npos) {
        throw std::invalid_argument("Invalid coordinates: " + std::string{str});
    }
    return {parse_int<int>(str.substr(0, comma)), parse_int<int>(str.substr(comma + 1))};
}

Instruction parse_instruction(std::string_view line) {
    std::array<std::string_view, 6> words;
    const auto count = split_words(line, words);
    if (count == 4 && words[1] == "is" && words[2] == "at") {
        return Location{std::string{words[0]}, parse_vector(words[3])};
    }
    if (count == 5 && words[1] == "is" && words[3] == "from") {
        return Displacement{std::string{words[0]}, std::string{words[4]}, parse_vector(words[2])};
    }
    if (count == 6 && words[1] == "is" && words[2] == "between" && words[4] == "and") {
        return HalfwayBetween{std::string{words[0]}, std::string{words[3]}, std::string{words[5]}};
    }
    throw std::invalid_argument("Invalid input: " + std::string{line});
}

std::vector<Instruction> parse_instructions(std::string_view input) {
    const auto input_lines = lines(input);
    std::vector<Instruction> instructions;
    instructions.reserve(input_lines.size());
    for (const auto line : input_lines) {
        instructions.push_back(parse_instruction(line));
    }
    return instructions;
}

// ---- Part 1: follow the instructions from SHOVEL, using the last definition of each name ----

class Locator {
public:
    explicit Locator(const std::vector<Instruction>& instructions) {
        for (const auto& instruction : instructions) {
            instructions_.insert_or_assign(id_of(instruction), &instruction);
        }
    }

    std::optional<Vector2D> location_of(const std::string& id) {
        if (const auto cached = cache_.find(id); cached != cache_.end()) return cached->second;

        const auto it = instructions_.find(id);
        if (it == instructions_.end()) return std::nullopt;

        const auto result = std::visit([this](const auto& i) { return locate(i); }, *it->second);
        if (result) cache_.emplace(id, *result);
        return result;
    }

private:
    std::optional<Vector2D> locate(const Location& i) { return i.location; }

    std::optional<Vector2D> locate(const Displacement& i) {
        const auto base = location_of(i.relative_to);
        if (!base) return std::nullopt;
        return *base + i.displacement;
    }

    std::optional<Vector2D> locate(const HalfwayBetween& i) {
        const auto first = location_of(i.first);
        const auto second = location_of(i.second);
        if (!first || !second) return std::nullopt;
        return Vector2D{(first->x + second->x) / 2, (first->y + second->y) / 2};
    }

    std::unordered_map<std::string, const Instruction*> instructions_;
    std::unordered_map<std::string, Vector2D> cache_;
};

// ---- Part 2: treat every line as a linear equation per axis and solve for X ----

int64_t checked_add(int64_t a, int64_t b) {
    int64_t result;
    if (__builtin_add_overflow(a, b, &result)) throw std::overflow_error("Fraction overflow");
    return result;
}

int64_t checked_mul(int64_t a, int64_t b) {
    int64_t result;
    if (__builtin_mul_overflow(a, b, &result)) throw std::overflow_error("Fraction overflow");
    return result;
}

// Exact rational number, always in lowest terms with a positive denominator. 64 bits is
// plenty here (the coefficients stay tiny), and overflow is detected rather than ignored.
class Fraction {
public:
    constexpr Fraction(int64_t n = 0) : numerator_{n}, denominator_{1} {}

    Fraction(int64_t n, int64_t d) {
        if (d == 0) throw std::domain_error("Zero denominator");
        int64_t gcd = std::gcd(n, d);
        if (d < 0) gcd = -gcd;
        numerator_ = n / gcd;
        denominator_ = d / gcd;
    }

    // Whole numbers (most of the values here) skip the general case and its gcd, which is
    // slow on a 68000.
    friend Fraction operator+(Fraction a, Fraction b) {
        if (a.denominator_ == 1 && b.denominator_ == 1) return checked_add(a.numerator_, b.numerator_);
        return {checked_add(checked_mul(a.numerator_, b.denominator_), checked_mul(b.numerator_, a.denominator_)),
                checked_mul(a.denominator_, b.denominator_)};
    }
    friend Fraction operator-(Fraction a, Fraction b) { return a + -b; }
    friend Fraction operator*(Fraction a, Fraction b) {
        if (a.denominator_ == 1 && b.denominator_ == 1) return checked_mul(a.numerator_, b.numerator_);
        return {checked_mul(a.numerator_, b.numerator_), checked_mul(a.denominator_, b.denominator_)};
    }
    friend Fraction operator/(Fraction a, Fraction b) {
        return {checked_mul(a.numerator_, b.denominator_), checked_mul(a.denominator_, b.numerator_)};
    }
    Fraction operator-() const {
        Fraction result = *this;
        result.numerator_ = -numerator_;
        return result;
    }

    bool is_zero() const { return numerator_ == 0; }

    std::string to_string() const {
        return denominator_ == 1 ? std::format("{}", numerator_)
                                 : std::format("{}/{}", numerator_, denominator_);
    }

private:
    int64_t numerator_;
    int64_t denominator_;
};

// Packs a name of 1 to 12 capital letters into a number, 5 bits per letter (A = 1, so no
// two names pack the same), so that names can be sorted and compared as plain integers.
std::uint64_t pack_name(std::string_view name) {
    if (name.empty() || name.size() > 12) throw std::invalid_argument("Unsupported name: " + std::string{name});
    std::uint64_t packed = 0;
    for (const char c : name) {
        if (c < 'A' || c > 'Z') throw std::invalid_argument("Unsupported name: " + std::string{name});
        packed = packed << 5 | static_cast<std::uint64_t>(c - 'A' + 1);
    }
    return packed;
}

// Numbers every name in the instructions, so that equations can refer to names by number.
// The names are packed into integers, sorted, and numbered by their position in that list:
// no hashing (slow on a 68000, with no 32-bit multiply or divide instruction) and only a
// couple of allocations.
class Names {
public:
    explicit Names(const std::vector<Instruction>& instructions) {
        for (const auto& instruction : instructions) {
            std::visit([this](const auto& i) { add_names_in(i); }, instruction);
        }
        std::ranges::sort(packed_);
        const auto [first, last] = std::ranges::unique(packed_);
        packed_.erase(first, last);
    }

    // The number of a name that's in the instructions.
    int id_of(std::string_view name) const { return *find(name); }

    std::optional<int> find(std::string_view name) const {
        const auto packed = pack_name(name);
        const auto it = std::ranges::lower_bound(packed_, packed);
        if (it == packed_.end() || *it != packed) return std::nullopt;
        return static_cast<int>(it - packed_.begin());
    }

    int size() const { return static_cast<int>(packed_.size()); }

private:
    void add_names_in(const Location& i) { packed_.push_back(pack_name(i.id)); }

    void add_names_in(const Displacement& i) {
        packed_.push_back(pack_name(i.id));
        packed_.push_back(pack_name(i.relative_to));
    }

    void add_names_in(const HalfwayBetween& i) {
        packed_.push_back(pack_name(i.id));
        packed_.push_back(pack_name(i.first));
        packed_.push_back(pack_name(i.second));
    }

    std::vector<std::uint64_t> packed_;
};

struct Term {
    int name;
    Fraction coefficient;
};

// The right-hand side of an equation, for each axis.
struct Constants {
    Fraction x;
    Fraction y;
};

// sum(coefficient * name) = constants, with the terms sorted by name and none of them zero.
//
// The x and y equations for an instruction have the same coefficients, and differ only in
// their constants. So elimination does exactly the same steps on both axes (the same rows
// become empty, and the same names become pivots), and they can be solved together, with
// a constant per axis.
struct Equation {
    std::vector<Term> terms;
    Constants constants;

    void divide_by(Fraction divisor) {
        for (auto& term : terms) term.coefficient = term.coefficient / divisor;
        constants.x = constants.x / divisor;
        constants.y = constants.y / divisor;
    }
};

// result = row - other * factor, merging the two sorted lists of terms. Reuses result's
// memory, so this doesn't allocate once result is big enough.
void subtract_multiple(const Equation& row, const Equation& other, Fraction factor, Equation& result) {
    result.terms.clear();
    auto add = [&](int name, Fraction coefficient) {
        if (!coefficient.is_zero()) result.terms.push_back({name, coefficient});
    };
    auto a = row.terms.begin();
    auto b = other.terms.begin();
    while (a != row.terms.end() || b != other.terms.end()) {
        if (b == other.terms.end() || (a != row.terms.end() && a->name < b->name)) {
            add(a->name, a->coefficient);
            ++a;
        } else if (a == row.terms.end() || b->name < a->name) {
            add(b->name, -(b->coefficient * factor));
            ++b;
        } else {
            add(a->name, a->coefficient - b->coefficient * factor);
            ++a;
            ++b;
        }
    }
    result.constants = {row.constants.x - other.constants.x * factor, row.constants.y - other.constants.y * factor};
}

// Builds an equation, adding up repeated names (e.g. "G is +0,-0 from G") and dropping zeros.
Equation make_equation(std::initializer_list<Term> terms, Constants constants) {
    Equation equation{.terms = {}, .constants = constants};
    equation.terms.reserve(terms.size());
    for (const auto& term : terms) {
        const auto it = std::ranges::find(equation.terms, term.name, &Term::name);
        if (it == equation.terms.end()) equation.terms.push_back(term);
        else it->coefficient = it->coefficient + term.coefficient;
    }
    std::erase_if(equation.terms, [](const Term& term) { return term.coefficient.is_zero(); });
    std::ranges::sort(equation.terms, {}, &Term::name);
    return equation;
}

Equation to_equation(const Instruction& instruction, const Names& names) {
    struct Visitor {
        const Names& names;
        // A is at 3,5  ->  A = (3, 5)
        Equation operator()(const Location& i) const {
            return make_equation({{names.id_of(i.id), 1}}, {i.location.x, i.location.y});
        }
        // B is +2,-1 from A  ->  B - A = (2, -1)
        Equation operator()(const Displacement& i) const {
            return make_equation({{names.id_of(i.id), 1}, {names.id_of(i.relative_to), -1}},
                                 {i.displacement.x, i.displacement.y});
        }
        // C is between A and B  ->  2C - A - B = (0, 0)  (doubled, so no rounding)
        Equation operator()(const HalfwayBetween& i) const {
            return make_equation({{names.id_of(i.id), 2}, {names.id_of(i.first), -1}, {names.id_of(i.second), -1}},
                                 {0, 0});
        }
    };
    return std::visit(Visitor{names}, instruction);
}

// Exact sparse Gaussian elimination, taking the equations in order. Equations that contradict
// earlier ones (reducing to 0 = c) or are redundant (0 = 0) are skipped. Gives the position of
// a name if the equations pin it down to a single value.
class Solver {
public:
    explicit Solver(int num_names) : pivot_rows_(num_names), pivot_order_(num_names, not_a_pivot) {}

    void add(Equation row) {
        eliminate_pivots(row, no_name);
        if (row.terms.empty()) return;  // contradictory or redundant

        // No name left in the row is a pivot yet, so take the first. Rows are only reduced
        // by the pivots that existed when they were added, so a pivot's row can contain
        // later pivots, but never earlier ones.
        const int pivot = row.terms.front().name;
        row.divide_by(row.terms.front().coefficient);
        pivot_rows_[pivot] = std::move(row);
        pivot_order_[pivot] = next_order_++;
    }

    std::optional<Constants> value_of(int name) {
        // A name that isn't a pivot is free to take any value.
        if (pivot_order_[name] == not_a_pivot) return std::nullopt;

        // Substitute away the other pivots in its row. It's determined if nothing else is left.
        auto row = pivot_rows_[name];
        eliminate_pivots(row, name);
        if (row.terms.size() != 1) return std::nullopt;
        return row.constants;
    }

private:
    static constexpr int not_a_pivot = -1;
    static constexpr int no_name = -1;

    // Removes every pivot except `keep` from the row, earliest pivot first. Each pivot row
    // only brings in later pivots, so this always finishes.
    void eliminate_pivots(Equation& row, int keep) {
        while (true) {
            const Term* earliest = nullptr;
            for (const auto& term : row.terms) {
                const int order = pivot_order_[term.name];
                if (term.name != keep && order != not_a_pivot &&
                    (earliest == nullptr || order < pivot_order_[earliest->name])) {
                    earliest = &term;
                }
            }
            if (earliest == nullptr) return;

            // Into scratch_, then copied back, so both keep their memory for next time.
            subtract_multiple(row, pivot_rows_[earliest->name], earliest->coefficient, scratch_);
            row.terms.assign(scratch_.terms.begin(), scratch_.terms.end());
            row.constants = scratch_.constants;
        }
    }

    // For each name that's a pivot: its row, normalised so its own coefficient is 1, and
    // the order in which it became a pivot.
    std::vector<Equation> pivot_rows_;
    std::vector<int> pivot_order_;
    int next_order_ = 0;
    Equation scratch_;
};

} // namespace

std::string day07_part1(std::string_view input) {
    const auto instructions = parse_instructions(input);
    const auto shovel = Locator{instructions}.location_of("SHOVEL");
    if (!shovel) throw std::runtime_error("Can't locate SHOVEL");
    return std::format("{},{}", shovel->x, shovel->y);
}

std::string day07_part2(std::string_view input) {
    // Keep every line, including repeated definitions of the same name.
    const auto instructions = parse_instructions(input);

    const Names names{instructions};
    const auto x = names.find("X");
    if (!x) return "undetermined";

    Solver solver{names.size()};
    for (const auto& instruction : instructions) {
        solver.add(to_equation(instruction, names));
    }

    const auto position = solver.value_of(*x);
    return position ? position->x.to_string() + "," + position->y.to_string() : "undetermined";
}
