package day10

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import utils.ListUtils.splitByBlankLines
import utils.Vector2D
import utils.Vector2D.Companion.DOWN
import utils.Vector2D.Companion.LEFT
import utils.Vector2D.Companion.RIGHT
import utils.Vector2D.Companion.UP
import utils.toGrid
import java.util.PriorityQueue

private fun part1(input: List<String>): Long {
    return input
        .splitByBlankLines()
        .map { it.toGrid() }
        .map { it.totalMovesToGetRobotsToShelterIndependently() }
        .fold(1L) { acc, x -> acc * x }
}

private fun part2(input: List<String>): Long =
    input
        .splitByBlankLines()
        .map { it.toGrid() }
        .map { it.totalMovesToGetAllRobotsToShelterTogether() }
        .fold(1L) { acc, x -> acc * x }

private fun Map<Vector2D, Char>.totalMovesToGetAllRobotsToShelterTogether(): Int {
    val robotPoses = filter { (_, ch) -> ch == '@' }
        .map { (pos, _) -> pos }
    val shelterPoses = filter { (_, ch) -> ch == 'S' }
        .map { (pos, _) -> pos }

    val distancesFromNearestShelter = computeDistancesByBfs(shelterPoses)

    val initialSet =
        robotPoses
            .zip(shelterPoses)
            .map { (robotPos, shelterPos) ->
        AStarRobot(robotPos, shelterPos)
    }

    return aStar(initialSet, this, distancesFromNearestShelter)
}

private fun aStar(
    initialRobots: List<AStarRobot>,
    grid: Map<Vector2D, Char>,
    distancesFromNearestShelter: Map<Vector2D, Int>
): Int {
    val initialNode = AStarNode(initialRobots)

    val openSet = PriorityQueue<Pair<AStarNode, Int>>(compareBy { it.second })
    openSet.add(initialNode to initialNode.heuristic(distancesFromNearestShelter))

    val gScore = mutableMapOf<AStarNode, Int>().withDefault { Int.MAX_VALUE }
    gScore[initialNode] = 0

    while (openSet.isNotEmpty()) {
        val (current, f) = openSet.poll()
        val g = gScore.getValue(current)

        if (f > g + current.heuristic(distancesFromNearestShelter)) continue

        if (current.isGoal()) {
            return g
        }

        current.neighbours(grid).forEach { neighbour ->
            val tentativeGScore = g + 1
            if (tentativeGScore < gScore.getValue(neighbour)) {
                gScore[neighbour] = tentativeGScore
                openSet.add(neighbour to tentativeGScore + neighbour.heuristic(distancesFromNearestShelter))
            }
        }
    }

    throw IllegalStateException("No solution found!!!1")
}


data class AStarNode(val robots: List<AStarRobot>) {
    fun heuristic(distancesFromNearestShelter: Map<Vector2D, Int>) =
        robots.maxOf { robot -> robot.heuristic(distancesFromNearestShelter) }

    fun isGoal() = robots.all { it.pos == it.destination }

    fun neighbours(grid: Map<Vector2D, Char>): List<AStarNode> {
        return listOf(UP, DOWN, LEFT, RIGHT)
            .map { step -> AStarNode(robots.map { robot -> robot.move(step, grid) }) }
    }
}

data class AStarRobot(
    val pos: Vector2D,
    val destination: Vector2D
) {
    fun heuristic(distancesFromNearestShelter: Map<Vector2D, Int>) =
        distancesFromNearestShelter.getValue(pos)

    fun move(step: Vector2D, grid: Map<Vector2D, Char>): AStarRobot {
        val newPost = pos + step
        return if (grid[newPost] == '#') this else this.copy(pos = newPost)
    }
}

private fun Map<Vector2D, Char>.computeDistancesByBfs(startPoses: Collection<Vector2D>): Map<Vector2D, Int> {
    val distances = startPoses.associateWith { 0 }.toMutableMap()
    val queue = ArrayDeque(startPoses)

    while (queue.isNotEmpty()) {
        val p = queue.removeFirst()
        listOf(UP, DOWN, LEFT, RIGHT).map { p + it }
            .filter { it in this && this[it] != '#' && it !in distances }
            .forEach {
                distances[it] = distances.getValue(p) + 1
                queue.addLast(it)
            }
    }
    return distances
}

data class Robot(
    val poses: Set<Vector2D>,
    val visited: Set<Vector2D>,
    val pathLength: Int,
    val atShelter: Boolean,
    val destination: Vector2D,
) {
    companion object {
        fun of(pos: Vector2D, destination: Vector2D): Robot {
            val poses = setOf(pos)
            val visited = setOf(pos)

            return Robot(poses, visited, 0, false, destination)
        }
    }
}

private fun Map<Vector2D, Char>.totalMovesToGetRobotsToShelterIndependently(): Int {
    val robotPoses = filter { (_, ch) -> ch == '@' }
        .map { (pos, _) -> pos }
    val shelterPoses = filter { (_, ch) -> ch == 'S' }
        .map { (pos, _) -> pos }

    val lengths = computeDistancesByBfs(robotPoses)
        .filter { (pos, _) -> pos in shelterPoses }
        .values

    return lengths.sum()
}

class Day10Test {
    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 48384
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day10.txt")) shouldBe 31054233600
    }

    @Test
    fun `part 2 with test input`() {
        part2(testInput) shouldBe 21 * 16 * 34
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day10.txt")) shouldBe 783045120
    }

    @Test
    fun `counts min steps to move all robots to a shelter`() {
        val input = """
            ###################
            #@#...#@....#@....#
            #.#.#.#.###.#.#####
            #...#.#.#.#.#.#...#
            #.#####.#.#.#.#.#.#
            #....S#...#S#...#S#
            ###################
        """.trimIndent().lines()

        input.toGrid().totalMovesToGetRobotsToShelterIndependently() shouldBe 28
    }

    @Test
    fun `counts min steps for all robots moving together to reach shelter for simple input`() {
        val input = """
            ###################
            #@#...#@....#@....#
            #.#.#.#.###.#.#####
            #...#.#.#.#.#.#...#
            #.#####.#.#.#.#.#.#
            #....S#...#S#...#S#
            ###################
        """.trimIndent().lines().toGrid()

        input.totalMovesToGetAllRobotsToShelterTogether() shouldBe 21
    }
}


val testInput =
    """
        ###################
        #@#...#@....#@....#
        #.#.#.#.###.#.#####
        #...#.#.#.#.#.#...#
        #.#####.#.#.#.#.#.#
        #....S#...#S#...#S#
        ###################

        #########################
        #@..#.#@....#@..#.#@....#
        #.###.#.#####.#.#.#####.#
        #.....#.#...#.#.#.#.#...#
        #####.#.#.###.###.#.#.###
        #....S#....S#....S#....S#
        #########################

        #########################
        #@..#...#@....#.#@......#
        #.#.#.#.#.#####.#.#.#####
        #.#...#.#.#.....#.#.....#
        #.#######.#.###.#.#####.#
        #...#...#.#...#.#.#...#.#
        #.#.#.###.###.#.#.###.#.#
        #.#....S#.....#S#...#..S#
        #########################
    """.trimIndent().lines()
