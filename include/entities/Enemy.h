#pragma once
#include "entities/Entity.h"
#include "world/Point.h"
#include "core/Direction.h"

enum class Status {
    PATROL,
    CHASE,
};

class Enemy : public Entity {
public:
    Enemy(int hp, int damage, int agility): Entity(hp, damage,agility), combatState_(Status::PATROL) {}
    void takeDamage(int damage) override;
    Direction decideMove(Point selfPosition, Point playerPosition);

private:
    Status combatState_;
    int chaseRadius_ = 4;

    void updateState(Point selfPosition, Point playerPosition);
    Direction moveTowardPlayer(Point selfPosition, Point playerPosition) const;
    Direction randomDirection() const;
};