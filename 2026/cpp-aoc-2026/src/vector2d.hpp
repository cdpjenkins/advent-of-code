#pragma once

struct Vector2D {
    int x;
    int y;

    friend constexpr Vector2D operator+(Vector2D a, Vector2D b) { return {a.x + b.x, a.y + b.y}; }
    friend constexpr Vector2D operator-(Vector2D a, Vector2D b) { return {a.x - b.x, a.y - b.y}; }
    friend constexpr bool operator==(Vector2D, Vector2D) = default;
};
