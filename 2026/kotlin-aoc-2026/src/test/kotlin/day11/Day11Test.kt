package day11

import day11.Instruction.Companion.CONDITIONAL_ADD_INSTRUCTION_REGEX
import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import io.kotest.matchers.string.shouldMatch
import org.junit.jupiter.api.Test
import utils.RegexUtils.parseUsingRegex
import kotlin.math.max
import kotlin.math.min

private fun part1(input: List<String>): Long {
    val instructions = input.map { Instruction.of(it) }

    return instructions.fold(2026L) { acc, instruction -> instruction.execute(acc) }
}

private fun part2(input: List<String>): Long {
    val instructions = input.map { Instruction.of(it) }
    val instructionsReversed = instructions.reversed()

    val initialRanges = listOf(2026L..2026L)

    val ranges = instructionsReversed.fold(initialRanges) { ranges, instruction ->
        val ranges =
            ranges
                .filter { !it.isEmpty() }
                .flatMap { instruction.executeInReverse(it) }
                .sortedBy { it.first }

        mergedRanges(ranges)
    }


    val result = ranges.sumOf { it.last - it.first + 1 }

    return result
}

fun mergedRanges(freshIngredientRanges: List<LongRange>): MutableList<LongRange> {
    val rangesToMerge = freshIngredientRanges.sortedBy { it.first }
    val mergedRanges = mutableListOf<LongRange>()

    rangesToMerge.forEach { range ->
        if (mergedRanges.isEmpty()) {
            mergedRanges.add(range)
        } else {
            val lastRange = mergedRanges.last()

            if (range.canMergeInto(lastRange)) {
                val mergedLastRange = lastRange.mergeWith(range)
                mergedRanges.removeLast()
                mergedRanges.add(mergedLastRange)
            } else {
                mergedRanges.add(range)
            }
        }
    }
    return mergedRanges
}

private fun LongRange.canMergeInto(lastRange: LongRange): Boolean =
    this.first >= lastRange.first && this.first <= lastRange.last + 1

private fun LongRange.mergeWith(that: LongRange): LongRange {
    return min(this.first, that.first)..max(this.last, that.last)
}


sealed interface Instruction {
    fun execute(acc: Long): Long
    fun executeInReverse(range: LongRange): List<LongRange>

    data class Add(val x: Long, val condition: Condition): Instruction {
        override fun execute(acc: Long) = if (condition.evaluate(acc)) acc + x else acc
        override fun executeInReverse(range: LongRange): List<LongRange> {
            val preImageWithoutCondition = (range.first - x)..(range.last - x)
            return listOf(
                condition.partThatPassesComparison(preImageWithoutCondition),
                condition.partThatFailsComparison(range)
            )
        }
    }

    data class Sub(val x: Long, val condition: Condition): Instruction {
        override fun execute(acc: Long): Long = if (condition.evaluate(acc)) x - acc else acc
        override fun executeInReverse(range: LongRange): List<LongRange> {
            val preimageWithoutCondition = (x - range.last)..(x - range.first)
            return listOf(
                condition.partThatPassesComparison(preimageWithoutCondition),
                condition.partThatFailsComparison(range)
            )
        }
    }

    companion object {
        val ADD_INSTRUCTION_REGEX = """^acc = acc \+ (-?\d+)$""".toRegex()
        val SUB_INSTRUCTION_REGEX = """^acc = (-?\d+) - acc$""".toRegex()
        val CONDITIONAL_ADD_INSTRUCTION_REGEX = """^acc = acc \+ (-?\d+) if acc ([<>]) (-?\d+)$""".toRegex()
        val CONDITIONAL_SUB_INSTRUCTION_REGEX = """^acc = (-?\d+) - acc if acc ([<>]) (-?\d+)$""".toRegex()

        fun of(line: String): Instruction {
            return if (line.matches(ADD_INSTRUCTION_REGEX)) {
                val (xString) = line.parseUsingRegex(ADD_INSTRUCTION_REGEX)
                Add(xString.toLong(), Condition.Always)
            } else if (line.matches(SUB_INSTRUCTION_REGEX)) {
                val (xString) = line.parseUsingRegex(SUB_INSTRUCTION_REGEX)
                Sub(xString.toLong(), Condition.Always)
            } else if (line.matches(CONDITIONAL_ADD_INSTRUCTION_REGEX)) {
                val (xString, comaratorString, yString) = line.parseUsingRegex(CONDITIONAL_ADD_INSTRUCTION_REGEX)
                Add(xString.toLong(), Condition.of(comaratorString, yString.toLong()))
            }  else if (line.matches(CONDITIONAL_SUB_INSTRUCTION_REGEX)) {
                val (xString, comaratorString, yString) = line.parseUsingRegex(CONDITIONAL_SUB_INSTRUCTION_REGEX)
                Sub(xString.toLong(), Condition.of(comaratorString, yString.toLong()))
            } else {
                throw IllegalArgumentException("Invalid instruction $line")
            }
        }
    }

}

sealed class Condition {
    abstract fun evaluate(acc: Long): Boolean
    abstract fun partThatPassesComparison(range: LongRange): LongRange
    abstract fun partThatFailsComparison(range: LongRange): LongRange

    data class LessThan(val y: Long): Condition() {
        override fun evaluate(acc: Long) = acc < y
        override fun partThatPassesComparison(range: LongRange) =
            when {
                y <= range.first -> LongRange.EMPTY
                y <= range.last + 1 -> range.first..<y
                else -> range
            }

        override fun partThatFailsComparison(range: LongRange): LongRange {
            return when {
                y < range.first -> range
                y <= range.last -> y..range.last
                else -> LongRange.EMPTY
            }
        }
    }

    data class GreaterThan(val y: Long): Condition() {
        override fun evaluate(acc: Long): Boolean = acc > y
        override fun partThatPassesComparison(range: LongRange) =
            when {
                y < range.first -> range
                y < range.last -> (y + 1)..range.last
                else -> LongRange.EMPTY
            }

        override fun partThatFailsComparison(range: LongRange) =
            when {
                y < range.first -> LongRange.EMPTY
                y < range.last -> range.first..y
                else -> range
            }
    }

    object Always: Condition() {
        override fun evaluate(acc: Long): Boolean = true
        override fun partThatPassesComparison(range: LongRange) = range
        override fun partThatFailsComparison(range: LongRange): LongRange = LongRange.EMPTY
    }

    companion object {
        fun of(operatorString: String, y: Long) =
            when (operatorString) {
                "<" -> LessThan(y)
                ">" -> GreaterThan(y)
                else -> throw IllegalArgumentException("Invalid operator: $operatorString")
            }
    }
}


class Day11Test {

    @Test
    fun `part 1 with test input`() {
        "acc = 1538 - acc".matches("""^acc = (\d+) [+\-] acc$""".toRegex()) shouldBe true

        "acc = acc + 48 if acc < 460" shouldMatch CONDITIONAL_ADD_INSTRUCTION_REGEX

        part1(testInput) shouldBe 3545
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day11.txt")) shouldBe 551968297
    }

    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe 40
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day11.txt")) shouldBe 153509377631616
    }

    @Test
    fun name() {
        mergedRanges(listOf(0L..1L, 0L..1L)) shouldBe listOf(0L..1L)
    }
}

val testInput =
    """
        acc = acc + 48 if acc < 460
        acc = 1538 - acc
        acc = 2109 - acc if acc > 1055
        acc = acc + 513
        acc = acc + -8 if acc > 1554
        acc = 3937 - acc
        acc = 4773 - acc if acc > 2385
        acc = acc + 1 if acc > 2380
        acc = 4765 - acc if acc < 2382
        acc = acc + -1 if acc < 2384
        acc = 4769 - acc if acc < 2385
        acc = acc + -359
    """.trimIndent().lines()
