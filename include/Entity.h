#pragma once

class Entity {
public:
    Entity(int hp, int damage);
    virtual ~Entity() = default;
    virtual int getDamage() const { return damage_; }
    int getHp() const { return hp_; }
    bool isDead() const { return hp_ <= 0; }
    virtual void takeDamage(int damage);
    virtual int getRange() const {return rangeMelee_; }
protected:
    int hp_;
    int damage_;
    int rangeMelee_;
    int agility;
};