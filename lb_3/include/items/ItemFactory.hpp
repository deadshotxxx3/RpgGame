#ifndef ROBOT_GAME_ITEMS_ITEM_FACTORY_HPP_
#define ROBOT_GAME_ITEMS_ITEM_FACTORY_HPP_

#include "items/IItem.hpp"
#include "items/ItemType.hpp"
#include "utils/RandomGenerator.hpp"
#include <memory>
#include <vector>

class ItemFactory {
public:
	std::unique_ptr<IItem> create(ItemType type) const;
	std::unique_ptr<IItem> createRandom();
	std::unique_ptr<IItem> restore(ItemType type, const std::vector<int>& parameters) const;

private:
	RandomGenerator random_;
};

#endif
