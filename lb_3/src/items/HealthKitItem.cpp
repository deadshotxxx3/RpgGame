#include "items/HealthKitItem.hpp"
#include "entities/Robot.hpp"
#include <stdexcept>

HealthKitItem::HealthKitItem(int healAmount) : healAmount_(healAmount) {
	if (healAmount <= 0) {
		throw std::invalid_argument("HealthKitItem: лечение должно быть > 0");
	}
}

std::string HealthKitItem::getName() const {
	return "Аптечка (+" + std::to_string(healAmount_) + " ОЗ)";
}

void HealthKitItem::use(Robot& robot) {
	robot.changeHp(healAmount_);
}
