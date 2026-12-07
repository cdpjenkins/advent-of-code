package day07

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import utils.RegexUtils.parseUsingRegex
import utils.Vector2D
import java.math.BigInteger
import java.util.Vector
import kotlin.test.Ignore

private fun part1(input: List<String>): String {
    val instructions = input.map { Instruction.parse(it) }.map { it.id to it }.toMap()

    val locationCache = mutableMapOf<String, Vector2D>()
    val result = instructions["SHOVEL"]!!.getLocation(instructions, locationCache)

    return "${result!!.x},${result.y}"
}

sealed class Instruction {
    fun getLocationCached(instructions: Map<String, Instruction>, locationCache: MutableMap<String, Vector2D>): Vector2D? {

        if (locationCache.containsKey(this.id)) {
            return locationCache[this.id]!!
        } else {
            val result = this.getLocation(instructions, locationCache)
            if (result != null) {
                locationCache[this.id] = result
                return result
            } else {
                return null
            }
        }
    }

    abstract fun getLocation(instructions: Map<String, Instruction>, locationCache: MutableMap<String, Vector2D>): Vector2D?

    abstract val id: String

    companion object {
        val LOCATION_REGEX = """([A-Z]+) is at (\d+),(\d+)""".toRegex()
        val DISPLACEMENT_REGEX = """([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+)""".toRegex()
        val BETWEEN_REGEX = """([A-Z]+) is between ([A-Z]+) and ([A-Z]+)""".toRegex()

        fun parse(it: String): Instruction {
            if (it.matches(LOCATION_REGEX)) {
                val (id, xString, yString) = it.parseUsingRegex(LOCATION_REGEX)
                return Location(id, Vector2D(xString.toInt(), yString.toInt()))
            } else if (it.matches(DISPLACEMENT_REGEX)) {
                val (id, xString, yString, otherId) = it.parseUsingRegex(DISPLACEMENT_REGEX)
                return DisplacementInstruction(id, otherId, Vector2D(xString.toInt(), yString.toInt()))
            } else if (it.matches(BETWEEN_REGEX)) {
                val (id, firstId, secondId) = it.parseUsingRegex(BETWEEN_REGEX)
                return HalfwayBetween(id, firstId, secondId)
            } else {
                throw IllegalArgumentException("Invalid input: $it")
            }
        }
    }
}

data class Location(override val id: String, val location: Vector2D) : Instruction() {
    override fun getLocation(
        instructions: Map<String, Instruction>,
        locationCache: MutableMap<String, Vector2D>
    ): Vector2D {
        return location
    }
}
data class HalfwayBetween(override val id: String, val first: String, val second: String) : Instruction() {
    override fun getLocation(
        instructions: Map<String, Instruction>,
        locationCache: MutableMap<String, Vector2D>
    ): Vector2D? {
        val firstThang = instructions[first]
        val secondThang = instructions[second]

        if (firstThang != null && secondThang != null) {
            val firstLocation = firstThang.getLocationCached(instructions, locationCache)
            val secondLocation = secondThang.getLocationCached(instructions, locationCache)

            if (firstLocation != null && secondLocation != null) {
                val x = (firstLocation.x + secondLocation.x) / 2
                val y = (firstLocation.y + secondLocation.y) / 2

                return Vector2D(x, y)
            } else {
                return null
            }

        } else {
            return null
        }

    }
}
data class DisplacementInstruction(override val id: String, val relativeTo: String, val displacement: Vector2D) : Instruction() {
    override fun getLocation(
        instructions: Map<String, Instruction>,
        locationCache: MutableMap<String, Vector2D>
    ): Vector2D? {
        val relativeToInstruction = instructions[relativeTo]
        if (relativeToInstruction == null) {
            return null
        }
        val location = relativeToInstruction.getLocationCached(instructions, locationCache)
        if (location != null) {
            val thisLocation = location + displacement

            return thisLocation
        } else {
            return null
        }
    }
}

private fun part2(input: List<String>): String {
    // Keep every line, including repeated definitions of the same name
    val instructions = input.map { Instruction.parse(it) }

    val xSolution = solveAxis(instructions) { it.x }
    val ySolution = solveAxis(instructions) { it.y }

    val xValue = xSolution.values["X"]
    val yValue = ySolution.values["X"]

    return if (xValue != null && yValue != null) "$xValue,$yValue" else "undetermined"
}

// I cheated and got Claude Code to write the code below for solving a system of partial equations to find the position
// of X

// ---- Step 1: every line becomes one linear equation per axis ----

/** sum(coefficients[name] * name) = constant */
data class Equation(val coefficients: Map<String, Fraction>, val constant: Fraction)

private fun Instruction.toEquation(axis: (Vector2D) -> Int): Equation = when (this) {
    // A is at 3,5  ->  A = 3
    is Location -> Equation(mapOf(id to Fraction.ONE), Fraction.of(axis(location)))
    // B is +2,-1 from A  ->  B - A = 2
    is DisplacementInstruction -> Equation(
        combine(id to Fraction.ONE, relativeTo to -Fraction.ONE),
        Fraction.of(axis(displacement))
    )
    // C is between A and B  ->  2C - A - B = 0  (doubled, so no rounding)
    is HalfwayBetween -> Equation(
        combine(id to Fraction.of(2), first to -Fraction.ONE, second to -Fraction.ONE),
        Fraction.ZERO
    )
}

/** Adds coefficients for repeated names (e.g. "G is +0,-0 from G") and drops zeros. */
private fun combine(vararg terms: Pair<String, Fraction>): Map<String, Fraction> {
    val result = mutableMapOf<String, Fraction>()
    for ((name, coefficient) in terms) {
        result[name] = (result[name] ?: Fraction.ZERO) + coefficient
    }
    return result.filterValues { !it.isZero() }
}

// ---- Step 2: solve with exact sparse Gauss-Jordan elimination ----

data class AxisSolution(
    val values: Map<String, Fraction>,      // names pinned to a single value
    val undetermined: Set<String>,          // names that still depend on free unknowns
    val contradictions: List<Fraction>,     // equations that reduced to 0 = c, c != 0
    val redundant: Int,                     // equations that reduced to 0 = 0
)

private fun solveAxis(instructions: List<Instruction>, axis: (Vector2D) -> Int): AxisSolution {
    val equations = instructions.map { it.toEquation(axis) }
    val allNames = equations.flatMap { it.coefficients.keys }.toSet()

    // pivot name -> row (normalised so the pivot's coefficient is 1),
    // kept fully reduced: no pivot name appears in any other pivot row
    val pivotRows = mutableMapOf<String, Equation>()
    val contradictions = mutableListOf<Fraction>()
    var redundant = 0

    for (equation in equations) {
        // Eliminate every existing pivot from the new equation
        var row = equation
        for (name in row.coefficients.keys.filter { it in pivotRows }) {
            val factor = row.coefficients[name] ?: continue
            row = row.minus(pivotRows.getValue(name), factor)
        }

        if (row.coefficients.isEmpty()) {
            if (row.constant.isZero()) redundant++ else contradictions += row.constant
            continue
        }

        // Any name left in the row is not yet a pivot, so take the first
        val pivot = row.coefficients.keys.first()
        val normalised = row.dividedBy(row.coefficients.getValue(pivot))

        // Back-substitute into existing pivot rows to keep everything fully reduced
        for ((name, existing) in pivotRows.entries.toList()) {
            val factor = existing.coefficients[pivot] ?: continue
            pivotRows[name] = existing.minus(normalised, factor)
        }
        pivotRows[pivot] = normalised
    }

    // A pivot is determined when its row has no other names left in it
    val values = pivotRows
        .filter { (_, row) -> row.coefficients.size == 1 }
        .mapValues { (_, row) -> row.constant }

    return AxisSolution(values, allNames - values.keys, contradictions, redundant)
}

private fun Equation.minus(other: Equation, factor: Fraction): Equation {
    val result = coefficients.toMutableMap()
    for ((name, coefficient) in other.coefficients) {
        val updated = (result[name] ?: Fraction.ZERO) - coefficient * factor
        if (updated.isZero()) result.remove(name) else result[name] = updated
    }
    return Equation(result, constant - other.constant * factor)
}

private fun Equation.dividedBy(divisor: Fraction) =
    Equation(coefficients.mapValues { it.value / divisor }, constant / divisor)

/** Exact rational number, always stored in lowest terms with a positive denominator. */
class Fraction private constructor(val numerator: BigInteger, val denominator: BigInteger) {
    operator fun plus(o: Fraction) = of(numerator * o.denominator + o.numerator * denominator, denominator * o.denominator)
    operator fun minus(o: Fraction) = this + (-o)
    operator fun times(o: Fraction) = of(numerator * o.numerator, denominator * o.denominator)
    operator fun div(o: Fraction) = of(numerator * o.denominator, denominator * o.numerator)
    operator fun unaryMinus() = Fraction(-numerator, denominator)
    fun isZero() = numerator.signum() == 0

    override fun equals(other: Any?) =
        other is Fraction && numerator == other.numerator && denominator == other.denominator
    override fun hashCode() = 31 * numerator.hashCode() + denominator.hashCode()
    override fun toString() = if (denominator == BigInteger.ONE) "$numerator" else "$numerator/$denominator"

    companion object {
        val ZERO = of(0)
        val ONE = of(1)
        fun of(n: Int) = Fraction(BigInteger.valueOf(n.toLong()), BigInteger.ONE)
        fun of(n: BigInteger, d: BigInteger): Fraction {
            require(d.signum() != 0) { "Zero denominator" }
            val gcd = n.gcd(d).let { if (d.signum() < 0) -it else it }
            return Fraction(n / gcd, d / gcd)
        }
    }
}

class Day07Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe "10185,13797"
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day07.txt")) shouldBe "10364,15127"
    }

    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe "undetermined"
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day07.txt")) shouldBe "17387,11625"
    }
}

val testInput =
    """
        A is at 10606,13707
        B is +17,-161 from A
        C is -91,+60 from D
        E is at 10379,13888
        G is +0,-0 from H
        SHOVEL is between F and C
        F is at 9960,13817
        D is between E and B
    """.trimIndent().lines()
