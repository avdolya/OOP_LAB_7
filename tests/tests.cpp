#include <gtest/gtest.h>
#include "../include/factory.h"
#include "../include/npc.h"
#include "../include/constants.h"
#include "../include/dragon.h"
#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/game.h"
#include <thread>
#include <atomic>


TEST(GameTest, GameInitialization) {
    Game game;
    SUCCEED();
}


TEST(NPCTest, NPCCreation) {
    auto npc = NPCFactory::create_random();
    ASSERT_NE(npc, nullptr);

    NPCType type = npc->get_type();
    EXPECT_TRUE(type == NPCType::PRINCESS || 
                type == NPCType::DRAGON || 
                type == NPCType::KNIGHT);
    Point pos = npc->get_position();
    EXPECT_GE(pos.getter_x(), 0);
    EXPECT_LT(pos.getter_x(), GameConstants::MAP_WIDTH);
    EXPECT_GE(pos.getter_y(), 0);
    EXPECT_LT(pos.getter_y(), GameConstants::MAP_HEIGHT);
}

TEST(NPCTest, NPCMovement) {
    Point startPos(50, 50);
    NPC npc(startPos, NPCType::KNIGHT, "Test_Knight", 10, 5);

    EXPECT_TRUE(npc.is_alive());
    Point pos1 = npc.get_position();
    npc.move_random();
    Point pos2 = npc.get_position();
    EXPECT_TRUE(pos2.is_within_bounds(100, 100));

    npc.kill();
    EXPECT_FALSE(npc.is_alive());
    Point pos3 = npc.get_position();
    npc.move_random();
    Point pos4 = npc.get_position();
    EXPECT_EQ(pos3.getter_x(), pos4.getter_x());
    EXPECT_EQ(pos3.getter_y(), pos4.getter_y());
}

TEST(NPCTest, MapBoundaries) {
    NPC edge_npc(Point(99, 99), NPCType::DRAGON, "Edge_Dragon", 50, 30);
    for (int i = 0; i < 20; ++i) {
        edge_npc.move_random();
        Point pos = edge_npc.get_position();
        EXPECT_GE(pos.getter_x(), 0);
        EXPECT_LT(pos.getter_x(), 100);
        EXPECT_GE(pos.getter_y(), 0);
        EXPECT_LT(pos.getter_y(), 100);
    }
}

TEST(GameTest, CombatMechanics) {
    auto attacker = std::make_shared<NPC>(
        Point(0, 0), 
        NPCType::DRAGON, 
        "Attacker", 
        50, 30
    );
    auto defender = std::make_shared<NPC>(
        Point(15, 0), 
        NPCType::PRINCESS, 
        "Defender", 
        1, 1
    );
    EXPECT_TRUE(attacker->can_attack(*defender));
    EXPECT_TRUE(attacker->is_alive());
    EXPECT_TRUE(defender->is_alive());
    defender->kill();
    EXPECT_FALSE(defender->is_alive());
    EXPECT_FALSE(defender->can_attack(*attacker));
    Point initialPos = defender->get_position();
    defender->move_random();
    Point finalPos = defender->get_position();
    EXPECT_EQ(initialPos.getter_x(), finalPos.getter_x());
    EXPECT_EQ(initialPos.getter_y(), finalPos.getter_y());
    SUCCEED(); 
}


TEST(NPCTest, AttackDistances) {
    Princess princess(Point(0, 0), "Princess");
    Dragon dragon(Point(0, 0), "Dragon");
    Knight knight(Point(0, 0), "Knight");
    EXPECT_EQ(princess.get_move_distance(), 1);
    EXPECT_EQ(princess.get_kill_distance(), 1);
    EXPECT_EQ(dragon.get_move_distance(), 50);
    EXPECT_EQ(dragon.get_kill_distance(), 30);
    EXPECT_EQ(knight.get_move_distance(), 30);
    EXPECT_EQ(knight.get_kill_distance(), 10);
}

TEST(GameTest, ThreadCreation) {
    std::atomic<bool> thread1_done{false};
    std::atomic<bool> thread2_done{false};
    std::atomic<bool> thread3_done{false};
    std::thread t1([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        thread1_done = true;
    });
    std::thread t2([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        thread2_done = true;
    });
    std::thread t3([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        thread3_done = true;
    });
    t1.join();
    t2.join();
    t3.join();
    EXPECT_TRUE(thread1_done);
    EXPECT_TRUE(thread2_done);
    EXPECT_TRUE(thread3_done);
}


TEST(GameTest, ResourceSharing) {
    std::shared_ptr<NPC> shared_npc = std::make_shared<NPC>(
        Point(50, 50), 
        NPCType::KNIGHT, 
        "Shared_Knight", 
        10, 5
    );
    std::atomic<int> read_count{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&, i]() {
            for (int j = 0; j < 10; ++j) {
                auto pos = shared_npc->get_position();
                auto type = shared_npc->get_type();
                read_count++;
                EXPECT_TRUE(pos.is_within_bounds(100, 100));
                EXPECT_TRUE(type == NPCType::KNIGHT);
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    EXPECT_EQ(read_count.load(), 50);
}

TEST(GameTest, GameDuration) {
    EXPECT_EQ(GameConstants::GAME_DURATION_SECONDS, 30);
    auto start = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    auto end = std::chrono::steady_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    EXPECT_GE(duration.count(), 100);
}

TEST(IntegrationTest, MainRequirements) {
    Game game;
    auto npc1 = NPCFactory::create_random();
    auto npc2 = NPCFactory::create_random();
    ASSERT_NE(npc1, nullptr);
    ASSERT_NE(npc2, nullptr);
    EXPECT_GT(npc1->get_move_distance(), 0);
    EXPECT_GT(npc1->get_kill_distance(), 0);
    Point pos = npc1->get_position();
    EXPECT_TRUE(pos.is_within_bounds(100, 100));
    EXPECT_TRUE(npc1->is_alive());
    npc1->kill();
    EXPECT_FALSE(npc1->is_alive());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    return RUN_ALL_TESTS();
}