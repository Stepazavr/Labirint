#include "edge.h"


void Edge::Init(void* first, void* second, bool argIsPassable) {
    vertices = std::make_pair(first, second);
    isPassable = argIsPassable;
}

void* Edge::getNeighbor(void* vertex) const {
    if (vertices.first == vertex) {
        return vertices.second;
    }
    if (vertices.second == vertex) {
        return vertices.first;
    }
    return nullptr;
}
