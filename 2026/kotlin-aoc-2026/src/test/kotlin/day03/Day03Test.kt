package day03

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import utils.Vector2D
import utils.height
import utils.toGrid
import utils.width
import kotlin.math.min
import kotlin.test.Ignore

private fun part1CountSquares(input: List<String>): Int {
    val grid = input.toGrid()
    val width = grid.width()
    val height = grid.height()

    var numSquares = 0
    grid.keys.forEach { pos ->
        val (x, y) = pos
        for (size in 1..min(width-x-1, height-y-1)) {
            if (grid[pos] == '#' &&
                grid[Vector2D(x + size, y)] == '#' &&
                grid[Vector2D(x, y + size)] == '#' &&
                grid[Vector2D(x + size, y + size)] == '#') {
                    numSquares++
            }
        }
    }

    return numSquares
}


private fun part2(input: List<String>): Int {
    val numberOfSquaresFound = input
        .toGrid()
        .filter { it.value == '#' }
        .keys
        .sumOf { tree -> tree.findAllSquares(input.toGrid().filter { it.value == '#' }.keys) }

    // each square gets found four times (once per corner), so we just divide by four here
    return numberOfSquaresFound / 4
}

private fun Vector2D.findAllSquares(trees: Set<Vector2D>) = trees.count { isInASquareWith(it, trees) }

private fun Vector2D.isInASquareWith(that: Vector2D, trees: Set<Vector2D>): Boolean {
    if (that == this) return false

    val displacement = that - this
    val displacementRotated90Degrees = Vector2D(displacement.y, -displacement.x)

    val corner1 = this
    val corner2 = that
    val corner3 = this + displacement + displacementRotated90Degrees
    val corner4 = this + displacementRotated90Degrees

    return corner1 in trees && corner2 in trees && corner3 in trees && corner4 in trees
}

class Day03Test {

    @Test
    fun simpleMapContainsOneSquare() {
        part1CountSquares(
            grid(
                """
                            #...#
                            .....
                            .....
                            .....
                            #...#
                        """
            )
        ) shouldBe 1
    }

    @Test
    fun `completely filled in grid contains 30 squares`() {
        part1CountSquares(
            grid(
                """
                            #####
                            #####
                            #####
                            #####
                            #####
                        """
            )
        ) shouldBe 30

    }

    private fun grid(string: String): List<String> = string.trimIndent().lines()

    @Ignore
    @Test
    fun `part 1 with test input`() {
        part1CountSquares(testInput) shouldBe -1
    }

    @Test
    fun `part 1 with real input`() {
        part1CountSquares(readInputFileToList("day03.txt")) shouldBe 300
    }

    @Test
    fun `part 2 with test input`() {
        part2(
            grid(
                """
                            #.###
                            .##.#
                            ##.##
                            .#.#.
                            .##.#
                        """
            )
        ) shouldBe 5
    }

    @Test
    fun `part 2 with completely full grid`() {
        part2(
            grid(
                """
                            #######
                            #######
                            #######
                            #######
                            #######
                            #######
                            #######
                        """
            )
        ) shouldBe 196
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day03.txt")) shouldBe 1219
    }
}

val testInput =
    """
    """.trimIndent().lines()
