#pragma once
#include <string>
class Player;
class Map;

class Command {
public:
    virtual ~Command() = default;

    virtual void execute(Player& player, Map& map, bool& gameIsRunning, std::string& message) = 0;


    virtual std::string getKey() const = 0;
    virtual std::string getDescription() const = 0;
};