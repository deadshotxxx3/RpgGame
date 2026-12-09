#ifndef ROBOT_GAME_ITEMS_ENERGY_CELL_ITEM_HPP_
#define ROBOT_GAME_ITEMS_ENERGY_CELL_ITEM_HPP_

#include "items/IItem.hpp"

class EnergyCellItem : public IItem {
public:
	explicit EnergyCellItem(int energyAmount);

	ItemType getType() const override { return ItemType::ENERGY_CELL; }
	std::string getName() const override;
	std::vector<int> getParameters() const override { return {energyAmount_}; }
	void use(Robot& robot) override;

private:
	int energyAmount_;
};

#endif
