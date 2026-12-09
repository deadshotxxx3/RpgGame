#include "statuses/StatusFactory.hpp"
#include "statuses/AttackBoostStatus.hpp"
#include "statuses/BurningStatus.hpp"
#include "statuses/ItemPickupStatus.hpp"
#include "statuses/OverloadStatus.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/SlowStatus.hpp"
#include <stdexcept>

namespace {
	constexpr int kCellSlowTurns = 1;
	constexpr int kCellBurningTurns = 2;
	constexpr int kCellShieldAmount = 3;
	constexpr int kRandomAttackBonus = 2;
	constexpr int kRandomAttackTurns = 2;

	const std::vector<StatusType> kRandomStatusTypes = {
		StatusType::SLOW,
		StatusType::OVERLOAD,
		StatusType::BURNING,
		StatusType::SHIELD,
		StatusType::ATTACK_BOOST
	};
}

std::unique_ptr<IStatus> StatusFactory::createCellStatus(StatusType type) {
	switch (type) {
		case StatusType::SLOW:
			return std::make_unique<SlowStatus>(kCellSlowTurns);
		case StatusType::OVERLOAD:
			return std::make_unique<OverloadStatus>();
		case StatusType::BURNING:
			return std::make_unique<BurningStatus>(kCellBurningTurns);
		case StatusType::SHIELD:
			return std::make_unique<ShieldStatus>(kCellShieldAmount);
		case StatusType::ITEM_PICKUP:
			return std::make_unique<ItemPickupStatus>(itemFactory_.createRandom());
		case StatusType::ATTACK_BOOST:
			break;
	}
	throw std::invalid_argument("StatusFactory: этот статус нельзя положить на клетку");
}

std::unique_ptr<IStatus> StatusFactory::createRandom() {
	int typesCount = static_cast<int>(kRandomStatusTypes.size());
	StatusType type = kRandomStatusTypes[random_.nextInt(0, typesCount - 1)];
	if (type == StatusType::ATTACK_BOOST) {
		return std::make_unique<AttackBoostStatus>(kRandomAttackBonus, kRandomAttackTurns);
	}
	return createCellStatus(type);
}

std::unique_ptr<IStatus> StatusFactory::restore(StatusType type,
		const std::vector<int>& parameters) const {
	int count = static_cast<int>(parameters.size());
	if (type == StatusType::SLOW && count == 1) {
		return std::make_unique<SlowStatus>(parameters[0]);
	}
	if (type == StatusType::OVERLOAD && count == 0) {
		return std::make_unique<OverloadStatus>();
	}
	if (type == StatusType::BURNING && count == 1) {
		return std::make_unique<BurningStatus>(parameters[0]);
	}
	if (type == StatusType::SHIELD && count == 1) {
		return std::make_unique<ShieldStatus>(parameters[0]);
	}
	if (type == StatusType::ATTACK_BOOST && count == 2) {
		return std::make_unique<AttackBoostStatus>(parameters[0], parameters[1]);
	}
	throw std::invalid_argument("StatusFactory: этот статус нельзя восстановить из сохранения");
}
