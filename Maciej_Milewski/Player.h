#pragma once
#include <vector>
#include <memory>
#include "Item.h"
#include "Tile.h"
class Tile;
//------------------------------------------------------------
//WAŻNE:
//w emailu do Pana wytłumaczyłem 
// dlaczego nie udało mi się zamienić raw pointerów 
// na unique ptr w leftHand oraz righthand
//Muszę jednak podkreślić,
// że zabezpieczyłem logikę zmian w leftHand i rightHand 
// więc nie dochodzi już do bugów,
// z powodów których miałem zamienić raw pointery
//------------------------------------------------------------

class Player {
private:
    int x, y;
    int strength, dexterity, health, luck, aggression, wisdom;
    int coins, gold;

    Item* leftHand;
    Item* rightHand;
    std::vector<std::unique_ptr<Item>> inventory;

public:
    Player(int startX = 1, int startY = 1); //w wersji z dziurą w scianie zmienic na (0,0)

    void moveUp(); void moveDown(); void moveLeft(); void moveRight();
    int getX() const; int getY() const;

    void equipLeft(Item* item);
    void equipRight(Item* item);
    void clearHands();

    void addToInventory(std::unique_ptr<Item> item);
    void addGold(int amount);
    void addCoins(int amount);

    int getGold() const;
    int getCoins() const;
    const std::vector<std::unique_ptr<Item>>& getInventory() const;

    Item* getLeftHand() const;
    Item* getRightHand() const;

    void Drop(Tile* targetTile, int opt = -1);
};