#pragma once
#include "./npc.h"


class Princess : public NPC {
    public:
        Princess(const Point& pos, const std::string& name);
};