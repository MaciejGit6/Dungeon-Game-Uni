#include "Map.h"



Map::Map() : width(40), height(20) {
    grid.resize(height);
    for (int y = 0; y < height; ++y)
        grid[y].resize(width);
}

void Map::setTile(int x, int y, std::unique_ptr<Tile> tile) {
    if (isValidCoordinate(x, y))
        grid[y][x] = std::move(tile);
}

bool Map::isValidCoordinate(int x, int y) const {
    return (x >= 0 && x < width && y >= 0 && y < height);
}

Tile* Map::getTile(int x, int y) const {
    if (isValidCoordinate(x, y)) {
        return grid[y][x].get();
    }
    return nullptr;
}

//zwraca pierwszą płytkę na ktorej moze byc gracz
std::pair<int, int> Map::findPassableTile() const {
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            Tile* t = getTile(x, y);
            if (t && t->isPassable())
                return { x, y };
        }
    return { 1, 1 };
}