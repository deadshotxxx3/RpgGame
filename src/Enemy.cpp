#include "Enemy.h"

void Enemy::takeDamage(int damage) {
    Entity::takeDamage(damage);
    combatState = Status::CHASE;
}