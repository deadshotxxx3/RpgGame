#include "items/AttackBoostItem.hpp"
#include "entities/Robot.hpp"
#include "statuses/AttackBoostStatus.hpp"
#include <memory>
#include <stdexcept>

AttackBoostItem::AttackBoostItem(int bonus, int turns) : bonus_(bonus), turns_(turns) {
	if (bonus <= 0 || turns <= 0) {
		throw std::invalid_argument("AttackBoostItem: бонус и число ходов должны быть > 0");
	}
}

std::string AttackBoostItem::getName() const {
	return "Усиление атаки (+" + std::to_string(bonus_) + " к урону, ходов: " +
		std::to_string(turns_) + ")";
}

void AttackBoostItem::use(Robot& robot) {
	robot.addStatus(std::make_unique<AttackBoostStatus>(bonus_, turns_));
}
