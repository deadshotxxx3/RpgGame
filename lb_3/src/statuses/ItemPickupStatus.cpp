#include "statuses/ItemPickupStatus.hpp"
#include "entities/Robot.hpp"
#include <stdexcept>

ItemPickupStatus::ItemPickupStatus(std::unique_ptr<IItem> item) : item_(std::move(item)) {
	if (!item_) {
		throw std::invalid_argument("ItemPickupStatus: предмет не должен быть пустым");
	}
}

void ItemPickupStatus::onApply(Robot& robot) {
	if (robot.hasInventory() && item_) {
		robot.getInventory().addItem(std::move(item_));
	}
}
