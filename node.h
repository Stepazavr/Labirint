#pragma once

#include "location.h"


struct Node {
    Node() = default;

    void Init(const std::vector<Tile*>& tiles, int argID) {
        location.Init(tiles);
        id = argID;
    }
    std::vector<Edge*>& getNeighbors() { return neighbors; }

    Location location;
    std::vector<Edge*> neighbors;
    int id;
};


struct NodeWithObjects {
    Node* node;
    std::vector<int> nessessaryObjects;
};
