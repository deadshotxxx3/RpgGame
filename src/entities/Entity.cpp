#include "entities/Entity.h"
#include <algorithm>
#include <random>
#include <stdexcept>

Entity::Entity(int hp, int damage, int agility, int lucky)
    : hp_(hp), 
      damage_(damage),
      agility_(agility),
      lucky_(lucky),
      rangeMelee_(1) {
    if (hp <= 0) throw std::invalid_argument("Entity: hp must be > 0");
    if (damage <= 0) throw std::invalid_argument("Entity: damage must be > 0");
    if (agility < 0) throw std::invalid_argument("Entity: agility must be >= 0");
    if (lucky < 0) throw std::invalid_argument("Entity: lucky must be >= 0");
}


int Entity::applyCritical(int baseDamage) const {
    int totalCritChance = kBaseCritChance + static_cast<int>(kCritChanceMultiplier * lucky_);

    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> distrib(1, 100);

    if (distrib(gen) <= totalCritChance) {
        return baseDamage * 2;
    }
    return baseDamage;
}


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