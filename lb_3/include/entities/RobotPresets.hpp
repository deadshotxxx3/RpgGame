#ifndef ROBOT_GAME_ENTITIES_ROBOT_PRESETS_HPP_
#define ROBOT_GAME_ENTITIES_ROBOT_PRESETS_HPP_

#include "abilities/AbilityFactory.hpp"
#include "entities/Robot.hpp"
#include "entities/RobotFactory.hpp"

class RobotPresets {
public:
	Robot createPlayer() const;
	Robot createEnemy(int rank);
	Robot createAlly() const;
	RobotFactory createFactory(int enemyRank, int spawnInterval) const;

private:
	AbilityFactory abilityFactory_;
};

#endif
