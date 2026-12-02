package day02

import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import org.junit.jupiter.params.ParameterizedTest
import org.junit.jupiter.params.provider.CsvSource
import utils.FileUtil.readInputFileToString
import kotlin.test.Ignore

private fun part1(input: String): Int {
    var pos = 0
    input.forEach {
        pos += step(pos, it)
    }

    return pos
}

private fun part2(input: String): Int {
    var lettersRemaining = input.groupingBy { it }.eachCount().toMutableMap()

    var pos = 0
    input.forEach {
        val ston = lettersRemaining.filter { (ch, num) -> num > 0 }

        val letterToChoose = ston.keys.maxBy { step(pos, it) }

        pos += step(pos, letterToChoose)
        lettersRemaining[letterToChoose] = lettersRemaining[letterToChoose]!! - 1
    }

    return pos
}

val colours = hashMapOf(
    'r' to 0,
    'o' to 1,
    'y' to 2,
    'g' to 3,
    'b' to 4,
    'v' to 5
)

private fun step(pos: Int, ch: Char): Int {
    val y = colours[ch]!!

    val move = (y - pos).mod(6)

    if (move == 0)
        return 6
    else
        return move
}

class Day02Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 16
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToString("day02.txt")) shouldBe 3880
    }

    @ParameterizedTest
    @CsvSource(
        "rybryb, 32",
        "vrvbvg, 33",
        "groovyyoyo, 55",
        "roygbvroygbvroygbv, 103",
    )
    fun `part 2 with test input`(input: String, expected: Int) {
        part2(input) shouldBe expected
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToString("day02.txt")) shouldBe -1
    }

    @ParameterizedTest
    @CsvSource(
        "0,r,6",
        "0,o,1",
        "0,y,2",
        "0,g,3",
        "0,b,4",
        "0,v,5",
        "1,r,5",
        "1,b,3",
        "4,b,6",
        "10,v,1",
        "11,b,5"
    )
    fun ston(pos: Int, ch: Char, expectedNewPos: Int) {
        step(pos, ch) shouldBe expectedNewPos
    }
}

val testInput = "obbvb"
