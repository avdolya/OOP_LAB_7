#include "../include/knight.h"
#include "../include/constants.h"

Knight::Knight(const Point& pos, const std::string& name) : NPC(pos, NPCType::KNIGHT, name, GameConstants::NPCParams::KNIGHT_MOVE, GameConstants::NPCParams::KNIGHT_KILL) {}
