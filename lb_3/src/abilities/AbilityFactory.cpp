#include "abilities/AbilityFactory.hpp"
#include "abilities/AreaStrikeAbility.hpp"
#include "abilities/HealAbility.hpp"
#include "abilities/RangedStrikeAbility.hpp"
#include "abilities/TeleportAbility.hpp"
#include <stdexcept>

namespace {
	constexpr int kAreaStrikeDamage = 3;
	constexpr int kAreaStrikeRadius = 1;
	constexpr int kAreaStrikeCost = 6;

	constexpr int kRangedStrikeDamage = 4;
	constexpr int kRangedStrikeRange = 3;
	constexpr int kRangedStrikeCost = 5;
	constexpr int kRangedStrikeBurningTurns = 2;

	constexpr int kHealAmount = 5;
	constexpr int kHealCost = 5;
	constexpr int kEnemyHealAmount = 2;
	constexpr int kEnemyHealCost = 4;

	constexpr int kTeleportRange = 5;
	constexpr int kTeleportCost = 7;

	constexpr int kHealChancePercent = 50;
	constexpr int kMaxPercent = 100;
}

std::unique_ptr<IAbility> AbilityFactory::create(AbilityType type) const {
	switch (type) {
		case AbilityType::AREA_STRIKE:
			return std::make_unique<AreaStrikeAbility>(kAreaStrikeDamage, kAreaStrikeRadius,
				kAreaStrikeCost);
		case AbilityType::RANGED_STRIKE:
			return std::make_unique<RangedStrikeAbility>(kRangedStrikeDamage, kRangedStrikeRange,
				kRangedStrikeCost, kRangedStrikeBurningTurns);
		case AbilityType::HEAL:
			return std::make_unique<HealAbility>(kHealAmount, kHealCost);
		case AbilityType::TELEPORT:
			return std::make_unique<TeleportAbility>(kTeleportRange, kTeleportCost);
	}
	throw std::invalid_argument("AbilityFactory: неизвестный тип способности");
}

std::unique_ptr<IAbility> AbilityFactory::createEnemyAbility() {
	if (random_.nextInt(1, kMaxPercent) <= kHealChancePercent) {
		return std::make_unique<HealAbility>(kEnemyHealAmount, kEnemyHealCost);
	}
	return create(AbilityType::TELEPORT);
}

std::unique_ptr<IAbility> AbilityFactory::restore(AbilityType type,
		const std::vector<int>& parameters) const {
	int count = static_cast<int>(parameters.size());
	if (type == AbilityType::AREA_STRIKE && count == 3) {
		return std::make_unique<AreaStrikeAbility>(parameters[0], parameters[1], parameters[2]);
	}
	if (type == AbilityType::RANGED_STRIKE && count == 4) {
		return std::make_unique<RangedStrikeAbility>(parameters[0], parameters[1], parameters[2],
			parameters[3]);
	}
	if (type == AbilityType::HEAL && count == 2) {
		return std::make_unique<HealAbility>(parameters[0], parameters[1]);
	}
	if (type == AbilityType::TELEPORT && count == 2) {
		return std::make_unique<TeleportAbility>(parameters[0], parameters[1]);
	}
	throw std::invalid_argument("AbilityFactory: неверное число параметров способности");
}
