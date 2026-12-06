package day06

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import kotlin.test.Ignore

private fun part1(input: List<String>): Int {

    val allEdges = input.flatMap { line ->
        val (sourceStr, destsStr) = line.split("-")
        val source = sourceStr.toInt()

        val dests = destsStr.split(",").map { destStr -> destStr.toInt() }

        val sourceToDests = dests.map { dest -> source to dest }
        val destsToSource = dests.map { dest -> dest to source }

        sourceToDests + destsToSource
    }.groupBy({it.first}, {it.second})

    val entriesList = allEdges.entries.toList().sortedBy { it.key }

    entriesList.forEach { println(it) }

    val corners = entriesList.filter { it.value.size == 2 }.map { it.key }

    println("corners: $corners")

    val distancesFromCorners = bfs(allEdges, corners)

    distancesFromCorners.entries.sortedBy { it.value }.forEach { println(it) }

    return distancesFromCorners.entries.sortedBy { it.value }.last().key
}

private fun bfs(
    graph: Map<Int, List<Int>>,
    corners: List<Int>
): Map<Int, Int> {
    val distances = graph.map { it.key }.map { it to -1 }.toMap().toMutableMap()
    corners.forEach { distances[it] = 0 }

    val queue = ArrayDeque<Int>()
    queue.addAll(corners)

    while (queue.isNotEmpty()) {
        val u = queue.removeFirst()
        for (v in graph[u].orEmpty()) {
            if (distances[v] == -1) {
                distances[v] = distances.getValue(u) + 1
                queue.addLast(v)
            }
        }
    }

    return distances
}

private fun part2(input: List<String>): Int {
    return 123
}

class Day06Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 6
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day06.txt")) shouldBe -1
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
        7-8
        6-9,8
        1-4,6
        5-7,6,2
        9-2,4
        3-1
        8-3
    """.trimIndent().lines()
