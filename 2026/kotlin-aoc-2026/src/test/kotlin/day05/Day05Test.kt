package day05

import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import utils.FileUtil.readInputFileToString
import utils.RegexUtils.parseUsingRegex
import java.lang.Character.isDigit

private fun part1(input: String): Int {
    val instructions = input.split(" ")

    val seq = generateSequence(setOf(0)) { set ->
        set.flatMap { x ->
            instructions.map { instruction -> applyInstruction(x, instruction) }
        }.toSet()
    }

    return seq.drop(3).first().sum()
}

private fun part2(input: String): Int {
    val instructions = input.split(" ")

    val seq = generateSequence(setOf(0)) { set ->
        set.flatMap { x ->
            instructions.map { instruction -> applyInstructionLimitingToFourDigits(x, instruction) }
        }.toSet()
    }

    val (finalState, _) = seq
        .zipWithNext()
        .first { (prev, curr) -> prev == curr }

    return finalState.sum()
}

val REPLACE_REGEX = """^(\d)->(\d)$""".toRegex()
fun applyInstruction(x: Int, instructionWithBrackets: String): Int {
    val instruction = instructionWithBrackets.drop(1).dropLast(1)
    return when {
        instruction.all { isDigit(it) } -> {
            (x.toString() + instruction).toInt()
        }
        instruction.startsWith('*') -> {
            x * instruction.drop(1).toInt()
        }
        instruction.startsWith('/') -> {
            x / instruction.drop(1).toInt()
        }
        instruction.matches(REPLACE_REGEX) -> {
            val (fromString, toString) = instruction.parseUsingRegex(REPLACE_REGEX)
            x.toString().replace(fromString, toString).toInt()
        }
        instruction == "oct" -> {
            x.toString(8).toInt()
        }
        instruction == "bksp" -> {
            val dropLast = x.toString().dropLast(1)
            if (dropLast.isEmpty()) {
                0
            } else {
                dropLast.toInt()
            }
        }
        else -> -1
    }
}

fun applyInstructionLimitingToFourDigits(x: Int, instruction: String): Int {
    val result = applyInstruction(x, instruction)
    if (result.toString().length <= 4) {
        return result
    } else {
        return x
    }
}


class Day05Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 4268
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToString("day05.txt")) shouldBe 18997
    }

    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe 35332647
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToString("day05.txt")) shouldBe 41593922
    }

    @Test
    fun `appending number to z gives that number`() {
        applyInstruction(0, "[9]") shouldBe 9
    }

    @Test
    fun `appending number to a number concatenates that number on the end`() {
        applyInstruction(1, "[9]") shouldBe 19
    }

    @Test
    fun `multiplication instruction multiplies by that number`() {
        applyInstruction(123, "[*11]") shouldBe 1353
    }

    @Test
    fun `division instruction divides by that number`() {
        applyInstruction(118, "[/7]") shouldBe 16
    }

    @Test
    fun `replace instruction replaces all instances of that char`() {
        applyInstruction(101, "[1->8]") shouldBe 808
    }

    @Test
    fun `replace instruction replaces some other stuff`() {
        applyInstruction(0, "[0->8]") shouldBe 8
    }

    @Test
    fun `oct instruction replcaes contents of display with the digits of its octal representation`() {
        applyInstruction(123, "[oct]") shouldBe 173
        applyInstruction(173, "[oct]") shouldBe 255
    }

    @Test
    fun `bksp instruction removes rightmost digit`() {
        applyInstruction(25, "[bksp]") shouldBe 2
    }

    @Test
    fun `bksp instruction to single digit x results in 0`() {
        applyInstruction(2, "[bksp]") shouldBe 0
    }
}

val testInput = "[9] [*9] [/2] [1->9] [oct] [bksp]"
