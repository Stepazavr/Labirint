#pragma once

#include "point.h"
#include "edge.h"

#include <vector>


enum class TileType {
    EMPTY,
    WALL,
    HALL,
};

enum class TileObjectType {
    EMPTY,
    DOOR,
    KEY,
};

enum class TileHolderType {
    EMPTY,
    PLAYER,
    AI,
};


struct Tile {
    Point pos;
    TileType type;
    TileObjectType objectType;
    TileHolderType holderType;
    std::vector<Edge*> neighbors;

    Tile()
        : pos(), type(TileType::EMPTY), objectType(TileObjectType::EMPTY), holderType(TileHolderType::EMPTY) {}

    Tile(Point argPos,
         TileType argType = TileType::EMPTY,
         TileObjectType argObjectType = TileObjectType::EMPTY,
         TileHolderType argHolderType = TileHolderType::EMPTY)
        : pos(argPos),
          type(argType),
          objectType(argObjectType),
          holderType(argHolderType) {}

    bool isAllowed() const {
        return (type != TileType::WALL && objectType != TileObjectType::DOOR);
    }

    std::vector<Edge*>& getNeighbors() { return neighbors; }
};
