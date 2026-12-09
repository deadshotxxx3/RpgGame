#ifndef ROBOT_GAME_ITEMS_ATTACK_BOOST_ITEM_HPP_
#define ROBOT_GAME_ITEMS_ATTACK_BOOST_ITEM_HPP_

#include "items/IItem.hpp"

class AttackBoostItem : public IItem {
public:
	AttackBoostItem(int bonus, int turns);

	ItemType getType() const override { return ItemType::ATTACK_BOOST; }
	std::string getName() const override;
	std::vector<int> getParameters() const override { return {bonus_, turns_}; }
	void use(Robot& robot) override;

private:
	int bonus_;
	int turns_;
};

#endif
