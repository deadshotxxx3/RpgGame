#pragma once

class EnemyBuilding {
public:
    EnemyBuilding(int cntEnemiesSpawn,int tick): cntEnemiesSpawn_(cntEnemiesSpawn), counter_(0), spawnInterval_(tick) {}
    int getEnemiesToSpawnCount() const { return cntEnemiesSpawn_; }
    bool tick();

private:
    int cntEnemiesSpawn_;
    int counter_;
    int spawnInterval_;
};