#include "location.h"


void Location::Init(const std::vector<Tile*>& argTiles) {
    tiles = argTiles;
    wavesForLocation();
}

std::vector<Tile*> Location::findPath(Tile* start, Tile* end) {
    return restorePath<Tile>(start, end, waves);
}

void Location::wavesForLocation() {
    waves = buildWaves<Tile>(tiles);
}
