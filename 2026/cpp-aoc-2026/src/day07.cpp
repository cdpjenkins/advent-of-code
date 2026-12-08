#include "day07.hpp"

#include <cstdint>
#include <format>
#include <map>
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

    friend Fraction operator+(Fraction a, Fraction b) {
        return {checked_add(checked_mul(a.numerator_, b.denominator_), checked_mul(b.numerator_, a.denominator_)),
                checked_mul(a.denominator_, b.denominator_)};
    }
    friend Fraction operator-(Fraction a, Fraction b) { return a + -b; }
    friend Fraction operator*(Fraction a, Fraction b) {
        return {checked_mul(a.numerator_, b.numerator_), checked_mul(a.denominator_, b.denominator_)};
    }
    friend Fraction operator/(Fraction a, Fraction b) {
        return {checked_mul(a.numerator_, b.denominator_), checked_mul(a.denominator_, b.numerator_)};
    }
    Fraction operator-() const { return {-numerator_, denominator_}; }

    bool is_zero() const { return numerator_ == 0; }

    std::string to_string() const {
        return denominator_ == 1 ? std::format("{}", numerator_)
                                 : std::format("{}/{}", numerator_, denominator_);
    }

private:
    int64_t numerator_;
    int64_t denominator_;
};

// sum(coefficients[name] * name) = constant
struct Equation {
    std::map<std::string, Fraction> coefficients;
    Fraction constant;

    // this - other * factor
    Equation minus(const Equation& other, Fraction factor) const {
        Equation result = *this;
        for (const auto& [name, coefficient] : other.coefficients) {
            const auto updated = result.coefficients[name] - coefficient * factor;
            if (updated.is_zero()) result.coefficients.erase(name);
            else result.coefficients[name] = updated;
        }
        result.constant = constant - other.constant * factor;
        return result;
    }

    Equation divided_by(Fraction divisor) const {
        Equation result = *this;
        for (auto& [name, coefficient] : result.coefficients) coefficient = coefficient / divisor;
        result.constant = constant / divisor;
        return result;
    }
};

// Builds coefficients, adding up repeated names (e.g. "G is +0,-0 from G") and dropping zeros.
std::map<std::string, Fraction> combine(std::initializer_list<std::pair<std::string, Fraction>> terms) {
    std::map<std::string, Fraction> result;
    for (const auto& [name, coefficient] : terms) result[name] = result[name] + coefficient;
    std::erase_if(result, [](const auto& term) { return term.second.is_zero(); });
    return result;
}

using Axis = int Vector2D::*;

Equation to_equation(const Instruction& instruction, Axis axis) {
    struct Visitor {
        Axis axis;
        // A is at 3,5  ->  A = 3
        Equation operator()(const Location& i) const {
            return {combine({{i.id, 1}}), i.location.*axis};
        }
        // B is +2,-1 from A  ->  B - A = 2
        Equation operator()(const Displacement& i) const {
            return {combine({{i.id, 1}, {i.relative_to, -1}}), i.displacement.*axis};
        }
        // C is between A and B  ->  2C - A - B = 0  (doubled, so no rounding)
        Equation operator()(const HalfwayBetween& i) const {
            return {combine({{i.id, 2}, {i.first, -1}, {i.second, -1}}), 0};
        }
    };
    return std::visit(Visitor{axis}, instruction);
}

// Exact sparse Gauss-Jordan elimination. Equations that contradict earlier ones (0 = c)
// or are redundant (0 = 0) are skipped. Returns the value of `name` if the equations pin
// it down to a single value.
std::optional<Fraction> solve_axis_for(const std::vector<Instruction>& instructions, Axis axis,
                                       const std::string& name) {
    // pivot name -> row normalised so the pivot's coefficient is 1, kept fully reduced:
    // no pivot name appears in any other pivot row.
    std::map<std::string, Equation> pivot_rows;

    for (const auto& instruction : instructions) {
        // Eliminate every existing pivot from the new equation.
        auto row = to_equation(instruction, axis);
        std::vector<std::string> pivots_in_row;
        for (const auto& [n, _] : row.coefficients) {
            if (pivot_rows.contains(n)) pivots_in_row.push_back(n);
        }
        for (const auto& pivot : pivots_in_row) {
            if (const auto it = row.coefficients.find(pivot); it != row.coefficients.end()) {
                row = row.minus(pivot_rows.at(pivot), it->second);
            }
        }

        if (row.coefficients.empty()) continue;  // contradictory or redundant

        // Any name left in the row is not yet a pivot, so take the first.
        const auto pivot = row.coefficients.begin()->first;
        auto normalised = row.divided_by(row.coefficients.begin()->second);

        // Back-substitute into existing pivot rows to keep everything fully reduced.
        for (auto& [_, existing] : pivot_rows) {
            if (const auto it = existing.coefficients.find(pivot); it != existing.coefficients.end()) {
                existing = existing.minus(normalised, it->second);
            }
        }
        pivot_rows.emplace(pivot, std::move(normalised));
    }

    // A pivot is determined when its row has no other names left in it.
    const auto it = pivot_rows.find(name);
    if (it == pivot_rows.end() || it->second.coefficients.size() != 1) return std::nullopt;
    return it->second.constant;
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
