#include "entities/Enemy.h"
#include <random>

void Enemy::takeDamage(int damage) {
    Entity::takeDamage(damage);
    combatState_ = Status::CHASE;
}

void Enemy::updateState(Point selfPosition, Point playerPosition) {
    if (selfPosition.distanceTo(playerPosition) <= chaseRadius_) {
        combatState_ = Status::CHASE;
    } else {
        combatState_ = Status::PATROL;
    }
}

Direction Enemy::moveTowardPlayer(Point selfPosition, Point playerPosition) const {
    int dx = playerPosition.x - selfPosition.x;
    int dy = playerPosition.y - selfPosition.y;

    if (std::abs(dx) >= std::abs(dy)) {
        return dx > 0 ? Direction::RIGHT : Direction::LEFT;
    }
    return dy > 0 ? Direction::UP : Direction::DOWN;
}

Direction Enemy::randomDirection() const {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(0, 3);

    switch (dist(gen)) {
        case 0: return Direction::UP;
        case 1: return Direction::DOWN;
        case 2: return Direction::LEFT;
        default: return Direction::RIGHT;
    }
}

Direction Enemy::decideMove(Point selfPosition, Point playerPosition) {
    updateState(selfPosition, playerPosition);

    if (combatState_ == Status::CHASE) {
        return moveTowardPlayer(selfPosition, playerPosition);
    }
    return randomDirection();
}