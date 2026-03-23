#include "GameEngine.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <memory>
#include "UnusableItem.h"
#include "Sword.h"
#include "CurrencyItem.h"
#include "GreatSword.h"
#include "Axe.h"
#include "DungeonBuilder.h"
#include "DungeonStrategies.h"
#include "Commands.h"



using namespace std;

GameEngine::GameEngine() {
    gameIsRunning = true;
    srand(time(0));

    DungeonBuilder builder(gameMap, dungeonContext);
    buildDungeonGrounds(builder);
    //buildSimpleDungeon(builder); //mapa z jednym pokojem po srodku 10x10

    auto spawn = gameMap.findPassableTile();
    player = Player(spawn.first, spawn.second);

    InstructionBuilder ib(dungeonContext);
    ib.addMovementInstructions();
    ib.addItemInstructions();
    ib.addWeaponInstructions();
    ib.addGeneralInstructions();
    instructions = ib.build();


    commands['w'] = std::make_unique<MoveUpCommand>();
    commands['s'] = std::make_unique<MoveDownCommand>();
    commands['a'] = std::make_unique<MoveLeftCommand>();
    commands['d'] = std::make_unique<MoveRightCommand>();
    commands['e'] = std::make_unique<PickupCommand>();
    commands['x'] = std::make_unique<DropCommand>();
    commands['q'] = std::make_unique<QuitCommand>();
}

bool GameEngine::isRunning() const {
    return gameIsRunning;
}

void GameEngine::processUserInput() {
    char input = tolower(_getch());
    lastMessage = "";


    if (input >= '1' && input <= '9') {
        int index = input - '1';
        if (index < (int)player.getInventory().size())
            player.getInventory()[index]->onEquip(player);
        else
            lastMessage = "No item in slot " + std::string(1, input) + ".";
        return;
    }

    auto it = commands.find(input);
    if (it != commands.end()) {
        it->second->execute(player, gameMap, gameIsRunning, lastMessage);


        if (input == 'x' && !player.getInventory().empty()) {
            drawFrame();
            char choice = _getch();
            lastMessage = "";
            if (choice >= '1' && choice <= '9') {
                int index = choice - '1';
                if (index < (int)player.getInventory().size()) {
                    Tile* t = gameMap.getTile(player.getX(), player.getY());
                    player.Drop(t, index);
                }
                else {
                    lastMessage = "Invalid slot.";
                }
            }
            else {
                lastMessage = "Drop cancelled.";
            }
        }
    }
    else {
        lastMessage = std::string("Unknown key: '") + input + "'. Press Q to quit.";
    }
}

void GameEngine::drawFrame() const {
    cout << "\033[H";

    for (int y = 0; y < gameMap.getHeight(); ++y) {
        for (int x = 0; x < gameMap.getWidth(); ++x) {
            if (x == player.getX() && y == player.getY())
                cout << "P";
            else
                cout << gameMap.getTile(x, y)->getSymbol();
        }
        drawSideUI(y);
        cout << "\n";
    }

    cout << "\n";
    for (const auto& line : instructions)
        cout << line << "  ";
    cout << "\n";

    const int MSG_WIDTH = 60;
    string padded = lastMessage;
    padded += string(MSG_WIDTH - min((int)padded.size(), MSG_WIDTH), ' ');
    cout << padded << "\n";
}

void GameEngine::drawSideUI(int currentRow) const {
    string spacing = "   |   ";
    string line = "";

    if (currentRow == 1) {
        line = spacing + "--- PLAYER STATS ---";
    }
    else if (currentRow == 2) {
        line = spacing + "Gold: " + to_string(player.getGold()) + "  Coins: " + to_string(player.getCoins());
    }
    else if (currentRow == 4) {
        line = spacing + "--- EQUIPMENT ---";
    }
    else if (currentRow == 5) {
        Item* left = player.getLeftHand();
        line = spacing + "Left Hand:  " + (left ? left->getName() : "Empty");
    }
    else if (currentRow == 6) {
        Item* right = player.getRightHand();
        line = spacing + "Right Hand: " + (right ? right->getName() : "Empty");
    }
    else if (currentRow == 8) {
        line = spacing + "--- INVENTORY ---";
    }
    else if (currentRow >= 9 && currentRow < 9 + player.getInventory().size()) {
        int invIndex = currentRow - 9;
        line = spacing + to_string(invIndex + 1) + ". " + player.getInventory()[invIndex]->getName();
    }
    else if (currentRow == 18) {
        Tile* currentTile = gameMap.getTile(player.getX(), player.getY());
        line = spacing + "Standing on: ";
        if (!currentTile->getItems().empty()) {
            line += currentTile->getItems().back()->getName() + " ";
        }
        else {
            line += "Nothing ";
        }
        line += "(" + to_string(player.getX()) + "," + to_string(player.getY()) + ")";
    }

    const int SIDE_UI_WIDTH = 45; //czyszczenie UI wcxesniej bylo 40 -> za krótkie
    string padded = line;
    if ((int)padded.size() < SIDE_UI_WIDTH)
        padded += string(SIDE_UI_WIDTH - padded.size(), ' ');
    cout << padded;
}