#pragma once
#pragma once

#include <memory>

#include "Enemy.h"

class EnemyFactory {
public:
    static std::unique_ptr<Enemy> CreateEnemy(int id);
    static std::unique_ptr<Enemy> CreateEnemy(const EnemyData& data);
};