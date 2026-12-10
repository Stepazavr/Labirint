#pragma once

#include "tile.h"

#include <algorithm>
#include <queue>
#include <unordered_map>
#include <concepts>
#include <string>
#include <vector>


const std::vector<Point> DIRECTIONS = { Point(0, -1), Point(0, 1), Point(-1, 0), Point(1, 0) };

template<typename T>
std::vector<std::vector<T*>> copyMatrix(const std::vector<std::vector<T>>& argTiles) {
    std::vector<std::vector<T*>> copy(argTiles.size());
    for (int i = 0; i < argTiles.size(); i++) {
        copy[i].resize(argTiles[i].size(), nullptr);
        for (int j = 0; j < argTiles[i].size(); j++) {
            copy[i][j] = new T(argTiles[i][j]);
        }
    }
    return copy;
}

template <typename Key>
struct PairMapHash {
    std::size_t operator()(const std::pair<Key, Key>& key) const {
        std::size_t firstHash = std::hash<Key>{}(key.first);
        std::size_t secondHash = std::hash<Key>{}(key.second);
        return firstHash ^ (secondHash + 0x9e3779b9 + (firstHash << 6) + (firstHash >> 2));
    }
};

template <typename Key>
using pairMap = std::unordered_map<std::pair<Key, Key>, Key, PairMapHash<Key>>;

using ObjectMap = std::unordered_map<TileObjectType, std::pair<int, std::vector<Tile*>>>;


template <typename T>
std::vector<int> findPointerIndexes(const std::vector<T*>& values, T* value) {
    std::vector<int> indexes;
    for (int i = 0; i < values.size(); i++) {
        if (values[i] == value) {
            indexes.push_back(i);
        }
    }
    return indexes;
}

std::string intVectorToString(const std::vector<int>& values);


template <typename T, typename Pred> requires std::predicate<Pred, T>
std::vector<T*> findTInMatrix(const std::vector<std::vector<T*>>& tiles, Pred pred) {
    std::vector<T*> result;
    for (const auto& row : tiles)
        for (T* tile : row)
            if (tile != nullptr && pred(*tile))
                result.push_back(tile);
    return result;
}


template <typename T, typename Pred> requires std::predicate<Pred, T>
bool hasValue(const std::vector<T>& values, Pred pred) {
    return std::find_if(values.begin(), values.end(), pred) != values.end();
}

template <typename T>
std::vector<std::vector<T>> buildNullMatrix(T fillValue, Point size) {
    return std::vector<std::vector<T>>(size.y, std::vector<T>(size.x, fillValue));
}


// Permutations

void recOrdered(int n, std::vector<bool>& used, std::vector<int>& cur, std::vector<std::vector<int>>& out);
std::vector<std::vector<int>> allOrderedSubsets(int n);

//


template <typename Key>
std::vector<Key*> restorePath(Key* start, Key* end, pairMap<Key*>& waves) {
    if (waves.find(std::make_pair(start, end)) == waves.end()) {
        return {};
    }

    std::vector<Key*> path;
    Key* current = end;
    while (waves[std::make_pair(start, current)] != nullptr) {
        path.push_back(current);
        current = waves[std::make_pair(start, current)];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

template <typename Key> requires requires(Key* k) { k->getNeighbors(); }
pairMap<Key*> buildWaves(std::vector<Key*>& keys) {
    pairMap<Key*> waves;

    for (Key* start : keys) {
        std::queue<std::pair<Key*, Key*>> wavesQueue;
        wavesQueue.push(std::make_pair(start, nullptr));

        while (!wavesQueue.empty()) {
            Key* currentKey = wavesQueue.front().first;
            Key* previousKey = wavesQueue.front().second;
            wavesQueue.pop();

            std::pair<Key*, Key*> currentWave = std::make_pair(start, currentKey);
            if (waves.find(currentWave) != waves.end()) {
                continue;
            }
            waves[currentWave] = previousKey;

            for (Edge* edge : currentKey->getNeighbors()) {
                if (!edge->isPassable) {
                    continue;
                }
                Key* neighbor = static_cast<Key*>(edge->getNeighbor(currentKey));
                if (waves.find(std::make_pair(start, neighbor)) == waves.end()) {
                    wavesQueue.push(std::make_pair(neighbor, currentKey));
                }
            }
        }
    }
    return waves;
}
