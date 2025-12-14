#include "../include/factory.h"
#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"
#include <random>
#include "../include/constants.h"
std::shared_ptr<NPC> NPCFactory::create_random() {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> type_dist(0, 2);
    NPCType type = static_cast<NPCType>(type_dist(gen));

    std::uniform_int_distribution<> pos_dist(0, GameConstants::MAP_WIDTH - 1);
    Point pos(pos_dist(gen), pos_dist(gen));

    static int counter = 0;
    std::string name = "NPC_" + std::to_string(++counter);

    switch(type) {
        case NPCType::PRINCESS:
            return std::make_shared<Princess>(pos, name);
        case NPCType::DRAGON:
            return std::make_shared<Dragon>(pos, name);
        case NPCType::KNIGHT:
            return std::make_shared<Knight>(pos, name);
    }
    return nullptr;
}