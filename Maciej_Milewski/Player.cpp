#include "Player.h"

Player::Player(int startX, int startY)
    : x(startX), y(startY),
    strength(5), dexterity(5), health(100), luck(5), aggression(5), wisdom(5),
    coins(0), gold(0),
    leftHand(nullptr), rightHand(nullptr) {
}

void Player::moveUp() { y--; }
void Player::moveDown() { y++; }
void Player::moveLeft() { x--; }
void Player::moveRight() { x++; }
int Player::getX() const { return x; }
int Player::getY() const { return y; }

void Player::equipLeft(Item* item) { leftHand = item; }
void Player::equipRight(Item* item) { rightHand = item; }
void Player::clearHands() { leftHand = nullptr; rightHand = nullptr; }

void Player::addToInventory(std::unique_ptr<Item> item) {
    inventory.push_back(std::move(item));
}
void Player::addGold(int amount) { gold += amount; }
void Player::addCoins(int amount) { coins += amount; }

int Player::getGold() const { return gold; }

int Player::getCoins() const { return coins; }
const std::vector<std::unique_ptr<Item>>& Player::getInventory() const { return inventory; }
Item* Player::getLeftHand() const { return leftHand; }
Item* Player::getRightHand() const { return rightHand; }

void Player::Drop(Tile* targetTile, int opt) {
    if (targetTile == nullptr) return;
    if (opt < 0 || opt >= (int)inventory.size()) return;

    Item* item = inventory[opt].get();
    if (rightHand == item) rightHand = nullptr;
    if (leftHand == item) leftHand = nullptr;

    targetTile->addItem(std::move(inventory[opt]));
    inventory.erase(inventory.begin() + opt);
}