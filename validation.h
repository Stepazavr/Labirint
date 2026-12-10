#pragma once

#include "tile.h"


namespace validation {

template <typename T>
bool hasRectangularDimensions(const std::vector<std::vector<T>>& tilesData) {
    if (tilesData.empty() || tilesData.front().empty()) {
        return false;
    }

    int width = tilesData.front().size();
    for (const auto& row : tilesData) {
        if (row.size() != width) {
            return false;
        }
    }
    return true;
}

template <typename T>
bool validateDimensions(const std::vector<std::vector<T>>& tilesData) {
    return hasRectangularDimensions<T>(tilesData);
}

bool validateWallBorder(const std::vector<std::vector<Tile>>& tilesData, Point start, Point end);

}
