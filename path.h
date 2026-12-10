#pragma once

#include "node.h"


struct PathInfo {
    std::vector<Tile*> tilePath;
    std::vector<NodeWithObjects> nodePath;
    bool allLocationsVisited = false;
    bool hasSelfIntersection = false;
    std::vector<int> nodeVisitCounts;
};


class Path {
public:
    Path() = default;

    Node* getCurrentNode() const { return path.back().node; }
    const std::vector<NodeWithObjects>& getPath() const { return path; }
    const ObjectMap& getObjects() const { return objects; }

    void addNodeWithObjects(const NodeWithObjects& nodeWithObjects);
    bool openDoor(Edge* edge);

    bool hasVisitedNode(Node* node) const;
    bool hasVisitedDoor(Edge* edge) const;

private:
    std::vector<NodeWithObjects> path;
    std::vector<Node*> visitedNodes;
    ObjectMap objects;
    std::vector<Edge*> visitedDoors;
};
