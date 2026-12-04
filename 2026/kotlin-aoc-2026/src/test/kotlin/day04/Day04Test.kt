package day04

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import org.junit.jupiter.params.ParameterizedTest
import org.junit.jupiter.params.provider.CsvSource
import kotlin.test.Ignore

private fun part1(input: List<String>): Int {
    return input.map { minimumLengthFor(it) }.sum()
}

private fun part2(input: List<String>): Int {
    val input1 = input.joinToString("")
    println(input1)
    return minimumLengthFor(input1)
}

fun minimumLengthFor(input: String): Int {
    for (tryLength in 1 .. input.length) {
        if (trySequenceOfLength(tryLength, input)) {
            return tryLength
        }
    }

    throw IllegalStateException("Arghghghghgh")
}

fun trySequenceOfLength(tryLength: Int, input: String): Boolean {
    val poses = Array<Char?>(tryLength) { null }
    input.withIndex().forEach { (i, c) ->
        if (c != '?') {
            val pos = i % tryLength

            if (poses[pos] != null && poses[pos] != c) {
                return false
            } else {
                poses[pos] = c
            }
        }
    }

    return true
}

class Day04Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 16
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day04.txt")) shouldBe 8122
    }

    @Test
    fun `part 2 with test input`() {

        val input = """
            rro??
            ?g
            ?g???
            ??r?????
            ??g?
            ??
            yy?v?o
            ???v
            b?g??
            ?y??v?or
            ????r?o
            ??
            ?????
            ?r??v?r
        """.trimIndent().lines()

        part2(input) shouldBe 16
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day04.txt")) shouldBe 1902
    }

    @ParameterizedTest
    @CsvSource(
        "rgbrgbrgbr, 3",
        "?rv, 2",
        "o??v???y, 5",
        "??bg?v??, 4",
        "??b?????, 1",
        "???, 1",
    )
    fun `computes minimum length for simple sequence`(input: String, minimumLength: Int) {

        minimumLengthFor(input) shouldBe minimumLength
    }
}

val testInput =
    """
        rgbrgbrgbr
        ?rv
        o??v???y
        ??bg?v??
        ??b?????
        ???
    """.trimIndent().lines()
