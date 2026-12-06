package day06

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test

private fun part1(input: List<String>): Int {
    val graph = parseGraph(input)
    val corners = graph.entries.toList().filter { it.value.size == 2 }.map { it.key }
    val distancesFromCorners = bfs(graph, corners)

    return distancesFromCorners.entries.sortedBy { it.value }.last().key
}

private fun part2(input: List<String>): String {

    val graph = parseGraph(input)
    val corners = graph.entries.toList().filter { it.value.size == 2 }.map { it.key }

    val nodesOnEdgeOfGridNotCorners = graph.filter { it.value.size == 3 }.map { it.key }
    val edgesOfGraphGraph =
        graph
            .filter { it.key in nodesOnEdgeOfGridNotCorners }
            .map { (node, edges) -> node to edges.filter { it in nodesOnEdgeOfGridNotCorners } }
            .toMap()

    val connectedComponents = edgesOfGraphGraph.connectedComponents()

//    println("distances from edges to node 1: ${connectedComponents.map { graph.distance(it, 1) }}")
//    println("distances from edges to node 2: ${connectedComponents.map { graph.distance(it, 2) }}")
//    println("distances from edges to node 3: ${connectedComponents.map { graph.distance(it, 3) }}")

//    printOutStuffAboutThwCorners(corners, graph)

    //    println("distance 1-2: ${distance(1, 2, graph)} ${abs(29-47) + abs(59-30)}")
    //    println("distance 1-3: ${distance(1, 3, graph)} ${abs(56-47) + abs(35-30)}")

    // corners (my input):
    //
    // 3  0
    //
    // 1  2
    //
    // scale factor == 1 (because manhatten distance betwewen two nodes is the same as distance in the graph
    //
    // connectedComponents[0] is x0 edge
    // connectedComponents[1] is y0 edge

    val x0 = 20
    val y0 = 26
//    val graphHeightWidth = 40
//
//    val distanceFromBottomLeft = graph.distance(corners[1], 2026)
//    val distanceFromTopLeft = graph.distance(corners[3], 2026)
//    val xCoord = (distanceFromBottomLeft + distanceFromTopLeft - graphHeightWidth) / 2 + x0
//
//    val distanceFromTopRight = graph.distance(corners[0], 2026)
//    val yCoord = (distanceFromTopLeft + distanceFromTopRight - graphHeightWidth) / 2 + y0

    val leftEdge = connectedComponents[0]
    val topEdge = connectedComponents[1]

    val xCoord = graph.distance(leftEdge, 2026) + x0
    val yCoord = graph.distance(topEdge, 2026) + y0

    return "${xCoord},${yCoord}"
}

private fun printDistancesFromTheCorners(
    corners: List<Int>,
    graph: Map<Int, List<Int>>
) {
    println("mah ${47 + 30}")
    println(corners.map { graph.distance(it, 1) })
    println("mah ${29 + 59}")
    println(corners.map { graph.distance(it, 2) })
    println("mah ${56 + 35}")
    println(corners.map { graph.distance(it, 3) })
    // right, so corner 3 is the top left

    println("waa ${100 - 47 + 30}")
    println(corners.map { graph.distance(it, 1) })
    println("waa ${100 - 29 + 59}")
    println(corners.map { graph.distance(it, 2) })
    println("waa ${100 - 56 + 35}")
    println(corners.map { graph.distance(it, 3) })
    // corner 0 is top right

    println("moo ${100 - 47 + 100 - 30}")
    println(corners.map { graph.distance(it, 1) })
    println("moo ${100 - 29 + 100 - 59}")
    println(corners.map { graph.distance(it, 2) })
    println("moo ${100 - 56 + 100 - 35}")
    println(corners.map { graph.distance(it, 3) })
    // corner 1 is bottom right

    println("foo ${47 + 100 - 30}")
    println(corners.map { graph.distance(it, 1) })
    println("foo ${29 + 100 - 59}")
    println(corners.map { graph.distance(it, 2) })
    println("foo ${56 + 100 - 35}")
    println(corners.map { graph.distance(it, 3) })
    // corner 2 is bottom left
}

fun Map<Int, List<Int>>.distance(it: Int, that: Int): Int {
    return bfs(this, listOf(it))[that]!!
}

fun Map<Int, List<Int>>.distance(it: Collection<Int>, that: Int): Int {
    val bfs = bfs(this, it)
    return bfs[that]!!
}

private fun Map<Int, List<Int>>.connectedComponents(): List<Set<Int>> {
    val allNodes = this.keys + this.values.flatten()

    val visited = HashSet<Int>()
    val components = mutableListOf<Set<Int>>()

    for (start in allNodes) {
        if (!visited.add(start)) continue   // already in some component

        val component = mutableSetOf<Int>()
        val queue = ArrayDeque<Int>().apply { add(start) }

        while (queue.isNotEmpty()) {
            val node = queue.removeFirst()
            component += node
            for (neighbour in this[node].orEmpty()) {
                if (visited.add(neighbour)) queue.addLast(neighbour)
            }
        }
        components += component
    }
    return components
}

private fun parseGraph(input: List<String>): Map<Int, List<Int>> = input.flatMap { line ->
    val (sourceStr, destsStr) = line.split("-")
    val source = sourceStr.toInt()

    val dests = destsStr.split(",").map { destStr -> destStr.toInt() }

    val sourceToDests = dests.map { dest -> source to dest }
    val destsToSource = dests.map { dest -> dest to source }

    sourceToDests + destsToSource
}.groupBy({ it.first }, { it.second })

private fun bfs(
    graph: Map<Int, List<Int>>,
    corners: Collection<Int>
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


class Day06Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 6
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day06.txt")) shouldBe 1196
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day06.txt")) shouldBe "46,40"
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
