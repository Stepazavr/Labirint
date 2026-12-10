#pragma once

#include "labirint.h"
#include "ShapeRenderer.h"
#include "vector2.h"
#include "Engine.h"
#include "path.h"

#include <cstdint>
#include <optional>
#include <vector>


namespace Color {
    constexpr uint32_t WHITE = 0xFFFFFFFF;
    constexpr uint32_t GRAY = 0xFF808080;
    constexpr uint32_t LIGHT_GRAY = 0xFFD3D3D3;
    constexpr uint32_t DARK_GRAY = 0xFF404040;
    constexpr uint32_t ORANGE = 0xFFFFA500;
    constexpr uint32_t DARK_ORANGE = 0xFFFFA500;
    constexpr uint32_t GREEN = 0xFF00FF00;
    constexpr uint32_t RED = 0xFFB22222;
    constexpr uint32_t RED_2 = 0xFFc22542;
	constexpr uint32_t BLUE = 0xFF0008ff;
	constexpr uint32_t Violet = 0xFF4b36d6;
	constexpr uint32_t PINK = 0xFF8c1bb5;
};

namespace GameData {

    // Geometric interface parameters
    constexpr int HUD_MARGIN_Y = 30; // Y-coordinate distance between lines of text
    constexpr int HUD_MARGIN_X = 1; // X-coordinate distance between symbols of text
    constexpr int HUD_SCALE_COMMON = 2; // Scaling the interface

    constexpr int LABIRINT_MARGIN = 80;
    constexpr float PATH_TILE_INTERVAL = 0.1f;
    constexpr int LABIRINT_COLUMNS = 25;
    constexpr int LABIRINT_ROWS = 25;
    constexpr int ROOM_COLUMNS = 3;
    constexpr int ROOM_ROWS = 3;
    const Vector2 screenCenter(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);

};

namespace GameObjects {

    extern bool printEnabled;
    extern bool drawPathMode;
    extern std::optional<Labirint> labirint;
    extern std::optional<Square> square;
    extern PathInfo pathInfo;
    extern std::vector<Tile*> displayedPath;

};
