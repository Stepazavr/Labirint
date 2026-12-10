#pragma once

#include <utility>

struct Edge {
    std::pair<void*, void*> vertices;
    bool isPassable = false;

    Edge() = default;

    Edge(void* first, void* second, bool isPassable)
        : vertices(first, second), isPassable(isPassable) {}

    void Init(void* first, void* second, bool argIsPassable);

    void* getNeighbor(void* vertex) const;
};
