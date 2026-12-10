#pragma once

#include "helper.h"


class Location {
public:
    Location() = default;

    void Init(const std::vector<Tile*>& argTiles);

    std::vector<Tile*>& getTiles() { return tiles; }

    std::vector<Tile*> findPath(Tile* start, Tile* end);

    std::vector<Tile*>& getObjectTiles() { return objectTiles; }

private:
    void wavesForLocation();

private:
    std::vector<Tile*> tiles;
    pairMap<Tile*> waves;
    std::vector<Tile*> objectTiles;
};
