#pragma once
#include <iostream>
#include <string>
#include <cmath>

enum class NPCType { PRINCESS, DRAGON, KNIGHT };

class Point {
    private:
        int x;
        int y;
    public:
        Point();
        Point(int x, int y);
        void setter_x(int x);
        void setter_y(int y);
        int getter_x() const;
        int getter_y() const;
        bool is_within_bounds(int max_x, int max_y) const; // проверка выходит ли за границы карты 
        double distance_to(const Point& other) const;
};
class NPC {
    protected:
        Point position;
        NPCType type;
        bool alive;
        std::string name;
        int move_distance;
        int kill_distance;   
    public:
        NPC(const Point& pos, NPCType type, const std::string& name, int move_dist, int kill_dist);
        virtual ~NPC() = default;

        virtual Point get_position() const;
        NPCType get_type() const;
        std::string get_name() const;
        bool is_alive() const;
        int get_move_distance() const;
        int get_kill_distance() const;
        void kill();
        void move_random();
        bool can_attack(const NPC& other) const;
        bool is_within_bounds(int max_x, int max_y) const; 
        double distance_to(const NPC& other) const;
    
};