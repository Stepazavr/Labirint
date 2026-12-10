#pragma once

struct Point {
    int x;
    int y;

    Point(int argX = -1, int argY = -1) : x(argX), y(argY) {}

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};
