#include "Enemy.h"

#include <algorithm>

Enemy::Enemy(const EnemyData& data)
    : initialData_(data) {
    Init();
}

void Enemy::Init() {
    hp_ = initialData_.hp;
    mp_ = initialData_.mp;
}

void Enemy::Reset() {
    Init();
}

int Enemy::GetId() const {
    return initialData_.id;
}

const std::string& Enemy::GetName() const {
    return initialData_.name;
}

int Enemy::GetHp() const {
    return hp_;
}

int Enemy::GetMaxHp() const {
    return initialData_.hp;
}

int Enemy::GetMp() const {
    return mp_;
}

int Enemy::GetMaxMp() const {
    return initialData_.mp;
}

int Enemy::GetAttack() const {
    return initialData_.attack;
}

int Enemy::GetDefense() const {
    return initialData_.defense;
}

int Enemy::GetSpeed() const {
    return initialData_.speed;
}

int Enemy::GetCriticalRate() const {
    return initialData_.criticalRate;
}

int Enemy::GetGold() const {
    return initialData_.gold;
}

int Enemy::GetExp() const {
    return initialData_.exp;
}

void Enemy::TakeDamage(int damage) {
    if (damage <= 0 || IsDead()) {
        return;
    }

    hp_ = std::max(0, hp_ - damage);
}

bool Enemy::IsDead() const {
    return hp_ <= 0;
}