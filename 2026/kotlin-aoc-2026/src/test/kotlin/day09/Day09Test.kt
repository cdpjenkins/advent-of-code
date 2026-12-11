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

private fun part2(input: List<String>): Long? {

    val filledInBoard = LoopSolver(Mainboard.of(input)).solve()

    return filledInBoard?.printTime()
}

/**
 * Solves the board by deciding, for every pair of adjacent squares, whether the loop
 * passes between them. Each square that isn't '#' must have exactly two connections, and
 * no path may close into a loop until it covers every square.
 *
 * Cells are indexed y * width + x. Each cell owns two edges: 2 * cell joins it to the
 * cell to its right, and 2 * cell + 1 joins it to the cell below.
 */
class LoopSolver private constructor(
    private val width: Int,
    private val height: Int,
    private val blocked: BooleanArray,
    private val totalCells: Int,
    // UNKNOWN, YES or NO for each edge
    private val edges: ByteArray,
    // For a path's end cell: the cell at its other end (itself for a lone cell)
    private val otherEnd: IntArray,
    // For a path's end cell: how many cells the path covers
    private val pathSize: IntArray,
) {
    constructor(board: Mainboard) : this(
        width = board.width,
        height = board.height,
        blocked = BooleanArray(board.width * board.height) { board.grid[it / board.width][it % board.width] == '#' },
        totalCells = board.grid.sumOf { row -> row.count { it != '#' } },
        edges = ByteArray(2 * board.width * board.height),
        otherEnd = IntArray(board.width * board.height) { it },
        pathSize = IntArray(board.width * board.height) { 1 },
    ) {
        initialGrid = board.grid
    }

    private var initialGrid: Array<CharArray>? = null
    private val queue = ArrayDeque<Int>()

    private object Contradiction : RuntimeException() {
        override fun fillInStackTrace(): Throwable = this
    }

    fun solve(): Mainboard? {
        try {
            applyKnownShapes()
            propagate()
        } catch (_: Contradiction) {
            return null
        }
        return search()?.toMainboard()
    }

    private fun applyKnownShapes() {
        val grid = initialGrid!!
        for (cell in 0 until width * height) {
            val x = cell % width
            val y = cell / width
            val shape = grid[y][x]
            for ((direction, edge) in edgesOf(cell)) {
                when {
                    shape == '#' || blocked[neighbour(cell, direction)] -> setEdge(edge, NO)
                    shape == '.' -> {}
                    direction in connectionsForShapes.getValue(shape) -> setEdge(edge, YES)
                    else -> setEdge(edge, NO)
                }
            }
            if (shape != '.' && shape != '#' &&
                connectionsForShapes.getValue(shape).any { !inBounds(x + it.x, y + it.y) }
            ) throw Contradiction
        }
        for (cell in 0 until width * height) queue.addLast(cell)
    }

    /** Depth-first search over the remaining undecided edges, propagating after each guess. */
    private fun search(): LoopSolver? {
        val edge = chooseEdge() ?: return this

        for (value in listOf(YES, NO)) {
            val attempt = copy()
            try {
                attempt.setEdge(edge, value)
                attempt.propagate()
            } catch (_: Contradiction) {
                continue
            }
            attempt.search()?.let { return it }
        }
        return null
    }

    /** An undecided edge at the most constrained cell: prefer path ends with fewest choices. */
    private fun chooseEdge(): Int? {
        var best: Int? = null
        var bestScore = Int.MAX_VALUE
        for (cell in 0 until width * height) {
            if (blocked[cell]) continue
            val unknown = edgesOf(cell).filter { edges[it.second] == UNKNOWN }
            if (unknown.isEmpty()) continue
            val score = unknown.size * 3 - countEdges(cell, YES)
            if (score < bestScore) {
                bestScore = score
                best = unknown.first().second
            }
        }
        return best
    }

    private fun propagate() {
        while (queue.isNotEmpty()) {
            val cell = queue.removeFirst()
            if (blocked[cell]) continue

            val yes = countEdges(cell, YES)
            val unknown = countEdges(cell, UNKNOWN)
            when {
                yes > 2 || yes + unknown < 2 -> throw Contradiction
                unknown == 0 -> {}
                yes == 2 -> edgesOf(cell).forEach { (_, e) -> if (edges[e] == UNKNOWN) setEdge(e, NO) }
                yes + unknown == 2 -> edgesOf(cell).forEach { (_, e) -> if (edges[e] == UNKNOWN) setEdge(e, YES) }
            }
        }
    }

    private fun setEdge(edge: Int, value: Byte) {
        val current = edges[edge]
        if (current == value) return
        if (current != UNKNOWN) throw Contradiction

        val a = edge / 2
        val b = if (edge % 2 == 0) a + 1 else a + width

        if (value == YES) {
            if (countEdges(a, YES) >= 2 || countEdges(b, YES) >= 2) throw Contradiction
            edges[edge] = YES
            joinPaths(a, b)
        } else {
            edges[edge] = NO
        }
        queue.addLast(a)
        queue.addLast(b)
    }

    private fun joinPaths(a: Int, b: Int) {
        val endA = otherEnd[a]
        val endB = otherEnd[b]

        if (endA == b) {
            // This edge closes a loop, which is only allowed once it covers every cell
            if (pathSize[a] != totalCells) throw Contradiction
            return
        }

        val size = pathSize[a] + pathSize[b]
        otherEnd[endA] = endB
        otherEnd[endB] = endA
        pathSize[endA] = size
        pathSize[endB] = size

        // The new path's ends must not be joined directly unless that completes the full loop
        if (size < totalCells) {
            val closing = edgeBetween(endA, endB)
            if (closing != null && edges[closing] == UNKNOWN) setEdge(closing, NO)
        }
    }

    private fun countEdges(cell: Int, value: Byte): Int = edgesOf(cell).count { edges[it.second] == value }

    /** Pairs of (direction to neighbour, edge index) for each in-bounds neighbour of [cell]. */
    private fun edgesOf(cell: Int): List<Pair<Vector2D, Int>> {
        val x = cell % width
        val y = cell / width
        return buildList(4) {
            if (x < width - 1) add(RIGHT to 2 * cell)
            if (x > 0) add(LEFT to 2 * (cell - 1))
            if (y < height - 1) add(DOWN to 2 * cell + 1)
            if (y > 0) add(UP to 2 * (cell - width) + 1)
        }
    }

    private fun edgeBetween(p: Int, q: Int): Int? = when {
        q == p + 1 && p % width != width - 1 -> 2 * p
        p == q + 1 && q % width != width - 1 -> 2 * q
        q == p + width -> 2 * p + 1
        p == q + width -> 2 * q + 1
        else -> null
    }

    private fun neighbour(cell: Int, direction: Vector2D) = cell + direction.x + direction.y * width

    private fun inBounds(x: Int, y: Int) = x in 0..<width && y in 0..<height

    private fun copy() = LoopSolver(
        width, height, blocked, totalCells, edges.copyOf(), otherEnd.copyOf(), pathSize.copyOf()
    )

    private fun toMainboard(): Mainboard {
        val grid = Array(height) { y ->
            CharArray(width) { x ->
                val cell = y * width + x
                if (blocked[cell]) '#'
                else {
                    val connections = edgesOf(cell).filter { edges[it.second] == YES }.map { it.first }.toSet()
                    shapesForConnections[connections] ?: '.'
                }
            }
        }
        return Mainboard(grid)
    }

    companion object {
        private const val UNKNOWN: Byte = 0
        private const val YES: Byte = 1
        private const val NO: Byte = 2

        private val RIGHT = Vector2D(1, 0)
        private val LEFT = Vector2D(-1, 0)
        private val DOWN = Vector2D(0, 1)
        private val UP = Vector2D(0, -1)
    }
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

        val squaresWithNeighbours = squares.filter { squareAt(it) != '.' }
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

        // A previous guess has made this board impossible, so backtrack straight away
        if (boardSton.hasContradiction()) {
            return null
        }

        val squareToGuess = boardSton.squares.firstOrNull() { boardSton.squareAt(it) == '.' }
        if (squareToGuess == null) {
            return if (boardSton.isSingleLoop()) boardSton else null
        }

        val possibleNeighboursOf = boardSton.possibleNeighboursOf(squareToGuess).map { it - squareToGuess }
        val mandatoryNeighboursOf = boardSton.mandatoryNeighboursOf(squareToGuess).map { it - squareToGuess }
        // A shape may only point at neighbours that can connect back, and must point at
        // every neighbour that already points at this square
        val possibleShapes =
            shapesForConnections.filter { (connections, shape) ->
                possibleNeighboursOf.containsAll(connections) && connections.containsAll(mandatoryNeighboursOf)
            }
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

    /**
     * True if some empty square can no longer be filled: either fewer than 2 neighbours
     * could connect to it (no shape fits), or more than 2 neighbours already point at it.
     */
    fun hasContradiction(): Boolean =
        squares.any { pos ->
            squareAt(pos) == '.' &&
                (possibleNeighboursOf(pos).size < 2 || mandatoryNeighboursOf(pos).size > 2)
        }

    fun isSingleLoop(): Boolean {
        val pieces = squares.filter { squareAt(it) != '#' }.toList()
        if (pieces.isEmpty()) return false

        val allConnectionsMatch = pieces.all { pos ->
            connectionsOf(pos).all { direction ->
                val neighbour = pos + direction
                inBounds(neighbour) && squareAt(neighbour).mustConnectTo(Vector2D(0, 0) - direction)
            }
        }
        if (!allConnectionsMatch) return false

        val visited = mutableSetOf<Vector2D>()
        val toVisit = ArrayDeque(listOf(pieces.first()))
        while (toVisit.isNotEmpty()) {
            val pos = toVisit.removeFirst()
            if (visited.add(pos)) {
                toVisit.addAll(connectionsOf(pos).map { pos + it })
            }
        }

        return visited.size == pieces.size
    }

    private fun connectionsOf(pos: Vector2D): Set<Vector2D> =
        connectionsForShapes[squareAt(pos)] ?: throw IllegalStateException("unexpected character ${squareAt(pos)}")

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

    @Test
    fun `part 2 with test input`() {
        part2(largerTestInput) shouldBe 2663193
    }

    @Test
    fun `part 2 with real input`() {
        part2(readInputFileToList("day09.txt")) shouldBe 8722479491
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

val largerTestInput =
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