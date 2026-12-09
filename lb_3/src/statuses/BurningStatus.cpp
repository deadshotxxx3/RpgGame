#include "statuses/BurningStatus.hpp"
#include "entities/Robot.hpp"
#include <stdexcept>

namespace {
	constexpr int kDamagePerTurn = 2;
}

BurningStatus::BurningStatus(int turns) : turns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("BurningStatus: число ходов должно быть > 0");
	}
}

void BurningStatus::onTurnEnd(Robot& robot) {
	robot.changeHp(-kDamagePerTurn);
	--turns_;
}
