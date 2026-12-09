#include "game/ComputerTurns.hpp"
#include <set>
#include <stdexcept>

namespace {
	constexpr Point kNoStep{0, 0};
}

void ComputerTurns::run(Field& field, ILogger& logger) {
	std::set<Point> finishedPositions;

	for (const Point& position : field.getRobotPositions()) {
		bool isPlayer = position == field.getPlayerPosition();
		bool hasActed = finishedPositions.count(position) > 0;
		bool canAct = !field.isPlayerDead() && !isPlayer && !hasActed &&
			field.hasRobotAt(position);
		if (canAct) {
			try {
				finishedPositions.insert(moveRobot(field, position, logger));
			}
			catch (const std::logic_error& error) {
				logger.log(LogLevel::GAME_ERROR, "Робот " + position.toString() +
					" пропустил ход из-за ошибки: " + error.what());
			}
		}
	}
}

Point ComputerTurns::moveRobot(Field& field, Point position, ILogger& logger) {
	std::string name = getRobotName(field, position);
	int hpBefore = field.getRobotAt(position).getStats().hp;

	Point afterAbilities = ai_.useAbilities(position, field);
	if (afterAbilities != position) {
		logger.log(LogLevel::GAME_INFO, name + " " + position.toString() +
			" телепортировался в " + afterAbilities.toString());
	}
	position = afterAbilities;
	if (field.getRobotAt(position).getStats().hp > hpBefore) {
		logger.log(LogLevel::GAME_INFO, name + " " + position.toString() + " вылечился");
	}

	int remainingSpeed = field.getRobotAt(position).getStats().speed;
	bool isMoving = true;
	while (isMoving && remainingSpeed > 0) {
		Point step = ai_.decideStep(position, field);
		Point target = position + step;
		std::string targetText = describeTarget(field, position, target);

		MoveStepResult result = MoveStepResult::BLOCKED;
		if (step != kNoStep) {
			result = field.moveRobotStep(position, step, remainingSpeed);
		}

		if (result == MoveStepResult::MOVED) {
			logger.log(LogLevel::GAME_INFO, name + " переместился из " + position.toString() +
				" в " + target.toString());
			position = target;
		}
		else {
			if (result == MoveStepResult::INTERACTED) {
				logger.log(LogLevel::GAME_INFO, name + " " + position.toString() + " " +
					targetText);
			}
			isMoving = false;
		}
	}
	return position;
}

std::string ComputerTurns::getRobotName(const Field& field, Point position) const {
	if (field.getRobotAt(position).getStats().team == TypeRobot::HOSTILE) {
		return "Враг";
	}
	return "Союзник";
}

std::string ComputerTurns::describeTarget(const Field& field, Point from, Point target) const {
	if (field.isPartOfAnyFactory(target)) {
		return "атаковал завод в " + target.toString();
	}
	if (!field.hasRobotAt(target)) {
		return "";
	}
	if (target == field.getPlayerPosition()) {
		return "атаковал игрока в " + target.toString();
	}
	TypeRobot ownTeam = field.getRobotAt(from).getStats().team;
	if (field.getRobotAt(target).getStats().team == ownTeam) {
		return "вылечил робота в " + target.toString();
	}
	return "атаковал робота в " + target.toString();
}
