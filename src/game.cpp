#include "../include/game.h"
#include <random>
#include <chrono>
#include <thread>
Game::Game(){
    this->game_running = false; 
    safe_print("Игра создана");
} 

Game::~Game() {
    stop();
}

void Game::safe_print(const std::string& msg) const {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << msg << std::endl;
}

void Game::initialize_npcs() {
    std::unique_lock lock(npcs_mutex); // захват мьютекса
    npcs.clear(); // критическая секция 
    for (int i = 0; i < GameConstants::TOTAL_NPCS; ++i) {
        auto npc = NPCFactory::create_random();
        if (npc) {
            npcs.push_back(npc);
        }
    }
    safe_print("Создано " + std::to_string(npcs.size()) + " NPC");
}

void Game::print_map() const {
    std::shared_lock lock(npcs_mutex); // несколько потоков читают один пишет
    int alive_count = 0;
    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            alive_count++;
            auto pos = npc->get_position();
            std::string type_str;
            switch(npc->get_type()) {
                case NPCType::PRINCESS: type_str = "P"; break;
                case NPCType::DRAGON: type_str = "D"; break;
                case NPCType::KNIGHT: type_str = "K"; break;
            }
            safe_print(type_str + " " + npc->get_name() + " (" + std::to_string(pos.getter_x()) + "," + std::to_string(pos.getter_y()) + ") " + "move=" + std::to_string(npc->get_move_distance()) + " kill=" + std::to_string(npc->get_kill_distance()));
        }
    }
    safe_print("Живых NPC: " + std::to_string(alive_count));
}

bool Game::fight(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dice(1, 6);
    int attack_power = dice(gen);
    int defense_power = dice(gen);

    safe_print(attacker->get_name() + " атакует " + defender->get_name() + " (атака: " + std::to_string(attack_power) + " vs защита: " + std::to_string(defense_power) + ")");
    if (attack_power > defense_power) {
        defender->kill();
        safe_print(defender->get_name() + " убит!");
        return true;
    }
    safe_print(defender->get_name() + " защитился!");
    return false;
    
}

void Game::process_battles() {
    std::unique_lock lock(npcs_mutex); // блокируем доступ к npc друшим потокам
    for (size_t i = 0; i < npcs.size(); ++i) {
        auto& attacker = npcs[i];
        if (!attacker->is_alive()) continue;
        for (size_t j = i + 1; j < npcs.size(); ++j) {
            auto& defender = npcs[j];
            if (!defender->is_alive()) continue;
            if (attacker->can_attack(*defender) || defender->can_attack(*attacker)) {
                if (rand() % 2 == 0) {
                    fight(attacker, defender);
                } else {
                    fight(defender, attacker);
                }
            }
        }
    }
}

void Game::movement_loop() {
    while (game_running) {
        {
            std::unique_lock lock(npcs_mutex);
            
            for (auto& npc : npcs) {
                if (npc->is_alive()) {
                    npc->move_random();
                }
            }
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
}

void Game::battle_loop() {
    while (game_running) {
        process_battles();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Game::print_survivors() const {
    std::shared_lock lock(npcs_mutex);
    int count = 0;
    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            count++;
            safe_print(npc->get_name() + " - " + 
                      (npc->get_type() == NPCType::PRINCESS ? "Принцесса" :
                       npc->get_type() == NPCType::DRAGON ? "Дракон" : "Рыцарь"));
        }
    }  
    safe_print("Всего выжило: " + std::to_string(count));
}


void Game::start() {
    safe_print("ЗАПУСК ИГРЫ");
    game_running = true;
    initialize_npcs();
    movement_thread = std::thread([this]() { movement_loop(); });
    battle_thread = std::thread([this]() { battle_loop(); });
    auto start_time = std::chrono::steady_clock::now();
    int second = 0;
    
    while (game_running) {
        safe_print("\n--- Секунда " + std::to_string(++second) + " ---");
        print_map();
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        auto now = std::chrono::steady_clock::now();
        if (now - start_time > std::chrono::seconds(GameConstants::GAME_DURATION_SECONDS)) {
            game_running = false;
        }
    }
    movement_thread.join();
    battle_thread.join();
    print_survivors();
    safe_print("ИГРА ЗАВЕРШЕНА");
}


void Game::stop() {
    game_running = false;
    
    if (movement_thread.joinable()) movement_thread.join();
    if (battle_thread.joinable()) battle_thread.join();
}