#include "items/ItemFactory.hpp"
#include "items/AttackBoostItem.hpp"
#include "items/EnergyCellItem.hpp"
#include "items/HealthKitItem.hpp"
#include <stdexcept>
#include <vector>

namespace {
	constexpr int kHealthKitAmount = 8;
	constexpr int kEnergyCellAmount = 6;
	constexpr int kAttackBoostBonus = 3;
	constexpr int kAttackBoostTurns = 3;
}

std::unique_ptr<IItem> ItemFactory::create(ItemType type) const {
	switch (type) {
		case ItemType::HEALTH_KIT:
			return std::make_unique<HealthKitItem>(kHealthKitAmount);
		case ItemType::ENERGY_CELL:
			return std::make_unique<EnergyCellItem>(kEnergyCellAmount);
		case ItemType::ATTACK_BOOST:
			return std::make_unique<AttackBoostItem>(kAttackBoostBonus, kAttackBoostTurns);
	}
	throw std::invalid_argument("ItemFactory: неизвестный тип предмета");
}

std::unique_ptr<IItem> ItemFactory::createRandom() {
	const std::vector<ItemType> types = {
		ItemType::HEALTH_KIT,
		ItemType::ENERGY_CELL,
		ItemType::ATTACK_BOOST
	};
	int typesCount = static_cast<int>(types.size());
	return create(types[random_.nextInt(0, typesCount - 1)]);
}

std::unique_ptr<IItem> ItemFactory::restore(ItemType type,
		const std::vector<int>& parameters) const {
	int count = static_cast<int>(parameters.size());
	if (type == ItemType::HEALTH_KIT && count == 1) {
		return std::make_unique<HealthKitItem>(parameters[0]);
	}
	if (type == ItemType::ENERGY_CELL && count == 1) {
		return std::make_unique<EnergyCellItem>(parameters[0]);
	}
	if (type == ItemType::ATTACK_BOOST && count == 2) {
		return std::make_unique<AttackBoostItem>(parameters[0], parameters[1]);
	}
	throw std::invalid_argument("ItemFactory: неверное число параметров предмета");
}
