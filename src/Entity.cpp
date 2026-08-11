#include "Entity.h"
#include <algorithm>

Entity::Entity(int hp, int damage) : hp_(hp), damage_(damage),
                                    rangeMelee_(2), agility(0) {}

void Entity::takeDamage(int damage) {
    
    hp_ = std::max(0, hp_ - damage);
}