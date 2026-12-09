#ifndef ROBOT_GAME_ITEMS_I_ITEM_HPP_
#define ROBOT_GAME_ITEMS_I_ITEM_HPP_

#include "items/ItemType.hpp"
#include <string>
#include <vector>

class Robot;

class IItem {
public:
	virtual ~IItem() = default;

	virtual ItemType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual std::vector<int> getParameters() const = 0;
	virtual void use(Robot& robot) = 0;
};

#endif
