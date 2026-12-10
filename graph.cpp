#include "graph.h"

#include <algorithm>


void Graph::reset() {
    nodes.clear();
    edges.clear();
    locationMatrix.clear();
    waves.clear();
}

void Graph::Init(std::vector<std::vector<Tile*>> locations, std::vector<Tile*> halls, Point labirintSize) {
    reset();
    locationMatrix = std::vector<std::vector<Node*>>(labirintSize.y, std::vector<Node*>(labirintSize.x, nullptr));
    nodes.resize(locations.size());
    edges.resize(halls.size());
    createGraph(locations, halls);
    wavesForGragh();
}

void Graph::createGraph(const std::vector<std::vector<Tile*>>& locations, const std::vector<Tile*>& halls) {
    for (int nodeIndex = 0; nodeIndex < locations.size(); nodeIndex++) {
        createNode(nodeIndex, locations[nodeIndex]);
    }
    createEdges(halls);
}


void Graph::createNode(int nodeIndex, const std::vector<Tile*>& tiles) {
    Node* node = &nodes[nodeIndex];
    for (Tile* tile : tiles) {
        locationMatrix[tile->pos.y][tile->pos.x] = node;
    }
    node->Init(tiles, nodeIndex);
}

void Graph::createEdges(const std::vector<Tile*>& halls) {
    for (int edgeIndex = 0; edgeIndex < halls.size(); edgeIndex++) {
        buildEdge(edgeIndex, halls[edgeIndex]);
    }
}

void Graph::buildEdge(int edgeIndex, Tile* hall) {
    auto [first, second] = findTwoLocationsBetweenHall(hall);

    Edge* edge = &edges[edgeIndex];
    edge->Init(first, second, hall->objectType != TileObjectType::DOOR);
    first->getNeighbors().push_back(edge);
    second->getNeighbors().push_back(edge);
}

Edge* Graph::findEdge(Node* node1, Node* node2) {
    for (Edge& edge : edges) {
        if (edge.getNeighbor(node1) == node2) {
            return &edge;
        }
    }
    return nullptr;
}

void Graph::updateWaves() {
    wavesForGragh();
}

void Graph::wavesForGragh() {
    std::vector<Node*> keys;
    for (Node& node : nodes) {
        keys.push_back(&node);
    }
    waves.clear();
    waves = buildWaves<Node>(keys);
}

PathInfo Graph::findPath(Node* start, Node* end, bool includeObjects) {
    PathInfo pathInfo;
    if (includeObjects) {
        pathInfo.nodePath = findPathWithObjects(start, end);
    } else {
        std::vector<Node*> nodePath = restorePath<Node>(start, end, waves);
        for (Node* node : nodePath) {
            pathInfo.nodePath.push_back({node, {}});
        }
    }

    pathInfo.nodeVisitCounts = getNodeVisitCounts(pathInfo.nodePath);
    pathInfo.hasSelfIntersection = hasValue(pathInfo.nodeVisitCounts, [](int count) { return count >= 2; });
    pathInfo.allLocationsVisited = !hasValue(pathInfo.nodeVisitCounts, [](int count) { return count == 0; });
    return pathInfo;
}

std::vector<NodeWithObjects> Graph::findPathWithObjects(Node* start, Node* end) {
    if (start == end) {
        return {NodeWithObjects{start, {}}};
    }
    std::queue<Path> pathsQueue;
    std::vector<NodeWithObjects> startPathOptions = getNodeWithObjects(start, ObjectMap{});
    for (const NodeWithObjects& startNodeWithObjects : startPathOptions) {
        Path startPath;
        startPath.addNodeWithObjects(startNodeWithObjects);
        pathsQueue.push(startPath);
    }
    while (!pathsQueue.empty()) {
        Path currentPath = pathsQueue.front();
        pathsQueue.pop();
        Node* currentNode = currentPath.getCurrentNode();

        for (Edge* edge : currentNode->getNeighbors()) {
            Node* neighbor = static_cast<Node*>(edge->getNeighbor(currentNode));
            if (currentPath.hasVisitedNode(neighbor)) {
                continue;
            }
            std::vector<NodeWithObjects> nodePathOptions = getNodeWithObjects(neighbor, currentPath.getObjects());
            for (const NodeWithObjects& nodeWithObjects : nodePathOptions) {
                Path nextPath = currentPath;
                if (!edge->isPassable && !nextPath.hasVisitedDoor(edge) && !nextPath.openDoor(edge)) {
                    continue;
                }
                nextPath.addNodeWithObjects(nodeWithObjects);

                if (neighbor == end) {
                    return nextPath.getPath();
                }
                pathsQueue.push(nextPath);
            }
        }
    }
    return {};
}

std::vector<NodeWithObjects> Graph::getNodeWithObjects(Node* node, const ObjectMap& visitedObjects) {
    std::vector<NodeWithObjects> nodePathOptions;
    std::vector<Tile*>& objectTiles = node->location.getObjectTiles();
    std::vector<std::vector<int>> orderedSubsets = allOrderedSubsets(objectTiles.size());
    for (const std::vector<int>& orderedSubset : orderedSubsets) {
        bool isValidSubset = true;
        for (int objectIndex : orderedSubset) {
            Tile* objectTile = objectTiles[objectIndex];
            auto objectData = visitedObjects.find(objectTile->objectType);
            if (objectData != visitedObjects.end() &&
                std::find(objectData->second.second.begin(), objectData->second.second.end(), objectTile) !=
                    objectData->second.second.end()) {
                isValidSubset = false;
                break;
            }
        }
        if (!isValidSubset) {
            continue;
        }
        nodePathOptions.push_back(NodeWithObjects{node, orderedSubset});
    }
    return nodePathOptions;
}

std::vector<int> Graph::getNodeVisitCounts(const std::vector<NodeWithObjects>& nodePath) {
    std::vector<int> nodeVisitCounts(nodes.size(), 0);
    for (const NodeWithObjects& nodeWithObjects : nodePath) {
        nodeVisitCounts[nodeWithObjects.node->id]++;
    }
    return nodeVisitCounts;
}

std::pair<Node*, Node*> Graph::findTwoLocationsBetweenHall(Tile* hall) {
    std::vector<Node*> locationsNearbyHall;
    for (Edge* edge : hall->getNeighbors()) {
        Tile* neighborTile = static_cast<Tile*>(edge->getNeighbor(hall));
        Node* neighbor = locationMatrix[neighborTile->pos.y][neighborTile->pos.x];
        if (neighbor != nullptr) {
            locationsNearbyHall.push_back(neighbor);
        }
    }
    return std::make_pair(locationsNearbyHall[0], locationsNearbyHall[1]);
}
