#include "items/EnergyCellItem.hpp"
#include "entities/Robot.hpp"
#include <stdexcept>

EnergyCellItem::EnergyCellItem(int energyAmount) : energyAmount_(energyAmount) {
	if (energyAmount <= 0) {
		throw std::invalid_argument("EnergyCellItem: количество энергии должно быть > 0");
	}
}

std::string EnergyCellItem::getName() const {
	return "Батарея (+" + std::to_string(energyAmount_) + " к энергии)";
}

void EnergyCellItem::use(Robot& robot) {
	robot.restoreEnergy(energyAmount_);
}
