#pragma once

#include "entities/Entity.h"

enum class CombatMode { MELEE, RANGED };

class Player : public Entity{
public:
    Player(int hp, int damage, int agility, int lucky)
    : Entity(hp, damage,agility,lucky), 
      combatMode_(CombatMode::MELEE),
      rangedDamage_(1),
      defense_(0),
      isSlowed_(false) {}
    int getDamage() const override;
    void switchCombatMode();
    void takeDamage(int damage) override;
    int getRange() const override;
    void applySlow() {isSlowed_ = true; }
    bool isSlowed() const {return isSlowed_;}
    void advanceTurn();



private:
    CombatMode combatMode_;
    int rangedDamage_;
    int rangedAttackRange_ = 6;
    int defense_;
    bool isSlowed_;
    int level_ = 0; // для лабы 3
    int point_ = 0; // для лабы 3
    // Inventory 

};
