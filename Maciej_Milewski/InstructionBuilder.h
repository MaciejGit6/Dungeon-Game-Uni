#pragma once
#include <vector>
#include <string>
#include "DungeonContext.h"

class InstructionBuilder {
    const DungeonContext& context;
    std::vector<std::string> lines;
public:
    InstructionBuilder(const DungeonContext& context) : context(context) {}

    InstructionBuilder& addMovementInstructions();


    InstructionBuilder& addItemInstructions();
    InstructionBuilder& addWeaponInstructions();
    InstructionBuilder& addGeneralInstructions();

    const std::vector<std::string>& build() const { return lines; }
};