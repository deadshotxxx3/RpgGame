#include "entities/EnemyBuilding.h"

bool EnemyBuilding::tick() {
    counter_++;
    if (counter_ == spawnInterval_){
        counter_ = 0;
        return true;
    }
    return false;
}