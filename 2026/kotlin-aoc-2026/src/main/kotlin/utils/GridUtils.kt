package utils


fun List<String>.toGrid() =
    flatMapIndexed { y: Int, line: String ->
        line.mapIndexed { x, c ->
            Vector2D(x, y) to c
        }
    }.toMap()

fun Map<Vector2D, Char>.width(): Int = this.keys.maxOf { it.x } + 1
fun Map<Vector2D, Char>.height(): Int = this.keys.maxOf { it.y } + 1
