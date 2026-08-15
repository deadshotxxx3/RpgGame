#include "entities/EnemyBuilding.h"
#include <algorithm>

bool EnemyBuilding::tick() {
    counter_++;
    if (counter_ == spawnInterval_) {
        counter_ = 0;
        return true;
    }
    return false;
}

void EnemyBuilding::takeDamage(int damage) {
    hpBuild_ = std::max(0, hpBuild_ - damage);
}

Enemy EnemyBuilding::createEnemy() const {
    return Enemy(enemyHp_, enemyDamage_, enemyAgility_, enemyLucky_);
}