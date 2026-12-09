#include "abilities/RangedStrikeAbility.hpp"
#include "statuses/BurningStatus.hpp"
#include "world/Field.hpp"
#include <memory>
#include <stdexcept>

namespace {
	constexpr int kDamagePerUpgrade = 2;
}

RangedStrikeAbility::RangedStrikeAbility(int damage, int range, int energyCost, int burningTurns)
	: damage_(damage), range_(range), energyCost_(energyCost), burningTurns_(burningTurns) {
	if (damage <= 0 || range <= 0 || energyCost <= 0 || burningTurns <= 0) {
		throw std::invalid_argument("RangedStrikeAbility: параметры должны быть > 0");
	}
}

std::string RangedStrikeAbility::getDescription() const {
	return "Дальний удар (урон " + std::to_string(damage_) +
		", дальность " + std::to_string(range_) + ", стоимость " +
		std::to_string(energyCost_) + ")";
}

bool RangedStrikeAbility::use(Field& field, Point user, Point target) {
	bool isInRange = user.distanceTo(target) <= range_;
	if (target == user || !isInRange) {
		return false;
	}

	if (field.isPartOfAnyFactory(target)) {
		field.damageFactory(user, target, damage_);
		return true;
	}
	if (!field.hasRobotAt(target)) {
		return false;
	}

	field.getRobotAt(target).addStatus(std::make_unique<BurningStatus>(burningTurns_));
	field.damageRobot(user, target, damage_);
	return true;
}

void RangedStrikeAbility::upgrade() {
	damage_ += kDamagePerUpgrade;
}
