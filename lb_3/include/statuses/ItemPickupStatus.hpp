#ifndef ROBOT_GAME_STATUSES_ITEM_PICKUP_STATUS_HPP_
#define ROBOT_GAME_STATUSES_ITEM_PICKUP_STATUS_HPP_

#include "items/IItem.hpp"
#include "statuses/IStatus.hpp"
#include <memory>

class ItemPickupStatus : public IStatus {
public:
	explicit ItemPickupStatus(std::unique_ptr<IItem> item);

	StatusType getType() const override { return StatusType::ITEM_PICKUP; }
	std::string getName() const override { return "Получение предмета"; }
	int getValue() const override { return 0; }
	std::vector<int> getParameters() const override { return {}; }

	void onApply(Robot& robot) override;
	void stack(const IStatus&) override {}
	void onTurnEnd(Robot&) override {}
	bool isExpired() const override { return true; }

	bool blocksMovement() const override { return false; }
	bool blocksAbility() const override { return false; }
	int absorbDamage(int damage) override { return damage; }
	int getDamageBonus() const override { return 0; }

private:
	std::unique_ptr<IItem> item_;
};

#endif
