#include "labirint.h"


Labirint::Labirint(const LabirintData& argLabirintData)
    : labirintData(argLabirintData)
{
    Init();
};

Labirint::~Labirint() {
    deleteTiles();
}


void Labirint::reset() {
    deleteTiles();
    tiles.clear();
    halls.clear();
    edges.clear();
    graph.reset();

    Init();
}

void Labirint::deleteTiles() {
    for (auto& row: tiles) {
        for (Tile* tile: row) {
            delete tile;
        }
    }
    tiles.clear();
}

void Labirint::Init() {
    tiles = copyMatrix<Tile>(labirintData.tilesData);
    buildTileNeighbors();

    halls = findTInMatrix<Tile>(tiles, [](const Tile& t) { return t.type == TileType::HALL; });

    graph.Init(buildLocationsOnTiles(labirintData.locationsData), halls, size());

    addObjectsToLocations();
}

void Labirint::addObjectsToLocations() {
    std::vector<Tile*> objectTiles = findTInMatrix<Tile>(tiles, [](const Tile& t) {
        return t.objectType != TileObjectType::EMPTY;
    });
    for (Tile* tile : objectTiles) {
        if (!graph.getLocationMatrix()[tile->pos.y][tile->pos.x]) {
            continue;
        }
        graph.getLocationMatrix()[tile->pos.y][tile->pos.x]->location.getObjectTiles().push_back(tile);
    }
}


void Labirint::buildTileNeighbors() {
    int height = tiles.size();
    for (int y = 0; y < height; ++y) {
        int width = tiles[y].size();
        for (int x = 0; x < width; ++x) {
            Tile* tile = tiles[y][x];
            if (tile->type != TileType::EMPTY && tile->type != TileType::HALL) {
                continue;
            }

            for (const Point& dir : DIRECTIONS) {
                int neighborX = tile->pos.x + dir.x;
                int neighborY = tile->pos.y + dir.y;
                if (neighborY < 0 || neighborY >= height) {
                    continue;
                }
                int neighborWidth = tiles[neighborY].size();
                if (neighborX < 0 || neighborX >= neighborWidth) {
                    continue;
                }

                Tile* neighbor = tiles[neighborY][neighborX];
                if (neighbor->type == TileType::EMPTY) {
                    bool edgeExists = false;
                    for (Edge* edge : tile->getNeighbors()) {
                        if (edge->getNeighbor(tile) == neighbor) {
                            edgeExists = true;
                            break;
                        }
                    }
                    if (edgeExists) {
                        continue;
                    }

                    edges.emplace_back(neighbor, tile, true);
                    Edge* edge = &edges.back();
                    tile->getNeighbors().push_back(edge);
                    if (tile->type == TileType::EMPTY) {
                        neighbor->getNeighbors().push_back(edge);
                    }
                }
            }
        }
    }
}

std::vector<std::vector<Tile*>> Labirint::buildLocationsOnTiles(const std::vector<std::vector<Point>>& locationOnPoints) {
    std::vector<std::vector<Tile*>> locationOnTilesAll;

    for (const auto& location : locationOnPoints) {
        std::vector<Tile*> locationOnTiles;
        for (const auto& point : location) {
            locationOnTiles.push_back(tiles[point.y][point.x]);
        }
        locationOnTilesAll.push_back(locationOnTiles);
    } 
    return locationOnTilesAll;
}

Tile* Labirint::findHallBetweenTwoLocations(Node* node1, Node* node2) {
    for (Tile* hall : halls) {
        auto [currNode1, currNode2] = graph.findTwoLocationsBetweenHall(hall);
        
        if ((currNode1 == node1 && currNode2 == node2) || 
            (currNode2 == node1 && currNode1 == node2)) {
            return hall;
        }
    }
    return nullptr;
}

PathInfo Labirint::findPath(Point startTile, Point endTile, bool includeObjects) {
    Node* startLocation = graph.getLocationMatrix()[startTile.y][startTile.x];
    Node* endLocation = graph.getLocationMatrix()[endTile.y][endTile.x];
    
    PathInfo pathInfo = graph.findPath(startLocation, endLocation, includeObjects);
    std::vector<NodeWithObjects>& graphPath = pathInfo.nodePath;
    
    if (graphPath.empty()) {
        return pathInfo;
    }

    std::vector<Tile*>& path = pathInfo.tilePath;
    Tile* currentStartTile = tiles[startTile.y][startTile.x];

    auto appendPathSegment = [&path](Location& location, Tile* segmentStart, Tile* segmentEnd) {
        std::vector<Tile*> segment = location.findPath(segmentStart, segmentEnd);
        for (int tileIndex = 1; tileIndex < segment.size(); tileIndex++) {
            path.push_back(segment[tileIndex]);
        }
    };

    for (int i = 0; i < graphPath.size(); i++) {
        Node* currentNode = graphPath[i].node;

        path.push_back(currentStartTile);
        for (int objectIndex : graphPath[i].nessessaryObjects) {
            Tile* currentEndTile = currentNode->location.getObjectTiles()[objectIndex];
            appendPathSegment(currentNode->location, currentStartTile, currentEndTile);
            currentStartTile = currentEndTile;
        }

        if (currentNode != endLocation) {
            Tile* hall = findHallBetweenTwoLocations(currentNode, graphPath[i + 1].node);

            std::vector<Tile*> hallNeighbors;
            for (Edge* edge : hall->getNeighbors()) {
                hallNeighbors.push_back(static_cast<Tile*>(edge->getNeighbor(hall)));
            }
            Tile* currentEndTile = hallNeighbors[0];
            Tile* nextStartTile = hallNeighbors[1];
            if (graph.getLocationMatrix()[currentEndTile->pos.y][currentEndTile->pos.x] != currentNode) {
                std::swap(currentEndTile, nextStartTile);
            }

            appendPathSegment(currentNode->location, currentStartTile, currentEndTile);

            path.push_back(hall);
            currentStartTile = nextStartTile;
        } else {
            Tile* currentEndTile = tiles[endTile.y][endTile.x];
            appendPathSegment(currentNode->location, currentStartTile, currentEndTile);
        }
    }
    return pathInfo;
}

void Labirint::deleteDoor(Point tileDoor) {
    Tile* tile = tiles[tileDoor.y][tileDoor.x];
    if (tile == nullptr || tile->objectType != TileObjectType::DOOR) {
        return;
    }

    auto [node1, node2] = graph.findTwoLocationsBetweenHall(tile);
    Edge* edge = graph.findEdge(node1, node2);

    tile->objectType = TileObjectType::EMPTY;
    edge->isPassable = true;
    graph.updateWaves();
}
