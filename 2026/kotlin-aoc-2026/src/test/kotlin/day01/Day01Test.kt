package day01

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test


private fun part1(input: List<String>): Long {
    val ids = input.map { it.toLong() }

    val frequencies = ids.groupingBy { it }.eachCount()

    val threeHighest = frequencies.entries
        .sortedByDescending { it.value }
        .take(3)
        .map { it.key }

    return threeHighest.reduce { a, b -> a * b }
}

private fun part2(input: List<String>): Long {
    val ids = input.map { it.toLong() }

    val frequencies = ids.groupingBy { it }.eachCount()

    val threeLowest = frequencies.entries
        .sortedBy { it.value }
        .take(3)
        .map { it.key }

    return threeLowest.reduce { a, b -> a * b }
}


class Day01Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 186276
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day01.txt")) shouldBe 122120325
    }

    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe 193050
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day01.txt")) shouldBe 134809948L
    }

}

val testInput =
    """
        57
        57
        55
        57
        76
        78
        57
        45
        43
        78
        43
        76
        43
        78
        57
        45
        57
        76
        43
        43
        76
    """.trimIndent().lines()
