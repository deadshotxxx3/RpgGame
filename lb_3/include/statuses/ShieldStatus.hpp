#ifndef ROBOT_GAME_STATUSES_SHIELD_STATUS_HPP_
#define ROBOT_GAME_STATUSES_SHIELD_STATUS_HPP_

#include "statuses/IStatus.hpp"

class ShieldStatus : public IStatus {
public:
	explicit ShieldStatus(int amount);

	StatusType getType() const override { return StatusType::SHIELD; }
	std::string getName() const override { return "Щит"; }
	int getValue() const override { return amount_; }
	std::vector<int> getParameters() const override { return {amount_}; }

	void onApply(Robot&) override {}
	void stack(const IStatus& other) override { amount_ += other.getValue(); }
	void onTurnEnd(Robot&) override {}
	bool isExpired() const override { return amount_ <= 0; }

	bool blocksMovement() const override { return false; }
	bool blocksAbility() const override { return false; }
	int absorbDamage(int damage) override;
	int getDamageBonus() const override { return 0; }

private:
	int amount_;
};

#endif
