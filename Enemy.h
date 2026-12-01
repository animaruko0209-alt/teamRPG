#pragma once
#pragma once

#include "EnemyData.h"

class Enemy {
public:
    explicit Enemy(const EnemyData& data);
    virtual ~Enemy() = default;

    void Init();
    void Reset();

    int GetId() const;
    const std::string& GetName() const;

    int GetHp() const;
    int GetMaxHp() const;
    int GetMp() const;
    int GetMaxMp() const;
    int GetAttack() const;
    int GetDefense() const;
    int GetSpeed() const;
    int GetCriticalRate() const;
    int GetGold() const;
    int GetExp() const;

    void TakeDamage(int damage);
    bool IsDead() const;

private:
    EnemyData initialData_;
    int hp_ = 0;
    int mp_ = 0;
};