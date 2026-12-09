#ifndef ROBOT_GAME_STATUSES_ATTACK_BOOST_STATUS_HPP_
#define ROBOT_GAME_STATUSES_ATTACK_BOOST_STATUS_HPP_

#include "statuses/IStatus.hpp"

class AttackBoostStatus : public IStatus {
public:
	AttackBoostStatus(int bonus, int turns);

	StatusType getType() const override { return StatusType::ATTACK_BOOST; }
	std::string getName() const override { return "Усиление атаки"; }
	int getValue() const override { return turns_; }
	std::vector<int> getParameters() const override { return {bonus_, turns_}; }

	void onApply(Robot&) override {}
	void stack(const IStatus& other) override { turns_ += other.getValue(); }
	void onTurnEnd(Robot&) override { --turns_; }
	bool isExpired() const override { return turns_ <= 0; }

	bool blocksMovement() const override { return false; }
	bool blocksAbility() const override { return false; }
	int absorbDamage(int damage) override { return damage; }
	int getDamageBonus() const override { return bonus_; }

private:
	int bonus_;
	int turns_;
};

#endif
