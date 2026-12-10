#include "sampler.h"
#include "helper.h"
#include "validation.h"
#include "gameData.h"

LabirintData::LabirintData(Point argSize, const TileChanges& argChanges, Point argStart, Point argEnd)
    : start(argStart), end(argEnd), tilesData(std::vector<std::vector<Tile>>(argSize.y, std::vector<Tile>(argSize.x)))
{
    for (int y = 0; y < argSize.y; y++) {
        for (int x = 0; x < argSize.x; x++) {
            tilesData[y][x].pos = Point(x, y);
            if (x == 0 || x == argSize.x - 1 || y == 0 || y == argSize.y - 1) {
                tilesData[y][x].type = TileType::WALL;
            }
        }
    }
    applyChanges(argChanges);
    buildLocationsData();
}

void LabirintData::applyChanges(const TileChanges& changes) {
    for (const auto& [type, positions] : changes.types) {
        for (Point pos : positions) {
            tilesData[pos.y][pos.x].type = type;
        }
    }
    for (const auto& [objectType, positions] : changes.objects) {
        for (Point pos : positions) {
            tilesData[pos.y][pos.x].objectType = objectType;
        }
    }
    for (const auto& [holderType, positions] : changes.holders) {
        for (Point pos : positions) {
            tilesData[pos.y][pos.x].holderType = holderType;
        }
    }
}

void LabirintData::buildLocationsData() {
    std::vector<std::vector<bool>> visited(tilesData.size(), std::vector<bool>(tilesData.front().size(), false));

    for (int y = 0; y < tilesData.size(); y++) {
        for (int x = 0; x < tilesData[y].size(); x++) {
            if (visited[y][x] || tilesData[y][x].type != TileType::EMPTY) {
                visited[y][x] = true;
                continue;
            }
            std::vector<Point> location;
            std::queue<Point> tilesQueue;
            visited[y][x] = true;
            tilesQueue.push(Point(x, y));

            while (!tilesQueue.empty()) {
                Point current = tilesQueue.front();
                tilesQueue.pop();
                location.push_back(current);

                for (const Point& dir : DIRECTIONS) {
                    Point neighborPos(current.x + dir.x, current.y + dir.y);
                    if (neighborPos.y < 0 || neighborPos.y >= tilesData.size() ||
                        neighborPos.x < 0 || neighborPos.x >= tilesData.front().size() ||
                        visited[neighborPos.y][neighborPos.x]) {
                        continue;
                    }
                    Tile& neighbor = tilesData[neighborPos.y][neighborPos.x];
                    if (neighbor.type == TileType::EMPTY) {
                        visited[neighborPos.y][neighborPos.x] = true;
                        tilesQueue.push(neighborPos);
                    }
                }
                visited[current.y][current.x] = true;
            }
            locationsData.push_back(location);
        }
    }
}

std::vector<std::string> LabirintData::validate() const {
    std::vector<std::string> errors;

    if (!validation::validateDimensions(tilesData)) {
        errors.push_back("Labirint must be a non-empty rectangle.");
    } else {
        if (!validation::validateWallBorder(tilesData, start, end)) {
            errors.push_back("Labirint must be surrounded by walls.");
        }

        int height = tilesData.size();
        int width = tilesData.front().size();
        auto isValidLocation = [this, width, height](Point location) {
            return location.x >= 0 && location.x < width &&
                   location.y >= 0 && location.y < height &&
                   tilesData[location.y][location.x].type == TileType::EMPTY &&
                   tilesData[location.y][location.x].objectType != TileObjectType::DOOR;
        };
        if (!isValidLocation(start)) {
            errors.push_back("Labirint must contain a valid START location.");
        }
        if (!isValidLocation(end)) {
            errors.push_back("Labirint must contain a valid END location.");
        }
        if (start == end) {
            errors.push_back("START and END locations must be different.");
        }
    }
    return errors;
}

void generateRoomWalls(TileChanges& tileChanges, Point labirintSize, Point roomCounts) {
    int stepX = (labirintSize.x - (roomCounts.x + 1)) / roomCounts.x;
    int currentX = 0;
    for (int currentStep = 0; currentStep < roomCounts.x - 1; currentStep++) {
        currentX += 1 + stepX;
        for (int y = 1; y < labirintSize.y - 1; y++) {
            tileChanges.types[TileType::WALL].push_back(Point(currentX, y));
        }
    }

    int stepY = (labirintSize.y - (roomCounts.y + 1)) / roomCounts.y;
    int currentY = 0;
    for (int currentStep = 0; currentStep < roomCounts.y - 1; currentStep++) {
        currentY += 1 + stepY;
        for (int x = 1; x < labirintSize.x - 1; x++) {
            tileChanges.types[TileType::WALL].push_back(Point(x, currentY));
        }
    }
}

std::vector<LabirintData> makeLabirintSamples() {
    return {
        LabirintData(
            Point(5, 5),
            TileChanges{
                {
                    {TileType::WALL, {
                        Point(2, 1), Point(2, 3), 
                    }},
                    {TileType::HALL, {Point(2, 2)}}
                },
                {
                    {TileObjectType::DOOR, {Point(2, 2)}},
                    {TileObjectType::KEY, {Point(3, 1), Point(1, 3)}}
                },
                {}
            },
            Point(1, 1),
            Point(3, 3)
        ),
        LabirintData(
            Point(5, 5),
            TileChanges{
                {
                    {TileType::WALL, {
                        Point(2, 1), Point(2, 3)
                    }},
                    {TileType::HALL, {Point(2, 2)}}
                },
                {
                    {TileObjectType::DOOR, {Point(2, 2)}},
                    {TileObjectType::KEY, {Point(1, 3)}}
                },
                {}
            },
            Point(1, 1),
            Point(3, 3)
        ),
        []() {
            Point largeLabirintSize(GameData::LABIRINT_COLUMNS, GameData::LABIRINT_ROWS);
            Point roomCounts(GameData::ROOM_COLUMNS, GameData::ROOM_ROWS);
            TileChanges tileChanges;
            generateRoomWalls(tileChanges, largeLabirintSize, roomCounts);

            tileChanges.objects[TileObjectType::KEY] = {
                Point(22, 6), Point(2, 21), Point(22, 18)
            };
            tileChanges.types[TileType::HALL] = {
                Point(8, 4), Point(16, 4), Point(4, 8), Point(12, 8),
                Point(8, 12), Point(16, 12), Point(4, 16), Point(8, 20),
                Point(16, 20), Point(12, 16)
            };
            tileChanges.objects[TileObjectType::DOOR] = {
                Point(4, 8), Point(12, 8), Point(8, 12), Point(16, 12),
                Point(12, 16)
            };

            return LabirintData(
                largeLabirintSize,
                tileChanges,
                Point(2, 2),
                Point(22, 11)
            );
        }()
    };
}
