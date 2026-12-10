#pragma once

#include <map>
#include <vector>


struct PixelFont {
    int width;
    int height;
    std::map<char, std::vector<bool>> characters;
};

namespace Fonts {
    extern const PixelFont Standard5x7;
}
