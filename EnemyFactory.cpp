#include "EnemyFactory.h"

#include <array>

namespace {

    const std::array<EnemyData, 10> enemyDataList = { {
            // ID, –¼‘O,        HP, MP, ATK, DEF, SPD, CRIT, Gold, EXP
            { 1, "Slime",       12,  2,   5,   1,   3,    5,    3,   2},
            { 2, "Goblin",      20,  4,   8,   3,   7,   10,    8,   5},
            { 3, "Bat",         14,  3,   6,   1,  13,   15,    5,   4},
            { 4, "Wolf",        26,  5,  10,   3,  12,   15,   10,   8},
            { 5, "Skeleton",    28,  4,   9,   6,   5,    8,   12,  10},
            { 6, "Orc",         38,  4,  14,   7,   4,   10,   18,  14},
            { 7, "Mage",        24, 12,   8,   2,   8,   12,   20,  16},
            { 8, "Dragon",      70, 16,  19,   9,  10,   20,   50,  40},
            { 9, "Golem",       55,  0,  16,  12,   2,    5,   30,  25},
            {10, "Ghost",       32, 14,  12,   4,  11,   18,   25,  20},
        } };

} // namespace

std::unique_ptr<Enemy> EnemyFactory::CreateEnemy(int id) {
    for (const EnemyData& data : enemyDataList) {
        if (data.id == id) {
            return CreateEnemy(data);
        }
    }

    return nullptr;
}

std::unique_ptr<Enemy> EnemyFactory::CreateEnemy(const EnemyData& data) {
    return std::make_unique<Enemy>(data);
}