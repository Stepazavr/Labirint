#pragma once

#include "tile.h"

#include <map>
#include <string>


struct TileChanges {
    std::map<TileType, std::vector<Point>> types;
    std::map<TileObjectType, std::vector<Point>> objects;
    std::map<TileHolderType, std::vector<Point>> holders;
};

struct LabirintData
{
    LabirintData(Point argSize, const TileChanges& argChanges, Point argStart, Point argEnd);

    std::vector<std::string> validate() const;

    std::vector<std::vector<Tile>> tilesData;
    std::vector<std::vector<Point>> locationsData;
    Point start;
    Point end;

private:
    void applyChanges(const TileChanges& changes);
    void buildLocationsData();
};

void generateRoomWalls(TileChanges& tileChanges, Point labirintSize, Point roomCounts);
std::vector<LabirintData> makeLabirintSamples();
