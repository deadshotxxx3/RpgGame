#ifndef ROBOT_GAME_STATUSES_OVERLOAD_STATUS_HPP_
#define ROBOT_GAME_STATUSES_OVERLOAD_STATUS_HPP_

#include "statuses/IStatus.hpp"

class OverloadStatus : public IStatus {
public:
	StatusType getType() const override { return StatusType::OVERLOAD; }
	std::string getName() const override { return "Перегрузка"; }
	int getValue() const override { return 1; }
	std::vector<int> getParameters() const override { return {}; }

	void onApply(Robot&) override {}
	void stack(const IStatus&) override {}
	void onTurnEnd(Robot&) override {}
	bool isExpired() const override { return false; }

	bool blocksMovement() const override { return false; }
	bool blocksAbility() const override { return true; }
	int absorbDamage(int damage) override { return damage; }
	int getDamageBonus() const override { return 0; }
};

#endif
