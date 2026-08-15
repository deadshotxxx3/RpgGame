#include "entities/EnemyBuilding.h"
#include <algorithm>
#include <stdexcept>

EnemyBuilding::EnemyBuilding(int cntEnemiesSpawn, int spawnInterval, int hp,
              int enemyHp, int enemyDamage, int enemyAgility,
              int enemyLucky)
    : hpBuild_(hp),
      cntEnemiesSpawn_(cntEnemiesSpawn),
      spawnInterval_(spawnInterval),
      counter_(0),
      enemyHp_(enemyHp),
      enemyDamage_(enemyDamage),
      enemyAgility_(enemyAgility),
      enemyLucky_(enemyLucky) {
    if (hp <= 0) throw std::invalid_argument("EnemyBuilding: hp must be > 0");
    if (spawnInterval <= 0) throw std::invalid_argument("EnemyBuilding: spawnInterval must be > 0");
    if (cntEnemiesSpawn <= 0) throw std::invalid_argument("EnemyBuilding: cntEnemiesSpawn must be > 0");
    if (enemyHp <= 0) throw std::invalid_argument("EnemyBuilding: enemyHp must be > 0");
    if (enemyDamage <= 0) throw std::invalid_argument("EnemyBuilding: enemyDamage must be > 0");
    if (enemyAgility < 0) throw std::invalid_argument("EnemyBuilding: enemyAgility must be >= 0");
    if (enemyLucky < 0) throw std::invalid_argument("EnemyBuilding: enemyLucky must be >= 0");
}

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