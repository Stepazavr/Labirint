#include "shapeRenderer.h"
#include "PixelFont.h"
#include "Engine.h"
#include "gameData.h"
#include "print.h"

#include <algorithm>


// void ShapeRenderer::DrawRect(int x, int y, int width, int height, uint32_t color) {
//     for (int i = y; i < y + height; i++)
//         for (int j = x; j < x + width; j++)
//             if (i >= 0 && i < SCREEN_HEIGHT && j >= 0 && j < SCREEN_WIDTH)
//                 buffer[i][j] = color;
// }


void ShapeRenderer::DrawLine(const Vector2& from, const Vector2& to, uint32_t color) {
    double steps = std::max(abs(to.x - from.x), abs(to.y - from.y));
    if (steps == 0) {
        buffer[int(to.y)][int(to.x)] = color;
        return;
    }
    for (int i = 0; i <= steps; i++) {
        double t = i / steps;
        int x = int(from.x + (to.x - from.x) * t);
        int y = int(from.y + (to.y - from.y) * t);

        if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT)
            buffer[y][x] = color;
    }
}

void ShapeRenderer::DrawText(int x, int y, const std::string& text, uint32_t color, int scale) {
    const auto& font = Fonts::Standard5x7;
    for (char c : text) {
        if (font.characters.count(c)) {
            const auto& bitmap = font.characters.at(c);
            for (int i = 0; i < font.height; i++) {
                for (int j = 0; j < font.width; j++) {
                    if (bitmap[i * font.width + j]) {
                        // Scaling
                        for (int dy = 0; dy < scale; dy++) {
                            for (int dx = 0; dx < scale; dx++) {
                                int px = x + j * scale + dx;
                                int py = y + i * scale + dy;
                                if (px >= 0 && px < SCREEN_WIDTH && py >= 0 && py < SCREEN_HEIGHT) {
                                    buffer[py][px] = color;
                                }
                            }
                        }
                    }
                }
            }
        }
        x += (font.width + GameData::HUD_MARGIN_X) * scale;
    }
}


void ShapeRenderer::DrawVectors2(std::vector<Vector2> vec, uint32_t color) {
    for (const Vector2& p : vec) {
        if (p.x >= 0 && p.x < SCREEN_WIDTH && p.y >= 0 && p.y < SCREEN_HEIGHT) {
            buffer[p.y][p.x] = color;
        }
    }
}

void ShapeRenderer::DrawLabirint(Labirint& labirint) {
    int length = GameObjects::square->getLength();

    Vector2 topLeft = GameData::screenCenter - Vector2(labirint.size()) * (length / 2);

    for (const std::vector<Tile*>& row : labirint.getTiles()) {
        for (Tile* tile : row) {
            Vector2 tileCenter(topLeft + Vector2(tile->pos) * length + Vector2(length / 2, length / 2));
            std::string text = getTileText(*tile);
            if (GameObjects::drawPathMode) {
                text += intVectorToString(findPointerIndexes<Tile>(GameObjects::displayedPath, tile));
            }
            DrawTile(tile, tileCenter, text);
        }
    }
}

void ShapeRenderer::DrawTile(Tile* tile, Vector2 pos, const std::string& text) {
    if (tile->type == TileType::WALL) {
        DrawVectors2(GameObjects::square->getBlock(pos), Color::DARK_GRAY);
        return;
    }

    DrawVectors2(GameObjects::square->getContour(pos), Color::DARK_GRAY);

    if (text.empty()) {
        return;
    }

    int fitScale = std::min(
        (GameObjects::square->getLength() - 2) / (int(text.size()) * 6 - 1),
        (GameObjects::square->getLength() - 2) / 7);

    int scale = std::max(1, fitScale / 2);
    int textWidth = (int(text.size()) * 6 - 1) * scale;
    int textHeight = 7 * scale;

    DrawText(pos.x - textWidth / 2, pos.y - textHeight / 2, text, Color::DARK_GRAY, scale);
}



std::vector<Vector2> Square::getContour(Vector2 pos) const {
    std::vector<Vector2> contour;
    int first = -length / 2;
    int last = first + length - 1;
    for (int y = first; y <= last; y++) {
        for (int x = first; x <= last; x++) {
            if (x == first || x == last || y == first || y == last) {
                contour.push_back(Vector2(pos.x + x, pos.y + y));
            }
        }
    }
    return contour;
}

std::vector<Vector2> Square::getBlock(Vector2 pos) const {
    std::vector<Vector2> block;
    int first = -length / 2;
    int last = first + length - 1;
    for (int y = first; y <= last; y++) {
        for (int x = first; x <= last; x++) {
            block.push_back(Vector2(pos.x + x, pos.y + y));
        }
    }
    return block;
}
