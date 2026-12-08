package day08

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import utils.RegexUtils.parseUsingRegex
import kotlin.math.max
import kotlin.math.sqrt

private fun part1(input: List<String>): String {
    val (seed, passwordStart, passwordLength) = input.parse()

    val seedSeq = generateSequence(Pair(1, seed)) { (n, thisSeed) ->
        val extended = extend(n, thisSeed)
        Pair(n + 1, extended)
    }.map { it.second }

    val ston = seedSeq.first { it.length >= passwordStart + passwordLength }

    return ston.substring(passwordStart - 1, passwordStart + passwordLength - 1)
}

private fun part2(input: List<String>): String {
    val (seed, passwordStart, passwordLength) = input.parse()
    val actualPasswordStart = 100000000000000 + passwordStart

    val result = ( (actualPasswordStart)..<(actualPasswordStart + passwordLength))
        .map { i -> charAt(seed, i) }
        .joinToString("")

    return result
}

tailrec fun charAt(seed: String, i: Long): Char {
    // length grows as triangular numbers
    // length at time n l == seed length + n(n+1)/2

    // forget about the seed length for a minute
    // n(n+1)/2 = l
    // n^2 + n = 2l
    // 4n^2 + 4n + 1 = 8l + 1
    // (2n + 1)^2 = 8l + 1
    // 2n + 1 = sqrt(8l + 1)
    // 2n = sqrt(8l + 1) - 1
    // n = (sqrt(8l + 1) - 1) / 2

    val seedLen = seed.length.toLong()
    if (i <= seedLen) {
        return seed[(i - 1).toInt()]
    }
    val l = i - seedLen
    var n = max(1L, (sqrtOfLong(8 * l) - 1) / 2)
    while (seedLen + n * (n + 1) / 2 < i) {
        n++
    }
    val k = i - (seedLen + (n - 1) * n / 2)
    return charAt(seed, 2 * n - k)
}

fun sqrtOfLong(x: Long): Long = sqrt(x.toDouble()).toLong()

private fun extend(n: Int, seed: String): String {
    val reversed = seed.substring(n-1, n+n-1).reversed()

    return seed + reversed
}


class Day08Test {

    @Test
    fun `extends the seed according to the rules`() {
        val (seed, _, _) = testInput.parse()

        val seedSeq = generateSequence(Pair(1, seed)) { (n, thisSeed) ->
            val extended = extend(n, thisSeed)
            Pair(n + 1, extended)
        }

        seedSeq.take(12).map { (_, s) -> s}.toList() shouldBe listOf(
            "abcde",
            "abcdea",
            "abcdeacb",
            "abcdeacbedc",
            "abcdeacbedccaed",
            "abcdeacbedccaedebcae",
            "abcdeacbedccaedebcaecdebca",
            "abcdeacbedccaedebcaecdebcaaccdebc",
            "abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb",
            "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde",
            "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd",
            "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc"
        )
    }

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe "dceacbed"
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day08.txt")) shouldBe "gsqcjhtqgsjhtnct"
    }

    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe "edebcaac"
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day08.txt")) shouldBe "jcqtnsjhtncgsjhq"
    }
}

private fun List<String>.parse(): Triple<String, Int, Int> {
    val (seed) = this[0].parseUsingRegex("^Seed: ([a-z]+)$")
    val (passwordStartString) = this[1].parseUsingRegex("""^Password start: (\d+)$""")
    val (passwordLengthString) = this[2].parseUsingRegex("""^Password length: (\d+)$""")

    return Triple(seed, passwordStartString.toInt(), passwordLengthString.toInt())
}

val testInput =
    """
        Seed: abcde
        Password start: 60
        Password length: 8
    """.trimIndent().lines()
