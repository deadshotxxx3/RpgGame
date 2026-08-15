#pragma once
#include "entities/Enemy.h"

class EnemyBuilding {
public:
    EnemyBuilding(int cntEnemiesSpawn, int spawnInterval, int hp,
                  int enemyHp, int enemyDamage, int enemyAgility,
                  int enemyLucky);

    void takeDamage(int damage);
    bool isDead() const {return hpBuild_ <= 0; }
    int getEnemiesToSpawnCount() const { return cntEnemiesSpawn_; }
    bool tick();
    Enemy createEnemy() const;

private:
    int hpBuild_;
    int cntEnemiesSpawn_;
    int spawnInterval_;
    int counter_;
    int enemyHp_;
    int enemyDamage_;
    int enemyAgility_;
    int enemyLucky_;
};