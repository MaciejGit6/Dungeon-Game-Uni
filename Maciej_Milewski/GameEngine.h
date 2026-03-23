#pragma once
#include "Player.h"
#include "Map.h"
#include "Command.h"
#include <unordered_map>
#include "DungeonContext.h"
#include "InstructionBuilder.h"

#include "Utils.h" 


class GameEngine {
private:
    Player player;
    Map gameMap;
    bool gameIsRunning;
    DungeonContext dungeonContext;
    std::vector<std::string> instructions;


    void drawSideUI(int currentRow) const;
    std::unordered_map<char, std::unique_ptr<Command>> commands;
    std::string lastMessage;
public:
    GameEngine();

    bool isRunning() const;

    void drawFrame() const;

    void processUserInput();
};