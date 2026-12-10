#pragma once

#include "labirint.h"

#include <iostream>
#include <string>


char getChar(const Tile& tile);
std::string getTileText(const Tile& tile);

namespace consolePrint {

template <typename T>
void printMatrix(const std::vector<std::vector<T>>& matrix) {
    for (const auto& row : matrix) {
        for (const T& value : row) {
            std::cout << value << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}


void print(const Labirint& labirint);

void printPathInfo(const PathInfo& pathInfo);
void printPathMatrix(const Labirint& labirint, const PathInfo& pathInfo);

}
