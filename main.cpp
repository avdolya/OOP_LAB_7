#include "./include/game.h"
#include <iostream>

int main() {
    try {
        std::cout << "Параметры игры:" << std::endl;
        std::cout << "Карта: " << GameConstants::MAP_WIDTH << "x" << GameConstants::MAP_HEIGHT << std::endl;
        std::cout << "Время игры: " << GameConstants::GAME_DURATION_SECONDS << " секунд" << std::endl;
        std::cout << "NPC: " << GameConstants::TOTAL_NPCS << " штук" << std::endl;
        std::cout << "Типы: Принцесса, Дракон, Рыцарь" << std::endl;
        
        Game game;
        game.start();
        
        std::cout << "Программа завершена успешно" << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
}