#include "abilities/HealAbility.hpp"
#include "statuses/ShieldStatus.hpp"
#include "world/Field.hpp"
#include <memory>
#include <stdexcept>

namespace {
	constexpr int kHealPerUpgrade = 3;
}

HealAbility::HealAbility(int healAmount, int energyCost)
	: healAmount_(healAmount), energyCost_(energyCost) {
	if (healAmount <= 0 || energyCost <= 0) {
		throw std::invalid_argument("HealAbility: параметры должны быть > 0");
	}
}

std::string HealAbility::getDescription() const {
	return "Лечение (+" + std::to_string(healAmount_) + " ОЗ, стоимость " +
		std::to_string(energyCost_) + ")";
}

bool HealAbility::use(Field& field, Point user, Point) {
	Robot& robot = field.getRobotAt(user);
	int missingHp = robot.getStats().maxHp - robot.getStats().hp;

	robot.changeHp(healAmount_);
	if (healAmount_ > missingHp) {
		robot.addStatus(std::make_unique<ShieldStatus>(healAmount_ - missingHp));
	}
	return true;
}

void HealAbility::upgrade() {
	healAmount_ += kHealPerUpgrade;
}
