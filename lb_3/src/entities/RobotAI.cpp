#include "entities/RobotAI.hpp"
#include <cstdlib>
#include <utility>

namespace {
	constexpr Point kNoStep{0, 0};
	constexpr Point kSteps[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
	constexpr int kStepsCount = 4;
	constexpr int kBadlyHurtDivider = 2;
}

Point RobotAI::decideStep(Point selfPosition, const Field& field) {
	Point enemy = findClosestTarget(selfPosition, field, true);
	if (enemy != selfPosition) {
		return stepToward(selfPosition, enemy, field);
	}

	Point injuredAlly = findClosestTarget(selfPosition, field, false);
	if (injuredAlly != selfPosition) {
		return stepToward(selfPosition, injuredAlly, field);
	}
	return randomStep();
}

Point RobotAI::useAbilities(Point selfPosition, Field& field) const {
	Robot& robot = field.getRobotAt(selfPosition);

	for (int i = 0; i < robot.getAbilityCount(); ++i) {
		AbilityType type = robot.getAbility(i).getType();
		if (type == AbilityType::HEAL && isBadlyHurt(robot)) {
			robot.useAbility(i, field, selfPosition, selfPosition);
		}
		else if (type == AbilityType::TELEPORT) {
			selfPosition = teleportToEnemy(i, selfPosition, field);
		}
	}
	return selfPosition;
}

Point RobotAI::findClosestTarget(Point selfPosition, const Field& field,
		bool lookForEnemy) const {
	const RobotStats& selfStats = field.getRobotAt(selfPosition).getStats();
	Point closest = selfPosition;
	int closestDistance = selfStats.visionRadius + 1;

	for (const Point& position : field.getRobotPositions()) {
		const RobotStats& stats = field.getRobotAt(position).getStats();
		bool isEnemy = stats.team != selfStats.team;
		bool isInjuredAlly = !isEnemy && stats.hp < stats.maxHp;
		bool isSuitable = lookForEnemy ? isEnemy : isInjuredAlly;

		int distance = selfPosition.distanceTo(position);
		if (position != selfPosition && isSuitable && distance < closestDistance) {
			closestDistance = distance;
			closest = position;
		}
	}
	return closest;
}

bool RobotAI::isBadlyHurt(const Robot& robot) const {
	return robot.getStats().hp <= robot.getStats().maxHp / kBadlyHurtDivider;
}

Point RobotAI::teleportToEnemy(int abilityIndex, Point selfPosition, Field& field) const {
	Robot& robot = field.getRobotAt(selfPosition);
	Point enemy = findClosestTarget(selfPosition, field, true);
	bool canReachByWalking = selfPosition.distanceTo(enemy) <= robot.getStats().speed;
	if (enemy == selfPosition || canReachByWalking) {
		return selfPosition;
	}

	for (const Point& step : kSteps) {
		Point destination = enemy + step;
		AbilityResult result = robot.useAbility(abilityIndex, field, selfPosition, destination);
		if (result == AbilityResult::USED) {
			return destination;
		}
		if (result != AbilityResult::INVALID_TARGET) {
			return selfPosition;
		}
	}
	return selfPosition;
}

Point RobotAI::stepToward(Point from, Point target, const Field& field) const {
	int dx = target.x - from.x;
	int dy = target.y - from.y;

	Point primaryStep{directionOf(dx), 0};
	Point secondaryStep{0, directionOf(dy)};
	if (std::abs(dy) > std::abs(dx)) {
		std::swap(primaryStep, secondaryStep);
	}

	if (canStep(from, primaryStep, field)) {
		return primaryStep;
	}
	if (canStep(from, secondaryStep, field)) {
		return secondaryStep;
	}
	return kNoStep;
}

bool RobotAI::canStep(Point from, Point step, const Field& field) const {
	return step != kNoStep && field.isPassable(from + step);
}

int RobotAI::directionOf(int delta) const {
	if (delta > 0) {
		return 1;
	}
	if (delta < 0) {
		return -1;
	}
	return 0;
}

Point RobotAI::randomStep() {
	return kSteps[random_.nextInt(0, kStepsCount - 1)];
}
