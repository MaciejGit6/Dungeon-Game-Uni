#pragma once
#include <vector>
#include <memory>
#include "Tile.h"

class Map {
private:
    int width;
    int height;

    //dwuwymiarowa tablica płytek by przechowywać obiekty
    //tak jak Pan wspomniał na ostatnim spotkaniu zmieniłem z raw pointerów na unique
    std::vector<std::vector<std::unique_ptr<Tile>>> grid;

public:
    Map();
    ~Map() = default;

    Tile* getTile(int x, int y) const;
    bool isValidCoordinate(int x, int y) const;

    void setTile(int x, int y, std::unique_ptr<Tile> tile);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    std::pair<int, int> findPassableTile() const;
};