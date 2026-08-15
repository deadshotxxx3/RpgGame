#pragma once

class Entity {
public:
    Entity(int hp, int damage, int agility, int lucky);
    virtual ~Entity() = default;
    virtual int getDamage() const { return applyCritical(damage_); }
    int getHp() const { return hp_; }
    bool isDead() const { return hp_ <= 0; }
    virtual void takeDamage(int damage);
    virtual int getRange() const {return rangeMelee_; }
    bool dodges() const;
    

protected:
    int applyCritical(int baseDamage) const;    

    static constexpr int kBaseMissChange = 5;
    static constexpr double kAgilityDodgeMultiplier = 1.5;
    static constexpr int kBaseCritChance = 1;
    static constexpr double kCritChanceMultiplier = 1.0;

    int hp_;
    int damage_;
    int agility_;
    int lucky_;
    int rangeMelee_;
};