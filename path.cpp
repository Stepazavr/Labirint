#include "path.h"

void Path::addNodeWithObjects(const NodeWithObjects& nodeWithObjects) {
    path.push_back(nodeWithObjects);

    if (!nodeWithObjects.nessessaryObjects.empty()) {
        visitedNodes.clear();
    }
    visitedNodes.push_back(nodeWithObjects.node);

    std::vector<Tile*>& objectTiles = nodeWithObjects.node->location.getObjectTiles();
    for (int objectIndex : nodeWithObjects.nessessaryObjects) {
        Tile* objectTile = objectTiles[objectIndex];
        std::pair<int, std::vector<Tile*>>& objectData = objects[objectTile->objectType];
        if (std::find(objectData.second.begin(), objectData.second.end(), objectTile) ==
            objectData.second.end()) {
            objectData.first++;
            objectData.second.push_back(objectTile);
        }
    }
}

bool Path::hasVisitedNode(Node* node) const {
    return std::find(visitedNodes.begin(), visitedNodes.end(), node) != visitedNodes.end();
}

bool Path::hasVisitedDoor(Edge* edge) const {
    return std::find(visitedDoors.begin(), visitedDoors.end(), edge) != visitedDoors.end();
}

bool Path::openDoor(Edge* edge) {
    std::pair<int, std::vector<Tile*>>& keyData = objects[TileObjectType::KEY];
    if (keyData.first == 0) {
        return false;
    }
    keyData.first--;
    visitedDoors.push_back(edge);
    return true;
}
