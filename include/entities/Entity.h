#pragma once

class Entity {
public:
    Entity(int hp, int damage, int agility);
    virtual ~Entity() = default;
    virtual int getDamage() const { return damage_; }
    int getHp() const { return hp_; }
    bool isDead() const { return hp_ <= 0; }
    virtual void takeDamage(int damage);
    virtual int getRange() const {return rangeMelee_; }
    bool dodges() const;
protected:
    static constexpr int kBaseMissChange = 5;
    static constexpr double kAgilityDodgeMultiplier = 1.5;

    int hp_;
    int damage_;
    int agility_;
    int rangeMelee_;
};