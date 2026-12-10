#pragma once

#include "helper.h"
#include "path.h"


class Graph {
public:
    Graph() = default;
    void Init(std::vector<std::vector<Tile*>> locations, std::vector<Tile*> halls, Point labirintSize);
    void reset();

    std::vector<std::vector<Node*>>& getLocationMatrix() { return locationMatrix; }
    std::vector<Node>& getNodes() { return nodes; }
    std::vector<Edge>& getEdges() { return edges; }
    PathInfo findPath(Node* start, Node* end, bool includeObjects = false);

    void updateWaves();
    Edge* findEdge(Node* node1, Node* node2);

    std::pair<Node*, Node*> findTwoLocationsBetweenHall(Tile* hall);

private:

    void createGraph(const std::vector<std::vector<Tile*>>& locations, const std::vector<Tile*>& halls);
    void createNode(int nodeIndex, const std::vector<Tile*>& tiles);
    void createEdges(const std::vector<Tile*>& halls);
    void buildEdge(int edgeIndex, Tile* hall);

    void wavesForGragh();
    std::vector<NodeWithObjects> findPathWithObjects(Node* start, Node* end);
    std::vector<NodeWithObjects> getNodeWithObjects(Node* node, const ObjectMap& visitedObjects);
    std::vector<int> getNodeVisitCounts(const std::vector<NodeWithObjects>& nodePath);


private:
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::vector<std::vector<Node*>> locationMatrix;
    pairMap<Node*> waves;
};
