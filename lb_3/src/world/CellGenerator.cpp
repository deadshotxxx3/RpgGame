#include "world/CellGenerator.hpp"
#include <stdexcept>

namespace {
	constexpr int kMaxPercent = 100;
	constexpr int kImpassableChancePercent = 15;

	constexpr int kLowCostChancePercent = 60;
	constexpr int kMediumCostChancePercent = 25;
	constexpr int kLowCost = 1;
	constexpr int kMediumCost = 2;
	constexpr int kHighCost = 3;

	constexpr int kTwoStatusesDivider = 4;

	const std::vector<StatusType> kCellStatusTypes = {
		StatusType::SLOW,
		StatusType::OVERLOAD,
		StatusType::BURNING,
		StatusType::SHIELD,
		StatusType::ITEM_PICKUP
	};
}

CellGenerator::CellGenerator(int statusChancePercent)
	: statusChancePercent_(statusChancePercent) {
	if (statusChancePercent < 0 || statusChancePercent > kMaxPercent) {
		throw std::invalid_argument("CellGenerator: шанс статуса должен быть от 0 до 100");
	}
}

Cell CellGenerator::generate() {
	if (random_.nextInt(1, kMaxPercent) <= kImpassableChancePercent) {
		return Cell(TypeCell::IMPASSABLE, kLowCost, {});
	}
	return Cell(TypeCell::PASSABLE, generateCost(), generateStatuses());
}

int CellGenerator::generateCost() {
	int roll = random_.nextInt(1, kMaxPercent);
	if (roll <= kLowCostChancePercent) {
		return kLowCost;
	}
	if (roll <= kLowCostChancePercent + kMediumCostChancePercent) {
		return kMediumCost;
	}
	return kHighCost;
}

std::vector<StatusType> CellGenerator::generateStatuses() {
	int roll = random_.nextInt(1, kMaxPercent);
	int count = 0;
	if (roll <= statusChancePercent_ / kTwoStatusesDivider) {
		count = 2;
	}
	else if (roll <= statusChancePercent_) {
		count = 1;
	}

	int typesCount = static_cast<int>(kCellStatusTypes.size());
	std::vector<StatusType> statuses;
	for (int i = 0; i < count; ++i) {
		statuses.push_back(kCellStatusTypes[random_.nextInt(0, typesCount - 1)]);
	}
	return statuses;
}
