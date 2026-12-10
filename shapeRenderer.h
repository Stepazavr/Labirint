#pragma once

#include "vector2.h"
#include "labirint.h"

#include <string>
#include <cstdint>

namespace ShapeRenderer {

    void DrawLine(const Vector2& from, const Vector2& to, uint32_t color);
    void DrawText(int x, int y, const std::string& text, uint32_t color, int scale = 1);

    void DrawVectors2(std::vector<Vector2> vec, uint32_t color);

    void DrawLabirint(Labirint& labirint);
    void DrawTile(Tile* tile, Vector2 pos, const std::string& text);

};


class Square {
public:
    Square(int argLength) : length(argLength) {}

    std::vector<Vector2> getContour(Vector2 argPos) const;
    std::vector<Vector2> getBlock(Vector2 argPos) const;
    
    int getLength() const { return length; }

private:
    int length;
};
