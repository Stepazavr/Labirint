#pragma once

#include "graph.h"
#include "sampler.h"

#include <list>

class Labirint {
public:
    Labirint(const LabirintData& labirintData);

    Labirint(const Labirint& labirint) = delete;
    Labirint& operator=(const Labirint& labirint) = delete;
    Labirint(Labirint&&) = delete;
    Labirint& operator=(Labirint&&) = delete;

    ~Labirint();

    void reset();

    const std::vector<std::vector<Tile*>>& getTiles() const { return tiles; }
    const LabirintData& getLabirintData() const { return labirintData; }
    
    Point size() const { return Point(tiles.front().size(), tiles.size()); }

    PathInfo findPath(Point startTile, Point endTile, bool includeObjects = false);

    void deleteDoor(Point tileDoor);

private:

    Graph& getGraph() {
        return graph;
    }
    void Init();

    void buildTileNeighbors();
    std::vector<std::vector<Tile*>> buildLocationsOnTiles(const std::vector<std::vector<Point>>& locationOnPoints);
    void addObjectsToLocations();

    Tile* findHallBetweenTwoLocations(Node* node1, Node* node2);

    void deleteTiles();

private:
    std::vector<std::vector<Tile*>> tiles;
    std::vector<Tile*> halls;
    std::list<Edge> edges;
    Graph graph;
    LabirintData labirintData;
};
