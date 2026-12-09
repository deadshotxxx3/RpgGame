#include "abilities/AreaStrikeAbility.hpp"
#include "statuses/OverloadStatus.hpp"
#include "world/Field.hpp"
#include <memory>
#include <stdexcept>

namespace {
	constexpr int kRadiusPerUpgrade = 1;
}

AreaStrikeAbility::AreaStrikeAbility(int damage, int radius, int energyCost)
	: damage_(damage), radius_(radius), energyCost_(energyCost) {
	if (damage <= 0 || radius <= 0 || energyCost <= 0) {
		throw std::invalid_argument("AreaStrikeAbility: параметры должны быть > 0");
	}
}

std::string AreaStrikeAbility::getDescription() const {
	return "Удар вокруг (урон " + std::to_string(damage_) +
		", радиус " + std::to_string(radius_) + ", стоимость " + std::to_string(energyCost_) + ")";
}

bool AreaStrikeAbility::use(Field& field, Point user, Point) {
	bool hitSomebody = false;

	for (const Point& position : field.getRobotPositions()) {
		if (position == user || user.distanceTo(position) > radius_) {
			continue;
		}

		field.getRobotAt(position).addStatus(std::make_unique<OverloadStatus>());
		field.damageRobot(user, position, damage_);
		hitSomebody = true;
	}

	for (const Point& factoryTopLeft : field.getFactoriesNear(user, radius_)) {
		field.damageFactory(user, factoryTopLeft, damage_);
		hitSomebody = true;
	}
	return hitSomebody;
}

void AreaStrikeAbility::upgrade() {
	radius_ += kRadiusPerUpgrade;
}
