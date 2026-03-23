#pragma once
#include "DungeonBuilder.h"

//tak jak było opisane w tasku: 
// fill oraz empty mają pierwszeństwo nad pozostałymi procedurami

void buildDungeonGrounds(DungeonBuilder& b) {

    b.filled();

    b.addCentralRoom(7, 5);
    b.addPaths(6);
    b.addChambers(4);
    b.addItems(5);
    b.addWeapons(3);
}

void buildSimpleDungeon(DungeonBuilder& b) {

    b.filled();

    b.addCentralRoom(10, 10);
    b.addItems(4);
}