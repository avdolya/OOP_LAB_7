#include "../include/npc.h"
#include "../include/constants.h"
#include <cstdlib>
#include <ctime> 
Point::Point() {
    this->x = 0;
    this->y = 0;
} 

Point::Point(int x, int y) {
    this->x = x;
    this->y = y;
}

void Point::setter_x(int x) { 
    this->x = x; 
}

void Point::setter_y(int y) { 
    this->y = y; 
}

int Point::getter_x() const { 
    return x; 
}
int Point::getter_y() const {
    return y; 
}

bool Point::is_within_bounds(int max_x, int max_y) const {
    return x >= 0 && x < max_x && y >= 0 && y < max_y;
}


double Point::distance_to(const Point& other) const {
    return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
}

NPC::NPC(const Point& pos, NPCType type, const std::string& name, int move_dist, int kill_dist) {
    this->position = pos;
    this->type = type; 
    this->alive = true;
    this->name = name;
    this->move_distance = move_dist;
    this->kill_distance = kill_dist;
}

Point NPC::get_position() const { 
    return position; 
}

NPCType NPC::get_type() const { 
    return type; 
}

std::string NPC::get_name() const { 
    return name; 
}

bool NPC::is_alive() const { 
    return alive; 
}

int NPC::get_move_distance() const { 
    return move_distance;
}

int NPC::get_kill_distance() const { 
    return kill_distance; 
}

void NPC::kill() { 
    alive = false; 
}

void NPC::move_random() {
    if (!alive) return;
    
    int dx = (std::rand() % (2 * move_distance + 1)) - move_distance;
    int dy = (std::rand() % (2 * move_distance + 1)) - move_distance;
    

    Point new_pos(position.getter_x() + dx, position.getter_y() + dy);
    

    if (new_pos.is_within_bounds(GameConstants::MAP_WIDTH, GameConstants::MAP_HEIGHT)) {
        position = new_pos;
    }
}

bool NPC::can_attack(const NPC& other) const {
    if (!alive || !other.alive) return false; 
    double dist = distance_to(other);
    return dist <= kill_distance;
}

bool NPC::is_within_bounds(int max_x, int max_y) const {
    return position.is_within_bounds(max_x, max_y);
}

double NPC::distance_to(const NPC& other) const {
    return position.distance_to(other.position);
}
