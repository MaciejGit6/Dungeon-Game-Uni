#pragma once
#include "Map.h"
#include "DungeonContext.h"

class DungeonBuilder {
    Map& map;
    DungeonContext& context;
public:
    DungeonBuilder(Map& map, DungeonContext& context)
        : map(map), context(context) {
    }

    DungeonBuilder& empty();

    DungeonBuilder& filled();


    DungeonBuilder& addPaths(int pathCount = 5);
    DungeonBuilder& addChambers(int chamberCount = 4);

    DungeonBuilder& addCentralRoom(int w, int h);
    DungeonBuilder& addItems(int count);
    DungeonBuilder& addWeapons(int count);
};