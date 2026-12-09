#ifndef ROBOT_GAME_STATUSES_BURNING_STATUS_HPP_
#define ROBOT_GAME_STATUSES_BURNING_STATUS_HPP_

#include "statuses/IStatus.hpp"

class BurningStatus : public IStatus {
public:
	explicit BurningStatus(int turns);

	StatusType getType() const override { return StatusType::BURNING; }
	std::string getName() const override { return "Горение"; }
	int getValue() const override { return turns_; }
	std::vector<int> getParameters() const override { return {turns_}; }

	void onApply(Robot&) override {}
	void stack(const IStatus& other) override { turns_ += other.getValue(); }
	void onTurnEnd(Robot& robot) override;
	bool isExpired() const override { return turns_ <= 0; }

	bool blocksMovement() const override { return false; }
	bool blocksAbility() const override { return false; }
	int absorbDamage(int damage) override { return damage; }
	int getDamageBonus() const override { return 0; }

private:
	int turns_;
};

#endif
