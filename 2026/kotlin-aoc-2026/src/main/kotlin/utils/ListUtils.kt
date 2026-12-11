package utils

object ListUtils {
    fun List<String>.splitByBlankLines(): List<List<String>> =
        if (isEmpty()) {
            listOf()
        } else {
            val restInput = dropWhile { !it.isEmpty() }.drop(1)
            listOf(takeWhile { !it.isEmpty() }) + restInput.splitByBlankLines()
        }

    fun parseSpaceSeparatedNumberList(it: String): List<Long> = it.split(" ").map { it.toLong() }

    fun String.toIntList(separator: String = ","): List<Int> = this.split(separator).map { it.toInt() }
}