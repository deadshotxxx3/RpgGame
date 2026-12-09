#include "items/Inventory.hpp"
#include <stdexcept>

namespace {
	constexpr int kMaxItems = 5;
}

bool Inventory::addItem(std::unique_ptr<IItem> item) {
	if (!item) {
		throw std::invalid_argument("Inventory: предмет не должен быть пустым");
	}
	if (getItemCount() >= kMaxItems) {
		return false;
	}
	items_.push_back(std::move(item));
	return true;
}

void Inventory::useItem(int index, Robot& robot) {
	std::unique_ptr<IItem> item = std::move(items_.at(index));
	items_.erase(items_.begin() + index);
	item->use(robot);
}
