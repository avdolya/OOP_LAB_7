#include "../include/dragon.h"
#include "../include/constants.h"

Dragon::Dragon(const Point& pos, const std::string& name) : NPC(pos, NPCType::DRAGON, name, GameConstants::NPCParams::DRAGON_MOVE, GameConstants::NPCParams::DRAGON_KILL) {}
