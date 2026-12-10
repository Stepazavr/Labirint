#include "Engine.h"
#include "labirint.h"
#include "ShapeRenderer.h"
#include "gameData.h"
#include "print.h"
#include "time.h"

#include <Windows.h>
#include <cstdio>
#include <iostream>
#include <optional>


void initializeConsole() {
    if (GetConsoleWindow() == nullptr && !AllocConsole()) {
        MessageBoxA(nullptr, "Failed to create the output console.", "Game startup error", MB_OK | MB_ICONERROR);
        return;
    }

    if (std::freopen("CONOUT$", "w", stdout) == nullptr) {
        MessageBoxA(nullptr, "Failed to connect standard output to the console.", "Game startup error", MB_OK | MB_ICONERROR);
        return;
    }
    std::ios::sync_with_stdio(true);
}


void initialize() {
    initializeConsole();

    std::vector<LabirintData> samples = makeLabirintSamples();
    GameObjects::labirint.emplace(samples[2]);

    if (GameObjects::drawPathMode) {
        GameObjects::displayedPath.clear();
        const LabirintData& labirintData = GameObjects::labirint->getLabirintData();
        GameObjects::pathInfo = GameObjects::labirint->findPath(
            labirintData.start, labirintData.end, true);
    }

    GameObjects::square.emplace(
        std::min((SCREEN_WIDTH - 2 * GameData::LABIRINT_MARGIN) / GameObjects::labirint->size().x, 
                 (SCREEN_HEIGHT - 2 * GameData::LABIRINT_MARGIN) / GameObjects::labirint->size().y)
    );
}

void act(float dt) {
    if (is_key_pressed(VK_ESCAPE))
        schedule_quit_game();

    
    Time::AddTime(dt);

    using namespace consolePrint;
    using namespace GameObjects;

    if (drawPathMode) {
        if (GameData::PATH_TILE_INTERVAL == 0.0f) {
            displayedPath = pathInfo.tilePath;
        } else {
            int pathIndex = int(Time::time / GameData::PATH_TILE_INTERVAL) - 1;
            int lastPathIndex = static_cast<int>(pathInfo.tilePath.size()) - 1;
            if (pathIndex > lastPathIndex) {
                pathIndex = lastPathIndex;
            }

            displayedPath.clear();
            if (pathIndex >= 0) {
                displayedPath.assign(pathInfo.tilePath.begin(), pathInfo.tilePath.begin() + pathIndex + 1);
            }
        }
    }

    if (GameObjects::printEnabled) {

        print(*labirint);

        if (drawPathMode) {
            printPathInfo(GameObjects::pathInfo);
        }

        GameObjects::printEnabled = false;
    }
}

void draw() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        std::fill(buffer[y], buffer[y] + SCREEN_WIDTH, Color::LIGHT_GRAY);
    }

    ShapeRenderer::DrawLabirint(*GameObjects::labirint);
}

void finalize() {
}
