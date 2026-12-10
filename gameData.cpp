#include "gameData.h"


namespace GameObjects {
    bool printEnabled = true;
    bool drawPathMode = true;
    std::optional<Labirint> labirint;
    std::optional<Square> square;
    PathInfo pathInfo;
    std::vector<Tile*> displayedPath;
}
