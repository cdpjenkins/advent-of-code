package utils

import kotlin.math.abs

// This will work great until we need Longs instead and Kotlin generics aren't quite up to it...
data class Vector2D(val x: Int, val y: Int) {
    operator fun minus(that: Vector2D): Vector2D =
        Vector2D(
            this.x - that.x,
            this.y - that.y
        )

    operator fun plus(that: Vector2D): Vector2D =
        Vector2D(
            this.x + that.x,
            this.y + that.y
        )

    fun manhattanDistanceTo(that: Vector2D) = abs(x - that.x) + abs(y - that.y)

    companion object {
        val ZERO = Vector2D(0, 0)
        val UP = Vector2D(0, 1)
        val RIGHT = Vector2D(1, 0)
        val DOWN = Vector2D(0, -1)
        val LEFT = Vector2D(-1, 0)
    }
}
