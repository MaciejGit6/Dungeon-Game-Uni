#pragma once
#include "Command.h"
#include "Player.h"
#include "Map.h"

class MoveUpCommand : public Command {
public:
    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        int nx = p.getX(), ny = p.getY() - 1;
        Tile* t = m.getTile(nx, ny);
        if (t && t->isPassable()) p.moveUp();
    }


    std::string getKey() const override { return "W"; }
    std::string getDescription() const override { return "Move up"; }
};



class MoveDownCommand : public Command {
public:

    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        int nx = p.getX(), ny = p.getY() + 1;
        Tile* t = m.getTile(nx, ny);
        if (t && t->isPassable()) p.moveDown();
    }
    std::string getKey() const override { return "S"; }

    std::string getDescription() const override { return "Move down"; }
};

class MoveLeftCommand : public Command {
public:
    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        int nx = p.getX() - 1, ny = p.getY();
        Tile* t = m.getTile(nx, ny);
        if (t && t->isPassable()) p.moveLeft();
    }
    std::string getKey() const override { return "A"; }
    std::string getDescription() const override { return "Move left"; }


};

class MoveRightCommand : public Command {
public:

    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        int nx = p.getX() + 1, ny = p.getY();
        Tile* t = m.getTile(nx, ny);
        if (t && t->isPassable()) p.moveRight();
    }

    std::string getKey() const override { return "D"; }
    std::string getDescription() const override { return "Move right"; }
};

class PickupCommand : public Command {
public:

    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        Tile* t = m.getTile(p.getX(), p.getY());

        auto& items = t->getItems();


        if (items.empty()) { msg = "Nothing to pick up."; return; }
        auto item = std::move(items.back());
        items.pop_back();
        bool destroy = item->onPickup(p);
        if (!destroy) p.addToInventory(std::move(item));
    }
    std::string getKey() const override { return "E"; }
    std::string getDescription() const override { return "Pick up item"; }
};

class DropCommand : public Command {
public:

    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        if (p.getInventory().empty()) { msg = "Inventory is empty."; return; }
        // ktory item 
        msg = "Drop which item? (1-" + std::to_string(p.getInventory().size()) + ") [ESC to cancel]";
    }

    std::string getKey() const override { return "X"; }
    std::string getDescription() const override { return "Drop item"; }
};

class EquipCommand : public Command {
public:


    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        if (p.getInventory().empty()) { msg = "Inventory is empty."; return; }
        msg = "Equip which item? (1-" + std::to_string(p.getInventory().size()) + ") [ESC to cancel]";
    }
    std::string getKey() const override { return "1-9"; }
    std::string getDescription() const override { return "Equip/use item"; }
};

class QuitCommand : public Command {
public:
    void execute(Player& p, Map& m, bool& running, std::string& msg) override {
        running = false;
    }

    std::string getKey() const override { return "Q"; }
    std::string getDescription() const override { return "Quit game"; }
};