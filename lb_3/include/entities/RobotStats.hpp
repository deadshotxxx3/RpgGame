#ifndef ROBOT_GAME_ENTITIES_ROBOT_STATS_HPP_
#define ROBOT_GAME_ENTITIES_ROBOT_STATS_HPP_

#include "entities/TypeRobot.hpp"

struct RobotStats {
	TypeRobot team;
	int maxHp;
	int damage;
	int heal;
	int maxEnergy;
	int needExp;
	int speed;
	int visionRadius;

	int hp = 0;
	int energy = 0;
	int currentExp = 0;
	int rank = 1;
};

#endif
