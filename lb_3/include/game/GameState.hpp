#ifndef ROBOT_GAME_GAME_GAME_STATE_HPP_
#define ROBOT_GAME_GAME_GAME_STATE_HPP_

#include "game/Difficulty.hpp"
#include "world/Field.hpp"
#include <string>

struct GameState {
	std::string modeName;
	int levelNumber;
	Difficulty difficulty;
	int remainingSpeed;
	bool abilityUsedThisTurn;
	Field field;
};

#endif
