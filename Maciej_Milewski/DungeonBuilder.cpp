#include "DungeonBuilder.h"
#include "Tile.h"
#include <cstdlib>
// itemy
#include "UnusableItem.h"
#include "CurrencyItem.h"
// bron
#include "Sword.h"
#include "Axe.h"
#include "GreatSword.h"

DungeonBuilder& DungeonBuilder::empty() {
    for (int y = 0; y < map.getHeight(); ++y)
        for (int x = 0; x < map.getWidth(); ++x)
            map.setTile(x, y, std::make_unique<FloorTile>());
    return *this;
}

DungeonBuilder& DungeonBuilder::filled() {
    for (int y = 0; y < map.getHeight(); ++y)
        for (int x = 0; x < map.getWidth(); ++x)
            map.setTile(x, y, std::make_unique<WallTile>());
    return *this;
}

DungeonBuilder& DungeonBuilder::addCentralRoom(int w, int h) {
    int startX = (map.getWidth() - w) / 2;
    int startY = (map.getHeight() - h) / 2;
    for (int y = startY; y < startY + h; ++y)
        for (int x = startX; x < startX + w; ++x)
            map.setTile(x, y, std::make_unique<FloorTile>());
    return *this;
}

DungeonBuilder& DungeonBuilder::addPaths(int pathCount) {

    int w = map.getWidth();
    int h = map.getHeight();

    const int dx[] = { 0, 0, 1, -1 };//kierunki sciezki
    const int dy[] = { 1, -1, 0, 0 };

    for (int p = 0; p < pathCount; ++p) {
        // wybor płytki startowej
        int sx, sy;
        int attempts = 0;
        do {
            sx = 1 + rand() % (w - 2);
            sy = 1 + rand() % (h - 2);
            attempts++;
        } while (map.getTile(sx, sy)->isPassable() == false && attempts < 100);

        int x = sx, y = sy;
        int steps = (w + h) / 2 + rand() % (w + h) / 2;

        for (int s = 0; s < steps; ++s) {
            int dir = rand() % 4;//losowanie kierunku sciezki
            int nx = x + dx[dir];
            int ny = y + dy[dir];

            if (nx > 0 && nx < w - 1 && ny > 0 && ny < h - 1) {
                map.setTile(nx, ny, std::make_unique<FloorTile>());
                x = nx;
                y = ny;
            }
        }
    }
    context.hasPaths = true;
    return *this;
}

DungeonBuilder& DungeonBuilder::addChambers(int chamberCount) {
    int w = map.getWidth();
    int h = map.getHeight();

    for (int c = 0; c < chamberCount; ++c) {
        int rw = 3 + rand() % 4; // szerokosc  3-6
        int rh = 3 + rand() % 3; // dlugość 3-5
        int rx = 1 + rand() % (w - rw - 2);
        int ry = 1 + rand() % (h - rh - 2);

        for (int y = ry; y < ry + rh; ++y)
            for (int x = rx; x < rx + rw; ++x)
                map.setTile(x, y, std::make_unique<FloorTile>());
    }
    context.hasChambers = true;
    return *this;
}


static Tile* randomPassableTile(Map& map) {
    int w = map.getWidth();
    int h = map.getHeight();
    Tile* t = nullptr;
    int attempts = 0;
    do {
        int x = rand() % w;
        int y = rand() % h;
        t = map.getTile(x, y);
        attempts++;
    } while ((t == nullptr || !t->isPassable()) && attempts < 1000);
    return t;
}

DungeonBuilder& DungeonBuilder::addItems(int count) {
    for (int i = 0; i < count; ++i) {
        Tile* t = randomPassableTile(map);
        if (!t) continue;
        switch (rand() % 5) {
        case 0: t->addItem(std::make_unique<Coin>());  break;
        case 1: t->addItem(std::make_unique<Gold>());  break;
        case 2: t->addItem(std::make_unique<Book>());  break;
        case 3: t->addItem(std::make_unique<Key>());   break;
        case 4: t->addItem(std::make_unique<Bone>());  break;
        }
    }
    context.hasItems = true;
    return *this;
}

DungeonBuilder& DungeonBuilder::addWeapons(int count) {
    for (int i = 0; i < count; ++i) {
        Tile* t = randomPassableTile(map);
        if (!t) continue;
        switch (rand() % 3) {
        case 0: t->addItem(std::make_unique<Sword>());      break;
        case 1: t->addItem(std::make_unique<Axe>());        break;
        case 2: t->addItem(std::make_unique<Greatsword>()); break;
        }
    }
    context.hasWeapons = true;
    return *this;
}