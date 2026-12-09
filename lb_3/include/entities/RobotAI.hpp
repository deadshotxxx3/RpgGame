#ifndef ROBOT_GAME_ENTITIES_ROBOT_AI_HPP_
#define ROBOT_GAME_ENTITIES_ROBOT_AI_HPP_

#include "utils/RandomGenerator.hpp"
#include "world/Field.hpp"
#include "world/Point.hpp"

class RobotAI {
public:
	Point decideStep(Point selfPosition, const Field& field);
	Point useAbilities(Point selfPosition, Field& field) const;

private:
	RandomGenerator random_;

	Point findClosestTarget(Point selfPosition, const Field& field, bool lookForEnemy) const;
	bool isBadlyHurt(const Robot& robot) const;
	Point teleportToEnemy(int abilityIndex, Point selfPosition, Field& field) const;

	Point stepToward(Point from, Point target, const Field& field) const;
	bool canStep(Point from, Point step, const Field& field) const;
	int directionOf(int delta) const;
	Point randomStep();
};

#endif
