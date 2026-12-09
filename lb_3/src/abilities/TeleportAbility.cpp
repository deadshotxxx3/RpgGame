#include "abilities/TeleportAbility.hpp"
#include "world/Field.hpp"
#include <algorithm>
#include <stdexcept>

namespace {
	constexpr int kCostReductionPerUpgrade = 1;
	constexpr int kMinEnergyCost = 3;
}

TeleportAbility::TeleportAbility(int range, int energyCost)
	: range_(range), energyCost_(energyCost) {
	if (range <= 0 || energyCost <= 0) {
		throw std::invalid_argument("TeleportAbility: параметры должны быть > 0");
	}
}

std::string TeleportAbility::getDescription() const {
	return "Телепорт (дальность " + std::to_string(range_) + ", стоимость " +
		std::to_string(energyCost_) + ")";
}

bool TeleportAbility::use(Field& field, Point user, Point target) {
	if (user.distanceTo(target) > range_) {
		return false;
	}
	return field.teleportRobot(user, target);
}

void TeleportAbility::upgrade() {
	energyCost_ = std::max(kMinEnergyCost, energyCost_ - kCostReductionPerUpgrade);
}
