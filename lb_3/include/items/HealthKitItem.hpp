#ifndef ROBOT_GAME_ITEMS_HEALTH_KIT_ITEM_HPP_
#define ROBOT_GAME_ITEMS_HEALTH_KIT_ITEM_HPP_

#include "items/IItem.hpp"

class HealthKitItem : public IItem {
public:
	explicit HealthKitItem(int healAmount);

	ItemType getType() const override { return ItemType::HEALTH_KIT; }
	std::string getName() const override;
	std::vector<int> getParameters() const override { return {healAmount_}; }
	void use(Robot& robot) override;

private:
	int healAmount_;
};

#endif
