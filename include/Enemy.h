#pragma once

#include "Entity.h"

enum class Status {
    PATROL,
    CHASE,
};


class Enemy : public Entity{
public:
    Enemy(int hp, int damage): Entity(hp, damage), combatState_(Status::PATROL) {}
    void takeDamage(int damage) override;
private:
    Status combatState_;
};