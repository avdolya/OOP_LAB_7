#pragma once
#include "./npc.h"

class Dragon : public NPC {
public:
    Dragon(const Point& pos, const std::string& name);
};