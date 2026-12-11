package day10

import day10.Instruction.Companion.CONDITIONAL_ADD_INSTRUCTION_REGEX
import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import io.kotest.matchers.string.shouldMatch
import org.junit.jupiter.api.Test
import utils.RegexUtils.parseUsingRegex
import kotlin.test.Ignore

private fun part1(input: List<String>): Long {
    val instructions = input.map { Instruction.of(it) }

    return instructions.fold(2026L) { acc, instruction -> instruction.execute(acc) }
}

sealed interface Instruction {
    fun execute(acc: Long): Long

    data class Add(val x: Long, val condition: Condition): Instruction {
        override fun execute(acc: Long) = if (condition.evaluate(acc)) acc + x else acc
    }

    data class Sub(val x: Long, val condition: Condition): Instruction {
        override fun execute(acc: Long): Long = if (condition.evaluate(acc)) x - acc else acc
    }

    companion object {
        val ADD_INSTRUCTION_REGEX = """^acc = acc \+ (-?\d+)$""".toRegex()
        val SUB_INSTRUCTION_REGEX = """^acc = (-?\d+) - acc$""".toRegex()
        val CONDITIONAL_ADD_INSTRUCTION_REGEX = """^acc = acc \+ (-?\d+) if acc ([<>]) (-?\d+)$""".toRegex()
        val CONDITIONAL_SUB_INSTRUCTION_REGEX = """^acc = (-?\d+) - acc if acc ([<>]) (-?\d+)$""".toRegex()

        fun of(line: String): Instruction {
            println(line)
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

    data class LessThan(val y: Long): Condition() {
        override fun evaluate(acc: Long) = acc < y
    }

    data class GreaterThan(val y: Long): Condition() {
        override fun evaluate(acc: Long): Boolean = acc > y
    }

    object Always: Condition() {
        override fun evaluate(acc: Long): Boolean = true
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

private fun part2(input: List<String>): Int {
    return 123
}

class Day10Test {

    @Test
    fun `part 1 with test input`() {

        "acc = 1538 - acc".matches("""^acc = (\d+) [+\-] acc$""".toRegex()) shouldBe true

        "acc = acc + 48 if acc < 460" shouldMatch CONDITIONAL_ADD_INSTRUCTION_REGEX

        part1(testInput) shouldBe 3545
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day10.txt")) shouldBe -1
    }

    @Ignore
    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe -1
    }

    @Ignore
    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day_template.txt")) shouldBe -1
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
