#include "../include/princess.h"
#include "../include/constants.h"

Princess::Princess(const Point& pos, const std::string& name) : NPC(pos, NPCType::PRINCESS, name, GameConstants::NPCParams::PRINCESS_MOVE, GameConstants::NPCParams::PRINCESS_KILL) {}
