#include "entities/Player.h"
#include <algorithm>
#include <random>

void Player::switchCombatMode(){
    if (combatMode_ == CombatMode::MELEE) combatMode_ = CombatMode::RANGED;
    else combatMode_ = CombatMode::MELEE;
}


int Player::getDamage() const {
    int baseDamage = (combatMode_ == CombatMode::MELEE) ? damage_ : rangedDamage_;
    return applyCritical(baseDamage);
}


void Player::takeDamage(int damage) {
    int reducedDamage = std::max(0, damage - defense_);
    Entity::takeDamage(reducedDamage);
}

int Player::getRange() const {
    if (combatMode_ == CombatMode::MELEE) return rangeMelee_;
    else return rangedAttackRange_;
}

void Player::advanceTurn(){
    isSlowed_ = false;
}