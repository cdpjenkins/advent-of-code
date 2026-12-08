#include "day07.hpp"

#include <algorithm>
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

Vector2D parse_vector(std::string_view str) {
    const auto parts = split(str, ",");
    if (parts.size() != 2) throw std::invalid_argument("Invalid coordinates: " + std::string{str});
    return {parse_int<int>(parts[0]), parse_int<int>(parts[1])};
}

Instruction parse_instruction(std::string_view line) {
    const auto words = split(line, " ");
    if (words.size() == 4 && words[1] == "is" && words[2] == "at") {
        return Location{words[0], parse_vector(words[3])};
    }
    if (words.size() == 5 && words[1] == "is" && words[3] == "from") {
        return Displacement{words[0], words[4], parse_vector(words[2])};
    }
    if (words.size() == 6 && words[1] == "is" && words[2] == "between" && words[4] == "and") {
        return HalfwayBetween{words[0], words[3], words[5]};
    }
    throw std::invalid_argument("Invalid input: " + std::string{line});
}

std::vector<Instruction> parse_instructions(std::string_view input) {
    std::vector<Instruction> instructions;
    for (const auto line : lines(input)) {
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

// Names are numbered as they're first seen, so equations can refer to them by number.
class Names {
public:
    int id_of(const std::string& name) {
        return ids_.try_emplace(name, static_cast<int>(ids_.size())).first->second;
    }

    std::optional<int> find(const std::string& name) const {
        const auto it = ids_.find(name);
        return it == ids_.end() ? std::nullopt : std::optional{it->second};
    }

    int size() const { return static_cast<int>(ids_.size()); }

private:
    std::unordered_map<std::string, int> ids_;
};

struct Term {
    int name;
    Fraction coefficient;
};

// sum(coefficient * name) = constant, with the terms sorted by name and none of them zero.
// The equations here only have a handful of terms, so a sorted vector beats a map.
struct Equation {
    std::vector<Term> terms;
    Fraction constant;

    // this - other * factor, merging the two sorted lists of terms.
    Equation minus(const Equation& other, Fraction factor) const {
        Equation result;
        result.terms.reserve(terms.size() + other.terms.size());
        auto add = [&](int name, Fraction coefficient) {
            if (!coefficient.is_zero()) result.terms.push_back({name, coefficient});
        };
        auto a = terms.begin();
        auto b = other.terms.begin();
        while (a != terms.end() || b != other.terms.end()) {
            if (b == other.terms.end() || (a != terms.end() && a->name < b->name)) {
                add(a->name, a->coefficient);
                ++a;
            } else if (a == terms.end() || b->name < a->name) {
                add(b->name, -(b->coefficient * factor));
                ++b;
            } else {
                add(a->name, a->coefficient - b->coefficient * factor);
                ++a;
                ++b;
            }
        }
        result.constant = constant - other.constant * factor;
        return result;
    }

    Equation divided_by(Fraction divisor) const {
        Equation result = *this;
        for (auto& term : result.terms) term.coefficient = term.coefficient / divisor;
        result.constant = constant / divisor;
        return result;
    }
};

// Builds an equation's terms, adding up repeated names (e.g. "G is +0,-0 from G") and
// dropping zeros.
std::vector<Term> combine(std::initializer_list<Term> terms) {
    std::vector<Term> result;
    for (const auto& term : terms) {
        const auto it = std::ranges::find(result, term.name, &Term::name);
        if (it == result.end()) result.push_back(term);
        else it->coefficient = it->coefficient + term.coefficient;
    }
    std::erase_if(result, [](const Term& term) { return term.coefficient.is_zero(); });
    std::ranges::sort(result, {}, &Term::name);
    return result;
}

using Axis = int Vector2D::*;

Equation to_equation(const Instruction& instruction, Axis axis, Names& names) {
    struct Visitor {
        Axis axis;
        Names& names;
        // A is at 3,5  ->  A = 3
        Equation operator()(const Location& i) const {
            return {combine({{names.id_of(i.id), 1}}), i.location.*axis};
        }
        // B is +2,-1 from A  ->  B - A = 2
        Equation operator()(const Displacement& i) const {
            return {combine({{names.id_of(i.id), 1}, {names.id_of(i.relative_to), -1}}), i.displacement.*axis};
        }
        // C is between A and B  ->  2C - A - B = 0  (doubled, so no rounding)
        Equation operator()(const HalfwayBetween& i) const {
            return {combine({{names.id_of(i.id), 2}, {names.id_of(i.first), -1}, {names.id_of(i.second), -1}}), 0};
        }
    };
    return std::visit(Visitor{axis, names}, instruction);
}

// Exact sparse Gaussian elimination, taking the equations in order. Equations that contradict
// earlier ones (reducing to 0 = c) or are redundant (0 = 0) are skipped. Returns the value of
// `name` if the equations pin it down to a single value.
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
        pivot_rows_[pivot] = row.divided_by(row.terms.front().coefficient);
        pivot_order_[pivot] = next_order_++;
    }

    std::optional<Fraction> value_of(int name) const {
        // A name that isn't a pivot is free to take any value.
        if (pivot_order_[name] == not_a_pivot) return std::nullopt;

        // Substitute away the other pivots in its row. It's determined if nothing else is left.
        auto row = pivot_rows_[name];
        eliminate_pivots(row, name);
        if (row.terms.size() != 1) return std::nullopt;
        return row.constant;
    }

private:
    static constexpr int not_a_pivot = -1;
    static constexpr int no_name = -1;

    // Removes every pivot except `keep` from the row, earliest pivot first. Each pivot row
    // only brings in later pivots, so this always finishes.
    void eliminate_pivots(Equation& row, int keep) const {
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
            row = row.minus(pivot_rows_[earliest->name], earliest->coefficient);
        }
    }

    // For each name that's a pivot: its row, normalised so its own coefficient is 1, and
    // the order in which it became a pivot.
    std::vector<Equation> pivot_rows_;
    std::vector<int> pivot_order_;
    int next_order_ = 0;
};

std::optional<Fraction> solve_axis_for(const std::vector<Instruction>& instructions, Axis axis,
                                       const std::string& name) {
    Names names;
    std::vector<Equation> equations;
    equations.reserve(instructions.size());
    for (const auto& instruction : instructions) {
        equations.push_back(to_equation(instruction, axis, names));
    }

    const auto id = names.find(name);
    if (!id) return std::nullopt;

    Solver solver{names.size()};
    for (auto& equation : equations) solver.add(std::move(equation));
    return solver.value_of(*id);
}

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

    const auto x = solve_axis_for(instructions, &Vector2D::x, "X");
    const auto y = solve_axis_for(instructions, &Vector2D::y, "X");

    return x && y ? x->to_string() + "," + y->to_string() : "undetermined";
}
