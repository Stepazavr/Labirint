#include "print.h"


char getChar(const Tile& tile) {
    char symbol = ' ';
    switch (tile.type) {
        case TileType::EMPTY:
            symbol = '.';
            break;
        case TileType::WALL:
            symbol = '#';
            break;
        case TileType::HALL:
            symbol = 'H';
            break;
    }
    switch (tile.objectType) {
        case TileObjectType::DOOR:
            symbol = 'D';
            break;
        case TileObjectType::KEY:
            symbol = 'K';
            break;
        default:
            break;
    }
    return symbol;
}

std::string getTileText(const Tile& tile) {
    std::string text = "";

    switch (tile.objectType) {
        case TileObjectType::DOOR:
            text += "D";
            break;
        case TileObjectType::KEY:
            text += "K";
            break;
        default:
            break;
    }

    switch (tile.holderType) {
        case TileHolderType::PLAYER:
            text += "P";
            break;
        case TileHolderType::AI:
            text += "M";
            break;
        default:
            break;
    }
    return text;
}

void consolePrint::print(const Labirint& labirint) {
    std::vector<std::vector<char>> labirintPrint = buildNullMatrix('.', labirint.size());
    for (const auto& row : labirint.getTiles()) {
        for (const Tile* tile : row) {
            labirintPrint[tile->pos.y][tile->pos.x] = getChar(*tile);
        }
    }
    labirintPrint[labirint.getLabirintData().start.y][labirint.getLabirintData().start.x] = 'S';
    labirintPrint[labirint.getLabirintData().end.y][labirint.getLabirintData().end.x] = 'E';
    printMatrix(labirintPrint);
}

void consolePrint::printPathInfo(const PathInfo& pathInfo) {
    const std::vector<Tile*>& path = pathInfo.tilePath;

    if (path.size() == 0) { 
        std::cout << "Path was not found!" << std::endl; 
        return; 
    }

    if (pathInfo.hasSelfIntersection) {
        std::cout << "Path has self-intersection!" << std::endl;
    }
    else {
        std::cout << "Path has not self-intersection!" << std::endl;
    }
    if (pathInfo.allLocationsVisited) {
        std::cout << "All locations visited!" << std::endl;
    }
    else {
        std::cout << "Not all locations visited!" << std::endl;
    }
}


void consolePrint::printPathMatrix(const Labirint& labirint, const PathInfo& pathInfo) {
    std::vector<std::vector<int>> pathMatrix = buildNullMatrix(8, labirint.size());
    const std::vector<Tile*>& path = pathInfo.tilePath;

    if (path.size() == 0) { 
        std::cout << "Path was not found!" << std::endl; 
        return; 
    }

    for (int d = 0; d < path.size(); ++d) {
        Tile* tile = path[d];
        pathMatrix[tile->pos.y][tile->pos.x] = d;
    }
    printMatrix(pathMatrix);
}
