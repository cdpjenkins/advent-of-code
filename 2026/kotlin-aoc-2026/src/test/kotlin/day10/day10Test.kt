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
import kotlin.test.Ignore

private fun part1(input: List<String>): Long {

    val regionsInput = input.splitByBlankLines()

    val productOfMoveLengths = regionsInput.map { region ->
        val grid = region.toGrid()

        val sum = movesForRegion(grid)

        sum
    }.fold(1L) { acc, x -> acc * x }

    return productOfMoveLengths
}

private fun part2(input: List<String>): Int {
    return 123
}

private fun movesForRegion(grid: Map<Vector2D, Char>): Int {
    val poses = grid
        .filter { (pos, ch) -> ch == '@' }
        .map { (pos, ch) -> pos }

    val robots = poses.map { pos -> Robot.of(pos) }

    val robotsSeq = generateSequence(robots) { robots ->
        robots.map { it.move(grid) }
    }

    val stons = robotsSeq.take(28).toList()

    println("stons")
    stons[5].forEach { println(it) }

    val first = robotsSeq.dropWhile { robots -> !robots.all { it.atShelter } }.first()

    println("robots:")
    first.forEach { println(it) }


    val lengths = first.map { it.pathLength }
    println("lengths: $lengths")

    val sum = lengths.sum()
    println("sum: $sum")
    return sum
}


class Day10Test {

    @Test
    fun `part 1 with test input`() {
        part1(testInput) shouldBe 48384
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

        val grid = input.toGrid()

        val sum = movesForRegion(grid)




        sum shouldBe 28
    }
}

data class Robot(
    val poses: Set<Vector2D>,
    val visited: Set<Vector2D>,
    val pathLength: Int,
    val atShelter: Boolean
) {

    fun move(grid: Map<Vector2D, Char>): Robot {
        if (atShelter) {
            return this
        }
        val nextPoses = poses.flatMap { pos ->
            setOf(
                pos + UP,
                pos + DOWN,
                pos + LEFT,
                pos + RIGHT
            ).filter { pos: Vector2D -> pos in grid && grid[pos] != '#' }
        }.toSet()

        val nextVisited = visited + nextPoses
        val nextPathLangth = pathLength + 1

        val finalPos = nextPoses.firstOrNull { grid[it] == 'S' }
        if (finalPos != null) {
            return Robot(setOf(finalPos), nextVisited, nextPathLangth, true)
        } else {
            return Robot(nextPoses, nextVisited, nextPathLangth, false)
        }

    }

    companion object {
        fun of(pos: Vector2D): Robot {
            val poses = setOf(pos)
            val visited = setOf(pos)

            return Robot(poses, visited, 0, false)
        }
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
