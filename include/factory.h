#pragma once
#include "npc.h"
#include <memory>
#include <vector>
class NPCFactory {
public:
    static std::shared_ptr<NPC>create_random();
};
