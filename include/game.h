#pragma once
#include "factory.h"
#include "constants.h"
#include <thread>
#include <mutex>
#include <iostream> 
#include <shared_mutex>
#include <atomic>
#include <vector>
#include <memory>
class Game {
    private:
        std::vector<std::shared_ptr<NPC>> npcs;
        // несоклько потоков читают но только один пишет
        mutable std::shared_mutex npcs_mutex; 
        mutable std::mutex cout_mutex;
        std::thread movement_thread;
        std::thread battle_thread;
        std::atomic<bool> game_running;

    public:
        Game();
        ~Game();
        void start();
        void stop();

    private:
    void initialize_npcs();
    void movement_loop();
    void battle_loop();
    void print_map() const;
    void print_survivors() const;
    void safe_print(const std::string& msg) const;
    
    void process_battles();
    bool fight(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender);

};