#pragma once

#include "Point.h"

#include <cmath>


struct Vector2 {
    int x;
    int y;

    Vector2(int argX, int argY) : x(argX), y(argY) {}
    Vector2(Point p) : x(p.x), y(p.y) {}

    Vector2 zero() { return Vector2(0, 0); }

    Vector2 operator+(const Vector2& a) const {
        return Vector2(x + a.x, y + a.y);
    }
    Vector2 operator-(const Vector2& a) const {
        return Vector2(x - a.x, y - a.y);
    }
    Vector2 operator*(int scalar) const {
        return Vector2(x * scalar, y * scalar);
    }


    float length() const {
        return sqrt(x * x + y * y);
    }
};
