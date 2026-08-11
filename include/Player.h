#pragma once

#include "Entity.h"

enum class CombatMode { MELEE, RANGED };

class Player : public Entity{
public:
    Player(int hp, int damage): Entity(hp, damage) {}
    int getDamage() const override;
    void switchCombatMode();
    void takeDamage(int damage) override;
    int getRange() const override;



private:
    CombatMode combatMode_;
    int damageRange_;
    int rangeRange_ = 6;
    int defense_;
    int level_ = 0;
    int point_ = 0;
    // Inventory 

};
