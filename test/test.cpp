#include <gtest/gtest.h>

#include "../include/npc.h"
#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"
#include "../include/editor.h"
#include "../include/fightManager.h"
#include "../include/utils.h"

#include <fstream>
#include <chrono>

// ===== Utils =====

TEST(UtilsTest, RandomDirectionLengthNotExceed) {
    int length = 10;
    // Несколько итераций, чтобы уменьшить вероятность флуктуаций
    for (int i = 0; i < 100; ++i) {
        auto [dx, dy] = randomDirection(length);
        int r2 = dx * dx + dy * dy;
        // randomDirection использует cos/sin, длина не должна превышать length
        EXPECT_LE(r2, length * length);
    }
}

TEST(UtilsTest, GameIsOverUsesGameDurationSeconds) {
    using namespace std::chrono;

    auto now    = steady_clock::now();
    auto before = now - seconds(static_cast<int>(GAME_DURATION_SECONDS) - 1); // ещё не истекло
    auto after  = now - seconds(static_cast<int>(GAME_DURATION_SECONDS) + 1); // уже истекло

    EXPECT_FALSE(game_is_over(before));
    EXPECT_TRUE(game_is_over(after));
}

// ===== NPC =====

TEST(NPCTest, MoveClampsToBounds) {
    std::string name = "test";
    Princess p{name, 0, 0};

    // Уход сильно в минус
    p.move(-100, -100, 10, 10);
    auto [x1, y1] = p.position();
    EXPECT_EQ(x1, 0);
    EXPECT_EQ(y1, 0);

    // Уход сильно в плюс
    p.move(100, 100, 10, 10);
    auto [x2, y2] = p.position();
    EXPECT_EQ(x2, 10);
    EXPECT_EQ(y2, 10);
}

TEST(NPCTest, IsCloseUsesEuclideanDistance) {
    std::string name1 = "a";
    std::string name2 = "b";

    auto p1 = std::make_shared<Princess>(name1, 0, 0);
    auto p2 = std::make_shared<Princess>(name2, 3, 4); // расстояние = 5

    EXPECT_TRUE(p1->is_close(p2, 5));
    EXPECT_FALSE(p1->is_close(p2, 4));
}

TEST(NPCTest, AliveFlagChangesOnMustDie) {
    std::string name = "knight";
    Knight k{name, 5, 5};

    EXPECT_TRUE(k.is_alive());
    k.must_die();
    EXPECT_FALSE(k.is_alive());
}

TEST(NPCTest, CheckMoveDistances) {
    std::string name1 = "princess";
    std::string name2 = "knight";
    std::string name3 = "dragon";

    Princess p{name1, 0, 0};
    Knight k{name2, 0, 0};
    Dragon d{name3, 0, 0};

    EXPECT_EQ(p.moveDistance(), 1);
    EXPECT_EQ(k.moveDistance(), 30);
    EXPECT_EQ(d.moveDistance(), 50);
}

TEST(NPCTest, CheckKillDistances) {
    std::string name1 = "princess";
    std::string name2 = "knight";
    std::string name3 = "dragon";

    Princess p{name1, 0, 0};
    Knight k{name2, 0, 0};
    Dragon d{name3, 0, 0};

    EXPECT_EQ(p.killDistance(), 1);
    EXPECT_EQ(k.killDistance(), 10);
    EXPECT_EQ(d.killDistance(), 30);
}

// ===== Editor / factory =====

TEST(EditorTest, FactoryCreatesCorrectTypesAndPositions) {
    std::string n1 = "p";
    std::string n2 = "k";
    std::string n3 = "d";

    auto p = factory(PrincessType, n1, 1, 2);
    auto k = factory(KnightType, n2, 3, 4);
    auto d = factory(DragonType, n3, 5, 6);

    ASSERT_NE(p, nullptr);
    ASSERT_NE(k, nullptr);
    ASSERT_NE(d, nullptr);

    EXPECT_EQ(p->get_type(), PrincessType);
    EXPECT_EQ(k->get_type(), KnightType);
    EXPECT_EQ(d->get_type(), DragonType);

    EXPECT_EQ(p->position(), std::make_pair(1, 2));
    EXPECT_EQ(k->position(), std::make_pair(3, 4));
    EXPECT_EQ(d->position(), std::make_pair(5, 6));
}

TEST(EditorTest, SaveAndLoadRoundTripKeepsCount) {
    set_t array;

    std::string n1 = "p";
    std::string n2 = "k";
    std::string n3 = "d";

    array.insert(factory(PrincessType, n1, 1, 2));
    array.insert(factory(KnightType, n2, 3, 4));
    array.insert(factory(DragonType, n3, 5, 6));

    const std::string filename = "test_npcs.txt";
    save(array, filename);

    set_t loaded = load(filename);

    EXPECT_EQ(array.size(), loaded.size());
}

// ===== Fight Logic Tests =====

TEST(FightLogicTest, DragonCanKillPrincess) {
    std::string dragon_name = "dragon";
    std::string princess_name = "princess";
    
    auto dragon = std::make_shared<Dragon>(dragon_name, 0, 0);
    auto princess = std::make_shared<Princess>(princess_name, 0, 0);
    
    EXPECT_TRUE(princess->accept(dragon));
}

TEST(FightLogicTest, DragonCanKillKnight) {
    std::string dragon_name = "dragon";
    std::string knight_name = "knight";
    
    auto dragon = std::make_shared<Dragon>(dragon_name, 0, 0);
    auto knight = std::make_shared<Knight>(knight_name, 0, 0);
    
    EXPECT_TRUE(knight->accept(dragon));
}

TEST(FightLogicTest, DragonCannotKillDragon) {
    std::string dragon1_name = "dragon1";
    std::string dragon2_name = "dragon2";
    
    auto dragon1 = std::make_shared<Dragon>(dragon1_name, 0, 0);
    auto dragon2 = std::make_shared<Dragon>(dragon2_name, 0, 0);
    
    EXPECT_FALSE(dragon2->accept(dragon1));
}

TEST(FightLogicTest, KnightCanKillPrincess) {
    std::string knight_name = "knight";
    std::string princess_name = "princess";
    
    auto knight = std::make_shared<Knight>(knight_name, 0, 0);
    auto princess = std::make_shared<Princess>(princess_name, 0, 0);
    
    EXPECT_TRUE(princess->accept(knight));
}

TEST(FightLogicTest, KnightCanKillDragon) {
    std::string knight_name = "knight";
    std::string dragon_name = "dragon";
    
    auto knight = std::make_shared<Knight>(knight_name, 0, 0);
    auto dragon = std::make_shared<Dragon>(dragon_name, 0, 0);
    
    EXPECT_TRUE(dragon->accept(knight));
}

TEST(FightLogicTest, KnightCannotKillKnight) {
    std::string knight1_name = "knight1";
    std::string knight2_name = "knight2";
    
    auto knight1 = std::make_shared<Knight>(knight1_name, 0, 0);
    auto knight2 = std::make_shared<Knight>(knight2_name, 0, 0);
    
    EXPECT_FALSE(knight2->accept(knight1));
}

TEST(FightLogicTest, PrincessCannotKillAnyone) {
    std::string princess_name = "princess";
    std::string knight_name = "knight";
    std::string dragon_name = "dragon";
    
    auto princess = std::make_shared<Princess>(princess_name, 0, 0);
    auto knight = std::make_shared<Knight>(knight_name, 0, 0);
    auto dragon = std::make_shared<Dragon>(dragon_name, 0, 0);
    
    EXPECT_FALSE(knight->accept(princess));
    EXPECT_FALSE(dragon->accept(princess));
    
    auto princess2 = std::make_shared<Princess>("princess2", 0, 0);
    EXPECT_FALSE(princess2->accept(princess));
}

// ===== FightManager (базовый тест) =====

TEST(FightManagerTest, AddEventIsThreadSafeAndDoesNotThrow) {
    std::string n1 = "dragon";
    std::string n2 = "princess";

    auto attacker = factory(DragonType, n1, 0, 0);
    auto defender = factory(PrincessType, n2, 1, 1);

    EXPECT_NO_THROW({
        FightManager::get().add_event({attacker, defender});
    });
}

TEST(FightManagerTest, SingletonPatternWorks) {
    FightManager& manager1 = FightManager::get();
    FightManager& manager2 = FightManager::get();
    
    // Оба вызова должны возвращать один и тот же экземпляр
    EXPECT_EQ(&manager1, &manager2);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}