#include "InstructionBuilder.h"

InstructionBuilder& InstructionBuilder::addMovementInstructions() {
    lines.push_back("WASD - Move");
    return *this;
}

InstructionBuilder& InstructionBuilder::addItemInstructions() {
    if (context.hasItems) {
        lines.push_back("E    - Pick up item");
        lines.push_back("X    - Drop item");
    }
    return *this;
}

InstructionBuilder& InstructionBuilder::addWeaponInstructions() {
    if (context.hasWeapons) {
        lines.push_back("1-9  - Equip/unequip weapon");
    }
    return *this;
}

InstructionBuilder& InstructionBuilder::addGeneralInstructions() {
    lines.push_back("Q    - Quit game");
    return *this;
}