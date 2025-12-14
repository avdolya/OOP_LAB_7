#pragma once
#include "./npc.h"


class Knight : public NPC {
public:
    Knight(const Point& pos, const std::string& name);
};