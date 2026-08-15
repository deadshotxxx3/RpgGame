#include "entities/Entity.h"
#include <algorithm>
#include <random>

Entity::Entity(int hp, int damage, int agility) : hp_(hp), damage_(damage),
                                    agility_(agility),rangeMelee_(1) {}

void Entity::takeDamage(int damage) {
    
    hp_ = std::max(0, hp_ - damage);
}


bool Entity::dodges() const {
    int totalMissChange = kBaseMissChange + static_cast<int>(agility_ * kAgilityDodgeMultiplier); 

    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> distrib(1, 100);

    return distrib(gen) <= totalMissChange; 
}