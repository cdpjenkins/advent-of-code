package day09

import utils.FileUtil.readInputFileToList
import io.kotest.matchers.shouldBe
import org.junit.jupiter.api.Test
import utils.Vector2D
import kotlin.test.Ignore

private fun part1(input: List<String>): Long {
    val mainboard = Mainboard.of(input)

    mainboard.fillInDamagedTraces()

    return mainboard.printTime()
}

private fun part2(input: List<String>): Int {


    return 123
}

val shapesForConnections = mapOf(
    setOf(Vector2D(0, 1), Vector2D(0, -1)) to '|',
    setOf(Vector2D(-1, 0), Vector2D(1, 0)) to '-',
    setOf(Vector2D(0, 1), Vector2D(1, 0)) to 'F',
    setOf(Vector2D(-1, 0), Vector2D(0, 1)) to '7',
    setOf(Vector2D(0, -1), Vector2D(1, 0)) to 'L',
    setOf(Vector2D(0, -1), Vector2D(-1, 0)) to 'J',
)

val connectionsForShapes =
    shapesForConnections.entries.associateBy({ it.value }) { it.key } +
            ('.' to emptySet()) +
            ('#' to emptySet())

class Mainboard(val grid: Array<CharArray>) {
    val height = grid.size
    val width = grid[0].size

    val squares =
        (0 until height).asSequence().flatMap { y ->
            (0 until width).asSequence().map { x ->
                Vector2D(x, y)
            }}




    fun toPrintableString(): String =
        grid.map { it.joinToString("") }
            .joinToString(separator = "\n")

    fun fillInDamagedTraces(): Mainboard {
        val edgeSquares =
            squares.filter { it.x == 0 || it.x == (width - 1) || it.y == 0 || it.y == (height - 1) }

        val squaresWithNeighbours = squares.filter { squareAt(it) != '.' && squareAt(it) != '#' }
            .flatMap { neighboursOf(it) }

        val inputQueue = ArrayDeque((edgeSquares + squaresWithNeighbours).toList())
        while (inputQueue.isNotEmpty()) {
            val candidate = inputQueue.removeFirst()

            if (squareAt(candidate) == '.') {
                val deduced = tryToDeduceTrace(candidate)

                if (deduced != '.') {
                    setSquare(candidate, deduced)
                    inputQueue.addAll(neighboursOf(candidate))
                }
            }
        }

        return this
    }

    private fun neighboursOf(d: Vector2D): List<Vector2D> = listOf(
        d + Vector2D(1, 0),
        d + Vector2D(-1, 0),
        d + Vector2D(0, 1),
        d + Vector2D(0, -1)
    ).filter(::inBounds)

    fun tryToDeduceTrace(pos: Vector2D): Char {
        val possibleNeighbours = possibleNeighboursOf(pos)

        if (possibleNeighbours.size == 2) {
            return shapesForConnections[possibleNeighbours.map { it - pos}.toSet() ] ?: throw IllegalStateException("urgh how did we get here???")
        }

        val mandatoryNeighbours = mandatoryNeighboursOf(pos)
        if (mandatoryNeighbours.size == 2) {
            return shapesForConnections[mandatoryNeighbours.map { it - pos}.toSet() ] ?: throw IllegalStateException("urgh this is even worse!!!")
        }

        return '.'
    }

    private fun mandatoryNeighboursOf(pos: Vector2D): Set<Vector2D> = possibleNeighboursOf(pos)
        .filter { squareAt(it).mustConnectTo(pos - it) }
        .toSet()

    private fun possibleNeighboursOf(pos: Vector2D): Set<Vector2D> {
        val neighbours = neighboursOf(pos)

        val possibleNeighbours = neighbours
            .filter { squareAt(it).canConnectTo(pos - it) }
            .toSet()
        return possibleNeighbours
    }

    private fun inBounds(d1: Vector2D): Boolean = d1.x in 0..<width && d1.y in 0..<height

    fun squareAt(pos: Vector2D) = grid[pos.y][pos.x]

    private fun setSquare(pos: Vector2D, deduced: Char) {
        grid[pos.y][pos.x] = deduced
    }

    fun printTime(): Long {
        val totalCost = squares.map { pos ->
            val thang = squareAt(pos)

            val basePrintTime = when (thang) {
                '|' -> 2
                '-' -> 3
                'F' -> 5
                '7' -> 7
                'L' -> 11
                'J' -> 13
                '.' -> 0
                '#' -> 0
                else -> throw IllegalStateException("unexpected character $thang")
            }

            val positionFactor: Long = 1L + pos.y + 1000*pos.x

            basePrintTime * positionFactor
        }.sum()

        return totalCost
    }

    fun deduce(): Mainboard? {
        val boardSton = fillInDamagedTraces()

        val squareToGuess = boardSton.squares.firstOrNull() { squareAt(it) == '.' }
        if (squareToGuess == null) {
            if (squares.none { squareAt(it) == '.' }) {
                return this
            } else {
                return null
            }
        }

        val possibleNeighboursOf = possibleNeighboursOf(squareToGuess).map { it - squareToGuess }
        val possibleShapes =
            shapesForConnections.filter { (connections, shape) -> possibleNeighboursOf.containsAll(connections) }
        if (possibleShapes.isEmpty()) {
            return null
        }

        for ((_, shape) in possibleShapes) {
            val attempt = boardSton.copy()
            attempt.setSquare(squareToGuess, shape)   // setSquare is private, but this is inside Mainboard so it's fine
            attempt.deduce()?.let { return it }
        }

        return null // TODO
    }

    fun copy(): Mainboard = Mainboard(Array(grid.size) { y -> grid[y].copyOf() })

    companion object {
        fun of(input: List<String>): Mainboard {
            val grid = input.withIndex().map { (y, line) ->
                line.toCharArray()
            }.toTypedArray()

            return Mainboard(grid)
        }
    }
}

private fun Char.canConnectTo(relativePosition: Vector2D) = this == '.' || this.mustConnectTo(relativePosition)
private fun Char.mustConnectTo(relativePosition: Vector2D) = relativePosition in connectionsForShapes[this]!!

class Day09Test {
    @Test
    fun `part 1 with simple grid`() {
        Mainboard.of(
            """
                F-7
                |#|
                L-J
            """.trimIndent().lines()
        ).printTime() shouldBe 50104
    }

    @Test
    fun `part 1 with more complex grid that needs filling in`() {
        Mainboard.of(
            """
                ..........
                .|.F..|...
                ..|....-..
                ...L.F-..J
                L...#...-.
                .....-...|
                ..7#L..|..
                |.........
                ..||..-.-.
                ..........
            """.trimIndent().lines()
        ).fillInDamagedTraces().printTime() shouldBe 1853455
    }

    @Test
    fun `part 1 with real input`() {
        part1(readInputFileToList("day09.txt")) shouldBe 7962637561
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
    fun `Mainboard can be parsed and then printed out again`() {
        val input = """
            ...#..
            ......
            F...F.
            L..7..
            ......
            ...#..
        """.trimIndent().lines()

        val mainboard = Mainboard.of(input)

        mainboard.toPrintableString() shouldBe """
            ...#..
            ......
            F...F.
            L..7..
            ......
            ...#..
        """.trimIndent()
    }

    @Test
    fun `can fill in damaged trace`() {
        val input = """
            ...#..
            ......
            F...F.
            L..7..
            ......
            ...#..
        """.trimIndent().lines()

        val mainboard = Mainboard.of(input)

        val filledInMainboard = mainboard.fillInDamagedTraces()

        filledInMainboard.toPrintableString() shouldBe """
                F-7#F7
                L.....
                F..JF.
                L..7..
                F.....
                L-J#LJ
            """.trimIndent()
    }

    @Test
    fun `fills in a square at the corner as F`() {
        val mainboard = Mainboard.of(testInput)

        mainboard.tryToDeduceTrace(Vector2D(2, 0)) shouldBe '7'
    }

    @Test
    fun `fills in a square a a 7`() {
        val mainboard = Mainboard.of(testInput)

        mainboard.tryToDeduceTrace(Vector2D(0, 0)) shouldBe 'F'
    }

    @Test
    fun `can deduce a - given connectors that it can connect to`() {
        val mainboard = Mainboard.of(
            """
                    F.7#..
                    ......
                    F...F.
                    L..7..
                    ......
                    ...#..
                """.trimIndent().lines()
        )

        mainboard.tryToDeduceTrace(Vector2D(1, 0)) shouldBe '-'
    }

    @Ignore
    @Test
    fun `can deduce final board for test input`() {
        Mainboard.of(testInput).deduce()?.toPrintableString() shouldBe """
            F-7#F7
            L7|FJ|
            FJLJFJ
            L7F7L7
            FJ|L7|
            L-J#LJ
        """.trimIndent()
    }
}

val testInput =
    """
        ...#..
        ......
        F...F.
        L..7..
        ......
        ...#..
    """.trimIndent().lines()
