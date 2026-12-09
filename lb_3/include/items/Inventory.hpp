#ifndef ROBOT_GAME_ITEMS_INVENTORY_HPP_
#define ROBOT_GAME_ITEMS_INVENTORY_HPP_

#include "items/IItem.hpp"
#include <memory>
#include <vector>

class Inventory {
public:
	bool addItem(std::unique_ptr<IItem> item);
	void useItem(int index, Robot& robot);

	int getItemCount() const { return static_cast<int>(items_.size()); }
	const IItem& getItem(int index) const { return *items_.at(index); }

private:
	std::vector<std::unique_ptr<IItem>> items_;
};

#endif
