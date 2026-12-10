#include "validation.h"


bool validation::validateWallBorder(const std::vector<std::vector<Tile>>& tilesData, Point start, Point end) {
    if (!hasRectangularDimensions<Tile>(tilesData)) {
        return false;
    }

    int height = tilesData.size();
    int width = tilesData.front().size();
    for (int y = 0; y < height; y++) { // x = 0 and x = width - 1
        if ((tilesData[y][0].type != TileType::WALL &&
             !(start.x == 0 && start.y == y) &&
             !(end.x == 0 && end.y == y)) ||
            (tilesData[y][width - 1].type != TileType::WALL &&
             !(start.x == width - 1 && start.y == y) &&
             !(end.x == width - 1 && end.y == y))) {
            return false;
        }
    }
    for (int x = 0; x < width; x++) { // y = 0 and y = height - 1
        if ((tilesData[0][x].type != TileType::WALL &&
             !(start.x == x && start.y == 0) &&
             !(end.x == x && end.y == 0)) ||
            (tilesData[height - 1][x].type != TileType::WALL &&
             !(start.x == x && start.y == height - 1) &&
             !(end.x == x && end.y == height - 1))) {
            return false;
        }
    }

    return true;
}
